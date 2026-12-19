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

## Nächster Schritt
**T-001** Arbeitssystem lokal einführen (siehe `work/CODEX_AUFTRAG_UMBAU.md`). Danach Fachaufgaben laut `work/BOARD.md`.

## Wartet auf Klio
- Bestätigung jedes Verschiebens/Archivierens (Teams, Gesamtdokumentation, alte Aufgabendateien) – einzeln.
- Änderung an `CLAUDE.md`/`AGENTS.md` (Verweis auf `work/`): Wortlaut-Vorschlag liegt im Codex-Auftrag.
- Welche Aufgabe nach T-001 zuerst? (Kandidaten im BOARD, alle unbestätigt.)

## Gesperrt / Hinweise
- Unreal nur ein Agent gleichzeitig (`tools/unreal_lock.ps1`).
- Unreal-Build nur bei geschlossenem Editor.
