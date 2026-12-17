const GOOGLE_GEMINI = "https://generativelanguage.googleapis.com";

const CORS = {
  "Access-Control-Allow-Origin": "*",
  "Access-Control-Allow-Methods": "GET, POST, OPTIONS",
  "Access-Control-Allow-Headers": "Content-Type, x-goog-api-key, x-proxy-secret",
  "Access-Control-Max-Age": "86400",
};

// Ищем ключ под разными именами (частые опечатки в Cloudflare)
function getApiKey(env, request) {
  const fromEnv =
    env.GEMINI_API_KEY ||
    env.GEMINT_API_KEY ||
    env.GOOGLE_API_KEY ||
    env.API_KEY;
  return (
    fromEnv ||
    request.headers.get("x-goog-api-key") ||
    new URL(request.url).searchParams.get("key") ||
    ""
  );
}

export default {
  async fetch(request, env) {
    if (request.method === "OPTIONS") {
      return new Response(null, { status: 204, headers: CORS });
    }

    const url = new URL(request.url);

    if (env.PROXY_SECRET) {
      const secret = request.headers.get("x-proxy-secret");
      if (secret !== env.PROXY_SECRET) {
        return json({ error: "Неверный x-proxy-secret" }, 401);
      }
    }

    if (url.pathname === "/" || url.pathname === "/health") {
      const foundSecrets = [];
      if (env.GEMINI_API_KEY) foundSecrets.push("GEMINI_API_KEY");
      if (env.GEMINT_API_KEY) foundSecrets.push("GEMINT_API_KEY (опечатка!)");
      if (env.GOOGLE_API_KEY) foundSecrets.push("GOOGLE_API_KEY");
      if (env.API_KEY) foundSecrets.push("API_KEY");

      return json({
        ok: true,
        service: "gemini-proxy",
        has_worker_key: foundSecrets.length > 0,
        secrets_found: foundSecrets,
        hint: foundSecrets.length === 0
          ? "Секрет не найден. Имя должно быть GEMINI_API_KEY. После добавления нажмите Deploy!"
          : "Ключ в Worker найден",
      });
    }

    if (!url.pathname.startsWith("/v1beta/") && !url.pathname.startsWith("/v1/")) {
      return json({ error: "Используйте /v1beta/models/..." }, 404);
    }

    const headerKey = request.headers.get("x-goog-api-key");
    const apiKey =
      headerKey ||
      env.GEMINI_API_KEY ||
      new URL(request.url).searchParams.get("key") ||
      "";

    if (!apiKey) {
      return json({
        error: "Нужен API-ключ Gemini",
        hint: "Cloudflare: Settings → Secrets → GEMINI_API_KEY → Deploy. Или передайте x-goog-api-key",
      }, 400);
    }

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
