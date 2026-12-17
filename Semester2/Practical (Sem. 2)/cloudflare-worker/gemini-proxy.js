
const GOOGLE_GEMINI = "https://generativelanguage.googleapis.com";

const CORS = {
  "Access-Control-Allow-Origin": "*",
  "Access-Control-Allow-Methods": "GET, POST, OPTIONS",
  "Access-Control-Allow-Headers": "Content-Type, x-goog-api-key, x-proxy-secret",
  "Access-Control-Max-Age": "86400",
};

export default {
  async fetch(request, env) {
    if (request.method === "OPTIONS") {
      return new Response(null, { status: 204, headers: CORS });
    }

    const url = new URL(request.url);

    // Защита прокси (если задан PROXY_SECRET в Cloudflare)
    if (env.PROXY_SECRET) {
      const secret = request.headers.get("x-proxy-secret");
      if (secret !== env.PROXY_SECRET) {
        return json({ error: "Неверный x-proxy-secret" }, 401);
      }
    }

    // Health check
    if (url.pathname === "/" || url.pathname === "/health") {
      return json({
        ok: true,
        service: "gemini-proxy",
        has_worker_key: Boolean(env.GEMINI_API_KEY),
        usage: "POST /v1beta/models/{model}:generateContent",
      });
    }

    // Только пути Gemini API
    if (!url.pathname.startsWith("/v1beta/") && !url.pathname.startsWith("/v1/")) {
      return json({
        error: "Используйте путь /v1beta/models/...",
        example: "/v1beta/models/gemini-2.0-flash-lite:generateContent",
      }, 404);
    }

    // Ключ: сначала из запроса (.env), иначе из секрета Worker
    const headerKey = request.headers.get("x-goog-api-key");
    const apiKey =
      headerKey ||
      env.GEMINI_API_KEY ||
      url.searchParams.get("key");

    if (!apiKey) {
      return json({
        error: "Нужен API-ключ Gemini",
        hint: "Добавьте GEMINI_API_KEY в Secrets Worker или передайте x-goog-api-key",
      }, 400);
    }

    // Собираем URL к Google (запрос идёт из дата-центра Cloudflare)
    const target = new URL(GOOGLE_GEMINI + url.pathname);
    target.searchParams.set("key", apiKey);

    const upstream = await fetch(target.toString(), {
      method: request.method,
      headers: {
        "Content-Type": request.headers.get("Content-Type") || "application/json",
      },
      body: ["GET", "HEAD"].includes(request.method) ? undefined : request.body,
    });

    const outHeaders = new Headers(CORS);
    const ct = upstream.headers.get("Content-Type");
    if (ct) outHeaders.set("Content-Type", ct);

    return new Response(upstream.body, {
      status: upstream.status,
      headers: outHeaders,
    });
  },
};

function json(data, status = 200) {
  return new Response(JSON.stringify(data, null, 2), {
    status,
    headers: { ...CORS, "Content-Type": "application/json; charset=utf-8" },
  });
}
