# STATUS – Einstiegsdatei (max. 60 Zeilen)

Zuletzt aktualisiert: 2026-12-19 · von: Claude (Cloud-Sitzung)

> **WICHTIG – Stand unbestätigt.** Dieser Stand stammt aus dem Git-Repo (letzter Commit 2026-11-22). Laut Klio ist das Repo **nicht mehr aktuell**: nicht alles ließ sich hochladen. Die erste lokale Sitzung muss diese Datei gegen den echten Stand auf `D:\gamer\gamer` prüfen und korrigieren.

## Projekt in einem Satz
Open-World-Koop-Siedlungs-RPG (Wikinger), Unreal 5.8.4 (Source-Build `E:\UE58`), Projekt `game/` (C++), Leitspiel Aska. Regeln: `CLAUDE.md`.

## Stand laut Repo (22.11.2026, nicht lokal geprüft)
- Phase 0 fertig, Phase 1 (Vertical Slice) weitgehend: Koop bis 8 Spieler, Figur, Sammeln, Bauen, Dorfbewohner, Essen/Feldbau, Taverne, Speichern, Leben/Tod.
- Danach: Kreaturen-/Kampfdaten (Schritt 1), Ausrüstung und Spielerwerte (2a). Nahkampf gegen Platzhalter (2b) ist nur Entwurf (`docs/26_schritt2b_nahkampf_platzhalter.md`).
- Details und Tests: `docs/02_phasenplan.md` (große Datei, nur abschnittsweise lesen).

## Bekannte Risiken
- Laut `PROJEKT_STATUS.md` waren MetaHuman-Figuren, neue Waffen-/Werkzeugmodelle und ca. 30 geänderte Dateien nicht in Git. **Vor jedem Verschieben: lokale Vollkopie des Projektordners anlegen.**
- `game/Config/DefaultEngine.ini` enthält ein Token und ist absichtlich nicht im Repo.

## Messbasis Kontext (2026-12-19, vor dem Umbau)
Quelle: Kontext-Anzeige von Klio (Claude Code, Cloud-Sitzung, Fenster 400.000 Token). Von Klio abgelesen, von mir nicht selbst gemessen. Eine einzelne Sitzung, kein Durchschnitt.

| Posten | Token | Anteil |
|---|---|---|
| Nachrichten | 108.811 | 27,2 % |
| MCP-Tools | 56.306 | 14,1 % |
| System-Tools | 21.306 | 5,3 % |
| Systemaufforderung | 13.370 | 3,3 % |
| MCP-Server-Anweisungen | 9.882 | 2,5 % |
| Puffer Komprimierung | 33.000 | 8,3 % |
| Frei | 144.000 | 36,0 % |

- **Fester Anteil vor der ersten Nachricht** (MCP-Tools + Anweisungen + System-Tools + Systemaufforderung): 100.864 Token = 25,2 %. Der Umbau in `work/` ändert diesen Teil **nicht**; er wirkt nur auf „Nachrichten“. Geladen: 58 MCP-Tools, 187 Skills, 4 eigene Agents.
- Einstellung „Automatisch komprimieren ab“: 400.000 (auto).
- Pflicht-Einstieg der Dateien (`python work/check.py entry`): 13,4 KB, ca. 3.400 Token (Schätzung Bytes/4).
- **Vergleich nach dem Umbau:** gleiche Art Aufgabe in neuer Sitzung stellen und dieselbe Anzeige ablesen. Nur „Nachrichten“ nach der ersten Antwort vergleichen, nicht die Gesamtsumme.

## Nächster Schritt
**T-001** Arbeitssystem lokal einführen (siehe `work/CODEX_AUFTRAG_UMBAU.md`). Danach Fachaufgaben laut `work/BOARD.md`.

## Wartet auf Klio
- Bestätigung jedes Verschiebens/Archivierens (Teams, Gesamtdokumentation, alte Aufgabendateien) – einzeln.
- Änderung an `CLAUDE.md`/`AGENTS.md` (Verweis auf `work/`): Wortlaut-Vorschlag liegt im Codex-Auftrag.
- Welche Aufgabe nach T-001 zuerst? (Kandidaten im BOARD, alle unbestätigt.)

## Gesperrt / Hinweise
- Unreal nur ein Agent gleichzeitig (`tools/unreal_lock.ps1`).
- Unreal-Build nur bei geschlossenem Editor.
