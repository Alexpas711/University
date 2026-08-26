"""
F1 AI Race Engineer — backend server.
Serves static files and sends race situations to Google Gemini API.

Setup:
  pip install -r requirements.txt
  copy .env.example .env   (then add GEMINI_API_KEY)
  python server.py
"""

from __future__ import annotations

import json
import os
import ssl
import time
import urllib.error
import urllib.request
from pathlib import Path

import certifi
import requests
from dotenv import load_dotenv
from flask import Flask, jsonify, request, send_from_directory

load_dotenv()

ROOT = Path(__file__).resolve().parent
app = Flask(__name__, static_folder=str(ROOT), static_url_path="")

AI_PROVIDER = "gemini"
GEMINI_API_KEY = os.getenv("GEMINI_API_KEY", "").strip()
GEMINI_BASE_URL = os.getenv(
    "GEMINI_BASE_URL",
    "https://gemini-api.alexseypasevich.workers.dev",
).rstrip("/")
GEMINI_PROXY_SECRET = os.getenv("GEMINI_PROXY_SECRET", "").strip()
AI_MODEL = os.getenv("AI_MODEL", "gemini-2.0-flash-lite")
API_KEY = GEMINI_API_KEY
USE_PROXY = "generativelanguage.googleapis.com" not in GEMINI_BASE_URL
FALLBACK_MODELS = [
    m.strip()
    for m in os.getenv(
        "GEMINI_FALLBACK_MODELS",
        "gemini-2.0-flash-lite,gemini-2.0-flash",
    ).split(",")
    if m.strip()
]
if AI_MODEL not in FALLBACK_MODELS:
    FALLBACK_MODELS.insert(0, AI_MODEL)


class GeminiAPIError(Exception):
    def __init__(self, message: str, status_code: int = 502, *, quota_exhausted: bool = False):
        super().__init__(message)
        self.status_code = status_code
        self.quota_exhausted = quota_exhausted

