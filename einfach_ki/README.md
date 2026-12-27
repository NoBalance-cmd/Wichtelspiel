# Einfach-KI

Kleines lokales KI-Programm ohne zusätzliche Python-Pakete.

## Start

1. Python 3 installieren.
2. Die Umgebungsvariable `MISTRAL_API_KEY` mit deinem Mistral-API-Schlüssel setzen.
3. In diesem Ordner ausführen:

```bash
python3 app.py
```

4. Im Browser `http://127.0.0.1:8000` öffnen.

Optional kann `MISTRAL_MODEL` den Modellnamen setzen; Standard ist `mistral-small-latest`. Mit `PORT` lässt sich der Port ändern.

## Funktionen

- Freundliche, einfache Antworten; der Nutzer wird als Schöpfer und Freund behandelt.
- Web-Suche über DuckDuckGo für aktuelle Fragen.
- Mikrofon-Fragen im Browser; dafür Chrome oder Edge verwenden.
- Gesprächsgedächtnis in `memory.json` im selben Ordner, maximal die letzten 30 Nachrichten.

Der Server bindet nur an `127.0.0.1` und ist nicht von außen erreichbar.

## Tests

```bash
python3 -m unittest discover -s einfach_ki
```
