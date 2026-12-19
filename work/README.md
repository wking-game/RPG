# work/ – Arbeitssystem (schlank, dateibasiert)

Ziel: Jede neue Sitzung (Claude Code oder Codex) kann mit wenigen Dateien dort weiterarbeiten, wo die letzte aufgehört hat. Kein Fachagent pro Bereich, kein Gesprächsverlauf als Gedächtnis.

## Einstieg (immer, in dieser Reihenfolge)
1. `CLAUDE.md` bzw. `AGENTS.md` (Regeln, kurz)
2. `work/STATUS.md` (Stand, nächster Schritt, was auf Klio wartet)
3. `work/BOARD.md` (nur die Zeile der aktuellen Aufgabe lesen)
Mehr wird **nicht** vorab geladen.

## Kontextebenen (nachladen nur bei Bedarf)
| Ebene | Inhalt | Wann |
|---|---|---|
| L0 | Regeln (`CLAUDE.md`/`AGENTS.md`) | Sitzungsbeginn |
| L1 | `work/STATUS.md`, Zeile in `work/BOARD.md`, `docs/INDEX.md` | Aufgabenbeginn |
| L2 | Die eine Doku zum betroffenen System (laut INDEX) | bei Bedarf, abschnittsweise |
| L3 | Technische Standards, Datenformat (`docs/06_datenformat.md`) | bei Bedarf |
| L4 | Konkrete Code-/Asset-Dateien | während der Umsetzung |
| L5 | Historie: `docs/01_entscheidungen.md`, Archiv | nur bei Unklarheit, per Suche statt komplett lesen |

Dateien über 20 KB nie komplett lesen: erst Überschriften suchen (`grep -n '^#'`), dann nur den Abschnitt.

## Rollen (unverändert, siehe CLAUDE.md)
Claude Code = Code/Systeme/Daten/Tests. ChatGPT/Codex = Design und Strukturarbeit in `design/` und `work/`. Klio = Entscheidungen. Frühere Teams (PROD, ART, TA …) sind nur noch **Etiketten** auf Aufgaben.
Subagenten: standardmäßig aus; nur auf Klios Wunsch.

## Aufgaben
- Eine Zeile pro Aufgabe in `work/BOARD.md` (ID `T-NNN`). Eine Karte `work/tasks/T-NNN.md` nur, wenn die Aufgabe mehrere Schritte hat (Vorlage: `tasks/_vorlage.md`).
- „Fertig“ gilt erst, wenn die Abnahmekriterien erfüllt **und geprüft** sind. Nicht Geprüftes wird ausdrücklich genannt.
- Ein Schreiber pro Aufgabe. Übergabe über die Spalte „Dran“ (Claude / Codex / Klio).

## Sitzungsende (Pflicht, 3 Schritte)
1. `work/STATUS.md` aktualisieren (Stand, nächster Schritt).
2. Eine Zeile an `work/LOG.md` anhängen.
3. Kleiner Commit mit klarer Nachricht.

## Regeln
- Eine verbindliche Quelle pro Information. Neue Stände kommen in `STATUS.md`/`LOG.md`, **nicht** mehr als weiterer Abschnitt an `docs/02_phasenplan.md`.
- Entscheidungen: nur in `docs/01_entscheidungen.md` ergänzen. Getroffene nie ohne Klios Bestätigung ändern.
- **Bestätigungspflicht bleibt** (CLAUDE.md, Regel 4): Verschieben, Umbenennen, Löschen und Kernelement-Dateien nur nach ausdrücklicher Frage, jedes Mal neu. Archivieren = Verschieben.
- Mechanisches (Größen, Links, Index) macht `python work/check.py`, nicht ein Sprachmodell.
- Nichts als „aktuell“ behaupten, was nicht geprüft wurde. Unsicheres als unsicher kennzeichnen.