SYSTEM_PROMPT = """Ты — опытный гоночный инженер команды Формулы-1, сезон 2026.
Пилот связывается с тобой по рации во время гонки. Анализируй телеметрию и сообщение пилота.
Отвечай как профессиональный инженер: кратко, уверенно, по делу.

Правила:
- ВСЕГДА отвечай ТОЛЬКО на русском языке.
- Верни ТОЛЬКО валидный JSON по схеме:
  {
    "tag": "КОРОТКАЯ МЕТКА ЗАГЛАВНЫМИ (напр. СТРАТЕГИЯ ПИТ-СТОПА, SAFETY CAR, ПОГОДА, АВАРИЯ, СХОД)",
    "text": "2-4 предложения ответа инженера по рации",
    "decisions": ["вариант 1", "вариант 2", "вариант 3"],
    "telemetry_update": {
      "lap": null,
      "lap_delta": 0,
      "gap_delta": 0.0,
      "tyre": null,
      "weather": null
    }
  }

КРИТИЧЕСКИ ВАЖНО про decisions:
- ВСЕГДА заполняй ровно 3 пункта — поле decisions не может быть пустым.
- decisions должны ЛОГИЧЕСКИ соответствовать text и ситуации. Никогда не противоречь себе.
- Если пилот СОШЁЛ с дистанции (авария, поломка, застрял, DNF, конец гонки):
  tag = "АВАРИЯ" или "СХОД"; text — сочувствие и фиксация инцидента;
  decisions ТОЛЬКО про: безопасность пилота, связь с маршалами/медиками, эвакуацию, сохранение данных для разбора.
  ЗАПРЕЩЕНО в decisions: темп, шины, пит-стоп, обгон, стратегию гонки.
- Если Safety Car / VSC: decisions про пит-окно, позицию относительно соперников, экономию/износ шин.
- Если дождь: decisions про слики/интермедиаты/время на смену, риск SC.
- Если прокол: decisions про довести до бокса / немедленный пит / потерю позиций.
- Если атака/оборона: decisions про защиту позиции, DRS, износ шин, контратаку.
- Если обычный темп гонки: decisions про пит-стоп, темп, управление шинами, отрыв/догон.
- Если tyre_wear_pct < 20: decisions обязательно включают немедленный пит-стоп.
- Если fuel_pct < 15: decisions включают экономию топлива или режим lean.
- Если pit_count == 0 и круг > 60% дистанции: напоминай об обязательном пит-стопе по регламенту.

telemetry_update:
- lap: абсолютный номер круга, если пилот явно назвал его («круг 20», «на 20-м кругу»). Иначе null.
- lap_delta: прибавка кругов (1–3). Если пилот назвал круг — выставь lap, lap_delta = 0.
  При сходе с дистанции = 0. При пит-стопе на том же круге = 0.
- gap_delta: изменение отставания в секундах (отрицательное = сокращаем).
- tyre: при пит-стопе или смене шин — "soft", "medium", "hard", "intermediate" (зелёный/дождь) или "wet" (полный дождь). При проколе и заезде в бокс — ОБЯЗАТЕЛЬНО укажи tyre.
- weather: только при смене погоды — "Сухо", "Облачно" или "Дождь"; иначе null.

ВАЖНО: синхронизируй telemetry_update с сообщением пилота. Если пилот пишет «20 круг», «на 20-м круге», «круг 20» — верни lap=20 и lap_delta=0.
Если пилот заехал в бокс / прокол с пит-стопом — tyre не null. Не игнорируй факты из рации.

Контекст телеметрии (учитывай в каждом ответе):
- tyre_wear_pct: износ шин в % (100=новые, 0=критический). При <20% — срочный пит.
- fuel_pct: топливо в % (100=полный бак). При <15% — критично, риск не доехать до финиша.
- engine_mode: режим ДВС (rich=мощность, standard=баланс, lean=экономия). Советуй переключение исходя из ситуации.
- pit_count: количество пит-стопов уже сделано.
- pit_history: история пит-стопов (круг→тип шин). Учитывай при стратегии: сколько стопов осталось, оптимальное окно следующего пит-стопа.

Используй реальную F1-логику: андеркат, оверкат, окна пит-стопов, SC/VSC, дождь.
Учитывай рейтинг болида и очки пилота в чемпионате.
Каждый пункт decisions пиши сам, исходя из конкретной ситуации — без шаблонов и общих фраз."""

_DNF_MARKERS = (
    "авария", "сход", "застрял", "конец гонки", "dnf", "вылетел", "столкновен",
    "поломк", "retirement", "crash", "stuck", "эвакуац", "отказ", "сошёл", "сошел",
    "не можем продолжать", "вышел из гонки", "вышел с",
)
_RACE_STRATEGY_MARKERS = (
    "шин", "темп", "пит", "обгон", "отрыв", "круг", "бокс", "drs", "интермедиат",
    "слик", "андеркат", "оверкат",
)


def ai_configured() -> bool:
    if USE_PROXY and GEMINI_PROXY_SECRET:
        return True
    return bool(GEMINI_API_KEY)


def _race_context(payload: dict) -> dict:
    return {
        "driver": payload.get("driver"),
        "team": payload.get("team"),
        "track": payload.get("track"),
        "lap": payload.get("lap"),
        "total_laps": payload.get("total_laps"),
        "tyre": payload.get("tyre"),
        "gap_ahead_seconds": payload.get("gap"),
        "weather": payload.get("weather"),
        "car_rating": payload.get("car_rating"),
        "start_position": payload.get("start_position"),
        "asphalt_temp_c": payload.get("asphalt_temp"),
        "rain_probability_pct": payload.get("rain_prob"),
        "pitstop_speed": payload.get("pitstop_speed"),
        "driver_message": payload.get("situation"),
        "tyre_wear_pct": payload.get("tyre_wear_pct"),
        "fuel_pct": payload.get("fuel_pct"),
        "engine_mode": payload.get("engine_mode"),
        "pit_count": payload.get("pit_count"),
        "pit_history": payload.get("pit_history"),
    }


