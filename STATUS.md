<!-- SPDX-License-Identifier: CC-BY-4.0 -->
<!-- Copyright (c) 2026, FerienBSD aka Marcel Sauder -->
# STATUS

Stand: 2026-11-29, Version 0.9.6 (letzter Release-Tag: v0.9.5)

## Was es ist
Retro-Textmenü (CP/M / MS-DOS Stil) für macOS, Linux, FreeBSD. Später ESP32.
Menüs stehen in einer Textdatei (.mdf). Doku: README.md, COOKBOOK.md, man/automenu.1.

## Stand
- 0.9.0: .mdf, Passwortsperre pro Eintrag, Maus, UTC-Uhr, Blackout
- 0.9.1: --kiosk, BSD-Header, man-Page vollständig
- 0.9.2: Englisch als einzige Sprache, neue Screenshots
- 0.9.3 bis 0.9.5: FreeBSD 15.1 amd64 getestet (Build, make test, Start), Port gebaut, check-plist und make package ok, portlint ohne echte Fehler, MAINTAINER eingetragen
- Auf macOS und FreeBSD getestet, läuft. Tests: make test

## Entschieden
- Nur Englisch in UI und Doku
- Kiosk sperrt nur Ctrl-C, Passwortsperre ist keine echte Sicherheit
- Namenscheck USPTO: keine aktiven Marken. Magee Enterprises nur als Würdigung

## Offen
- Port: poudriere-Test, danach Einreichung bei FreeBSD (Vorschlag)
- man-Page mit mandoc prüfen
- Vorschlag: 1.0.0 nach einigen Tagen Alltag
- Vorschlag: ESP32-Adapter als 1.1.0 (nur terminal.c ersetzen)

## Regeln
- Autor nur Marcel Sauder (noreply-Adresse), keine Claude-Zeilen
- Keine persönlichen Daten ohne Einwilligung
- Kein Push auf main, Branch und PR, Merge und Tags macht Marcel
