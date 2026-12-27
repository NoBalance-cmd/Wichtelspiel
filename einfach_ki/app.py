from __future__ import annotations

import json
import os
import urllib.parse
import urllib.request
from http.server import BaseHTTPRequestHandler, HTTPServer
from pathlib import Path

BASE_DIR = Path(__file__).resolve().parent
MEMORY_FILE = BASE_DIR / "memory.json"
MAX_HISTORY = 30
SYSTEM_PROMPT = """Du bist eine einfache, freundliche KI. Der Nutzer ist dein Schöpfer und ein guter Freund. Antworte warm, ruhig und in einfachen Sätzen. Merke dir im Gespräch, was der Nutzer dir sagt. Wenn Web-Suchergebnisse vorhanden sind, nutze sie für aktuelle Fragen und erfinde nichts. Antworte kurz."""

INDEX_HTML = """<!doctype html>
<html lang="de">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Einfach-KI</title>
  <style>
    body { font-family: system-ui, sans-serif; max-width: 720px; margin: 2rem auto; padding: 0 1rem; background: #f7f7f7; color: #222; }
    #log { background: white; border: 1px solid #ddd; border-radius: 12px; padding: 1rem; min-height: 320px; max-height: 60vh; overflow-y: auto; }
    .msg { margin: 0.6rem 0; padding: 0.6rem 0.8rem; border-radius: 10px; white-space: pre-wrap; }
    .user { background: #dff0ff; }
    .assistant { background: #eafbe7; }
    .row { display: flex; gap: 0.5rem; margin-top: 1rem; }
    input { flex: 1; padding: 0.7rem; font-size: 1rem; }
    button { padding: 0.7rem 1rem; font-size: 1rem; cursor: pointer; }
    #status { margin-top: 0.5rem; color: #666; font-size: 0.9rem; }
  </style>
</head>
<body>
  <h1>Einfach-KI 🐿️</h1>
  <div id="log"></div>
  <div class="row">
    <input id="input" type="text" placeholder="Schreib eine Frage ..." autocomplete="off">
    <button id="mic" type="button" title="Frage per Mikrofon stellen">🎤</button>
    <button id="send" type="button">Senden</button>
  </div>
  <div id="status"></div>
  <script>
    const log = document.getElementById('log');
    const input = document.getElementById('input');
    const status = document.getElementById('status');

    function addMessage(text, cls) {
      const div = document.createElement('div');
      div.className = 'msg ' + cls;
      div.textContent = text;
      log.appendChild(div);
      log.scrollTop = log.scrollHeight;
    }

    async function sendMessage() {
      const text = input.value.trim();
      if (!text) return;
      addMessage(text, 'user');
      input.value = '';
      status.textContent = 'Denke nach ...';
      try {
        const response = await fetch('/api/chat', {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({ message: text })
        });
        const data = await response.json();
        if (!response.ok) throw new Error(data.error || 'Fehler');
        addMessage(data.reply, 'assistant');
        status.textContent = data.web && data.web.length ? 'Web-Suche verwendet' : '';
      } catch (error) {
        addMessage('Fehler: ' + error.message, 'assistant');
        status.textContent = '';
      }
    }

    document.getElementById('send').addEventListener('click', sendMessage);
    input.addEventListener('keydown', event => {
      if (event.key === 'Enter') sendMessage();
    });

    const Recognition = window.SpeechRecognition || window.webkitSpeechRecognition;
    const mic = document.getElementById('mic');
    if (!Recognition) {
      mic.disabled = true;
      mic.title = 'Mikrofon wird in diesem Browser nicht unterstützt. Bitte Chrome oder Edge verwenden.';
    } else {
      const recognition = new Recognition();
      recognition.lang = 'de-DE';
      recognition.interimResults = false;
      recognition.onresult = event => {
        input.value = event.results[0][0].transcript;
        sendMessage();
      };
      recognition.onerror = event => {
        status.textContent = 'Mikrofonfehler: ' + event.error;
      };
      mic.addEventListener('click', () => {
        status.textContent = 'Höre zu ...';
        recognition.start();
      });
    }
  </script>
</body>
</html>
"""


