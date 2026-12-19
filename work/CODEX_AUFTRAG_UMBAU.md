# AUFTRAG T-001: Arbeitssystem lokal einführen

Für: Codex (oder Claude Code) auf dem lokalen PC, Projektordner `D:\gamer\gamer`. Auftraggeber: Klio.
Überarbeitet gegenüber dem ChatGPT-Entwurf: **Bestätigungspflicht bleibt, Rollen bleiben, Umfang klein.**

## Ziel
Eine neue Sitzung findet mit `CLAUDE.md`/`AGENTS.md` + `work/STATUS.md` + `docs/INDEX.md` (zusammen unter ca. 15 KB) den Stand und die nächste Aufgabe, ohne große Dokumente zu laden. Keine Fachagenten, keine Abteilungen.

## Harte Regeln (gelten vor allem anderen)
1. **Bestätigungspflicht, jedes Mal neu:** Vor Verschieben, Umbenennen, Löschen (auch „Archivieren“) und vor Änderungen an `CLAUDE.md`, `AGENTS.md`, `.gitignore`, `.gitattributes`, `*.uproject`, `game/Config/*`, `*.Build.cs`, `*.Target.cs`, Plugin-Einstellungen **einzeln fragen und die Antwort abwarten**. „Reversibel per Git“ ersetzt keine Bestätigung. Keine Sammelfreigabe.
2. **Neue Dateien anlegen** ist erlaubt. `docs/01_entscheidungen.md` nur ergänzen.
3. Nicht anfassen ohne Freigabe: `game/` (Code, Content, Config), `data/`, Unreal-Asset-Pfade, Blender-Verknüpfungen, Build-Dateien. Organisation und Technik getrennt halten.
4. Rollen bleiben: Claude Code = Code/Systeme/Daten/Tests. Codex = Design und Struktur in `design/`, `work/`, `docs/INDEX.md`. Wer das ändern will, fragt Klio.
5. Nichts erfinden. Was nicht geprüft wurde, wird so genannt. Widersprüche melden, nicht still auflösen.
6. Keine Subagenten, keine parallelen KI-Instanzen.

## Schritte
**0. Sicherung (vor allem anderen, Klio muss bestätigen, dass sie existiert)**
Vollkopie des Projektordners auf eine andere Platte (z. B. `E:`) **oder** Nachweis, dass eine besteht. Grund: laut `PROJEKT_STATUS.md` sind MetaHuman-Figuren, neue Modelle und ca. 30 geänderte Dateien nicht in Git. Danach `git status` festhalten, Branch `migration/arbeitssystem` anlegen. Ungesicherte Änderungen von Klio nicht überschreiben.

**1. Dateien aus dem Repo-Stand übernehmen** (liegen schon: `work/README.md`, `STATUS.md`, `BOARD.md`, `LOG.md`, `tasks/_vorlage.md`, `check.py`, `docs/INDEX.md`). Mit dem lokalen Stand abgleichen, nichts überschreiben, was lokal neuer ist.

**2. Echten Stand eintragen (T-002)**
`work/STATUS.md` gegen den lokalen Stand prüfen und korrigieren: Was läuft wirklich, letzter Test, was fehlt in Git. Aufgaben in `work/BOARD.md` mit dem lokalen Stand abgleichen. Nur Belegtes eintragen, sonst „unbestätigt“.

**3. Messen (Basis)**
`python work/check.py sizes` und `python work/check.py entry` ausführen, Zahlen im Abschlussbericht festhalten. Wenn ein echter Tokenizer verfügbar ist, damit gegenprüfen und beides getrennt ausweisen (Schätzung vs. gemessen).

**4. Vorschläge, die Klio einzeln bestätigen muss** (nicht selbst ausführen, erst fragen):
| Nr. | Vorschlag | Betrifft |
|---|---|---|
| V1 | `design/inbox/teams/` (10 Teamdateien, README, Gemini-Auswertung) nach `archiv/teams/` verschieben | Verschieben |
| V2 | `design/inbox/teams/aufgaben/G-001…G-006` nach `archiv/` verschieben (sind in `BOARD.md` als T-010…T-015 übernommen; Links in BOARD danach anpassen) | Verschieben |
| V3 | `docs/KUESTENASCHE_GESAMTDOKUMENTATION_PROJEKT.md` (797 KB) nach `archiv/` verschieben. Im Repo-Stand keine Verweise gefunden; lokal vorher mit Suche prüfen | Verschieben |
| V4 | `CLAUDE.md`: Abschnitt „Aktueller Stand“ durch Verweis auf `work/STATUS.md` ersetzen; Einstiegsregel „zuerst `work/STATUS.md`“ ergänzen | Kernelement |
| V5 | `AGENTS.md`: gleicher Verweis, plus „Subagenten aus“ | Kernelement |
| V6 | `README.md` ist vom 12.11. veraltet (sagt „Projekt noch nicht angelegt“): neu schreiben, kurz | Bearbeiten |
| V7 | `PROJEKT_STATUS.md` (20 KB, Umzugs-Bestandsaufnahme) nach `archiv/` oder `work/` verschieben | Verschieben |
| V8 | `.gitignore`: große Assets (`game/Content/**` Binärdaten, `Assets/**` Rohdaten) vom Git ausnehmen, Sicherung per Ordnerkopie statt Git LFS (LFS ist ab einer Grenze kostenpflichtig) | Kernelement |

Pro Vorschlag: Zielpfad nennen, betroffene Links vorher mit `python work/check.py links` und Suche prüfen, Klio fragen, Antwort abwarten, ausführen, `check.py` erneut laufen lassen.

**5. Wiederaufnahme-Test**
In einer neuen, leeren Sitzung nur `CLAUDE.md`/`AGENTS.md` + `work/STATUS.md` + `docs/INDEX.md` lesen und prüfen: Kann sie die nächste Aufgabe benennen und die richtige Zusatzdatei dafür finden? Ergebnis ehrlich festhalten (auch wenn es misslingt).

## Abnahme
- `python work/check.py` ohne neue Fehler (1 bekannter kaputter Link: G-001 → `Blender_Kuestenasche_Rebuild_2026-11-18/`, lokal prüfen).
- Pflicht-Einstieg unter 15 KB (`check.py entry`).
- Jede Verschiebung/Änderung mit Klios Bestätigung im `work/LOG.md` belegt.
- Sicherung nachgewiesen, Migrationsbranch vorhanden, nichts gelöscht.

## Abschlussbericht (kurz, in `work/LOG.md` + Antwort)
Was verschoben/angelegt wurde · Messwerte vorher/nachher (Schätzung kennzeichnen) · Testergebnis Schritt 5 · Risiken · offene Entscheidungen für Klio · nächster Schritt.
Nicht behaupten: Tokeneinsparung in Prozent ohne Messung. Das ChatGPT-Rechenbeispiel (87,5 %) beruht auf angenommenen Eingaben.