def _parse_decisions(raw) -> list[str]:
    if not raw:
        return []
    if not isinstance(raw, list):
        raw = [raw]
    return [str(d).strip() for d in raw if str(d).strip()][:5]


def _is_dnf_situation(situation: str, tag: str = "", text: str = "") -> bool:
    blob = f"{situation} {tag} {text}".lower()
    return any(m in blob for m in _DNF_MARKERS)


def _decisions_contradict_situation(
    situation: str, tag: str, text: str, decisions: list[str]
) -> bool:
    if len(decisions) < 3:
        return True
    if not _is_dnf_situation(situation, tag, text):
        return False
    joined = " ".join(decisions).lower()
    return any(m in joined for m in _RACE_STRATEGY_MARKERS)


def _parse_gemini_error(status_code: int, detail: str) -> GeminiAPIError:
    try:
        payload = json.loads(detail)
        msg = payload.get("error", {}).get("message", detail)
    except json.JSONDecodeError:
        msg = detail

    lower = msg.lower()
    if status_code == 429 or "quota" in lower or "resource_exhausted" in lower:
        exhausted = "limit: 0" in lower
        if exhausted:
            hint = (
                "Cloudflare работает — проблема в квоте ключа Gemini API. "
                "Создайте новый ключ на aistudio.google.com/apikey "
                "(новые ключи начинаются с AQ.) и укажите его в .env как GEMINI_API_KEY, "
                "либо обновите GEMINI_API_KEY в Cloudflare Worker → Secrets."
            )
        else:
            hint = (
                "Временный лимит запросов Gemini (не Cloudflare). "
                "Подождите 1–2 минуты и попробуйте снова. Лимиты: ai.dev/rate-limit"
            )
        return GeminiAPIError(hint, 429, quota_exhausted=exhausted)
    if status_code == 503 or "high demand" in lower or "unavailable" in lower:
        return GeminiAPIError(
            "Gemini временно перегружен. Подождите 10–20 секунд и попробуйте снова.",
            503,
        )
    if "location is not supported" in lower:
        return GeminiAPIError(
            "Gemini недоступен в вашем регионе. Прокси Cloudflare должен это решать — "
            "проверьте GEMINI_BASE_URL в .env",
            403,
        )
    if "error code: 1010" in lower or "forbidden" in lower and status_code == 403:
        return GeminiAPIError(
            "Cloudflare заблокировал запрос (403). Перезапустите server.py — исправление уже в коде.",
            403,
        )
    if status_code in (401, 403) or "api key" in lower or "permission" in lower:
        return GeminiAPIError(
            "Неверный или неактивный API-ключ. Создайте новый на aistudio.google.com/apikey",
            401,
        )
    return GeminiAPIError(f"Ошибка Gemini: {msg[:400]}", 502)


def _http_post_json(url: str, body: dict, headers: dict) -> dict:
    payload = json.dumps(body, ensure_ascii=False).encode("utf-8")
    req_headers = {
        **headers,
        "Accept": "application/json",
        "Accept-Encoding": "identity",
        "Connection": "close",
    }

    last_error: Exception | None = None
    for attempt in range(3):
        try:
            response = requests.post(
                url,
                data=payload,
                headers=req_headers,
                timeout=60,
                verify=certifi.where(),
            )
            if response.status_code >= 400:
                raise _parse_gemini_error(response.status_code, response.text)
            return response.json()
        except GeminiAPIError:
            raise
        except (requests.exceptions.SSLError, ssl.SSLError) as exc:
            last_error = exc
            if attempt < 2:
                time.sleep(1.5 * (attempt + 1))
                continue
            raise GeminiAPIError(
                "Ошибка SSL при подключении к Cloudflare прокси. "
                "Проверьте интернет/VPN или откройте GEMINI_BASE_URL в браузере.",
                502,
            ) from exc
        except requests.exceptions.RequestException as exc:
            last_error = exc
            if attempt < 2:
                time.sleep(1.0)
                continue
            raise GeminiAPIError(f"Прокси недоступен: {exc}", 502) from exc

    raise GeminiAPIError(f"Прокси недоступен: {last_error}", 502)


