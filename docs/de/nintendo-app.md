<!-- translated from docs/nintendo-app.md, sha256 17f0af417941 -->
# Von Nintendos App kommend

PlayGuard ist eine Jugendschutz-Funktion für eine modifizierte Nintendo Switch (Atmosphère), ohne Smartphone und ohne Nintendo-Account: ein tägliches Spielzeitlimit und eine Geheimzahl, direkt auf der Konsole eingestellt.

Eine modifizierte Konsole wird meist von Nintendos Servern ferngehalten, deshalb kann die App [Nintendo Switch Parental Controls](https://apps.apple.com/app/id1190074407) sie nicht mehr erreichen. PlayGuard steuert dieselben Altersbeschränkungen, die in der Konsole eingebaut sind: Die Konsole setzt das Limit und die Geheimzahl selbst durch, und im Hintergrund läuft nichts. Diese Seite gilt für PlayGuard 1.4.0 und eine Konsole mit Atmosphère; eine Version für die Switch 2 gibt es nicht.

## Bevor Sie anfangen

Ist die Konsole noch mit Nintendos App verbunden, trennen Sie sie mit *Sicherheit › Smart-Geräte-App trennen…*. Sonst überschreibt die nächste Synchronisierung, was Sie in PlayGuard eingestellt haben.

Eine gebraucht gekaufte Konsole kann noch eine Geheimzahl haben, die Sie nicht kennen: siehe [Ausgesperrt?](troubleshooting.md#ausgesperrt).

## Was Sie wiederfinden

| In Nintendos App | In PlayGuard |
|---|---|
| Ein tägliches Spielzeitlimit, jeden Tag gleich oder eines pro Tag | *Spielzeit* |
| Heute mehr Zeit, oder heute nicht mehr spielen | *Zusatzzeit für heute* und *Heute nicht mehr spielen* |
| Nur Alarm, oder das Spiel unterbrechen, wenn die Zeit um ist | *Spielzeit › Wenn die Zeit um ist* |
| Gute-Nacht-Alarm | *Spielzeit*, jeden Tag oder je Wochentag |
| Alterseinstufung, Einschränkungskategorie, Posten und Kommunikation | *Einschränkungen* |
| Welche Spiele wie lange gespielt wurden | *Aktivität*, je Spiel und je Benutzer, mit Export |
| Die Geheimzahl für die Altersbeschränkungen | *Sicherheit* |

## Was anders ist

- Alles wird auf der Konsole eingestellt, mit dem Controller. PlayGuard hat keine eigene Smartphone-App.
- [Home Assistant](../home-assistant.md) ist optional: In Ihrem Heimnetz kann es die Spielzeit anzeigen und Zusatzzeit oder neue Limits schicken.
- Die Uhrzeit, ab der nach der Schlafenszeit wieder gespielt werden darf, ist für jeden Tag dieselbe.
- PlayGuard bietet keine Ausnahmen für einzelne Spiele, keinen Verlauf der Geheimzahl-Eingaben und keinen Monatsbericht.

## Einrichten

1. [Installieren Sie PlayGuard](install.md) aus dem Homebrew App Store oder von Hand.
2. Öffnen Sie es über ein Spiel, mit dem Benutzer eines Elternteils, und folgen Sie den [ersten Schritten](getting-started.md).
3. Prüfen Sie die Netzwerkuhr, wenn PlayGuard danach fragt: Die Spielzeit wird nur mit der richtigen Uhrzeit gezählt.
