<!-- translated from docs/parental-controls.md, sha256 01167f7a9516 -->
# So funktionieren die Altersbeschränkungen der Switch

PlayGuard ist eine Jugendschutz-Funktion für eine modifizierte Nintendo Switch (Atmosphère), ohne Smartphone und ohne Nintendo-Account: ein tägliches Spielzeitlimit und eine Geheimzahl, auf der Konsole eingestellt. Diese Seite ist die technische Referenz dahinter.

Was PlayGuard über den Dienst der Konsole für die Altersbeschränkungen (`pctl`),
die Spielzeitbegrenzung und die Uhren darum herum weiß: was die öffentlichen
Quellen sagen und was beim Bau von PlayGuard auf echter Hardware herausgefunden
wurde. Die Seite soll wachsen: Jeder Diagnosebericht, der etwas Neues lehrt,
sollte hier landen.

Jede Angabe sagt, wie sicher sie ist:

- **verifiziert**: auf einer Konsole gesehen, mit der Firmware, auf der es gesehen wurde;
- **beobachtet**: in Diagnoseberichten gesehen, stimmig, aber nicht auf jede Art ausprobiert;
- **abgeleitet**: aus dem Aufbau oder anderen Tatsachen geschlossen, nicht direkt getestet;
- **unbekannt**: noch offen. Ein Diagnosebericht, der es beantwortet, ist willkommen.