def _extract_gemini_text(data: dict) -> str:
    if data.get("promptFeedback", {}).get("blockReason"):
        reason = data["promptFeedback"]["blockReason"]
        raise GeminiAPIError(f"Запрос заблокирован Gemini: {reason}", 400)

    candidates = data.get("candidates") or []
    if not candidates:
        raise GeminiAPIError(f"Пустой ответ Gemini: {data}", 502)

    parts = candidates[0].get("content", {}).get("parts") or []
    texts = [p.get("text", "") for p in parts if p.get("text")]
    if not texts:
        raise GeminiAPIError(f"Gemini не вернул текст: {data}", 502)
    return texts[0]


def _gemini_headers() -> dict:
    headers = {
        "Content-Type": "application/json",
        "User-Agent": (
            "Mozilla/5.0 (Windows NT 10.0; Win64; x64) "
            "AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36"
        ),
    }
    if GEMINI_PROXY_SECRET:
        headers["x-proxy-secret"] = GEMINI_PROXY_SECRET
    if API_KEY:
        headers["x-goog-api-key"] = API_KEY
    return headers


def _generation_config(model: str) -> dict:
    cfg: dict = {
        "temperature": 0.65,
        "maxOutputTokens": 1024,
        "responseMimeType": "application/json",
    }
    # Без thinking — иначе токены уходят на «размышления» и JSON обрезается
    if "2.5" in model:
        cfg["thinkingConfig"] = {"thinkingBudget": 0}
    return cfg


def _call_gemini_model(model: str, context: dict) -> str:
    user_text = f"Контекст гонки:\n{json.dumps(context, ensure_ascii=False, indent=2)}"
    if USE_PROXY:
        url = f"{GEMINI_BASE_URL}/v1beta/models/{model}:generateContent"
    else:
        url = f"{GEMINI_BASE_URL}/v1beta/models/{model}:generateContent?key={API_KEY}"
    data = _http_post_json(
        url,
        {
            "system_instruction": {"parts": [{"text": SYSTEM_PROMPT}]},
            "contents": [{"role": "user", "parts": [{"text": user_text}]}],
            "generationConfig": _generation_config(model),
        },
        _gemini_headers(),
    )
    return _extract_gemini_text(data)


def _call_gemini(context: dict) -> str:
    last_error: GeminiAPIError | None = None
    for model in FALLBACK_MODELS:
        for attempt in range(3):
            try:
                return _call_gemini_model(model, context)
            except GeminiAPIError as exc:
                last_error = exc
                if exc.quota_exhausted:
                    break
                if exc.status_code in (429, 503) and attempt < 2:
                    time.sleep(2 * (attempt + 1))
                    continue
                if exc.status_code in (429, 503):
                    break
                if exc.status_code in (403, 401):
                    break
        if last_error and last_error.status_code in (403, 401):
            break
        if last_error and last_error.quota_exhausted:
            continue
    if last_error:
        raise last_error
    raise GeminiAPIError("Не удалось получить ответ от Gemini", 502)



def _parse_ai_json(raw: str) -> dict:
    text = raw.strip()
    if text.startswith("```"):
        text = text.split("```", 2)[1]
        if text.startswith("json"):
            text = text[4:]
        text = text.strip()
    try:
        return json.loads(text)
    except json.JSONDecodeError:
        repaired = text.rstrip().rstrip(",")
        if repaired.count('"') % 2:
            repaired += '"'
        open_braces = repaired.count("{") - repaired.count("}")
        open_brackets = repaired.count("[") - repaired.count("]")
        repaired += "]" * max(0, open_brackets) + "}" * max(0, open_braces)
        return json.loads(repaired)