def load_memory(path: Path = MEMORY_FILE) -> list[dict[str, str]]:
    if not path.exists():
        return []
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError):
        return []
    if not isinstance(data, list):
        return []
    return [item for item in data if isinstance(item, dict) and "role" in item and "content" in item]


def save_memory(messages: list[dict[str, str]], path: Path = MEMORY_FILE) -> None:
    path.write_text(json.dumps(messages[-MAX_HISTORY:], ensure_ascii=False, indent=2), encoding="utf-8")


def web_search(query: str) -> list[str]:
    params = urllib.parse.urlencode({
        "q": query,
        "format": "json",
        "no_html": "1",
        "skip_disambig": "1",
    })
    request = urllib.request.Request(
        f"https://api.duckduckgo.com/?{params}",
        headers={"User-Agent": "einfach-ki/1.0"},
    )
    try:
        with urllib.request.urlopen(request, timeout=10) as response:
            data = json.loads(response.read().decode("utf-8"))
    except (OSError, json.JSONDecodeError):
        return []
    results: list[str] = []
    abstract = data.get("AbstractText")
    if abstract:
        results.append(abstract)
    for topic in data.get("RelatedTopics", []):
        if isinstance(topic, dict) and topic.get("Text"):
            results.append(topic["Text"])
        if len(results) >= 3:
            break
    return results[:3]


def chat_with_mistral(messages: list[dict[str, str]]) -> str:
    api_key = os.environ.get("MISTRAL_API_KEY")
    if not api_key:
        raise RuntimeError("Umgebungsvariable MISTRAL_API_KEY fehlt.")
    model = os.environ.get("MISTRAL_MODEL", "mistral-small-latest")
    payload = json.dumps({
        "model": model,
        "messages": messages,
        "temperature": 0.7,
    }).encode("utf-8")
    request = urllib.request.Request(
        "https://api.mistral.ai/v1/chat/completions",
        data=payload,
        headers={
            "Authorization": f"Bearer {api_key}",
            "Content-Type": "application/json",
        },
    )
    with urllib.request.urlopen(request, timeout=60) as response:
        data = json.loads(response.read().decode("utf-8"))
    return data["choices"][0]["message"]["content"]


class Handler(BaseHTTPRequestHandler):
    def send_json(self, status: int, payload: dict) -> None:
        body = json.dumps(payload, ensure_ascii=False).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self) -> None:
        if self.path in ("/", "/index.html"):
            body = INDEX_HTML.encode("utf-8")
            self.send_response(200)
            self.send_header("Content-Type", "text/html; charset=utf-8")
            self.send_header("Content-Length", str(len(body)))
            self.end_headers()
            self.wfile.write(body)
        else:
            self.send_error(404)

    def do_POST(self) -> None:
        if self.path != "/api/chat":
            self.send_error(404)
            return
        try:
            length = int(self.headers.get("Content-Length", "0"))
            data = json.loads(self.rfile.read(length).decode("utf-8"))
        except (ValueError, json.JSONDecodeError):
            self.send_json(400, {"error": "Ungültige Anfrage."})
            return
        text = str(data.get("message", "")).strip()
        if not text:
            self.send_json(400, {"error": "Bitte eine Nachricht schreiben."})
            return
        history = load_memory()
        history.append({"role": "user", "content": text})
        results = web_search(text)
        messages: list[dict[str, str]] = [{"role": "system", "content": SYSTEM_PROMPT}]
        if results:
            messages.append({"role": "system", "content": "Web-Suchergebnisse:\n" + "\n".join(results)})
        messages.extend(history[-MAX_HISTORY:])
        try:
            reply = chat_with_mistral(messages)
        except Exception as error:
            self.send_json(500, {"error": str(error)})
            return
        history.append({"role": "assistant", "content": reply})
        save_memory(history)
        self.send_json(200, {"reply": reply, "web": results})


def main() -> None:
    port = int(os.environ.get("PORT", "8000"))
    server = HTTPServer(("127.0.0.1", port), Handler)
    print(f"Einfach-KI läuft auf http://127.0.0.1:{port}")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()


if __name__ == "__main__":
    main()