Maßgeblich für die Details ist der Code: `library/boreale-link/modules/playguard/core/pctl_ops.c` (Befehlstabelle,
Sitzungsverwaltung), `library/boreale-link/modules/playguard/core/pure.h` (der Spielzeit-Block),
`library/boreale-link/modules/playguard/core/time_ops.h` (Uhren), `sysmodule/rescue/source/main.c` (Wiederherstellung).
Öffentliche Referenz: [switchbrew, Parental Control services](https://switchbrew.org/wiki/Parental_Control_services).

## Der Dienst und seine Sitzung

- PlayGuard läuft unter Atmosphère, wo `pctlInitialize` von libnx auf einer
  privilegierten Sitzung `pctl:a` / `pctl:s` landet. Die privilegierten Befehle
  (Einstellungen, Geheimzahl, Schreiben der Spielzeit) funktionieren nur dort.
- `pctl:a` nimmt **nur eine einzige Sitzung** an. Sie zu halten, während das
  System sie braucht (Geheimzahl-Abfrage im HOME-Menü, das Applet `pctlauth`),
  machte Atmosphère instabil (verifiziert, 22.5.0). PlayGuard öffnet deshalb
  eine Sitzung, erledigt eine Aufgabe und schließt sie, jedes Mal, auch bei
  Fehlern.
- Das Geheimzahl-Applet (`pctlauth`, zum Festlegen, Ändern oder Abfragen der
  Geheimzahl) öffnet eine eigene privilegierte Sitzung: Die von PlayGuard muss
  vorher geschlossen werden.
- Eine fehlerhafte Anfrage lässt den Dienst die Sitzung verwerfen (`0xF601`):
  Der nächste Befehl braucht eine neue (`pctl_ops_reinit`).

## Einschränkungen

| Befehl | Was | Hinweise |
|---|---|---|
| 1031 `IsRestrictionEnabled` | Altersbeschränkungen aktiv | `false`, solange keine Geheimzahl gesetzt ist (beobachtet, 22.0.0) |
| 1032 / 1033 `Get/SetSafetyLevel` | 0 keine, 1 nutzerdefiniert, 2 Kleinkind, 3 Kind, 4 Jugendliche | |
| 1034 `GetSafetyLevelSettings(level)` | was eine Voreinstellung einschränkt | 22.0.0: Stufe 2 → Alter 7, sns 1, comm 1; Stufe 3 → 12, 1, 1; Stufe 4 → 16, 0, 0 (beobachtet) |
| 1035 / 1036 `GetCurrentSettings` / `SetCustomSafetyLevelSettings` | 3 Bytes: Altersstufe, Posten in sozialen Netzwerken gesperrt, freie Kommunikation gesperrt | 1036 gilt nur in der nutzerdefinierten Stufe |
| 1037 / 1038 `Get/SetDefaultRatingOrganization` | Einstufungsstelle, < 13 | 6 ist PEGI auf einer europäischen Konsole (beobachtet) |
| 1039 / 1044 Anwendungsliste für freie Kommunikation | Anzahl, dann Einträge zu 16 Bytes | Eintrag: Anwendungs-ID (u64, LE), dann `01` und sieben Nullen (beobachtet); die Bedeutung der `01` ist unbekannt |
| 1062 / 1063 Beschränkung des stereoskopischen Sehens (3D) | bool | folgt der vorübergehenden Aufhebung: `false` während der Aufhebung, `true` nach erneutem Sperren (beobachtet, 22.0.0) |
| 1903 / 1904 Liste ausgenommener Anwendungen (Debug) | Anzahl, dann Einträge | bisher immer leer |
| 1406 `GetSettingsLastUpdated` | POSIX-Zeit | **schlägt auf der Testkonsole immer mit `0x0001188E` fehl** (beobachtet, 22.0.0 und 23.0.1); die Ursache ist unbekannt |
| 1403 `IsPairingActive` | Smart-Geräte-App verbunden | |
| 1043 `DeleteSettings` | löscht die Geheimzahl und jede Einschränkung | **kann nicht rückgängig gemacht werden** |
| 1941 `DeletePairing` | trennt die Smart-Geräte-App | |
| 1601 / 1602 / 1603 | | liefern auf einer normalen Konsole `0x00010A8E`: nicht nutzbar (das Sysmodul 22.5.0 gibt diesen Code zurück, wenn der Sitzung ein Berechtigungsbit fehlt, per Reverse Engineering von [NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md) ermittelt) |

## Geheimzahl und vorübergehende Aufhebung

- 1206 `GetPinCodeLength`: 0 bedeutet keine Geheimzahl.
- 1208 `GetPinCode`: Die Geheimzahl kommt in einem **HIPC-Pointer-Buffer**
  (`SfBufferAttr_HipcPointer`) zurück, NUL-terminiert. PlayGuard protokolliert
  oder meldet ihren Inhalt nie.
- 1201 `UnlockRestrictionTemporarily` (verifiziert, 22.1.0), zwei Fallen:
  - der Puffer muss ein HIPC-Pointer-Buffer sein; ein Map-Alias-Buffer oder
    gar kein Puffer lässt den Dienst die Sitzung verwerfen (`0xF601`);
  - die Geheimzahl muss NUL-terminiert übergeben werden (`length + 1` Bytes);
    die nackten Ziffern werden mit `0xF80E` abgelehnt.
  - Aus dem Sysmodul 22.5.0, per Reverse Engineering von
    [NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md):
    Seine Prüfung der Geheimzahl antwortet `0x0000F08E` (2142-0120) bei einer
    falschen Geheimzahl oder einer, die nicht 4 bis 8 Ziffern hat, und
    `0x0001088E` (2142-0132), wenn keine Geheimzahl festgelegt ist. PlayGuard
    benennt beide, noch nicht auf einer Konsole geprüft.
- 1006 `IsRestrictionTemporaryUnlocked` bestätigt die Aufhebung. 1201 kann
  gelingen, während 1006 noch `false` liefert: PlayGuard prüft das und sperrt
  mit 1007 `RevertRestrictionTemporaryUnlocked` wieder, wenn es das nicht
  feststellen kann.
- Während der vorübergehenden Aufhebung liefert 1453 `IsPlayTimerEnabled`
  `false` (beobachtet, 22.0.0).
- Ein Neustart der Konsole beendet eine vorübergehende Aufhebung: Die Konsole
  startet gesperrt, mit oder ohne PlayGuard (beobachtet, 23.0.1).
- Das Festlegen oder Ändern der Geheimzahl läuft über das Applet `pctlauth`;
  der direkte Befehl `SetPinCode` wird abgelehnt.
- Das Wiederherstellungs-Sysmodul nutzt beim Start dieselbe Abfolge
  1208 → 1201, ohne Applet und ohne Bildschirm, sodass es auch dann
  funktioniert, wenn die Spielzeitbegrenzung jedes Programm sperrt.

## Die Spielzeitbegrenzung

### Befehle

| Befehl | Was | Hinweise |
|---|---|---|
| 1453 `IsPlayTimerEnabled` | Timer aktiv | `true` selbst bei einem Block nur aus Nullen und ohne Geheimzahl; `false` während der vorübergehenden Aufhebung (beobachtet, 22.0.0) |
| 1455 `IsRestrictedByPlayTimer` | der Timer sperrt das Spielen gerade | bleibt über das Limit hinaus `false`, solange die Konsole nur warnt (`ALARM`); `true` danach, wenn sie unterbricht, auch während der vorübergehenden Aufhebung (beobachtet, 2026-10-14) |
| 1454 `GetPlayTimerRemainingTime` | TimeSpan, **Nanosekunden**, vorzeichenbehaftet | heutiges Limit minus verbrachte Zeit; 0, wenn heute kein Limit gilt; **unter 0**, sobald mehr gespielt wurde als das Limit (Konsole warnt nur, oder Altersbeschränkungen aufgehoben): minus die Zeit darüber, 1454 + 1952 ergibt weiterhin das Limit (beobachtet, 22.0.0, 2026-10-14: -224 s und 224 s an einem Tag mit 0 Minuten) |
| 1952 `GetPlayTimerSpentTimeForTest` | TimeSpan, Nanosekunden | heute verbrachte Zeit, siehe unten |
| 1459 `GetPlayTimerRemainingTimeDisplayInfo` [20.0.0+] | 0x20 Bytes | Aufbau teilweise bekannt, siehe unten |
| 1458 / 1953 Alarm deaktiviert (lesen / setzen zum Debuggen) | bool | solange gesetzt, erscheint der Alarm „Zeit ist um“ nicht |
| 1451 / 1452 `Start/StopPlayTimer` | | |
| 1954 `IsBedtimeAlarmEnabled` [18.0.0+] | bool | Schlafenszeit von heute |
| 1956 / 1957 Gute-Nacht-Alarm Stunde / Minute [18.0.0+] | je u8 | |
| 1958 / 1959 Schlafenszeit „wieder erlaubt“ Stunde / Minute [20.0.0+] | je u8 | |
| 1960 `GetExtraPlayingTimeForDebug` [20.0.0+] | | bisher immer 0 |
| 145601 `GetPlayTimerSettings` | 0x44 Bytes [Größe ab 21.0.0] | der Block unten |
| 195101 `SetPlayTimerSettingsForDebug` | 0x44 Bytes | schreibt den Block |
| 1460 `GetWatcherStatusDisplayInfo` [23.0.0+] | 1 Byte Eingabe, 0x18 Bytes Ausgabe | mit 0: die ersten 0x18 Bytes von 1459 (beobachtet, 23.0.1); der Rest des Aufbaus und die Eingabe sind unbekannt |

**Niemals 1456 oder 1951 aufrufen**: Das sind die „alten“ Varianten aus
18.0.0–20.5.0, und sie schließen ab 21.0.0 die Sitzung.

### Sicher schreiben

Die Einstellungen zu schreiben, während der Timer herunterzählt, macht
Atmosphère instabil. Vor jedem Schreiben der Spielzeit liest PlayGuard in
derselben Sitzung unmittelbar vorher erneut 1453 / 1455 / 1006 und lehnt ab,
solange der Timer aktiv ist oder sperrt und nicht vorübergehend aufgehoben ist.

Ohne festgelegte Geheimzahl schreibt 195101 nichts und antwortet trotzdem OK
(das Sysmodul 22.5.0, per Reverse Engineering von
[NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)):
Die Schreibvorgänge für Limit, Schlafenszeit und „Wenn die Zeit um ist“ lesen
zuerst 1206 und lehnen mit „keine Geheimzahl“ ab (lässt sich 1206 nicht lesen,
wird trotzdem geschrieben; das Zurücklesen erkennt einen übergangenen
Schreibvorgang dennoch). Dasselbe Sysmodul antwortet `0x00010E8E`
(2142-0135), solange sein Einstellungsverwalter noch nicht eingerichtet ist.

### Der Einstellungsblock (145601 / 195101)

0x44 Bytes: vier Modus-Bytes, die tägliche Regel und sieben Tage zu je 8 Bytes,
Sonntag bis Samstag.

```
offset  size  field
0x00     4    Modi
0x04     8    tägliche Regel (timerMode DAILY)
0x0C     8    Sonntag
0x14     8    Montag
 ...
0x3C     8    Samstag
```

Der Header stammt aus dem `pctl`-Sysmodul 22.5.0, per Reverse Engineering von
[NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)
ermittelt (die Feldtabelle seiner eigenen Einstellungsdatei, `enabled`, `mode`,
`weekUsed`, dann die Regeln, und die Namen des Serialisierers der
Server-Synchronisierung für die Bytes 1 und 2). Er passt zu jedem Block, den
PlayGuard gesehen hat (`01 01 01 00`); Byte `01` auf `0` (`ALARM`) wurde auf
einer Konsole verifiziert (2026-10-14), `DAILY` noch nicht:

| Byte | Beobachtet | Bedeutung |
|---|---|---|
| `00` | `01` | `enabled`: pctl löscht es beim Schreiben mit 195101 und setzt es erst wieder, wenn die Netzwerkuhr die Zeit liefert |
| `01` | `01` | `restrictionMode`: `0` `ALARM` (nur eine Warnung), `1` `FORCED_TERMINATION` (die Software wird unterbrochen) |
| `02` | `01` | `timerMode`: `0` `DAILY` (die tägliche Regel, jeden Tag), `1` `EACH_DAY_OF_THE_WEEK` (die sieben Tage) |
| `03` | `00` | reserviert |
| `04..0B` | `00 00 00 06 00 00 00 00` | die tägliche Regel, im Format eines Tages. Ihre `06` (Byte `07`) bleibt im „Aus“-Block, wurde aber auch zu `00` werdend gesehen, während die Limits erhalten blieben (beobachtet, 22.0.0, zwischen 20:10 und 20:44 am 2026-10-09; was sie geändert hat, ist nicht bekannt) |

Was PlayGuard damit macht (`library/boreale-link/modules/playguard/core/pure.c`): Im Modus `DAILY` sind die
angezeigten Limits und Schlafenszeiten die der täglichen Regel, für jeden Tag
(die sieben Tage werden von der Konsole ignoriert). Ein Schreibvorgang, der
einen solchen Block ändert, stellt ihn zuerst auf `EACH_DAY_OF_THE_WEEK` um und
gibt jedem Tag die tägliche Regel (Tage nur aus Nullen, wenn nichts aktiv ist),
sodass sich die Konsole bis auf die Änderung wie vorher verhält; das
Zurückschreiben des Gelesenen lässt ihn unverändert. `restrictionMode` bleibt
bei diesen Schreibvorgängen so, wie er gelesen wurde; *Spielzeit › Wenn die
Zeit um ist* zeigt ihn an und ändert ihn, allein das Byte `01`, sobald ein
Limit oder eine Schlafenszeit festgelegt ist (der „Aus“-Block besteht nur aus
Nullen, und das nächste Limit gibt ihm das beobachtete `01 01 01 00`). Der
Schreibvorgang wird zurückgelesen und der Block wiederhergestellt, wenn die
Konsole ihn nicht behält.

Die byteweise Lesung eines echten Blocks steht unter
[Einen Diagnosebericht lesen](#einen-diagnosebericht-lesen).

Ein Tag (8 Bytes):

| Byte | Feld | Stand |
|---|---|---|
| +0 | Schlafenszeit aktiv | **verifiziert, 22.0.0** |
| +1, +2 | Gute-Nacht-Alarm Stunde, Minute | **verifiziert, 22.0.0** |
| +3, +4 | Spielen wieder erlaubt, Stunde, Minute (standardmäßig 06:00) | **verifiziert, 22.0.0** |
| +5 | Kennzeichen „dieser Tag hat ein Limit“ | verifiziert |
| +6, +7 | Limit dieses Tages in Minuten, u16 LE | **verifiziert, 22.0.0** |

- Ein Tag ohne Limit: Kennzeichen 0, Minuten 0. Ein Tag mit gesetztem
  Kennzeichen und 0 Minuten ist ein echtes **Limit von 0 Minuten**: an dem Tag
  kein Spielen. PlayGuard schreibt es für einen auf 0 gesetzten Tag.
- Alles null außer Byte `07` des Headers (`06`): kein Limit und keine
  Schlafenszeit. PlayGuard schreibt lauter Nullen für „an keinem Tag ein
  Limit“, den einzigen „Aus“-Block, der nachweislich funktioniert. 1453 liefert
  mit diesem Block weiterhin `true` (beobachtet, 22.0.0).
- Die Bytes der Schlafenszeit entsprechen den täglichen Einstellungen der
  Smart-Geräte-App (`timeToPlayInOneDay`, `bedtime.enabled`, `endingTime`,
  `startingTime`). Verifiziert unter 22.0.0 (2026-10-14): mit 22:30, Spielen
  wieder erlaubt um 09:00, von PlayGuard gesetzt, liest jeder Tag
  `01 16 1E 09 00` (aktiv, 22, 30, 9, 0), und 1954 / 1956 / 1957 / 1958 /
  1959 melden aktiv, 22:30 und 09:00. Ein Schreiben der Schlafenszeit wird
  weiterhin gegen 1954 / 1956 / 1957 geprüft und rückgängig gemacht, wenn die
  Konsole abweicht.

Was PlayGuard als diesen Aufbau akzeptiert (`pt_plausible`, `library/boreale-link/modules/playguard/core/pure.c`):
in jedem Tag und in der täglichen Regel `04..0B` die Schalter für
Schlafenszeit und Limit `0` oder `1`, Stunden unter 24, Minuten unter 60, das
Limit 0 bis 1440 Minuten (oder `FFFF`). Die vier Modus-Bytes werden nicht
geprüft, dort geht also jeder Wert durch (ein Modus ungleich null wird als `1`
gelesen). Abgelehnt wird nur, was der Aufbau nicht fassen kann, sodass eine
noch nie gesehene Einstellung der Smart-Geräte-App PlayGuard nicht blockiert.
Ein Block, der durchfällt (eine Firmware, die den Aufbau geändert hat, oder
Datenmüll), wird nicht angezeigt, und jeder Schreibvorgang der Spielzeit lehnt
ihn ab, ohne zu schreiben (*die Spielzeit-Einstellungen der Konsole haben ein
Format, das PlayGuard nicht versteht*); der Diagnosebericht enthält ihn
trotzdem, Byte für Byte.

So wurde das Minutenfeld bestätigt (22.0.0, 2026-10-09): Der Block wurde als
Referenz gespeichert (Entwickler › Spielzeit-Block vergleichen), Sonntag und
Samstag wurden in PlayGuard von 120 auf 180 Minuten geändert, dann wurde der
Block erneut gelesen. Nur zwei Bytes änderten sich: `0x12` und `0x42`, beide
`78` → `B4`. Header, Kennzeichen und Bytes der Schlafenszeit blieben gleich.

### Der Header besteht aus den Modi plus einer „daily“-Regel

Das war eine Hypothese, inzwischen durch das Sysmodul bestätigt (siehe oben).
Die API der Smart-Geräte-App, wie sie von Open-Source-Clients nachgebildet wird
([pynintendoparental](https://github.com/pantherale0/pynintendoparental),
von Home Assistant verwendet, und
[switch-parental-controls](https://github.com/udondan/switch-parental-controls)),
beschreibt die Spielzeitbegrenzung mit:

- `restrictionMode`: `ALARM` (nur ein Alarm) oder `FORCED_TERMINATION` (die
  Software wird unterbrochen);
- `timerMode`: `DAILY` (eine Regel für jeden Tag) oder `EACH_DAY_OF_THE_WEEK`;
- `dailyRegulations`: diese eine Regel, und `eachDayOfTheWeekRegulations`:
  sieben, jede mit einem Limit und einer Schlafenszeit.

Das sind genau acht Regeln und ein paar Modi, und der Block enthält:

- 12 Header-Bytes = **4 Modus-Bytes + eine Regel zu 8 Bytes**;
- die Bytes `04..0B` folgen byteweise dem Tagesformat, bis hin zur `06` der
  standardmäßigen Uhrzeit 06:00 „wieder erlaubt“ an ihrem +3, was kein anderes
  Header-Feld erklären würde;
- diese `06` bleibt, wenn alles andere gelöscht ist, wie ein Standardwert. Sie
  wurde auch zu `00` werdend gesehen, während jedes Limit blieb: ein Wert, der
  sich ändern kann, so wie die „wieder erlaubt“-Stunde einer ungenutzten Regel.

Die Vermutung war also: Bytes `00..03` enthalten die Modi und die Bytes
`04..0B` die `DAILY`-Regel. Das Sysmodul ordnet sie zu: Byte `01` ist
`restrictionMode`, Byte `02` ist `timerMode`.

Noch auf einer Konsole zu prüfen (mit vorher gespeichertem und danach
wiederhergestelltem Block): ein Limit in die Regel `04..0B` setzen, Byte `02`
auf 0 stellen, dann 1454 / 1459 lesen: Die verbleibende Zeit sollte der
täglichen Regel folgen. Für `restrictionMode` die Zeit je einmal mit jedem Wert
von Byte `01` ablaufen lassen und notieren, ob die Software unterbrochen wird.

### Verbrachte und verbleibende Zeit

Beobachtet unter 22.0.0, 2026-10-09 (ein Freitag, Limit 120 Minuten):

- 1454 + 1952 = das heutige Limit, jedes Mal: 1645 + 5555, 1560 + 5640 und
  1428 + 5772 Sekunden, alle 7200 s = 120 min.
- Änderungen an Limits anderer Tage lassen die heutige verbleibende Zeit
  unberührt.
- 1952 läuft in Echtzeit weiter, solange eine Anwendung läuft, **PlayGuard
  eingeschlossen**: +85 s zwischen zwei Berichten im Abstand von 85 s, +132 s
  bei 132 s.
- Es zählt auch ohne Limit und ohne Geheimzahl (+370 s in 370 s, alle Tage
  leer).
- Es wuchs innerhalb von zwei Stunden nur um 354 s, ein Teil davon vorübergehend
  aufgehoben: Zeit außerhalb von Anwendungen oder während der Aufhebung scheint
  nicht zu zählen (abgeleitet; nicht getrennt gemessen).

**Das Ändern der Uhr setzt die verbrachte Zeit zurück** (beobachtet, 22.0.0,
2026-10-09, die Berichte vom Abend):

| Wann (Benutzeruhr, lokal) | Was passierte | 1952 verbracht | 1454 übrig |
|---|---|---|---|
| 20:10 | | 5772 s | 1428 s |
| dazwischen | automatische Korrektur eingeschaltet: Die Benutzeruhr springt 1411 s **vor**, auf die Netzwerkuhr | | |
| 21:08 | | **54 s** | 7146 s |
| 21:08 → 20:45 | PlayGuard stellt die Netzwerkuhr per NTP: Die Benutzeruhr folgt, 1387 s **zurück** | | |
| 20:45:14 | | **0 s** | 7200 s |
| 20:45:27 | | 0 s | 7200 s |
| 20:46:22 | PlayGuard die ganze Zeit offen | **0 s** | 7200 s |

- Nach dem Sprung nach vorn begann der Tag neu: 54 s seitdem gezählt, bei mehr
  als 1900 s Abstand zwischen den Berichten. Ob der Sprung selbst oder etwas
  anderes dazwischen den Reset ausgelöst hat, ist abgeleitet, nicht sicher.
- Der Sprung zurück setzte sie sofort zurück, und die Zeit **wurde dann nicht
  mehr gezählt** (55 s mit offenem PlayGuard, immer noch 0). Wahrscheinliche
  Erklärung, noch zu bestätigen: Die Konsole zählt ab einem Bezugszeitpunkt,
  der nun in der Zukunft liegt (21:08), und wartet, bis die Uhr ihn erreicht.
- Beide setzen die verbleibende Zeit auf das volle Limit zurück: Das Ändern der
  Uhr ist ein Weg, die Spielzeitbegrenzung zu umgehen, und PlayGuards eigene
  Funktion *Spielzeit › Netzwerkuhr* tut das.

Wann die verbrachte Zeit von selbst zurückgesetzt wird (Mitternacht Ortszeit
oder die Uhrzeit „wieder erlaubt“), ist noch nicht bestätigt.

Was PlayGuard daraus macht:

- **Zustand des Timers** (`source/action/timer_health_logic.cpp`): Da seine
  eigene Zeit zählt, während es als Anwendung läuft, muss die verbleibende Zeit
  sinken, solange es auf dem Bildschirm ist. Bei aktivem Timer, einem heutigen
  Limit über 0, nicht erreicht, nicht vorübergehend aufgehoben und PlayGuard
  nicht aus dem Album geöffnet, führt eine verbleibende Zeit, die sich in etwa
  90 s auf dem Bildschirm nicht um 5 s bewegt hat, dazu, dass *Heute* und die
  Spielzeit melden, dass die Konsole nicht zählt. Die genannten
  wahrscheinlichen Ursachen stammen von oben (eine zurückgestellte Uhr) und von
  Nutzern anderer Werkzeuge ([NX-Pctl-Manager #2](https://github.com/tailiang2008/NX-Pctl-Manager/issues/2),
  eine nie gestellte Netzwerkuhr; #3 und #7, ein gerade geschriebenes Limit).
  Noch nicht auf einer Konsole gesehen: aus der Tabelle oben abgeleitet.
- **Außerhalb von PlayGuard vorgenommene Änderungen** ([config.md](../config.md#watchjson)): die
  verbrachte Zeit, berechnet als heutiges Limit minus verbleibende Zeit (beide
  ergeben zusammen das Limit), die am selben Tag sinkt; die Benutzeruhr, die
  sich gegen die stetige Uhr verschiebt; Limits, die von den zuletzt von
  PlayGuard gesehenen abweichen.

### Wenn die Zeit abläuft

**Ein von PlayGuard geschriebenes Limit wird von der Konsole durchgesetzt**
(verifiziert, 22.0.0, 2026-10-09): Sobald die heutige Zeit aufgebraucht war,
zeigte das System seine bildschirmfüllende Meldung „Zeitlimit erreicht, heute
nicht mehr spielen“ (auf Französisch: *Vous avez atteint la limite de temps de
jeu et ne pouvez plus jouer aujourd'hui*), mit nur zwei Auswahlmöglichkeiten:
*Standby-Modus* und *Altersbeschränkungen deaktivieren* (die zweite fragt nach
der Geheimzahl).

- Keine Auswahl „Weiterspielen“: das Unterbrechungsverhalten
  (`FORCED_TERMINATION`), das Byte `01` dieses Blocks (`01`) angibt.
- PlayGuard sagt also anhand dieses Bytes, was die Konsole beim Limit tut:
  immer „Zeit ist um“, dann wird das Spiel unterbrochen, oder nur gewarnt,
  sobald „nur Alarm“ eingestellt ist (in der Smartphone-App oder unter *Wenn
  die Zeit um ist*; ein Limit unter der bereits gespielten Zeit kündigt dann
  keine Unterbrechung an). `ALARM` auf einer Konsole verifiziert (2026-10-14):
  Beim Limit warnte die Konsole und das Spiel lief weiter; 1455 blieb `false`,
  und 1454 fiel unter 0, um die Zeit über dem Limit, die *Heute* und der Tab
  „Spielzeit“ anzeigen. Das Unterbrechen kann nicht gespeicherten Fortschritt
  kosten (Nintendo: [Einstellungen zum Zeitlimit](https://www.nintendo.com/sg/parents/switch/time/settings.html)),
  daher weisen die Bestätigungen darauf hin, und *Heute nicht mehr spielen*
  kann 5 Minuten warten.
- Die Geheimzahl-Abfrage hinter *Altersbeschränkungen deaktivieren* ist die des
  Systems: Ein Kind, das die Geheimzahl kennt, kommt dort am Limit vorbei.

### 1459 `GetPlayTimerRemainingTimeDisplayInfo`

0x20 Bytes. Beobachtet unter 22.0.0:

| Offset | Größe | Wert |
|---|---|---|
| 0x00 | 1 | `02`, wenn heute ein Limit gilt, `00` ohne |
| 0x01..0x0F | | Nullen |
| 0x10 | 8 | die verbleibende Zeit in Nanosekunden, derselbe Wert wie 1454 |
| 0x18..0x1F | | Nullen |

Ohne jedes Limit sind alle 0x20 Bytes null. Was das erste Byte bedeutet (ein
Anzeigezustand? welche Meldung das HOME-Menü zeigt?), ist **unbekannt**: Ein
Bericht mit aufgebrauchter Zeit oder wenige Minuten davor sollte es zeigen.

## Uhren

Die Spielzeitbegrenzung zählt pro Tag, daher sind die Uhren der Konsole wichtig.

- Der Dienst `time:s` liefert die Benutzeruhr (die das HOME-Menü anzeigt), die
  Netzwerkuhr und die lokale Uhr, in UTC-POSIX-Sekunden.
- 100 `IsStandardUserSystemClockAutomaticCorrectionEnabled`: Ist sie aus, folgt
  die Benutzeruhr nicht der Netzwerkuhr. PlayGuard weigert sich dann, eine
  gemessene Zeit in die Netzwerkuhr zu schreiben, damit die Einstellung des
  Systems das Sagen behält. Ausnahme ist eine Konsole, der kein Zeitserver
  antwortet: *Netzwerkuhr auf die Konsolenuhr stellen…*
  (`time_clock_set_to_user`, entschieden von
  `source/action/offline_clock_logic.cpp`) schreibt die in derselben Sitzung
  gelesene Benutzeruhr in die Netzwerkuhr, auch bei ausgeschalteter Korrektur.
  Die Benutzeruhr ist die Quelle und bewegt sich nicht; das spätere Einschalten
  der Korrektur sollte sie dann unverändert lassen, da beide Uhren gleich sind
  (abgeleitet aus dem Sprung unten; noch nicht auf einer Konsole ausprobiert).
- 200 `IsStandardNetworkSystemClockAccuracySufficient`.
- Auf der Testkonsole ging die Netzwerkuhr 1411 s (23,5 min) vor der
  Benutzeruhr, bei ausgeschalteter automatischer Korrektur und unzureichender
  Genauigkeit (beobachtet, 22.0.0, 2026-10-09). Die Netzwerkuhr war die
  falsche: Sobald die automatische Korrektur eingeschaltet war, sprang die
  Benutzeruhr auf sie, und das Stellen der Netzwerkuhr per NTP
  (europe.pool.ntp.org, dann fr.pool.ntp.org) setzte beide um 1387 s zurück,
  durch Zurücklesen verifiziert. 200 lieferte dann `true`.
- Bei eingeschalteter automatischer Korrektur folgt die Benutzeruhr sofort
  einer von PlayGuard geschriebenen Netzwerkuhr (gleicher Wert im direkt danach
  erstellten Bericht).

## Einen Diagnosebericht lesen

Der Bericht gibt aus, was jeder Befehl zurückgibt, unverarbeitet. Drei
Gewohnheiten machen ihn lesbar:

- **Little-Endian.** Jede Zahl, die die Konsole sendet, wird mit dem
  niederwertigsten Byte zuerst gespeichert. `78 00` ist `0x0078` = 120;
  `00 C8 6E 7B 4C 01 00 00` ist `0x0000014C7B6EC800`.
- **TimeSpan ist in Nanosekunden.** Durch 1 000 000 000 teilen:
  `0x0000014C7B6EC800` = 1 428 000 000 000 ns = 1428 s = 23 min 48 s.
- **`rc=0x00000000` heißt Erfolg.** Alles andere ist ein
  Horizon-Ergebniscode; der Wert dahinter ist dann bedeutungslos (der Bericht
  gibt `-` aus).

### Ein Eintrag der Liste für freie Kommunikation (1044)

Der Bericht gibt eine Zeile je Eintrag aus: die Anwendungs-ID, dann die acht
Bytes dahinter wie zurückgegeben (`0100C9A00ECE6000  01 00 00 00 00 00 00 00`).
Byte für Byte:

```
00 60 CE 0E A0 C9 00 01   01   00 00 00 00 00 00 00
└──────── u64 LE ───────┘  │   └────── Nullen ─────┘
 Anwendung 0100C9A00ECE6000    unbekannt, immer 01
```

### Der Spielzeit-Block, Byte für Byte

Der Block aus dem Bericht von 20:10 (22.0.0, 2026-10-09), wie der Bericht ihn
ausgibt:

```
01 01 01 00 00 00 00 06 00 00 00 00 00 00 00 06
00 01 B4 00 00 00 00 06 00 01 00 00 00 00 00 06
00 01 00 00 00 00 00 06 00 01 00 00 00 00 00 06
00 01 00 00 00 00 00 06 00 01 78 00 00 00 00 06
00 01 B4 00
```

In seine Felder statt in Zeilen zu 16 zerlegt:

```
offset  bytes                     field
0x00    01 01 01 00               Modi: enabled, FORCED_TERMINATION, EACH_DAY_OF_THE_WEEK
0x04    00 00 00 06 00 00 00 00   die tägliche Regel (in diesem Modus ungenutzt)
0x0C    00 00 00 06 00 01 B4 00   Sonntag     Limit an, 0x00B4 = 180 min
0x14    00 00 00 06 00 01 00 00   Montag      Limit an, 0 min: kein Spielen
0x1C    00 00 00 06 00 01 00 00   Dienstag    Limit an, 0 min
0x24    00 00 00 06 00 01 00 00   Mittwoch    Limit an, 0 min
0x2C    00 00 00 06 00 01 00 00   Donnerstag  Limit an, 0 min
0x34    00 00 00 06 00 01 78 00   Freitag     Limit an, 0x0078 = 120 min
0x3C    00 00 00 06 00 01 B4 00   Samstag     Limit an, 0x00B4 = 180 min
```

Ein Tag, Feld für Feld (Sonntag oben):

```
00   00   00   06   00   01   B4 00
│    │    │    │    │    │    └───┴── Limit, Minuten, u16 LE: 0x00B4 = 180    verifiziert
│    │    │    │    │    └─────────── Limit-Kennzeichen: 1 = Tag mit Limit    verifiziert
│    │    │    │    └──────────────── Spielen wieder erlaubt, Minute: 00      verifiziert
│    │    │    └───────────────────── Spielen wieder erlaubt, Stunde: 06      verifiziert
│    │    └────────────────────────── Gute-Nacht-Alarm, Minute                verifiziert
│    └─────────────────────────────── Gute-Nacht-Alarm, Stunde                verifiziert
└──────────────────────────────────── Schlafenszeit aktiv                     verifiziert
```

Der Code (`library/boreale-link/modules/playguard/core/pure.h`) liest denselben Block als 34 u16 statt als
Bytes. `header=0101 0001` im Bericht sind die ersten beiden: Bytes `01 01`,
dann `01 00`. Weil der Header 12 Bytes lang ist, liegen die u16 eines Tages
quer über dessen Feldern: `[+0]` eines Tages = `0x0600` sind seine Bytes +2 und
+3 (Alarm-Minute, Wieder-erlaubt-Stunde), `[+1]` = `0x0100` seine Bytes +4 und
+5 (Wieder-erlaubt-Minute, Limit-Kennzeichen), `[+2]` seine Minuten.

Die Berichte vom Morgen (keine Geheimzahl, kein Limit) zeigen den Block
„alles aus“:

```
0x00    00 00 00 00               Header: alles null
0x04    00 00 00 06 00 00 00 00   nur die 06 ist übrig
0x0C    00 00 00 00 00 00 00 00   Sonntag … Samstag: alles null
 …
```

### 1459, Byte für Byte

Aus demselben Bericht von 20:10:

```
0x00  02 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
      └ 02: heute gilt ein Limit (00 ohne; andere Werte unbekannt)
0x10  00 C8 6E 7B 4C 01 00 00 00 00 00 00 00 00 00 00
      └──────── u64 LE ───────┘
       0x0000014C7B6EC800 ns = 1428 s, der Wert, den 1454 lieferte
```

## Noch offen

- 1406 `GetSettingsLastUpdated` schlägt mit `0x0001188E` fehl: warum?
- Eine Konsole im Modus `DAILY`, um Byte `02` auf Hardware zu bestätigen (es
  stammt aus dem Sysmodul, nicht aus einem von PlayGuard gesehenen Block).
- Von Tag zu Tag unterschiedliche Schlafenszeiten, aus der Smart-Geräte-App
  gesetzt (die Antwort der Konsole wurde nur für den heutigen Tag geprüft).
- Das erste Byte von 1459; die Eingabe von 1460 und was es von 1459
  unterscheidet (23.0.0+).
- Wann die verbrachte Zeit von selbst zurückgesetzt wird; wie lange sie
  stehen bleibt, nachdem die Uhr zurückgestellt wurde (bis die Uhr die alte
  Zeit überschreitet?).
- Was das Byte `07` des Headers von `06` auf `00` gesetzt hat.
- Das Byte `01` jedes Eintrags der Liste für freie Kommunikation.
- Ob die verbrachte Zeit während der vorübergehenden Aufhebung zählt (laut App
  *möglicherweise* nicht). PlayGuards Pause, während das Elternteil darin ist,
  verlässt sich darauf, dass nicht gezählt wird: 1454 vor und nach ein paar
  Minuten Pause vergleichen.
- Ob ein im HOME-Menü offen gelassenes Spiel zählt (Eltern berichten das; es
  passt zu „solange eine Anwendung offen ist“) und der Standby-Modus nicht:
  nicht von PlayGuard gemessen.
- Ob eine über das HOME-Menü eingegebene Geheimzahl irgendwo protokolliert
  wird, wo PlayGuard lesen kann (die Smart-Geräte-App zeigt es seit 2.5.0;
  siehe [companion-app.md](companion-app.md)).

## Wie man eine Erkenntnis hinzufügt

1. Schalten Sie die Entwicklertools ein, erstellen Sie einen Diagnosebericht,
   ändern Sie eine Sache, erstellen Sie einen weiteren. Beim Spielzeit-Block
   speichern Sie zuerst die Referenz (Entwickler › Spielzeit-Block
   vergleichen): Der nächste Bericht listet jedes geänderte Byte auf.
   Für das, was sich über die Zeit ändert (die verbrachte Zeit, 1459, ein
   Reset um Mitternacht), schalten Sie stattdessen *Entwickler › Spielzeit
   aufzeichnen* ein: eine CSV-Zeile alle 30 s in `logs/play_timer/log.csv`,
   solange PlayGuard offen ist (seine eigene Zeit zählt, die Zeit läuft also
   auch mit PlayGuard allein ab). Die beiden Hex-Spalten werden nur
   geschrieben, wenn sie sich ändern. Die letzte Spalte, `event`, sagt, warum
   eine Zeile außerhalb des 30-s-Takts geschrieben wurde: `recording started`,
   jede Änderung, die PlayGuard vornimmt, so formuliert wie im
   Änderungsverlauf (`limits per_day [120 …] -> [180 …]`, `clock`, `unlock` …),
   direkt danach geschrieben, und `play not counted for 1800 s`, wenn sich die
   verbrachte Zeit (1952) seit der vorherigen Zeile um mindestens 60 s weniger
   als die Benutzeruhr bewegt hat: Dazwischen war die Konsole im Standby, das
   Spiel geschlossen oder das HOME-Menü offen, denn dann läuft PlayGuard selbst
   nicht. Die beiden Messwerte nach der Lücke sind der Beweis. Eine in den
   Systemeinstellungen vorgestellte Uhr liest sich genauso. Um zu testen, dass
   der Standby nicht zählt: 1952 notieren, die Konsole ein paar Minuten in den
   Standby-Modus versetzen, PlayGuard wieder öffnen und die erste Zeile danach
   lesen. Für den Tages-Reset (1952 sinkt) gibt es keine Zeile. Was außerhalb
   von PlayGuard geschieht (Systemeinstellungen, die im HOME-Menü eingegebene
   Geheimzahl), wird nicht benannt: Notieren Sie es. Die letzten 48 KB gehen
   mit *Bericht online senden* mit. PlayGuard läuft nicht im Hintergrund: Die
   Aufzeichnung stoppt, während ein Spiel offen ist und während die Konsole im
   Standby ist.
2. Notieren Sie die Firmware, das Datum und genau das, was zwischen den beiden
   geändert wurde.
3. Fügen Sie die Tatsache hier mit ihrem Stand hinzu und aktualisieren Sie den
   Kommentar neben dem Code, der sie verwendet.
