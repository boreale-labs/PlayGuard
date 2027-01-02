<!-- translated from docs/companion-app.md, sha256 f60e26483fb5 -->
# PlayGuard und die Smart-Geräte-App

PlayGuard bringt diese Einstellungen auf eine modifizierte Nintendo Switch (Atmosphère), ohne Smartphone und ohne Nintendo-Account: ein tägliches Spielzeitlimit und eine Geheimzahl, auf der Konsole eingestellt. Sie kommen von Nintendos App? Beginnen Sie mit [der Kurzanleitung](nintendo-app.md).

PlayGuard holt die Einstellungen von Nintendos Smart-Geräte-App,
**Nintendo Switch Parental Controls**
([App Store](https://apps.apple.com/app/id1190074407),
[Google Play](https://play.google.com/store/apps/details?id=com.nintendo.znma)),
auf die Konsole selbst. Eine Konsole mit Atmosphère wird meist von Nintendos
Servern ferngehalten, die Smart-Geräte-App kann sie also nicht mehr erreichen:
Jede Einstellung, die sie bietet, soll in PlayGuard offline erreichbar sein.

Diese Seite listet auf, was die Smart-Geräte-App kann (Version 2.6.0,
September 2026, laut Store-Seite und Versionshinweisen), was PlayGuard bereits
abdeckt und was noch fehlt. Sie ist die Aufgabenliste für den gleichen
Funktionsumfang: Wird eine Lücke geschlossen, wandert sie in die erste Tabelle.

Wie die Einstellungen auf der Konsole gespeichert werden, steht in
[parental-controls.md](parental-controls.md).

## Bereits abgedeckt

| Smart-Geräte-App | PlayGuard | Hinweise |
|---|---|---|
| Tägliches Spielzeitlimit, jeden Tag gleich oder eines pro Tag | *Spielzeit* | Dazu gespeicherte Profile und das Wochendiagramm als Editor |
| „Heutige Spielzeit verlängern“ (+5 min … +1 h, +1 h seit 2.4.0); heutige Änderungen rückgängig machen | *Zusatzzeit für heute*, *Heute nicht mehr spielen*; das übliche Limit kehrt am nächsten Tag zurück | Werte unter *Spielzeit › Zusatzzeit*, auch +5/+10/+15 |
| Nur Alarm, oder die Software unterbrechen, wenn die Zeit um ist | *Spielzeit › Wenn die Zeit um ist* | Angezeigt, sobald ein Limit oder eine Schlafenszeit festgelegt ist (siehe Lücke 1) |
| Gute-Nacht-Alarm und die Uhrzeit, ab der wieder gespielt werden darf (2.1.0) | *Spielzeit › Gute-Nacht-Alarm* | Jeden Tag oder je Wochentag; die Uhrzeit, ab der wieder gespielt werden darf, ist für alle Tage dieselbe (siehe Lücke 2) |
| Einschränkungskategorie, Alterseinstufung, Alterseinstufungssystem, Posten in sozialen Netzwerken, Kommunikation mit anderen Spielern, VR-Modus (1.10.0) | *Einschränkungen* | |
| Spielverlauf je Spiel | *Aktivität* | Dazu je Benutzerkonto, Gesamtsummen und Export (CSV, JSON, XLSX, PDF) |
| Geheimzahl für die Altersbeschränkungen | *Sicherheit* | Dazu Anzeigen der Geheimzahl (mit Rückfrage) und eine Geheimzahl zum Öffnen von PlayGuard selbst; bei vergessener Geheimzahl das Wiederherstellungs-Sysmodul |
| Verbinden der App mit einer Konsole | *Sicherheit › Smart-Geräte-App trennen…* | PlayGuard kann nur trennen, was eine offline gehaltene Konsole braucht |

## Fehlt noch

Das Nützlichste zuerst. Jeder Punkt nennt, was ihn blockiert.

### 1. Nur Alarm, oder die Software unterbrechen

**Abgedeckt** durch *Spielzeit › Wenn die Zeit um ist*; bleibt hier stehen,
damit die Nummern der folgenden Lücken gleich bleiben.

- In der API der App ist es `restrictionMode`: `ALARM` oder `FORCED_TERMINATION`.
- Auf der Konsole ist es das Byte `01` des Headers im Spielzeit-Block (`0`
  `ALARM`, `1` `FORCED_TERMINATION`), per Reverse Engineering aus dem
  `pctl`-Sysmodul 22.5.0 ermittelt (siehe [den Header](parental-controls.md#der-header-besteht-aus-den-modi-plus-einer-daily-regel)).
- Auf einer Konsole verifiziert (2026-10-14): Von PlayGuard auf nur warnen
  gestellt, warnte die Konsole beim Limit, und das Spiel lief weiter, wobei
  die Zeit darüber gezählt wurde (1454 unter 0).

### 2. Gute-Nacht-Alarm und Startzeit je Wochentag

Seit 2.4.0 legt die Smart-Geräte-App für jeden Tag eine eigene Startzeit fest
(*Detailed end-of-day settings*), und die Regel jedes Tages hat ihre eigene
Schlafenszeit. PlayGuard stellt den Gute-Nacht-Alarm für jeden Tag oder je
Wochentag ein (Montag bis Freitag, das Wochenende oder ein einzelner Tag); die
Uhrzeit, ab der wieder gespielt werden darf, ist für alle Tage dieselbe.

- Die Bytes der Schlafenszeit je Tag sind unter 22.0.0 **verifiziert**
  (2026-10-14: eine von PlayGuard gesetzte Schlafenszeit, aus dem Block und
  aus 1954–1959 zurückgelesen); PlayGuard prüft trotzdem jedes Schreiben der
  Schlafenszeit gegen das, was die Konsole meldet, und macht es andernfalls
  rückgängig.
- **Benötigt:** eine Prüfung auf der Konsole: Ein Block mit unterschiedlichen
  Schlafenszeiten an zwei Tagen (von PlayGuard oder der Smart-Geräte-App
  gesetzt) würde bestätigen, dass die Konsole an jedem Tag die jeweils eigene
  verwendet; außerdem Code für eine Startzeit je Tag.

### 3. Ausnahmen für bestimmte Software

Die Smart-Geräte-App kann ein bestimmtes Spiel durch die
Einschränkungskategorie lassen (zum Beispiel Kommunikation nur in einem Spiel
erlauben). PlayGuard zeigt, wie viele Spiele auf der Liste für freie
Kommunikation stehen (Befehl 1039), aber nicht welche.

- Der Aufbau eines Listeneintrags ist nur teilweise bekannt (eine
  Anwendungs-ID, dann ein Byte `01`, dessen Bedeutung offen ist); die
  Rohliste steht im Diagnosebericht.
- **Benötigt:** einen Bericht mit bekannter Liste (ein oder zwei Spiele, aus
  der App hinzugefügt), um die Einträge zu entschlüsseln. Dann sie mit Namen
  anzeigen, danach hinzufügen und entfernen.

### 4. Verlauf der Geheimzahl-Eingaben

Seit 2.5.0 zeigt die Smart-Geräte-App, wann die Geheimzahl auf der Konsole
eingegeben wurde, und kann das Elternteil benachrichtigen.

- **Unbekannt**, ob die Konsole das an einer Stelle protokolliert, die
  PlayGuard lesen kann: im Spielereignisprotokoll (`pdm:qry`, wird bereits für
  *Aktivität* gelesen) oder im Dienst für die Altersbeschränkungen selbst.
- **Benötigt:** einen Auszug des Spielereignisprotokolls von einer Konsole, auf
  der die Geheimzahl eingegeben wurde, um nach einem Ereignis zu diesem
  Zeitpunkt zu suchen.
- Was PlayGuard bereits hat: Der eigene Änderungsverlauf (*Optionen ›
  Änderungsverlauf*) erfasst seine vorübergehenden Aufhebungen, nicht die über
  das HOME-Menü vorgenommenen.

### 5. Monatsbericht

Die Smart-Geräte-App verschickt einen monatlichen Aktivitätsbericht.

- Nichts blockiert ihn: *Aktivität* liest bereits das gesamte
  Spielereignisprotokoll. Es braucht eine Monatsansicht (je Spiel, je Konto,
  je Tag) und denselben Export.

## Nicht vorgesehen

| Smart-Geräte-App | Warum nicht |
|---|---|
| Push-Benachrichtigungen, Fernsteuerung, ein zweites Elternteil, bis zu acht Konsolen | PlayGuard läuft auf der Konsole, offline, und nichts davon läuft im Hintergrund |
| GameChat-Einstellungen | Nur Nintendo Switch 2, auf der Atmosphère nicht läuft |
| Kaufbeschränkungen | Einstellungen des Nintendo-Accounts, auf Nintendos Servern, nicht auf der Konsole |

## In den Store-Bewertungen gewünscht

Auch in der Smart-Geräte-App nicht vorhanden; hier vermerkt, weil Eltern
danach fragen.

| Wunsch | Stand |
|---|---|
| Ein Limit je Benutzerkonto | Mit der Spielzeitbegrenzung der Konsole nicht möglich: ein Limit für die ganze Konsole. Ein Ersatz-Sysmodul kann es ([Vergleich](compatibility.md)) |
| Eine Warnung einige Minuten vor dem Ende, auf der Konsole | Die eigenen Warnungen der Konsole; PlayGuard ändert sie nicht |
| Eine Startzeit, vor der die Konsole nicht benutzt werden kann | Abgedeckt durch die Uhrzeit „wieder erlaubt“ beim Gute-Nacht-Alarm; je Tag ist Lücke 2 |
| Einstellungen, die bei ausgeschalteter Konsole geändert und später übernommen werden | Nicht zutreffend: PlayGuard ändert die Konsole direkt |