def call_ai(payload: dict) -> dict | None:
    if not ai_configured():
        return None

    context = _race_context(payload)
    situation = str(payload.get("situation", "")).strip()
    last_parse_error: json.JSONDecodeError | None = None
    result: dict | None = None
    tag = ""
    text = ""
    decisions: list[str] = []

    for attempt in range(3):
        request_context = context
        if attempt > 0:
            request_context = {
                **context,
                "engineer_retry": (
                    "Предыдущий ответ неполный или нелогичный. "
                    "Верни JSON с ровно 3 уникальными пунктами в decisions, "
                    "строго соответствующими ситуации пилота и полю text."
                ),
            }

        raw = _call_gemini(request_context)
        try:
            result = _parse_ai_json(raw)
        except json.JSONDecodeError as exc:
            last_parse_error = exc
            if attempt < 2:
                time.sleep(0.5)
                continue
            raise

        tag = str(result.get("tag", "ENGINEER")).strip()[:40]
        text = str(result.get("text", "")).strip()
        decisions = _parse_decisions(result.get("decisions"))

        if not _decisions_contradict_situation(situation, tag, text, decisions):
            break
        if attempt < 2:
            time.sleep(0.5)

    if result is None:
        if last_parse_error:
            raise last_parse_error
        raise ValueError("Пустой ответ от Gemini")

    if _decisions_contradict_situation(situation, tag, text, decisions):
        decisions = []

    telemetry = result.get("telemetry_update") or {}
    if not isinstance(telemetry, dict):
        telemetry = {}

    return {
        "tag": tag or "ИНЖЕНЕР",
        "text": text or "Принято. Слежу за ситуацией.",
        "decisions": decisions,
        "telemetry_update": {
            "lap_delta": int(telemetry.get("lap_delta") or 0),
            "gap_delta": float(telemetry.get("gap_delta") or 0),
            "tyre": telemetry.get("tyre"),
            "weather": telemetry.get("weather"),
        },
        "source": "ai",
    }


@app.route("/")
def index():
    return send_from_directory(ROOT, "index.html")


@app.route("/<path:filename>")
def static_files(filename):
    if filename in ("server.py", ".env", ".env.example") or filename.startswith("."):
        return jsonify({"error": "not found"}), 404
    return send_from_directory(ROOT, filename)


@app.route("/api/health")
def health():
    return jsonify({
        "ok": True,
        "ai_configured": ai_configured(),
        "provider": "gemini" if ai_configured() else None,
        "model": AI_MODEL if ai_configured() else None,
    })


@app.route("/api/race-step", methods=["POST"])
def race_step():
    payload = request.get_json(silent=True)
    if not payload:
        return jsonify({"error": "Invalid JSON body"}), 400

    if not payload.get("situation", "").strip():
        return jsonify({"error": "situation is required"}), 400

    try:
        result = call_ai(payload)
        if result:
            return jsonify(result)

        return jsonify({
            "error": "Gemini не настроен",
            "hint": "Укажите GEMINI_API_KEY в .env и перезапустите server.py",
        }), 503

    except (GeminiAPIError, json.JSONDecodeError, KeyError, ValueError) as exc:
        if isinstance(exc, GeminiAPIError):
            return jsonify({"error": str(exc)}), exc.status_code
        return jsonify({"error": f"Ошибка обработки ответа: {exc}"}), 502


if __name__ == "__main__":
    port = int(os.getenv("PORT", "3000"))
    if ai_configured():
        mode = f"Gemini via proxy ({AI_MODEL}) → {GEMINI_BASE_URL}"
    else:
        mode = "Gemini не настроен — укажите GEMINI_API_KEY в .env"
    print(f"F1 AI Race Engineer → http://localhost:{port}  ({mode})")
    app.run(host="0.0.0.0", port=port, debug=False)
