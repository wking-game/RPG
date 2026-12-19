# docs/INDEX – Karte der Dokumentation

Regel: Dateien über 20 KB nie komplett lesen. Erst `grep -n '^#' <datei>`, dann nur den Abschnitt. Größe = Bytes (Token grob ≈ Bytes/4, **Schätzung**). Beschreibung aus Dateititel abgeleitet; nicht jede Datei wurde vollständig gelesen.

## Immer sinnvoll (klein)
| Datei | Inhalt | KB |
|---|---|---|
| `00_vision.md` | Vision | 2 |
| `04_technische_ziele.md` | Budgets (20 GB, 8/16 GB RAM), Ziele | 5 |
| `03_setup_checkliste.md` | PC-Setup, Unreal-Sperre | 9 |

## Entscheidungen und Plan (GROSS – nur gezielt)
| Datei | Inhalt | KB | Hinweis |
|---|---|---|---|
| `01_entscheidungen.md` | Entscheidungslog (Tabelle) | 108 | per `grep -i '<Stichwort>'` suchen; nur ergänzen |
| `02_phasenplan.md` | Phasenplan + chronologische Stand-Einträge | 94 | Überschriften mit `grep -n '^##'`; **neue Stände nicht mehr hier anhängen** |

## Technik und Daten
| Datei | Inhalt | KB |
|---|---|---|
| `05_source_build_plan.md` | Engine-Source-Build, Dedicated Server | 4 |
| `06_datenformat.md` | JSON-Datenformat der Spielinhalte | 25 |
| `24_schritt1_daten_und_logik.md` | Kreaturen-/Kampf-/Level-Daten und Rechenlogik | 12 |
| `25_schritt2a_ausruestung_und_spielerwerte.md` | Ausrüstung, Spielerwerte (umgesetzt) | 9 |
| `26_schritt2b_nahkampf_platzhalter.md` | Nahkampf gegen Platzhalter (Entwurf) | 8 |
| `28_stufen_schubladen.md` | Stufen für Waffen/Rüstung/Werkzeuge (Entwurf) | 22 |

## Spielsysteme
| Datei | Inhalt | KB |
|---|---|---|
| `08_umgebung_methoden.md`, `09_vegetation_material.md` | Umgebung, Vegetation, Jahreszeiten | 8 / 6 |
| `10_nahrung_feldbau.md`, `12_taverne_gerichte.md` | Nahrung, Feldbau, Taverne | 11 / 12 |
| `11_charaktere.md`, `16_metahuman_anmeldung.md` | Charaktere, MetaHuman | 5 / 16 |
| `13_magie_gespuer.md` | Umschauen/Lauschen | 9 |
| `23_bauen_rechte_logistik.md` | Bauen in Stufen, Koop-Rechte, Logistik | 11 |
| `21_kreaturen_level_kampf.md` | Kreaturen, Level, Kampfwerte | 35 |
| `22_kreaturen_daten.md` | **erzeugt**, Kreaturen-Daten | 81 – nie lesen, Daten liegen in `game/Content/Data/` |

## Story
| Datei | Inhalt | KB |
|---|---|---|
| `14_saga_quests.md` | Saga-System, Questlinien | 48 |
| `15_probe_spur_der_ersten.md` | Prolog | 14 |
| `17_hauptstory_kapitel.md` | Kapitelplan | 35 |
| `18_kapitel_1_text.md`, `19_kapitel_2_text.md`, `20_kapitel_3_text.md` | Spieltexte Kap. 1–3 | 16 / 18 / 14 |

## Werkzeuge, Fremdquellen, Archivkandidaten
| Datei | Inhalt | KB | Hinweis |
|---|---|---|---|
| `07_ki3d_dienste.md` | KI-3D-Dienste, Lizenzen | 10 | |
| `27_gemini_gdd_v3_einordnung.md` | Einordnung Gemini-GDD v3 | 6 | |
| `KUESTENASCHE_GESAMTDOKUMENTATION_PROJEKT.md` | Gemini-Gesamtdokumentation | 797 | **Archivkandidat, nie laden.** Im Repo keine Verweise gefunden. Verschieben nur nach Klios Bestätigung |

## Außerhalb von docs/
- Große Fremdquellen (nie laden): `design/referenz/gemini_*.md` (bis 99 KB), `design/ASSET_LIST_GESAMT.md` (34 KB), `design/asset_log.md` (31 KB, nur anhängen)
- `design/CHATGPT_BRIEFING.md` Design-Rolle · `design/asset_log.md` KI-Inhalte (Steam) · `design/ASSET_LIST_GESAMT.md` Assets
- `PROJEKT_STATUS.md` (22.11.) Umzugs-Bestandsaufnahme, Wunschliste · `tools/` Windows-Skripte (Build, Tests)
