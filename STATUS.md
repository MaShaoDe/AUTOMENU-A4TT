<!-- SPDX-License-Identifier: CC-BY-4.0 -->
<!-- Copyright (c) 2026, FerienBSD aka Marcel Sauder -->
# STATUS

Stand: 2026-11-28, Version 0.9.3 (letzter Release-Tag: v0.9.2)

## Was es ist
Retro-Textmenü (CP/M / MS-DOS Stil) für macOS, Linux, FreeBSD. Später ESP32.
Menüs stehen in einer Textdatei (.mdf). Doku: README.md, COOKBOOK.md, man/automenu.1.

## Stand
- 0.9.0: .mdf, Passwortsperre pro Eintrag, Maus, UTC-Uhr, Blackout
- 0.9.1: --kiosk, BSD-Header, man-Page vollständig
- 0.9.2: Englisch als einzige Sprache, neue Screenshots
- Auf macOS getestet, läuft. Tests: make test

## Entschieden
- Nur Englisch in UI und Doku
- Kiosk sperrt nur Ctrl-C, Passwortsperre ist keine echte Sicherheit
- Namenscheck USPTO: keine aktiven Marken. Magee Enterprises nur als Würdigung

## Offen
- FreeBSD: Build und Port testen (Port ist nur Skelett)
- man-Page mit mandoc prüfen
- Vorschlag: 1.0.0 nach FreeBSD-Test und einigen Tagen Alltag
- Vorschlag: ESP32-Adapter als 1.1.0 (nur terminal.c ersetzen)

## Regeln
- Autor nur Marcel Sauder (noreply-Adresse), keine Claude-Zeilen
- Keine persönlichen Daten ohne Einwilligung
- Kein Push auf main, Branch und PR, Merge und Tags macht Marcel
