<!-- translated from docs/features.md, sha256 9db205786c3c -->
# Funktionen

Was jeder Tab macht, wie PlayGuard sicher schreibt, und was die Konsole als Spielzeit zählt. Neu bei PlayGuard? Beginnen Sie mit dem [Einstieg](getting-started.md). Zurück zum [README](../../README.md).

<!-- github-only: the website shows each language's screenshots, in the page's theme -->

Die Screenshots zeigen das dunkle Design, die Voreinstellung von PlayGuard (auf Englisch).

| Heute | Konsole |
|---|---|
| ![Heute](../../images/screenshots/dashboard.png) | ![Konsole](../../images/screenshots/console.png) |
| **Spielzeit** | **Spielzeit › einen Tag bearbeiten** |
| ![Spielzeit](../../images/screenshots/play_timer.png) | ![Einen Tag bearbeiten](../../images/screenshots/per_day.png) |
| **Aktivität** | **Ein Spiel** |
| ![Aktivität](../../images/screenshots/activity.png) | ![Ein Spiel](../../images/screenshots/activity_game.png) |
| **Schutz › Altersbeschränkungen** | **Spielzeit › Netzwerkuhr** |
| ![Altersbeschränkungen](../../images/screenshots/restrictions.png) | ![Netzwerkuhr](../../images/screenshots/clock.png) |
| **Schutz** | **Optionen** |
| ![Schutz](../../images/screenshots/protection.png) | ![Optionen](../../images/screenshots/preferences.png) |

## Steuerung

| Taste | Was sie tut |
|---|---|
| ↑/↓ | Bewegen |
| Ⓐ | Bestätigen |
| Ⓑ | Zurück oder abbrechen (zweimal in der Seitenleiste zum Beenden) |
| Ⓧ | Aktualisieren (in den Tabs, die die Konsole lesen) |
| Ⓨ | Benachrichtigungen, aus jedem Tab |
| **−** | *Optionen*, aus jedem Tab (in der Fußzeile, als Erstes weggelassen, wenn die eigenen Tasten eines Bildschirms den Platz brauchen) |
| **L** / **R** | Der vorige oder nächste Tab oben, vom letzten wieder zum ersten |
| **L3** | Raster oder Liste, auf den Spielebildschirmen |
| **ZL**, **ZR** | Unter *Alle Spiele*: was angezeigt wird und in welcher Reihenfolge |
| **+** | Speichert die Limits pro Tag (und die in *Spielzeit* bearbeitete Woche) |
| **ZL** | *Hilfe* zu einer Einstellung mit einem **?** neben ihrem Namen |
| **ZR** | *Rückgängig*, einige Sekunden lang, nachdem eine Änderung gespeichert wurde |

Die App ist in Tabs gegliedert, wie die Systemeinstellungen; jeder hat unten seinen Abschnitt.

- **Was fehlgeschlagen ist, steht in einem Dialog, was geklappt hat, in einer kurzen Meldung.** Ein Dialog sagt nur, was jetzt für diese Konsole gilt: dass das laufende Spiel unterbrochen würde, nur solange ein Spiel offen ist; dass die Smart-Geräte-App eine Änderung überschreiben könnte, nur solange sie verknüpft ist und synchronisieren kann.
- **Die Kopfzeile** zeigt in jedem Tab an, solange der Jugendschutz vorübergehend aufgehoben ist (ihre Kapsel), und solange die App schreibgeschützt ist (ihre Kapsel sagt dann *Schreibgeschützt*; die Aktionen, die schreiben würden, sind ausgegraut und werden abgelehnt, mit dem Hinweis, wo es sich ausschalten lässt); ein Tippen darauf führt dorthin, wo es rückgängig gemacht wird (*Heute › Wieder aktivieren*, der Firmware-Bildschirm oder *Entwickler*). Die Fußzeile zeigt die Tasten, die sie aus jedem Tab öffnen: ⊖ für die *Optionen*, Ⓨ für die Benachrichtigungen (mit ihrer Anzahl).
- **Im schreibgeschützten Modus** bleiben die Aktionen an ihrem Platz, ausgegraut, und sagen beim Drücken, warum.

## Das Aussehen: Cadran

Das Aussehen von PlayGuard heißt Cadran: eine schmale Leiste mit Symbolen für die Tabs, eine Palette in Marineblau oder kühlem Weiß (je nach Design), Karten statt Listen. Die Kopfzeile zeigt den Namen und die Version der App, und die Leiste nennt den offenen Tab. Jeder Tab öffnet mit dem Wichtigsten (ein Ring, Kacheln, Karten, Chips), seine übrigen Einstellungen darunter.

- **Die Kapsel in der Kopfzeile** sagt, worum es im Tab geht (*Jugendschutz aktiv*, *Spielzeit aktiv*…); solange der Jugendschutz aufgehoben ist, sagt sie das in jedem Tab, und ein Tippen darauf öffnet *Heute › Wieder aktivieren*; solange er für Sie pausiert ist (siehe [unten](#die-geheimzahl-pausiert-den-jugendschutz-solange-sie-in-playguard-sind)), sagt sie ruhig *Jugendschutz pausiert*, und ein Tippen erklärt, was das ist. Nebentext ist nie kleiner als 15 px, damit er vom Sofa aus auf einem Fernseher lesbar ist. Die Uhr in der Fußzeile zeigt Stunden und Minuten (*16:00*).
- **Dialoge** sind Karten mit Schaltflächen als Kapseln, die Bestätigung in Petrol (in Korallenrot, wenn sie etwas entfernt oder beendet).
  - Die Auswahl öffnet sich als Karte über den Tastenhinweisen, die aktuelle Wahl auf hellem Petrol mit ihrem Häkchen. Der Ring in Petrol gehört überall allein dem Fokus: eine Kategorie, ein Benutzer, eine geltende Wahl behält die helle Füllung.
  - Ein langer Dialog wird an seinem unteren Rand ausgeblendet, solange noch etwas folgt, und seine Warnung (ein Spiel, das gleich unterbrochen wird) steht zuerst, in einer bernsteinfarbenen Karte.
  - Ein Fehlschlag nennt als Titel, was fehlgeschlagen ist, den Fehlercode klein unter dem Grund, und bietet *Bericht senden* an, wenn das hilft.
  - Meldungen erscheinen als Karten unter der Kopfzeile, mit einem Häkchen in Petrol für das, was erledigt wurde, und einem bernsteinfarbenen Zeichen für das, was abgelehnt wurde.
- **Die anderen Bildschirme** bekommen dasselbe Aussehen: Der Editor pro Tag eines Profils zeigt die Woche wie in *Spielzeit* (auf dieselbe Weise bearbeitet, die Schnellvorgaben als Kacheln); *Installierte Spiele* und *Alle Spiele* setzen ihre Zeilen in Karten; *Profile* und *Hilfe & Diagnose* geben jeder Zeile ihr Symbol.
- **Textgröße** (*Optionen*, oder **AA** in der Kopfzeile):
  - *Automatisch*, der Standard, macht jeden Text 25 % größer, solange die Konsole im TV-Modus ist, am Fernseher, und setzt ihn im Handheld-Modus zurück; *Größer* lässt ihn immer vergrößert, *Sehr groß* macht ihn 50 % größer, *Normal* nie.
  - Die Namen der Tabs in der Seitenleiste wachsen mit, ebenfalls um 25 %; Titel, Plakette und Datum der Kopfzeile sowie Tastenhinweise und Uhr der Fußzeile etwas weniger (15 bis 20 %), da ihre Zeilen schon voll sind. Ein Name, der in einer Sprache zu lang für seinen Platz ist, wird etwas kleiner gezeichnet, nie kleiner als in normaler Größe, statt abgeschnitten zu werden. Die Namen der Alterskategorien behalten ihre Größe, sie sind schon groß.
  - Die Änderung wirkt sofort, auf jedem Bildschirm, ohne Neustart.
  - Die 25 % stammen von einem 55"-Fernseher in 4K: Der kleinste Text (15 px) ist dann in Großbuchstaben 14,6 mm hoch, 20′ Sehwinkel aus 2,5 m, wo das Lesen angenehm ist (16′ in normaler Größe, das absolute Minimum).
- **Visuelle Effekte** (*Optionen › Erscheinungsbild*): *Automatisch: vollständig am Fernseher* behält den Hintergrundschein und jede Bewegung der Oberfläche, solange die Konsole im TV-Modus ist: die Bildschirme und ihre Zeilen, die an ihren Platz gleiten, den Ring, der sich zeichnet und zu einem neuen Wert gleitet, das Pulsieren des Rings auf dem Kinderbildschirm in seinen letzten Minuten, die kleinen Antworten auf einen Druck. In der Hand (Handheld- oder Tischmodus, ob sie lädt oder nicht) lässt es sie alle weg; kommt die Konsole zurück in den TV-Modus, sind sie wieder da. *Immer vollständig*, der Standard, behält sie auch in der Hand. *Weniger Bewegung* lässt jede bloß schmückende Bewegung weg, auch im TV-Modus, und behält den Schein: für alle, die Bewegung ermüdet.
- **Seitenleiste** (*Optionen*): *Automatisch: offen zur Tab-Auswahl*, der Standard, lässt die Seitenleiste auf ihre Symbole eingeklappt, solange ein Tab den Fokus hat, damit der Tab den Platz bekommt; zurück auf der Seitenleiste (Ⓑ oder ← aus einem Tab, oder ein Tippen auf ein Symbol) öffnet sie sich mit den Namen über dem Tab und klappt wieder ein, sobald man einen Tab betritt (→, Ⓐ oder ein Tippen auf den Tab). Der Tab behält in beiden Fällen seine Breite: Darunter verschiebt sich nichts. *Immer offen* zeigt die Namen neben den Symbolen, wie bisher; *Nur Symbole* zeigt nur die Symbole, die Tabs breiter. Eingeklappt sitzt das bernsteinfarbene Abzeichen eines Tabs an der Ecke seines Symbols.
- **Protokolle und Berichte** (*Hilfe und Info*): *Protokoll der App öffnen* öffnet das Protokoll als Terminal (das des Agenten oder das der App: Uhrzeit, Stufe, Modul, Text; scrollen, nach Stufe, Modul oder Suche filtern, exportieren). *Aufgezeichnete Stufe* ist Fehler, Warnung, Info, Debug oder Ausführlich (Debug und Ausführlich nur, solange der Entwicklermodus an ist): Fehler und Warnung sagen, was fehlgeschlagen ist oder abgelehnt wurde, Info jede Änderung an einer Einstellung, einem Profil, einer Sicherung oder einem Forwarder, Debug die Entscheidungen (welche Spiele geprüft wurden, welche Datei behalten oder beiseitegelegt wurde), Ausführlich jedes Lesen und Schreiben; *Größe einer Protokolldatei* und *Ältere Dateien behalten* legen die Rotation der Protokolldateien der App und des Agenten fest. *Aufbewahrte Berichte*, *Berichte löschen nach* und *Speicherplatz für Berichte* legen fest, wie viele gespeicherte Berichte, Absturzdateien, Sitzungsprotokolle und Links online gesendeter Berichte aufbewahrt werden.
- **Hilfe zu einer Einstellung:** Ein **?** neben dem Namen einer Einstellung zeigt, dass es mehr zu lesen gibt. **ZL** (*Hilfe* in der Fußzeile) oder ein Tippen auf das Zeichen öffnet sie: was die Einstellung tut, was sie in der Praxis ändert, eine Empfehlung und was gut zu wissen ist. Das Öffnen ändert nichts; ZL, Ⓑ oder *OK* schließt sie. Einstellungen, deren Name alles sagt, haben keine.
- **Rückgängig:** Nachdem eine Änderung gespeichert ist, bleibt **ZR** *Rückgängig* einige Sekunden in der Fußzeile: Es öffnet diese Änderung im Änderungsverlauf, um den vorherigen Wert wiederherzustellen. Ein leerer Änderungsverlauf sagt das in einer Karte.

## Benachrichtigungen — was Sie braucht, aus jedem Tab

Eine Glocke in der Kopfzeile, links von der Version, sammelt, was den Elternteil braucht; Ⓨ öffnet die Liste aus jedem Tab. Ihr Zähler zählt jeden Eintrag der Liste, ob zu erledigen oder zur Information (*5* bei zwei zu erledigenden Dingen und drei neueren Versionen): bernsteinfarben, solange eines zu erledigen ist, grau, wenn es nur Informationen gibt. Einen Eintrag als gelesen zu markieren oder ihn zu ignorieren nimmt ihn aus der Zählung. Die Abzeichen der Tabs zählen nur die zu erledigenden Einträge, die zu einem Tab gehören, daher kann ihre Summe kleiner sein als die Zahl der Glocke: Die Liste sagt das in ihrer ersten Zeile (*7 Benachrichtigungen, 4 davon in Tabs*).

Links von der Glocke die Sprache (ihr Kürzel, *FR*, *EN*…) und das Design (eine Sonne für hell, ein Mond für dunkel, ein halb gefüllter Kreis, wenn es der Konsole folgt), dann die Textgröße (**AA**, dessen großes A in Petrol, solange der Text vergrößert ist): Ein Tippen öffnet dieselbe Liste wie in *Optionen*, und **−** öffnet die *Optionen* aus jedem Tab. Ein neues Design oder eine neue Farbpalette wirkt sofort auf jedem Bildschirm, ohne dass etwas neu aufgebaut wird; eine neue Sprache ebenso, wobei jeder Bildschirm auf demselben Tab neu aufgebaut wird, mit dem Fokus auf derselben Zeile, Chinesisch und seine eigene Schrift eingeschlossen. Die Liste der Designs endet mit der Farbpalette ([unten](#optionen)).

### Zu erledigen

Jeweils mit einem bernsteinfarbenen Warnzeichen, in Bernstein auf der Glocke gezählt; bleibt, bis es behoben ist:

- noch keine Geheimzahl, oder eine Geheimzahl, die jeder zuerst ausprobieren würde (0000, 1234, 1212, 2580…: auf der Konsole geprüft, nie angezeigt);
- eine Geheimzahl auf der Konsole, während PlayGuard selbst ohne sie öffnet (*PlayGuard mit der Geheimzahl schützen* auf *Nie*);
- vorübergehend aufgehobener Jugendschutz (*Wieder aktivieren*);
- Zusatzzeit von einem früheren Tag, die noch zurückzunehmen ist;
- der Alarm „Zeit ist um“ ausgeschaltet;
- Änderungen außerhalb von PlayGuard;
- die Konsole, die keine Spielzeit zählt;
- eine ungenaue Netzwerkuhr.

### Zur Information

Jeweils mit einem „i“, auf der Glocke gezählt; kann als gelesen markiert werden:

- ein Limit, das an einem früheren Tag durch *Heute nicht mehr spielen* noch gesenkt ist (*Wiederherstellen*);
- eine neue installierte Version (*Neuigkeiten*; nach einem Update an Ort und Stelle der aufbewahrte vorherige Build), oder eine neuere Version von PlayGuard;
- ein online gesendeter Bericht (*Link anzeigen*), oder PlayGuard wurde beim letzten Mal unerwartet beendet (*Bericht senden*);
- die Spielzeit der Woche (alle 7 Tage, bis sie gelesen ist; mit dem Vergleich zur Vorwoche, pro Tag) und ein Limit, das an zwei oder mehr der letzten 7 Tage überschritten wurde, während die Konsole nur warnt;
- eine Sicherung der Einstellungen, die fällig ist (noch keine, oder keine seit 30 Tagen);
- alle Spiele seit einer Woche gesperrt;
- ein neues Benutzerkonto;
- die verknüpfte Smart-Geräte-App;
- die Netzwerkuhr, die beim Start abweichend gefunden wurde.

### Konsole

Die Einträge, die die Konsole statt des Jugendschutzes betreffen, kommen zuletzt, in einer Zeile, die Ⓐ öffnet (gleich offen, wenn sonst nichts da ist). Sie werden wie die anderen auf der Glocke gezählt (das Abzeichen des Tabs Konsole zählt nur die zu erledigenden):

- installierte Spiele, die nicht starten können (*Installierte Spiele prüfen*), Spiel-Patches, die einen Blick brauchen;
- die SD-Karte fast voll (unter 500 MB);
- eine von PlayGuards eigenen Dateien, die nicht beiseitegelegt oder auf die SD-Karte geschrieben werden konnte;
- eine Komponente, bei der etwas zu tun ist: ein neuerer Agent oder ein neueres Wiederherstellungsmodul zum Installieren, oder die Konsole, die für das Wiederherstellungsmodul neu zu starten ist, bis sie es wurde (*Öffnen* zeigt sie in *Verbindungen › Komponenten*);
- ein Build, der nicht fertig gestartet ist und von dem zurückgekehrt wurde (*Bericht senden*).

Die zur Information: ein Build, von dem zurückgekehrt wurde, eine mit dieser Version nicht getestete Firmware, ein neueres Atmosphère, hekate oder eine neuere Firmware (aus den Prüfungen des Agenten gelesen, wenn er sie durchführt (standardmäßig ein, *Verbindungen › Komponenten*), sonst von PlayGuard beim Start im Hintergrund geprüft, wenn die letzte Prüfung mehr als einen Tag alt ist; der Eintrag der Firmware rät, zu warten, bis Atmosphère sie unterstützt), eine neuere Version der Home-Assistant-Integration (sobald sie gemeldet hat, welche Version Home Assistant nutzt: *Neuigkeiten* zeigt, was sich seitdem geändert hat, und den QR-Code, der sie im Marketplace öffnet), die nicht anonymisierte Seriennummer auf emuMMC, der eigene Jugendschutz des anderen Systems, eine von PlayGuards eigenen Dateien, die beschädigt gefunden und beiseitegelegt wurde (eine Meldung beim Start verweist darauf). Ebenfalls dort: Der Boréale-Agent ist von der SD-Karte verschwunden, ohne über PlayGuard entfernt worden zu sein (mit dem letzten Tag, an dem er gesehen wurde); Ⓐ öffnet den Tab *Verbindungen*, um ihn erneut zu installieren. Wenn ein anderes Homebrew oder Sie selbst ihn absichtlich entfernt haben, markieren Sie den Eintrag als gelesen.

### Die anderen Boréale-Homebrews

Unter den eigenen Einträgen von PlayGuard bekommt jedes andere auf der Konsole installierte Boréale-Homebrew, das etwas zu sagen hat, einen Abschnitt unter seinem Namen: was es gerade herunterlädt, was fehlgeschlagen ist, was dort auf Sie wartet (Zu erledigendes oder Fehlgeschlagenes in Bernstein). Ⓐ auf einem davon startet dieses Homebrew auf dem genannten Bildschirm, sobald PlayGuard geschlossen ist; wurde PlayGuard nicht aus dem Homebrew-Menü gestartet, sagt eine Meldung, dass Sie es von dort öffnen sollen. In PlayGuard läuft nichts vom anderen Homebrew. Was dort zu erledigen oder fehlgeschlagen ist, wird auf der Glocke zusammen mit PlayGuards eigenem gezählt und jede Minute neu gelesen, solange der Hauptbildschirm offen ist; *Optionen › Benachrichtigungen der anderen Boréale-Homebrews* schaltet die Abschnitte und ihre Zählung aus. Umgekehrt werden die eigenen Einträge von PlayGuard in deren Glocken angezeigt, und einen dort zu öffnen startet PlayGuard in dem Tab, in dem er erledigt wird. Einmal am Tag sucht die Prüfung auf ein Update von PlayGuard selbst auch nach einer neueren Version jedes anderen installierten Boréale-Homebrews und hält die Antwort in `config/boreale/updates.conf` fest: Ein Homebrew mit einer neueren Version bekommt in dieser Liste eine eigene Zeile (*Pulka 1.4 ist verfügbar*), und Ⓐ darauf öffnet *Hilfe und Info*. Die Homebrews lesen diese Datei, statt jeweils selbst im Netz nachzufragen; eine Prüfung, die das Netz nicht erreicht, lässt die letzte Antwort stehen.

### Wie sich Einträge verhalten

- Jeder Abschnitt listet seine Einträge in einer festen Reihenfolge, egal welche Prüfung zuerst fertig war.
- **In der Seitenleiste** zählt ein bernsteinfarbenes Abzeichen neben dem Namen eines Tabs dessen zu erledigende Einträge, dort, wo sie behoben werden: der Tab Schutz (keine Geheimzahl, eine schwache Geheimzahl, PlayGuard ohne seine Geheimzahl, vorübergehend aufgehoben), die Spielzeit (der Alarm aus, die Konsole zählt nicht, die Netzwerkuhr), *Heute* (Änderungen außerhalb von PlayGuard, Zusatzzeit zum Zurücknehmen), die Konsole (ihre Einträge oben). Ignorierte Einträge und die zur Information werden nicht gezählt.
- Im Tab steht dasselbe Abzeichen in der Zeile, in der jeder behoben wird (*Netzwerkuhr*, *Installierte Spiele*, *Speicher*, *Spiel-Patches*; *Geheimzahl ›* (in Schutz: öffnet *Geheimzahl festlegen oder ändern*, *PlayGuard mit der Geheimzahl schützen*); *Erweitert* der Spielzeit für den Alarm), und der Tab öffnet beim ersten davon. Eine Zeile ohne eigenen Wert sagt davor in Bernstein, wofür das Abzeichen steht (*Leicht zu erraten*, *Ungenau*).
- **Ⓐ** auf einem Eintrag führt die Lösung aus (*Einschalten*, *Stellen*, *Aktualisieren*…) oder öffnet den Tab, in dem sie gemacht wird. Ein Eintrag verschwindet von selbst, sobald behoben ist, was er meldet.
- **Ⓧ** markiert einen Eintrag zur Information als gelesen; **Ⓨ** markiert alle. Ein als gelesen markierter Eintrag bleibt beim nächsten Start gelesen, bis sich sein Text ändert.
- **Ignorieren:** Einige zu erledigende Einträge können mit Ⓧ ignoriert werden, nach einer Bestätigung und der Geheimzahl: eine Geheimzahl, die jeder zuerst ausprobieren würde, PlayGuard, das ohne die Geheimzahl öffnet, der Alarm „Zeit ist um“ ausgeschaltet, die SD-Karte fast voll (nie die fehlende Geheimzahl, der aufgehobene Jugendschutz, die Uhr, die Spielzeit, die nicht gezählt wird, oder PlayGuards eigene Dateien). Ein ignorierter Eintrag wird nicht mehr gezählt und steht zuletzt unter *Ignoriert*, wo Ⓐ ihn wieder zählen lässt. Er kommt von selbst 30 Tage später zurück (außer *Ignorierte Warnungen nach 30 Tagen wieder zählen* ist aus), sobald das Gemeldete behoben ist und dann erneut auftritt, oder, bei der Geheimzahl, bei einer neuen Geheimzahl mit anderer Länge.
- **Letzte Meldungen**, am Ende der Liste: die letzten zehn Meldungen, die PlayGuard seit dem Start kurz eingeblendet hat, jede mit ihrer Uhrzeit; Ⓐ zeigt eine davon noch einmal. Sie werden nie gezählt, und beim nächsten Start ist die Liste wieder leer.
- *Optionen › Benachrichtigungen* schaltet drei Arten aus: neue Versionen von Atmosphère, hekate und Firmware; die Spielzeit der Woche; Erinnerungen (Sicherungen, zweites System der Konsole, Spielsperre).
- Der Zustand dahinter wird beim Start von PlayGuard gelesen, jede Minute auf dem Hauptbildschirm und alle 5 s, solange *Heute* angezeigt wird.

## Heute — der Tag auf einen Blick

*[Im Simulator ausprobieren ›](https://guard.boreale.dev/simulator/?utm_source=github&utm_medium=docs)*

### Der Ring und die Linie

**Die verbleibende Zeit** als Ring: Ein Tag ohne Spielen zeigt *Kein Spielen*, nicht *0 min*; die heute gegebene Zusatzzeit erscheint als hellerer Abschnitt an seinem Ende, und der Ring gleitet zu jedem neuen Wert.

Darunter, was das Spielen zuerst beendet:

- vor dem Ende der Zeit oder dem Gute-Nacht-Alarm der Rest des Tages als Linie, das Jetzt an ihrem linken Ende, jedes davon eine Marke mit seiner Uhrzeit (*16:40 Zeit um*, *21:00 Schlafenszeit*), in Petrol bis zur ersten, in Bernstein in ihren letzten 15 Minuten;
- sonst in Worten: der Gute-Nacht-Alarm, sobald die Zeit des Tages aufgebraucht ist, wann wieder gespielt werden darf; solange der Jugendschutz aufgehoben ist, das heutige Limit ausgesetzt und warum.

### Die Aktionen

- **Zusatzzeit**, ihre Mengen in einer Reihe (+15 min, +30 min, +1 h), jede nur einen Druck entfernt, dann **…** für jede andere (eine Dauer, ein anderer Tag): Eine ausgewählte Menge verschiebt das Zeitende auf der Linie (*mit 15 min mehr*) oder sagt an der Marke des Gute-Nacht-Alarms, dass dieser trotzdem zuerst kommt; die erste hebt sich in Petrol ab, sobald 15 min oder weniger übrig sind, oder nichts mehr. Zusatzzeit von einem früheren Tag, die nie zurückgenommen wurde, wird mit der nächsten Zusatzzeit oder *Heute nicht mehr spielen* im selben Schreibvorgang zurückgenommen, sodass das Limit nicht erhöht bleibt.
- **Für heute beenden**, **Dem Kind zeigen**.
- **Heutiges Limit…**: das heutige Limit direkt dort gewählt, nach einer Bestätigung geschrieben.
- **Das geltende Profil**, mit seinem Namen, sobald ein Profil gespeichert ist (*Profile…*, wenn keines passt): Ⓐ listet sie auf, das geltende abgehakt, um nach einer Bestätigung ein anderes anzuwenden (die Tage, die sich ändern), oder *Profile verwalten…*.
- Solange der Jugendschutz aufgehoben ist, kommt **Wieder aktivieren** zuerst, über die ganze Breite der Zeile, und *Zusatzzeit* tritt zurück.
- Ist an keinem Tag ein Limit gesetzt, öffnet **Limits der Woche festlegen** die Woche in *Spielzeit*.

### Die Karten und Kapseln

- Der **Gute-Nacht-Alarm** (wann wieder gespielt werden darf, oder wie lange es noch dauert, bis er klingelt, wenn die Konsole es nicht sagt; ausgeschaltet *Aus* in groß und Ⓐ *Einstellen*), der **Jugendschutz** und die **Netzwerkuhr**, als Karten.
- Der Zustand der Konsole als **Kapseln**:
  - eine sagt, ob die DNS-Umleitung von Atmosphère Nintendos Server blockiert, und Ⓐ darauf, welche und was das ändert: keine Synchronisierung für die Smart-Geräte-App, keine Netzwerkuhr, die sich selbst stellt;
  - eine andere, als Anwendung geöffnet, dass die Zeit in PlayGuard mitgezählt wird: als dieses Spiel, wenn es über einem Spiel geöffnet wurde (*Über ein Spiel geöffnet*), unter dem Namen seines Symbols, wenn es über einen Forwarder im HOME-Menü gestartet wurde (*Über sein HOME-Symbol geöffnet*), Ⓐ sagt, wie;
  - ein im HOME-Menü offen gelassenes Spiel erscheint als bernsteinfarbene Kapsel (*zählt weiter*, Ⓐ sagt, warum), wenn die Kapsel zur Zeit von PlayGuard selbst es nicht schon sagt;
  - keine der beiden, solange der Jugendschutz für Sie pausiert ist: Die Zeit hier ist dann nicht die des Kindes.
- Die Kapseln stellen an den Anfang, was den Elternteil braucht (Bernstein, mit einem Dreieck), dann, was aktiv ist (Petrol, mit einem Häkchen), dann den Rest (grau, mit einem Punkt): Die Form sagt es ebenso wie die Farbe.
- Was in Ordnung ist und was nur mitgeteilt wird, fasst sich nach den Kapseln, die den Elternteil brauchen, in einer Kapsel zusammen (*✓ 3 Prüfungen in Ordnung*); Ⓐ darauf zeigt sie, solange der Tab offen ist.
- Unter den Kapseln die noch zurückzunehmende Zusatzzeit (Ⓐ nimmt sie zurück) und der Alarm „Zeit ist um“, solange er aus ist (Ⓐ schaltet ihn wieder ein).

### Das Aussehen für den Anfang

Der erste Start fragt, welches Aussehen PlayGuard tragen soll: *Horizont* (vorausgewählt), *Boréale* oder *Mosaik*, jedes mit einem Bild seines Hauptbildschirms, im gerade verwendeten Design. Ⓐ übernimmt das mit dem Fokus, dann öffnet sich *Erste Schritte*; Ⓑ verschiebt die Wahl auf später, mit Horizont. Das native Aussehen der Switch bleibt in *Optionen › Erscheinungsbild*, neben den drei anderen.

Nach einem Update von einer Version, die nicht gefragt hat (1.4.0 oder früher), erscheint derselbe Bildschirm einmal, nach *Neuigkeiten*: Das verwendete Aussehen ist markiert, *Horizont* ist als neu markiert, und Ⓑ lässt Aussehen und Farben, wie sie waren. Folgen mehrere dieser Bildschirme aufeinander, zeigt eine Zeile oben die Schritte und den aktuellen.

### Erste Schritte

Solange die Geheimzahl und die Limits der Woche nicht festgelegt sind, listet eine Karte über den Karten die drei Schritte auf (die Geheimzahl, ein Tageslimit, die Netzwerkuhr), jeder in Petrol abgehakt, sobald er erledigt ist, oder in Bernstein umkreist, mit der Zahl der erledigten (*1 von 3*); Ⓐ auf einem erledigt ihn direkt dort.

### Zählt die Konsole?

Die Zeit von PlayGuard selbst zählt, während es als Anwendung läuft; mit einem Limit für heute sollte die verbleibende Zeit also sinken, solange es offen ist. Hat sie sich auf dem Bildschirm etwa 90 s lang nicht bewegt (Timer an, ein Limit für heute, weder aufgehoben noch für Sie pausiert, nicht aus dem Album geöffnet), sagt eine bernsteinfarbene Zeile unter der gespielten Zeit *Die Konsole zählt die Spielzeit gerade nicht*, mit den wahrscheinlichen Ursachen:

- die Uhr wurde zurückgestellt (sie zählt später wieder);
- die Netzwerkuhr wurde nie gestellt (*Spielzeit › Netzwerkuhr*);
- ein Limit wurde gerade geschrieben (starten Sie ein Spiel für eine Minute, dann prüfen Sie).

Sie verschwindet, sobald sich die verbleibende Zeit wieder bewegt. Der Tab Spielzeit sagt es auch.

### Außerhalb von PlayGuard geändert

Die heutige Spielzeit, die am selben Tag neu beginnt (eine Änderung der Uhr bewirkt das), die Konsolenuhr um mehr als 5 Minuten verstellt, Limits, die von denen abweichen, die PlayGuard zuletzt gesehen hat (die Smart-Geräte-App, ein anderes Werkzeug): eine bernsteinfarbene Karte über dem Ring, bis sie geschlossen wird (Ⓐ) oder bis zum nächsten Tag, und ein Eintrag im Änderungsverlauf. PlayGuard läuft nicht im Hintergrund: Es sieht nur, was sich geändert hat, während es offen war, oder seit es zuletzt offen war, wenn es die Konsole erneut liest.

### Einstellungen sind umgezogen

Die Einstellungen von PlayGuard sind in sieben Bereiche geordnet, in jedem Aussehen dieselben: Spielzeit, Schutz, Konsole, Verbindungen, Sicherungen, Optionen, Hilfe und Info. *Boréale* und *Nativ* haben sie in der Seitenleiste, unter *Heute* und *Aktivität*; *Mosaik* als Kacheln; *Horizont* in der Leiste von **＋**, jeden mit ein paar Worten zu seinem Inhalt.

Nach einem Update von einer Version, in der sie woanders waren, sagt ein Bildschirm einmal, wohin sie gezogen sind, nach *Neuigkeiten* und der Wahl des Aussehens: Aufgeführt ist nur, was sich seit Ihrer vorherigen Version bewegt hat, unter dem Namen seines Bereichs. Eine Erstinstallation zeigt ihn nie. Der Tab, mit dem PlayGuard startet, die in der Seitenleiste ausgeblendeten Tabs und die Verknüpfungen ziehen von selbst mit.

### Beim Limit

Die Konsole zeigt „Zeit ist um“ an und unterbricht dann das Spiel (ohne „Weiterspielen“) oder warnt nur: *Wenn die Zeit um ist* zeigt, was davon, und ändert es, sobald ein Limit oder eine Schlafenszeit festgelegt ist ([Details, auf Englisch](../parental-controls.md#when-the-time-runs-out)).

### Zusatzzeit und heute nicht mehr spielen

- **Zusatzzeit für heute**: standardmäßig +15 min, +30 min, +1 h.
- **Heute nicht mehr spielen**: Limit 0 nur für heute, *Jetzt* oder *In 5 Minuten*, wenn die gespielte Zeit bekannt ist (das Limit wird dann die gespielte Zeit + 5 min, Zeit zum Speichern). Bei der Sperre erscheint „Zeit ist um“ der Konsole, und nicht gespeicherter Fortschritt kann verloren gehen — die Bestätigung sagt das.
- **Am nächsten Tag** — beim Start, oder um Mitternacht, wenn die App offen ist — setzt PlayGuard das übliche Limit zurück:
  - nach Zusatzzeit von selbst, ohne Frage und ohne Geheimzahl (es senkt das Limit nur, wie das Wiederaktivieren des Jugendschutzes); es hebt die Sperre kurz auf, wenn der Timer zählt, und sperrt sofort wieder. Es wartet, solange es nicht schreiben kann (schreibgeschützter Modus, eine Firmware, die es nicht unterstützt, *Alle Spiele sperren* an) und, eine Woche später am selben Wochentag, solange das niedrigere Limit das laufende Spiel beenden würde (dann am nächsten Tag). Um an einem Tag mehr Zeit zu behalten, ändern Sie das Limit dieses Tages;
  - nach *Heute nicht mehr spielen* fragt es, ob 0 bleiben oder das Limit zurückgesetzt werden soll (mit der Geheimzahl, wie jede Änderung, die ein Limit erhöht), oder setzt es wie jede Änderung zurück (*Spielzeit › Zusatzzeit › Limit nach Spielstopp automatisch zurücksetzen*); ein Zurücksetzen auf „kein Limit“ wird immer erfragt.
- **Zusatzzeit an einem anderen Tag** (*Zusatzzeit › Ein anderer Tag…*, am Ende ihrer Liste): morgen oder einer der fünf Tage danach, jeder mit seinem Limit aufgeführt, dann die Menge. Das Limit dieses Tages wird sofort erhöht, nur für dieses Datum, und von selbst zurückgesetzt (es senkt das Limit nur), wenn PlayGuard nach Ablauf des Tages das nächste Mal geöffnet wird — nicht auf einer Konsole, auf der PlayGuard nicht geöffnet wird; dort behält es auch derselbe Wochentag danach. Immer nur eine: Die Liste bietet dann an, sie zu entfernen (ihr Limit sofort zurückgesetzt). Eine zwischenzeitliche Änderung des Limits dieses Tages (die Woche, ein Profil…) hat Vorrang: Es wird nichts zurückgesetzt.
- **Der Bildschirm „Zeit ist um“ der Konsole**, wenn eine Schlafenszeit eingestellt ist: Nach einer Änderung, die wieder Zeit gibt, bleibt er stehen. PlayGuard schließt ihn, indem es die heutige Schlafenszeit für 5 Sekunden ausschaltet und wieder einstellt, sobald die Altersbeschränkungen wieder gesperrt sind (nicht während der Schlafenszeit). Sie wird vorher auf der SD-Karte vermerkt und kommt auch zurück, wenn PlayGuard dazwischen beendet wird.

### Der Kinderbildschirm

*Dem Kind zeigen* in *Heute*, um die Konsole zu übergeben:

- nur die verbleibende Zeit (solange der Jugendschutz aufgehoben ist, das heutige Limit, ausgesetzt), wann das Spielen endet (*Ende gegen 16:40*; kommt der Gute-Nacht-Alarm zuerst, zählt der Ring stattdessen bis zu ihm herunter, *45 min bis zum Schlafen*, wie in der letzten Stunde eines Tages ohne Limit), die Schlafenszeit und was passiert, wenn die Zeit um ist;
- so groß, dass er quer durch den Raum lesbar ist, am Fernseher; sein Text behält seine Größe, egal welche Textgröße eingestellt ist (nur Titel und Fußzeile folgen ihr, wie auf jedem Bildschirm);
- in den letzten 5 Minuten (des Spielens oder vor der Schlafenszeit) wird das Ende bernsteinfarben und der Ring pulsiert langsam; die Schlafenszeit wird in ihren letzten 30 bernsteinfarben;
- Ⓐ und Ⓨ, die Tasten der Eltern, stehen klein oben rechts, sodass die Fußzeile nur die des Kindes zeigt;
- Ⓐ öffnet PlayGuard, die Bildschirme der Eltern, mit der Geheimzahl; Ⓨ gibt von dort aus Zusatzzeit, nach der Geheimzahl (die Mengen von *Zusatzzeit*, der Kinderbildschirm bleibt stehen); Ⓑ beendet PlayGuard, ohne etwas zu fragen;
- solange der Jugendschutz noch vorübergehend aufgehoben ist (*Vorübergehend aufheben*), bietet der Bildschirm beim Öffnen an, ihn beim Schließen von PlayGuard wieder zu aktivieren (*Beim Beenden wieder aktivieren*) oder ihn aufgehoben zu lassen: Gefragt wird, wenn der Kinderbildschirm erscheint, nicht wenn das Kind ihn verlässt;
- mit *Optionen › Beim Start › Mit dem Kinderbildschirm starten* öffnet PlayGuard damit, anstelle des Sperrbildschirms von *Beim Öffnen von PlayGuard* (seine Geheimzahl wird mit Ⓐ und Ⓨ abgefragt): Die Prüfungen beim Start und ihre Bildschirme (eine neue Version, die Firmware, die ersten Schritte) warten, bis der Elternteil hereinkommt.

Bei größerem Text passt *Heute* weiterhin auf einen Bildschirm: Die Zeile über der Überschrift nennt nur noch den Tag und sein Limit (*DONNERSTAG · 2 h*), die Schaltflächen und die Karten rücken etwas enger zusammen. Aktualisiert sich alle 5 s (Ⓧ aktualisiert sofort).

## Aktivität — wer was gespielt hat, und wie lange

*[Im Simulator ausprobieren ›](https://guard.boreale.dev/simulator/?tab=activity&utm_source=github&utm_medium=docs)*

Zeit pro Spiel **heute**, in den **letzten 7 Tagen** und **insgesamt**, aus dem eigenen Aktivitätsprotokoll der Konsole — für alle Benutzer oder **ein Benutzerkonto** (die Benutzer als Chips oben, wenn die Konsole mehrere hat). PlayGuard startet mit dem zuletzt angezeigten Benutzer, oder mit dem unter *Zuerst angezeigtes Konto* festgelegten (alle Benutzer, oder einer; unten im Tab, mit *Alle Spiele*).

### Oben

- Die Benutzer als Chips, der Zeitraum und *Exportieren*.
- Heute, die letzten 7 Tage und insgesamt als Zahlen. Unter den letzten 7 Tagen der Vergleich mit den 7 davor, pro Tag: ▲ *20 min mehr pro Tag als letzte Woche* in Bernstein, ▼ weniger in Petrol, *wie in der Vorwoche* bei höchstens 5 Minuten Unterschied.
- Die vier meistgespielten Spiele als Karten (Ⓐ öffnet eines); über die letzten 7 Tage sagt das Spiel, das am meisten mehr gespielt wurde als in der Woche davor, um wie viel, ab einer halben Stunde (▲ *2 h mehr als letzte Woche*).
- Im Zeitraum nichts gespielt: Eine Karte sagt das, mit *Gesamt ansehen*, wenn es etwas zu sehen gibt.

Darunter öffnen zwei Zeilen je einen eigenen Bildschirm: *Übersicht* und *Spielzeiten, letzte 7 Tage*.

### Diagramme und Zusammenfassung

- **Ein Diagramm der letzten sieben Tage** (heute rechts, eine Legende darunter), mit dem Limit dieser Woche für jeden Tag als Linie und der Zeit darüber in Bernstein, mit ! markiert; die Summen von heute, der Woche und insgesamt.
- **Eine Zusammenfassung** über den gewählten Zeitraum (heute, die letzten 7 Tage, die **letzten 30 Tage** oder insgesamt), für den angezeigten Benutzer: Durchschnitt pro Tag, das meistgespielte Spiel, die Spieltage und der intensivste (letzte 7 Tage), die durchschnittliche Sitzung (insgesamt).
- **Spielzeiten, letzte 7 Tage**: ein Feld für jede Stunde jedes Tages, ab dem Tag, an dem die Woche beginnt (*Optionen › Sprache und Kalender*; in den meisten Ländern Europas standardmäßig Montag), je kräftiger, desto mehr wurde gespielt (alle Spiele, der angezeigte Benutzer); dann die Sitzungen (Spielen mit Pausen unter 5 Minuten ist eine Sitzung, auch über einen Spielwechsel hinweg) und ihre durchschnittliche Länge, die längste und ihr Tag, die zwei aufeinanderfolgenden Stunden, in denen am meisten gespielt wurde, und die zwischen 21:00 und 06:00 gespielte Zeit.

### Alle Spiele und die Seite eines Spiels

- **Alle Spiele**, auf einem eigenen Bildschirm: jedes im Zeitraum gespielte Spiel, das meistgespielte zuerst, als **Raster aus Covern** oder als **Liste** (L3 wechselt, und die Wahl wird gemerkt), mit den Zahlen des ausgewählten Spiels immer oben: sein Symbol und Name, die Spielzeit im Zeitraum, insgesamt, Starts und zuletzt gespielt. Ⓧ wählt den Zeitraum (der Tab Aktivität folgt). Eine Zeile darunter öffnet *Konsole › Installierte Spiele*. **ZL** zeigt alles, nur die Spiele oder nur die Homebrews, jeweils mit ihrer Anzahl; **ZR** ordnet nach Spielzeit, letztem Spielen oder Name (ein Titel ohne Namen kommt zuletzt). Beides steht auf dem Bildschirm, mit *Standard*, sobald eines geändert ist; er öffnet sich immer mit allem, in der unter *Einstellungen* gewählten Reihenfolge.
- Symbole werden rund um das ausgewählte Spiel gelesen (nicht im Applet-Modus, um Speicher zu sparen); ein grauer Controller steht da, bis eines ankommt, und für ein Spiel ohne Symbol.
- Eine große Bibliothek zeigt ihre ersten 50 Spiele, dann *Alle Spiele anzeigen* (höchstens 100 Spiele im Applet-Modus); der Export enthält immer alle. PlayGuard liest höchstens 256 Spiele (die dieser Woche zuerst): Darüber hinaus sagen der Tab Aktivität, Alle Spiele und der Export (nicht CSV), dass welche fehlen, und die Gesamtsumme lässt sie weg.
- **Ⓐ auf einem Spiel:** zuletzt und zuerst gespielt, Starts und Alterseinstufung, die Werte von heute, den letzten sieben Tagen und insgesamt, die sieben Tage als Balken. Dann je eine Zeile: *Sitzungen*, *Monat für Monat* und *Nach Nutzer* (ihre Listen, jede auf einem eigenen Bildschirm), *Name und Bild*; ein Homebrew hat zuerst *Gespielt von*. Gelöschte Spiele behalten ihre Gesamtwerte, auch eines, das gelöscht wurde, bevor PlayGuard installiert war, solange das Spielprotokoll der Konsole es noch nennt, und ihren Namen, sobald PlayGuard ihn gesehen hat (sonst *Gelöschtes Spiel* und seine Title-ID). Die eigenen Programme der Konsole (das HOME-Menü, das Album, der Nintendo eShop …) zählen nie als Spiele: Taucht die Title-ID eines davon auf, wird es bei seinem Namen genannt statt als unbekanntes Spiel, und ein Applet, das eine neuere Firmware hinzufügt und das PlayGuard noch nicht kennt, erscheint als *Systemanwendung* mit seiner Title-ID.
- **Sitzungen** (Ⓐ auf einem Spiel, dann *Sitzungen*): wann es gespielt wurde, Sitzung für Sitzung. Die Zahl der Sitzungen und ihre durchschnittliche Dauer, die längste, die Zeit nach Wochentag als Balken, dann die letzten 50, jede mit Tag, Beginn und Ende, Dauer und dem Konto, das gespielt hat. In den Werten eines Kontos stehen nur seine eigenen Sitzungen und kein anderer Name; ein Homebrew, das einem Konto zugeordnet wurde, zählt als sein Spiel. Pausen unter 5 Minuten gehören zur Sitzung, außer ein anderes Konto übernimmt. Gelesen wird das Spielprotokoll der Konsole beim Öffnen des Bildschirms, ein Prozentwert zeigt den Fortschritt: Die Konsole löscht mit der Zeit ihre ältesten Einträge, daher sagt der Bildschirm, wann das Protokoll beginnt, und Importe und ältere Tage haben keine Sitzungen.
- **Umbenennen** (Ⓐ auf einem Spiel, dann *Name und Bild › Umbenennen*): ein eigener Name für ein Spiel oder ein Homebrew, etwa für ein inzwischen gelöschtes ohne Namen. Die Aktivität, die installierten Spiele, die Glocke und die Exporte dieser Ansichten verwenden ihn (in den Exporten bleibt die Title-ID daneben). *Ursprünglichen Namen wiederherstellen* zeigt diesen Namen und stellt ihn mit einem Druck wieder her. Die Geheimzahl wird wie bei jeder Änderung abgefragt. In die Konsole wird nichts geschrieben: Das HOME-Menü, die Forwarder, der Änderungsverlauf, das Tagesjournal und *Home Assistant* behalten den ursprünglichen Namen. Ein Homebrew behält den gewählten Namen, wenn sein Forwarder neu erstellt wird, und zwei Homebrews mit demselben gewählten Namen erscheinen als eine Zeile.
- **Bild ändern** (Ⓐ auf einem Spiel, dann *Name und Bild › Bild ändern*): ein eigenes Bild anstelle des Symbols eines Spiels oder Homebrews, etwa für ein inzwischen gelöschtes ohne Symbol. Legen Sie JPEG- oder PNG-Dateien (höchstens 8 MB, 4096 Pixel Kantenlänge und 8 Megapixel) in `config/playguard/icons` auf der SD-Karte ab oder nehmen Sie einen Screenshot aus dem Album; Dateien mit dem Namen des Spiels oder seiner Title-ID stehen vorn. L und R verschieben den behaltenen quadratischen Ausschnitt, wenn das Bild nicht quadratisch ist. Die Aktivität, die installierten Spiele und ihre Prüfungen verwenden es. PlayGuard behält eine kleine Kopie (256 × 256): Ein großes Bild verlangsamt keine Liste, und die Datei kann gelöscht werden; fehlt die Kopie oder ist sie beschädigt, erscheint das Original-Symbol von selbst wieder. *Original-Symbol wiederherstellen* stellt es mit einem Druck wieder her. Die Geheimzahl wird wie bei jeder Änderung abgefragt. In die Konsole wird nichts geschrieben: Das HOME-Menü, die Forwarder und *Home Assistant* behalten das Original-Symbol. Ein Homebrew behält sein Bild, wenn sein Forwarder neu erstellt wird. Nicht im Applet-Modus, der keine Symbole zeigt.
- **Homebrews** (ein Forwarder im HOME-Menü: der von PlayGuard selbst, die von PlayGuard erstellten, die einer anderen App) zählen in der Aktivität wie die Spiele, da die Spielzeit-Erfassung der Konsole ihre Zeit mitzählt: jedes unter dem Namen seines Homebrews, *PlayGuard* für den eigenen, der Name, den PlayGuard zuletzt gesehen hat, für einen inzwischen gelöschten, sonst *Homebrew* und seine Title-ID. Die Verbindung zu Home Assistant veröffentlicht nur die Spiele mit Namen; die Zeit der Homebrews geht dort als eine einzige Summe ein. Die Konsole öffnet in einem Forwarder keinen Nutzer, daher steht diese Zeit unter *Alle Nutzer*, aber bei keinem einzelnen Nutzer. Auf einer Konsole mit mehreren Nutzern ordnet *Aktivität › Wer spielt die Homebrews* (oder *Gespielt von* auf der Seite des Homebrews) jedes Homebrew dem Nutzer zu, der es spielt: Seine gesamte Zeit, vergangene und künftige, zählt dann in der Aktivität dieses Nutzers. Zwei Forwarder mit demselben Namen (neu erstellt oder von einer anderen App erstellt) erscheinen als eine Zeile. Das ändert nur, was die Aktivität zeigt: Die Limits, das Wochenlimit, die Daten der Konsole und das Tagesjournal bleiben unverändert. Home Assistant übernimmt die Zuordnung und zeigt die Zeit des Homebrews ebenfalls bei diesem Nutzer, heute und diese Woche. Einem von der Konsole gelöschten Nutzer ist kein Homebrew mehr zugeordnet. Das geht auch beim Erstellen eines Forwarders unter *Schutz › Geschützte Homebrews* (*Wer spielt …?*, nach dem Namen gefragt) oder in seinen Aktionen; bei einem bereits zugeordneten Namen wird nicht erneut gefragt. Mit *Beim Start einen Nutzer auswählen* entfällt die Wahl hier: Die Konsole hält dann fest, wer gespielt hat. Das Einschalten hebt die Zuordnung auf, damit keine Spielzeit doppelt zählt.

### Benutzerkonten

- Die Zeit eines Spiels, die keinem Benutzerkonto gehört (manche Spiele fragen nie nach einem, oder das Konto wurde inzwischen gelöscht), erscheint als *Ohne Nutzer*, ab einer Minute.
- Ein Benutzerkonto, das PlayGuard nie zuvor gesehen hat, wird 30 Tage lang im Tab in Bernstein markiert (*Neuer Nutzer seit …*, ein frisches Konto ist ein bekannter Weg, von vorn anzufangen) und im Änderungsverlauf festgehalten; die Konten, die da sind, wenn PlayGuard sie zum ersten Mal auflistet, werden nicht markiert.

### Export

- **Auf die SD-Karte exportieren** (*Exportieren*) als CSV, JSON, XLSX (Excel) oder PDF, eine Spalte pro Tag, dann die letzten 7 Tage, die letzten 30 Tage und insgesamt.
- **Das Tagesjournal** (*Exportieren › Das Tagesjournal*): jeder Tag, den PlayGuard aufbewahrt hat, eine Zeile pro Tag, Spiel und Benutzerkonto, in denselben vier Formaten. PlayGuard ergänzt seinen eigenen Verlauf (auf der SD-Karte, eine Datei pro Jahr und System) um die sechs vollständigen Tage vor heute, jedes Mal, wenn es die Spieldaten liest. Außerdem liest es das gesamte Spielprotokoll der Konsole einmal vollständig, danach einmal pro Woche, und ergänzt die älteren Tage, die seinem Verlauf fehlen, auch für jedes Benutzerkonto: Ein Tag, an dem die App nicht geöffnet wurde, geht nicht verloren, solange die Konsole ihn noch hat (sie löscht ihre ältesten Einträge mit der Zeit). CSV und JSON sind das [Format `activity-daily`](../config.md#activity-daily-the-play-time-history-to-exchange) (auf Englisch), lesbar mit einer Tabellenkalkulation oder einem anderen Werkzeug.
- **Importieren** (*Importieren*, links von *Exportieren*): liest eine Datei Tag für Tag, ein JSON oder CSV im [Format `activity-daily`](../config.md#activity-daily-the-play-time-history-to-exchange), aus `sd:/config/playguard/import/` (eine Tabelle von einer anderen Konsole, ein früherer Export, ein Skript) oder den eigenen Verlauf des anderen Systems (*Vom anderen System*, auf einer Konsole mit sysMMC und emuMMC). Eine Vorschau sagt, wie viele Zeilen gelesen wurden, welchen Zeitraum und welche Spiele sie abdecken, wie viele neu sind, wie viele Tage schon Daten haben und welche Zeilen warum übersprungen werden; nichts wird geschrieben, bis Sie bestätigen. Die eigenen Messungen der Konsole gehen immer vor einer Datei; zwischen zwei Importen bleibt der erste. Ein Import ist ein Paket: *Bisherige Importe* listet sie auf, und jedes lässt sich in einem Schritt entfernen. Importierte Tage fließen in die Verlaufsdatei und ihren Export ein; sie ändern nie ein Limit.
- **Dieses Jahr** und **Gesamter Verlauf** (in der Liste der Zeiträume, mit *Letzte 30 Tage*): dieselben Karten, Zusammenfassung und *Alle Spiele* über den datierten Verlauf, den PlayGuard auf der SD-Karte aufbewahrt (die vollständigen Tage der Konsole, bei jedem Öffnen der App gelesen, und was Sie importiert haben), das heutige Spielen dazugerechnet. Er reicht so weit zurück wie das Spielprotokoll der Konsole, als PlayGuard es zum ersten Mal las. Der eigene Bildschirm eines Spiels listet seine letzten zwölf Monate. *Gesamt* bleibt die eigene Gesamtsumme der Konsole plus dem, was Importe hinzugefügt haben, wobei der importierte Teil getrennt genannt wird (*davon 3 h importiert*): Ein Import, der Tage abdeckt, die die Konsole schon in ihrer Summe mitgezählt hat, zählt doppelt, also importieren Sie nur, was die Konsole nie gesehen hat. Ein Import ohne Benutzerkonto erscheint nur unter *Alle Nutzer*. Keiner der beiden Zeiträume wird exportiert oder an Home Assistant gesendet.
- Öffnet sofort mit den zuletzt gelesenen Zahlen (zwischen den Starts auf der SD-Karte aufbewahrt), im Hintergrund aktualisiert, wenn sie älter als eine Minute sind; Ⓧ liest sie sofort neu, mit einer Ladeanzeige.
- Zeiten sind ungefähr, wenn die Konsolenuhr geändert wurde.

### Die Aktivität verknüpfter Konsolen

Mit [verknüpften Konsolen](#verknüpfte-konsolen) erscheint neben den Konten eine Auswahl **Diese Konsole**: *Diese Konsole*, *Alle verknüpften Konsolen*, eine Konsole oder eine Person (die unter *Wer spielt* zugeordneten Konten). Eine einzelne Konsole zeigt nichts davon.

- Die Werte, die Wochenbalken, *Nach Konsole*, *Wer gespielt hat* und die Spiele gelten für die ganze Gruppe im gewählten Zeitraum. Jeder Wert nennt den Anteil jeder Konsole; ein auf zwei Konsolen gespieltes Spiel steht in einer Zeile.
- Nichts wird doppelt gezählt: Der Tag einer Konsole stammt nur von ihr, und aus einer Datei importierte Zeit zählt nicht zur Gruppe.
- Eine abwesende Konsole wird in Bernstein mit dem Datum ihrer letzten Nachricht genannt: Was sie bis dahin gespielt hat, zählt. Tage, die eine Konsole nie gesendet hat, gelten als fehlend, nicht als ungespielt.
- Ⓐ auf einer Konsole zeigt nur sie, noch einmal wieder alle. Ⓐ auf einem Spiel, das auf mehreren Konsolen gespielt wurde, zeigt die Zeit je Konsole.
- An einem über den Broker gelesenen Tag werden die Spiele nicht je Person aufgeschlüsselt: Die Summen sind vollständig, und der Bildschirm sagt es.

Wie viel Verlauf der anderen Konsolen behalten wird, wird unter [Verknüpfte Konsolen](#verknüpfte-konsolen) gewählt (*Spielzeit der anderen Konsolen*).

## Spielzeit — die Woche ist der Editor

*[Im Simulator ausprobieren ›](https://guard.boreale.dev/simulator/?tab=play_timer&utm_source=github&utm_medium=docs)*

### Die Woche bearbeiten

Ⓐ auf einem Tag bearbeitet ihn:

| Taste | Bei der Bearbeitung |
|---|---|
| ↑/↓ | Um 15 min ändern, gehalten in Stundenschritten |
| ←/→ | Zum nächsten Tag gehen |
| Ⓛ | Auf Montag–Freitag kopieren |
| Ⓡ | Aufs Wochenende kopieren |
| Ⓨ | Kein Limit |
| Ⓧ | Eine genaue Dauer (*Dauer eingeben…*: ↑/↓ in 15-min-Schritten, gehalten in Stundenschritten, Ⓛ/Ⓡ in 5-min-Schritten, OK ausgewählt) |
| Ⓐ oder Ⓑ | Die Bearbeitung beenden (Ⓐ sagt, welcher Tag: *Fertig mit Montag*; noch ist nichts gespeichert) |

- Per Touch wird ein angetippter Tag bearbeitet, dann ändert ein Tippen auf sein oberes oder unteres Ende ihn um 15 min.
- Die Änderungen werden gemeinsam gespeichert, mit **+** oder *Speichern*, wie im Editor pro Tag (die Bestätigung listet die geänderten Tage auf, vorher → nachher); *Verwerfen* setzt sie zurück. Sie bleiben erhalten, wenn Sie zu einem anderen Bildschirm wechseln, auch zum Editor pro Tag; wird PlayGuard mit offenen Änderungen beendet, fragt es, ob sie gespeichert werden sollen.
- In jedem Tagesbalken die Zeit, die an diesem Wochentag zuletzt gespielt wurde (heute eingeschlossen, alle Benutzer). Über dem Limit ist der Balken voll und sein oberer Teil in Korallenrot, so groß wie der Anteil der Zeit über dem Limit an der gespielten Zeit; eine Legende unter der Woche sagt das (*Limit überschritten*), und auch das Limit ist in Korallenrot. Die Tage nach heute zeigen das Spielen der letzten Woche, blasser (ausgewählt: *Freitag letzte Woche: 2 h 10 von 2 h gespielt*).
- Ein geänderter, noch nicht gespeicherter Tag hat sein Limit in Bernstein und seinen Balken bernsteinfarben umrandet; unter der Woche die Zahlen des ausgewählten Tages (*Donnerstag: 1 h 20 von 2 h gespielt*).
- Über der Woche, in Bernstein, ein erreichtes Limit und was die Konsole dann tut, oder dass die Konsole keine Spielzeit zählt.
- `0` Minuten bedeutet *an diesem Tag kein Spielen*; *Spielzeitlimit entfernen* schaltet den Timer aus.

### Die Regeln, je eine Zeile

Jede Zeile sagt, was eingestellt ist, und öffnet ihren eigenen kurzen Bildschirm; was gerade keine Wirkung hat, wird nicht gezeigt. Mit einer Seitenleiste (*Boréale*, *Nativ*) kommt die Woche zuerst, über den Zeilen; die anderen Aussehen haben sie in *Limits pro Tag*, und *Horizont* auch in seinen *Regeln*.

- **Limits pro Tag ›** die Woche, wie oben bearbeitet, mit ihren Schnellvorgaben: *Jeden Tag gleiches Limit*, *Montag bis Freitag…*, *Wochenende…* (eine kurze Liste oder eine genaue Dauer, *Dauer eingeben…*), und die **Profile**. Vor *Speichern* wird nichts geschrieben. Solange *Alle Spiele sperren* an ist, sagt die Zeile das und öffnet *Schutz*, wo es ausgeschaltet wird.
- **Wochenlimit ›** ein Budget für die ganze Woche ([unten](#wochenlimit)). Für das Wochenlimit und die Augenpausen sorgt der Boréale-Agent: Ist er nicht installiert, zeigt die Zeile *Agent installieren* und öffnet *Verbindungen › Komponenten*; ein zuvor gesetztes Limit oder zuvor gesetzte Pausen bleiben erhalten und zeigen in Bernstein *nicht angewendet*.
- **Gute-Nacht-Alarm ›** der Alarm, nach Wochentag, und ab wann wieder gespielt werden darf ([unten](#gute-nacht-alarm)).
- **Wenn die Zeit um ist**: die Software unterbrechen oder nur warnen; wird gezeigt, sobald ein Limit oder eine Schlafenszeit gesetzt ist. Was beides bewirkt, steht in der Hilfe. Wer *Software unterbrechen* wählt, während die Augenpausen an sind, erfährt, dass sie dann nicht mehr funktionieren.
- **Augenpausen ›** ([unten](#pausen-für-die-augen)): nicht gezeigt, solange der Timer die Software unterbricht, außer sie sind an (in Bernstein: Sie bewirken dann nichts).
- **Zusatzzeit ›** die angebotenen Zeiten und das Zurücksetzen auf das übliche Limit.
- **Netzwerkuhr ›** und ob sie genau geht, da die Limits auf sie bauen ([unten](#netzwerkuhr)).
- **Erweitert ›** die Debug-Aktionen und *Limit entfernen* (im Verlauf rückgängig zu machen).

Jede Bestätigung führt die Tage auf, die sich ändern, vorher → nachher. Während der Jugendschutz vorübergehend aufgehoben ist, wird die Spielzeit *möglicherweise* nicht gezählt: Das ist noch offen ([Doku, auf Englisch](../parental-controls.md#still-open)).

### Pausen für die Augen

*Spielzeit › Augenpausen* verlangt eine Pause nach einer längeren Spielzeit am Stück (*Erinnern nach*: Aus, 30, 45, 60 oder 90 min, oder eine andere Dauer von 5 min bis 4 h), für eine Pause, die ab einer Mindestlänge zählt (*Eine Pause dauert mindestens*: 5, 10 oder 15 min, oder eine andere von 1 min bis 1 h, immer kürzer als die Spielzeit am Stück). Ein typischer Tag: zwei Stunden in vier Blöcken zu 30 Minuten, mit 5 Minuten dazwischen. Im Entwicklermodus bieten die Listen zusätzlich kurze Werte an (2, 5 und 10 min für die Spielzeit am Stück, 1 und 2 min für die Pause), und *Andere…* nimmt eine Spielzeit ab 2 min an, um die Pausen ohne Warten auszuprobieren; die Konsole führt ihre Limits in ganzen Minuten, also nichts unter einer Minute.

- **So funktioniert es.** Die Konsole hat ein Limit pro Tag, und nichts kann über ein Spiel gezeichnet werden, daher ist die Erinnerung die eigene Meldung *Zeit ist um* der Konsole: Der Boréale-Agent setzt das Tageslimit auf das Ende des laufenden Blocks und danach zurück, sobald eine Pause gemacht wurde oder das Spiel darüber hinaus weiterging (eine weitere Erinnerung kommt eine Blocklänge später). Eine Pause ist, wenn sich die Spielzeit mindestens für die Länge der Pause nicht bewegt, aus welchem Grund auch immer: das HOME-Menü, der Standby-Modus oder die ausgeschaltete Konsole. Zeit im Standby zählt nicht als Spielen, also kostet eine Ruhepause im Standby nichts. Das echte Tageslimit gilt, wenn es zuerst kommt, wie gewohnt.
- **Braucht *Wenn die Zeit um ist › Nur warnen*,** sonst würde die Konsole das Spiel bei jeder Erinnerung beenden (der Bildschirm sagt das), und den Alarm „Zeit ist um“ eingeschaltet (*Spielzeit › Erweitert*), sonst zeigt die Konsole keine Meldung. Der Agent muss installiert sein (*Verbindungen › Komponenten*): PlayGuard läuft nicht, während auf der Konsole gespielt wird.
- **Die App „Nintendo Switch-Altersbeschränkungen“ sieht die Änderung des Limits** bei jedem Block: etwa ein Schreibvorgang pro Block, vier bei zwei Stunden in Blöcken zu 30 Minuten.
- **Wo es gespeichert wird:** in `rules.json` im Ordner des Systems (`breaks`, [Formate](../contributing/formats.md), auf Englisch), jedes Mal neu gelesen, sodass eine aus Home Assistant vorgenommene Änderung (*Pause interval*, *Pause length*) angezeigt wird. Beim ersten Mal wird die Datei aus der aktuellen Woche der Konsole als der vom Elternteil festgelegten Woche angelegt.

### Profile

- **Profile**, auf der SD-Karte gespeichert: eines anwenden (ein bereits geltendes Profil sagt das einfach), bearbeiten, umbenennen oder löschen; die aktuellen Limits speichern oder ein neues anlegen.
- Jeder Name, in jeder Schrift (*École*, *周末*, *Выходные* …) — ein Name ohne lateinische Buchstaben bekommt einen eigenen Dateinamen, und zwei Namen, die auf dieselbe Datei hinauslaufen würden, werden erkannt.
- **Geplantes Profil** (*Profile › Geplantes Profil*): *Mit Home Assistant*. PlayGuard läuft nur, während es geöffnet ist, und kann daher nicht von selbst am richtigen Tag das Profil wechseln: Home Assistant übernimmt das, nach einem Kalender oder den Schulferien, sobald *Verbindungen › Home Assistant* die Konsole damit verbindet (eine Automatisierung, die seine Auswahl *Profil* setzt; [die Home-Assistant-Anleitung](../home-assistant.md), auf Englisch). Ein mit einer früheren Version geplantes Profil wird weiterhin angeboten, wenn sein Zeitraum beginnt, und die Zeile ändert, entfernt oder beendet es weiterhin.

### Gute-Nacht-Alarm

- Die Alarmzeit (16:00 bis 23:45, oder *Aus*) und wann wieder gespielt werden darf (05:00 bis 09:00), jeden Tag gleich, mit dem Stick eingestellt: hoch und runter um eine Viertelstunde, L und R um eine Stunde.
- Oder, mit *Pro Tag* (Ⓨ auch im Dialog des Alarms), für Montag bis Freitag, das Wochenende oder einen einzelnen Tag, während die anderen Tage ihre Zeit behalten (jede Gruppe von Tagen mit ihrer Uhrzeit aufgeführt). Wenn sich die Tage unterscheiden, nennt die Zeile jede Gruppe von Tagen, und die Woche in *Spielzeit* zeigt den Alarm jedes Tages unter seinem Namen.
- Seine Stelle in den Einstellungen des Timers, aus den Einstellungen der Smart-Geräte-App erschlossen, ist auf einer Konsole (22.0.0) bestätigt; PlayGuard ändert ihn trotzdem nur, wenn die Konsole meldet, was PlayGuard dort liest, prüft die Antwort der Konsole nach der Änderung und setzt die vorherigen Einstellungen zurück, wenn sie abweicht.

### Einstellungen der Zusatzzeit und Erweitert

- **Zusatzzeit:** die angebotenen Mengen (+15/+30/+1 h, +10/+20/+30 min …) und das Zurücksetzen des üblichen Limits ohne Nachfrage nach *Heute nicht mehr spielen* (Zusatzzeit wird immer ohne Nachfrage zurückgenommen). Beides geschieht beim nächsten Öffnen von PlayGuard, ab dem nächsten Tag: Eine Konsole, auf der es nicht geöffnet wird, behält das Limit dieses Tages.
- **Erweitert ›**, ein eigener Bildschirm: *Limit entfernen*, zuletzt und abgesetzt, sobald ein Tag eines hat; der Schalter für die Debug-Aktionen und, solange er an ist, der Alarm „Zeit ist um“ an/aus sowie den Countdown anhalten / fortsetzen. Derselbe Schalter erlaubt einer Sicherung oder dem Verlauf, den Alarm wiederherzustellen. Mit *Wenn die Zeit um ist › Nur warnen* meldet allein dieser Alarm, dass die Zeit um ist: Er hat dann keinen Schalter und bleibt an. PlayGuard schaltet ihn ein, wenn Sie *Nur warnen* wählen, und von selbst, wenn es ihn ausgeschaltet findet (es sagt das, und der Verlauf hält es fest).

### Wochenlimit

*Wochenlimit ›*, ein eigener Bildschirm, legt zusätzlich zum Limit jedes Tages ein Budget an Spielzeit für die ganze Woche fest: zum Beispiel höchstens 1 h am Tag und 5 h in der Woche, wobei die Tage frei gewählt werden. Keines der beiden Limits wird überschritten.

- Das Budget ist *Aus*, 3 h, 5 h, 7 h, 10 h oder eine beliebige Dauer; es zu ändern fragt nach der Geheimzahl, wie jede Erhöhung eines Limits. Die Woche beginnt an dem Tag, den *Optionen › Sprache und Kalender › Die Woche beginnt am* angibt.
- Der Bildschirm zeigt, was diese Woche (alle Benutzerkonten) im Verhältnis zum Budget gespielt wurde, was noch übrig ist und die Tage, die das Budget senkt (*Donnerstag: 40 min statt 1 h*). Ist nichts mehr übrig, ist bis zum ersten Tag der Woche Schluss.
- Die Konsole kennt nur ein Limit pro Wochentag, daher wirkt das Budget, indem es das Limit eines Tages senkt: Das heutige Limit ist das kleinere aus dem eigenen Limit des Tages und dem, was von der Woche übrig ist, und die kommenden Tage werden im Voraus gesenkt, damit Mitternacht abgedeckt ist. Der Agent (das Hintergrundmodul) erledigt das, einmal am Tag und bei jeder Änderung des Budgets; ohne ihn hält nichts die Woche im Budget: Der Bildschirm sagt das und bietet an, ihn zu installieren, das Budget für später zu behalten oder es auszuschalten, nicht aber, ein anderes zu wählen.
- Solange ein Budget gilt, ist die Woche in *Spielzeit* die von Ihnen festgelegte, nicht die durch das Budget gesenkte; sie zu speichern speichert auch die Woche, die das Budget dafür führt (die Limits liegen nie über dem Budget). *Aus* stellt Ihre Woche sofort wieder her. Eine auf anderem Weg gesetzte Woche (*Jeden Tag gleiches Limit*, das heutige Limit, ein Profil, eine Sicherung, ein Rückgängigmachen aus dem Verlauf, *Limit entfernen*) wird ebenfalls zu der Woche, die Sie eingestellt haben, und die Rückfrage sagt, was das Wochenlimit davon übrig lässt. Die App „Nintendo Switch-Altersbeschränkungen“ sieht die Änderung des Tageslimits.
- Die Einstellungen liegen in `nand/<system>/rules.json` (`week_budget_min`, `week_first_day`), vom Agenten gelesen; der Verlauf führt die Schreibvorgänge als *Wochenlimit* auf.
- Home Assistant setzt es mit der Zahl *Weekly limit* (Minuten, 0 = keines) und sieht *Played this week* und *Left this week*. Der Befehl ändert nur das Budget, egal ob PlayGuard offen ist oder der Agent ihn annimmt; die Limits folgen beim nächsten Lesen des Agenten (innerhalb einer Minute). Ein Tageslimit, eine Woche oder ein Profil, das Home Assistant sendet, wird wie an der Konsole zu der Woche, die Sie eingestellt haben, und das Wochenlimit hält die Tage weiterhin darunter.

### Netzwerkuhr

*Netzwerkuhr ›*, ein eigener Bildschirm — die Uhr, auf die sich der Timer verlässt. Eine Konsole, die nie Nintendos Server erreicht, hält diese Uhr ungenau, was den Timer verfälscht.

- **Konsolen- und Netzwerkuhr**, Zeitzone, Genauigkeit. Wenn die DNS-Umleitung von Atmosphère (`atmosphere/hosts`) Nintendos Zeitserver (`aauth-lp1.ndas.srv.nintendo.net`) umleitet, kann die Konsole ihre Netzwerkuhr nicht mehr selbst stellen: Dieser Bildschirm, der Eintrag in der Glocke und die Karte in *Heute* sagen das und verweisen auf die Messung unten.
- **Wählen Sie einen öffentlichen NTP-Server** (≈ 50 eingebaut, nach Region, oder einen eigenen).
- **Messen** gegen 3 Server (Median; eine bernsteinfarbene Warnung, wenn sie sich nicht einig sind): Ein Dialog zeigt das Ergebnis — wie weit die Netzwerkuhr vor- oder nachgeht, groß, die Zeit der Server neben der der Netzwerkuhr, die Antwort jedes Servers — und stellt die Netzwerkuhr von dort aus. Eine Messung bleibt 2 Minuten lang nutzbar, mit einem Countdown unter *Netzwerkuhr stellen* (nicht angeboten, solange die Konsole nicht der Internetzeit folgt, da sie es ablehnen würde). Die Bestätigung sagt es: Das Ändern der Uhr lässt die heutige Spielzeit neu beginnen, also steht das ganze Limit wieder zur Verfügung.
- **Eine Prüfung der Netzwerkuhr beim Start**, standardmäßig ein (*Netzwerkuhr › Netzwerkuhr beim Start prüfen*): eine Aufgabe in der Glocke und eine Meldung, wenn sie eine Minute oder mehr abweicht, ab 5 s nur eine Information in der Glocke; sie stellt die Uhr nie. *Netzwerkuhr* zeigt dieselbe Messung beim Öffnen, ohne neu messen zu müssen. Unter der Netzwerkuhr steht, wie weit sie von dem genannten Zeitserver abweicht, in Bernstein ab 5 s, und rechts die Uhrzeit dieses Servers, die daneben mitläuft (ein Strich, bis gemessen ist). Die Konsolenuhr folgt der Netzwerkuhr, solange *Uhr mithilfe des Internets synchronisieren* an ist: Dann sind beide eine Karte, *Konsole*. Ist es aus oder unterscheiden sie sich, hat jede ihre eigene. *nicht synchronisiert* ist etwas anderes: die Angabe der Konsole selbst, dass ihre Netzwerkuhr weder vom Nintendo-Server noch von PlayGuard gestellt wurde, wie genau sie auch geht. *Spielzeit › Netzwerkuhr* sagt ebenfalls, ob sie genau ist.

#### Kein Server antwortet

Auf einer Konsole ohne Internet wird *Konsolenuhr verwenden* im Dialog des Ergebnisses angeboten, *Netzwerkuhr auf die Konsolenuhr stellen* unter der Messung (und auf der Karte der Netzwerkuhr in *Heute*, nachdem ihre Messung fehlschlägt), hinter derselben Bestätigung.

- PlayGuard hat nichts anderes, womit es die Konsolenuhr vergleichen könnte: Die Bestätigung zeigt ihre Uhrzeit und bittet Sie, sie zuerst mit einem Handy oder einer Uhr zu vergleichen, und eine Konsolenuhr vor 2026 (nie gestellt) wird abgelehnt.
- Mit *Uhr mithilfe des Internets synchronisieren* aus bleibt die Konsolenuhr, wo sie ist, und das spätere Einschalten der Einstellung lässt sie nicht mehr springen; ist es an, folgt die Konsolenuhr bereits der Netzwerkuhr, also sagt die Bestätigung, es auszuschalten und die Uhrzeit von Hand zu stellen, falls sie falsch ist.
- Es schreibt nur die Uhr, nicht den Jugendschutz, braucht also kein Aufheben (die Geheimzahl von *PlayGuard mit der Geheimzahl schützen* gilt trotzdem); wie jede Änderung der Uhr lässt es die heutige Spielzeit neu beginnen.
- Noch nicht auf einer Konsole ausprobiert.

## Schutz — Altersbeschränkungen, die Geheimzahl, Aufheben, Homebrews

*[Im Simulator ausprobieren ›](https://guard.boreale.dev/simulator/?tab=protection&utm_source=github&utm_medium=docs)*

Eine Zeile für jede Sache, ihr Zustand am Ende; jede öffnet ihren eigenen kurzen Bildschirm, und was gerade keine Wirkung hat, wird nicht gezeigt.

- **Altersbeschränkungen ›** die geltende Kategorie ([unten](#altersbeschränkungen)).
- **Geheimzahl ›** festgelegt oder nicht; in Bernstein, wenn sie Sie braucht (keine, eine leicht zu erratende, PlayGuard öffnet ohne sie).
  - **Auf dem Bildschirm der Geheimzahl:** sie festlegen oder ändern (Systembildschirm), sie anzeigen, PlayGuard mit ihr schützen, sie erneut abfragen, den Jugendschutz pausieren, solange Sie in PlayGuard sind. Ohne Geheimzahl nur der Weg, eine festzulegen.
  - **Geheimzahl anzeigen**: nach einer Warnung und der Geheimzahl selbst, die jedes Mal abgefragt wird; im Verlauf festgehalten, danach wird eine neue Geheimzahl angeboten.
- **Alle Spiele sperren**, ein Schalter ([unten](#alle-spiele-sperren)).
- **Geschützte Homebrews ›** die Homebrews im HOME-Menü, welche von ihnen die Geheimzahl verlangen, und die Sperre des Homebrew-Menüs selbst ([unten](#forwarder)). Die Zeile zeigt *Menü gesperrt* oder *Menü offen*; ohne Geheimzahl nichts.
- **Altersbeschränkungen-App ›** nur, solange sie verknüpft ist; in Bernstein, wenn ihre nächste Synchronisierung die Limits überschreiben würde.
- **Vorübergehend aufheben:** hebt alle Einschränkungen auf, bis Sie sie wieder aktivieren oder die Konsole neu startet. Nicht gezeigt ohne Geheimzahl und nicht, solange aufgehoben ist.
- **Erweitert ›** *Nach einer Änderung automatisch wieder aktivieren* (ob PlayGuard den Jugendschutz direkt nach einer Änderung, die das Aufheben brauchte, von selbst wieder aktiviert, standardmäßig an; ist es aus, zeigt die Zeile in Bernstein *Bleibt nach einer Änderung aufgehoben*) und, zuletzt und abgesetzt, [*Alle Altersbeschränkungen löschen*](#alle-altersbeschränkungen-löschen).

### Altersbeschränkungen

*Schutz › Altersbeschränkungen*, ein eigener Bildschirm: was die Spiele sein und tun dürfen, unabhängig von der Zeit.

- **Die Einschränkungskategorie:** Kleinkinder, Kinder, Jugendliche und Nutzerdefiniert nebeneinander als Kacheln, jede mit dem, was sie einschränkt (ein korallenrotes Vorhängeschloss für eingeschränkt, sonst ein grünes Häkchen, und die installierten Spiele, die sie sperrt; Ⓐ legt sie fest; ist *Nutzerdefiniert* aktiv, öffnet Ⓐ seine Einstellungen); *Keine* darunter. Die geltende Kategorie zeigt *✓ Aktiv*; der Ring in Petrol steht nur dort, wo der Fokus ist. Was eine Kategorie einschränkt (Altersgrenze, Posten, Kommunikation), wird noch einmal gesagt, bevor sie festgelegt wird; *Keine* fragt in Korallenrot nach, da sie jede Einschränkung aufhebt.
- **Nutzerdefinierte Einstellungen ›** Altersfreigabe, Posten in sozialen Medien, Kommunikation mit anderen, auf einem eigenen kurzen Bildschirm; die Zeile ist da, solange *Nutzerdefiniert* die geltende Kategorie ist (die einer Vorgabe stehen in ihrer Kachel und ändern sich nur mit der Kategorie). *Nutzerdefiniert* kommt mit den Einstellungen zurück, die es hatte: Sie werden vor dem Festlegen aufgeführt, dann öffnet sich ihr Bildschirm.
- **Alterseinstufungssystem** (PEGI, ESRB, USK, CERO …): Die Liste sagt, für welche Länder jedes einstuft (PEGI: der größte Teil Europas, ESRB: die USA, Kanada und Lateinamerika, USK: Deutschland, PEGI BBFC: das Vereinigte Königreich…).
- **Blockierte installierte Spiele:** wie viele der installierten Spiele die geltende Kategorie wegen ihrer Altersfreigabe blockiert (*3 von 15*), Ⓐ listet sie mit ihrer Freigabe auf (*PEGI 16*); die Kachel jeder Kategorie sagt es auch (*Blockierte Spiele · 3*).
  - Die Freigaben sind die jedes Spiels selbst (seine Steuerdaten, gelesen von der Prüfung der installierten Spiele beim Start oder über *Konsole › Installierte Spiele*), nach dem System, das die Konsole verwendet.
  - Ein Spiel, das dieses System nicht einstuft, wird nicht gezählt, ebenso wenig die in der Smart-Geräte-App festgelegten Ausnahmen.
  - Der Bildschirm eines Spiels in Aktivität zeigt seine Freigabe, und *auf der aktuellen Stufe blockiert*, wenn es das ist.
- **VR-Modus.** Die Spiele, die kommunizieren dürfen, stehen im Diagnosebericht, roh, bis ihre Liste verstanden ist.

### Alle Spiele sperren

*Schutz › Alle Spiele sperren*: ein Schalter, der das Limit jedes Tages auf 0 setzt, sodass zum Starten eines Spiels eine Geheimzahl nötig ist — eine leichte Sperre ohne Altersfreigaben oder Kommunikationsgrenzen.

- Es sperrt das Starten von Spielen, nicht das HOME-Menü, und braucht eine Geheimzahl: Ohne sie oder vor Firmware 21.0.0 wird es nicht gezeigt.
- Die vorherigen Limits kommen zurück, wenn sie ausgeschaltet wird.
- Solange sie an ist, werden *Zusatzzeit* und *heute nicht mehr spielen* abgelehnt, und auf anderem Weg gesetzte Limits (ein Profil, eine Sicherung, der Verlauf…) ersetzen sie.

### PlayGuard mit der Geheimzahl schützen

Die Geheimzahl in PlayGuard selbst:

| Einstellung | Wirkung |
|---|---|
| *Nie* | Keine Geheimzahl in PlayGuard (die Glocke meldet das, solange die Konsole eine hat) |
| *Vor einer Änderung* (Standard) | Jeder kann schauen, nur der Elternteil ändert etwas |
| *Beim Öffnen von PlayGuard* | Ein Sperrbildschirm beim Start |

- Einmal eingegeben, gilt die Geheimzahl, bis PlayGuard geschlossen wird; *Geheimzahl nach 5 Minuten erneut abfragen* (standardmäßig ein) fragt danach erneut und bringt den Sperrbildschirm von *Beim Öffnen von PlayGuard* zurück, wenn PlayGuard nach 5 min oder mehr außerhalb des Fokus zurückkehrt.
- Wird in der Dienstschicht geprüft, sodass keine Änderung sie umgeht; das Wiederaktivieren fragt nie danach. *Geheimzahl anzeigen* fragt jedes Mal danach, in jedem Modus und sogar direkt nach der Eingabe, und eine fehlende oder beschädigte `config.json` zählt als *Vor einer Änderung*.
- Die Konsole zeigt über ihrem Geheimzahl-Bildschirm das letzte Bild der App, unscharf: PlayGuard zeichnet dafür ein schlichtes in den Farben seines Designs, mit dem Grund der Abfrage (*Zum Öffnen von PlayGuard*, *Zum Ändern einer Einstellung*, *Zum Anzeigen der Geheimzahl*), sodass der geschützte Bildschirm dahinter nicht zu sehen ist.
#### Die Geheimzahl pausiert den Jugendschutz, solange Sie in PlayGuard sind

- Nur wenn *Schutz › Geheimzahl › Jugendschutz pausieren, solange ich in PlayGuard bin* eingeschaltet ist (standardmäßig ein; ist es aus, lässt die Eingabe der Geheimzahl den Jugendschutz, wie er ist, und die Zeit in PlayGuard zählt als Spielzeit). Das Einschalten fragt nach der Geheimzahl.
- Sobald die Geheimzahl eingegeben ist (der Sperrbildschirm von *Beim Öffnen von PlayGuard*, die erste Änderung mit *Vor einer Änderung*, der Weg zurück vom Kinderbildschirm…), hebt PlayGuard den Jugendschutz vorübergehend auf, sodass die Zeit darin nicht von der Spielzeit des Kindes abgeht; *Über ein Spiel geöffnet* verschwindet aus Heute.
- Die Kapsel in der Kopfzeile sagt *Jugendschutz pausiert*, in Petrol; ein Tippen erklärt, was das ist, mit *Jetzt wieder aktivieren* (dann nicht wieder pausiert, bis die Geheimzahl erneut eingegeben wird). Heute zeigt den Tag so, wie er für das Kind ist, und die Kachel in Sicherheit sagt *Jugendschutz pausiert*, ohne Warnung.
- Er wird von selbst wieder aktiv, sobald PlayGuard verlassen (HOME-Menü, Standby) oder geschlossen wird, auch über das HOME-Menü (das Beenden wartet darauf), und solange der Kinderbildschirm oder der Sperrbildschirm angezeigt wird. Zurück in PlayGuard, während die Geheimzahl noch gilt, pausiert er wieder.
- Nicht aus dem Album (dort zählt die Zeit nicht, und dahinter kann ein Spiel offen bleiben), nicht im schreibgeschützten Modus, und nie über einem mit *Vorübergehend aufheben* gemachten Aufheben, das bleibt, wie es ist.
- Wie jedes Aufheben festgehalten: Sollte PlayGuard anhalten, ohne ihn wieder zu aktivieren, aktiviert ihn sein nächster Start wieder, und ein Neustart der Konsole tut es von selbst. Es beruht darauf, dass die Zeit während des Aufhebens nicht zählt, abgeleitet, aber noch nicht gemessen ([unten](#was-als-spielzeit-zählt)).
- **Das Homebrew-Menü sperren** Sie in *Schutz › Geschützte Homebrews › Homebrew-Menü*, nach den Prüfungen (siehe [Forwarder](#forwarder)); angeboten, sobald eine Geheimzahl festgelegt ist, da die Sperre sie verlangt.
- **Beenden**, während der Jugendschutz noch aufgehoben ist, fragt, ob er wieder aktiviert werden soll (*Wieder aktivieren und beenden* schließt auch das Spiel, über dem PlayGuard geöffnet wurde, zurück zum HOME-Menü statt zu hbmenu); wird PlayGuard stattdessen über das HOME-Menü geschlossen, aktiviert es ihn beim nächsten Start wieder, und ein Neustart der Konsole aktiviert ihn von selbst. Die eigene Pause von PlayGuard fragt nichts: Sie endet, wenn PlayGuard geschlossen wird.

### Smart-Geräte-App

- Auf ihrem eigenen Bildschirm (*Schutz › Altersbeschränkungen-App*): ob die App „Nintendo Switch-Altersbeschränkungen“ verknüpft ist, ihre letzte Synchronisierung, und **trennen** (sonst überschreibt ihre nächste Synchronisierung die hier gesetzten Limits: Solange sie verknüpft ist, sagt das jede Änderung, die PlayGuard bestätigen lässt).
- Wenn die DNS-Umleitung von Atmosphère (`atmosphere/hosts`) Nintendos Jugendschutz-Server umleitet, kann sich die App nicht synchronisieren: PlayGuard zeigt dann hier *Sync blockiert (DNS)* und erwähnt die App nirgends sonst (kein Hinweis in den Dialogen, kein Eintrag in der Glocke, kein Schritt in den ersten Schritten, keine Kapsel in *Heute*, keine Hilfe beim Entschlüsseln, und das Trennen fragt nach, ohne zu sagen, was die App überschreiben würde).
- Solange sie verknüpft ist und synchronisieren kann, öffnet *Vor dem Trennen: zwei Einstellungen entschlüsseln* den Vergleich des Blocks (siehe [CONTRIBUTING.md](../../CONTRIBUTING.md#no-code-needed), auf Englisch).

### Alle Altersbeschränkungen löschen

*Schutz › Erweitert*. Zwei Bestätigungen, unumkehrbar; vorher wird eine Sicherung der Einstellungen gespeichert.

### Forwarder

*Schutz › Geschützte Homebrews*: ein Homebrew im HOME-Menü, mit seinem Symbol und seinem Namen, von dort wie ein Spiel gestartet (ein NRO-Forwarder, wie sphaira sie erstellt), und was die Geheimzahl verlangt.

- **Die Liste nach Gruppen:** der von PlayGuard, die anderen, die es erstellt hat (geschützt oder nicht, in einer Karte), die einer anderen App, die nicht mehr im HOME-Menü. Ein Wort am Ende jeder Zeile: *Geheimzahl*, *Geheimzahl, mit eigenen Regeln* (Zeiten oder das Tageslimit), *Ohne Geheimzahl* oder, in Bernstein, was anzusehen ist (pausiert, `.nro` verschwunden, neu zu erstellen). Ein geschützter hat ein Vorhängeschloss auf seinem Symbol (ein Häkchen für ein Menü, das nachweislich über sein Tor funktioniert), ein hier ohne Geheimzahl erstellter ein offenes Vorhängeschloss in Bernstein.
- **Darunter zwei Zeilen, je ein Bildschirm:** *Homebrew-Menü ›* (gesperrt oder offen, in Bernstein, wenn es gesperrt ist und etwas nicht stimmt) und *Regeln ›*, sobald ein Homebrew nach der Geheimzahl fragt. Ohne Geheimzahl auf der Konsole kommt zuerst *Geheimzahl festlegen*.
- **Der Bildschirm des Homebrew-Menüs** beginnt mit einer Karte: gesperrt oder offen, seine Rückwege (der Forwarder von PlayGuard, die geschützten Menüs, die noch nie über das HOME-Menü gestarteten), was es noch ohne Geheimzahl öffnet und ob das Wiederherstellungs-Sysmodul installiert ist. Ⓐ darauf listet auf, was zu tun ist, jedes einen Druck entfernt (der nächste Schritt zur Sperre, einen Forwarder schützen oder löschen, der es ohne Geheimzahl öffnet, *Alle neu installieren*). Darunter: *Homebrew-Menü sperren*, *Alle Forwarder mit der Geheimzahl schützen*, solange ein hier erstellter ohne sie startet, *Homebrew-Menü prüfen* und *Notfallblatt*.
- **Ⓨ** öffnet diesen Teil der Anleitung (ein QR-Code). Nach dem Löschen oder Vergessen eines Forwarders oder dem Ändern seiner Zeiten ohne Geheimzahl, von *Nach der Geheimzahl fragen* oder *Geschlossen, sobald die heutige Spielzeit aufgebraucht ist* stellt **ZR** ihn einige Sekunden lang wieder her (mit derselben Programm-ID neu installiert, oder die Einstellung wie vorher).
- **PlayGuard** mit einem Druck, solange es nicht im HOME-Menü ist: sein eigenes Symbol und sein Name, der Forwarder startet die `.nro`, von der aus PlayGuard geöffnet wurde.
- **Andere Homebrew-App**: jede `.nro` aus dem Ordner `/switch` der SD-Karte (und einen Ordner tiefer), von A bis Z mit Herausgeber, Version und Ordner aufgelistet, die schon im HOME-Menü vorhandenen markiert, zuerst wird nach ihrem Namen gefragt (dem der `.nro`, zum Behalten oder Ändern), dann bestätigt mit dem, was das HOME-Menü zeigen wird: ihr Symbol, ihr Name und ihr Herausgeber. Ihr Symbol ist das der `.nro`, umgewandelt in das JPEG mit 256 × 256, das das HOME-Menü anzeigt, wenn es eine andere Größe hat oder ein PNG ist (ein Controller an seiner Stelle, wenn die `.nro` keines hat), wie es sphaira tut. Ein Pfad mit einem Leerzeichen wird dem Homebrew in Anführungszeichen übergeben. Eine **32-Bit**-`.nro` (eine, die mit einem A32-Sprung beginnt, selten: Der Loader des Forwarders startet nur 64-Bit-Programme) wird sofort abgelehnt, mit Begründung, bevor PlayGuard irgendetwas fragt: Ihr Forwarder läge im HOME-Menü und würde nie starten. Dazu gehören die drei 32-Bit-Aufbauten der Xenosphere-Homebrews (ein `XEN0`-Eintrag im MOD0 der `.nro`: Vita32, Ctr32, Big32), die einen 32-Bit-Loader brauchen, den der Forwarder von PlayGuard nicht hat. Der vierte, **Low39** (ein 64-Bit-Programm in einem 39-Bit-Adressraum), wird angenommen, und sein Forwarder wird dafür gemacht: ein 39-Bit-Adressraum und vier Kerne. Ein Homebrew, das auf drei Kerne ausgelegt ist, startet direkt aus einem Forwarder mit vier Kernen und umgekehrt: Der Loader startet die `.nro` in seinem eigenen Prozess und startet nichts neu.
- **Die Forwarder im HOME-Menü**, jeder mit seinem Symbol: die, die PlayGuard erstellt hat (Ⓐ: Details, umbenennen, den Herausgeber ändern, die Version ändern, wieder Name, Herausgeber und Version der `.nro` übernehmen, neu installieren, löschen), und die einer anderen App (Details, löschen). Ⓐ öffnet ein Blatt in Abschnitten (*Dieser Forwarder*, *Beim Start*, *Schutz*, *Installieren und löschen*) unter seinem Symbol und seinem Zustand, jede Zeile mit ihrem Symbol und dem, was jetzt eingestellt ist (seine Zeiten; ein Schalter für *Nach der Geheimzahl fragen*, *Geschlossen, sobald die heutige Spielzeit aufgebraucht ist* und jede Startoption), *Löschen* in Rot; B oder eine Berührung außerhalb schließt es. *Details* listet seine Regeln auf dieselbe Weise auf, dann seinen Herausgeber, seine Version, seine `.nro` und seine Programm-ID; Ⓐ auf einer Regel (oder dem Herausgeber) ändert sie, wie im Blatt. Einer, dessen `.nro` verschwunden ist, sagt das; einer, der in den Systemeinstellungen gelöscht wurde, bleibt aufgeführt, bis er neu installiert oder vergessen wird. Neu installieren behält seine Programm-ID, sodass der Eintrag im HOME-Menü ersetzt und nicht verdoppelt wird; ein Forwarder, den ein anderes Werkzeug für dieselbe `.nro` erstellt hat, wird ebenfalls ersetzt. *Version ändern* legt die Version fest, die das HOME-Menü dafür anzeigt (druckbare Zeichen, höchstens 15; geleert wieder die der `.nro`), und *Name, Herausgeber und Version der .nro übernehmen* gibt nach einem Umbenennen wieder, was die `.nro` über sich sagt; beide behalten die Programm-ID, das Symbol, den Schutz und seine Regeln, und jedes wird im Protokoll festgehalten.
- **Als NSP-Datei speichern** (Ⓐ › *Als NSP-Datei speichern*, für einen von PlayGuard erstellten): der Forwarder, wie er jetzt ist (Symbol, Name, Herausgeber, Schutz und Regeln), als `.nsp` in `config/playguard/nsp/` geschrieben, benannt nach ihm und seiner Programm-ID, um ihn aufzubewahren oder in einem anderen Werkzeug zu öffnen. Nichts wird installiert oder gemerkt; eine anderswo installierte NSP startet nur mit denselben Signatur-Patches. Ganz geschrieben, dann umbenannt, sodass eine durch Stromausfall abgeschnittene Datei nie unter ihrem Namen zurückbleibt.
- **Mit der Geheimzahl geschützt** (Ⓐ › *Mit der Geheimzahl schützen*, für einen von PlayGuard erstellten außer seinem eigenen): Über das HOME-Menü gestartet, öffnet der Forwarder zuerst ein kleines Tor (`config/playguard/gate.nro`, ein paar hundert Kilobyte, die PlayGuard aus seinen eigenen Dateien schreibt), das sofort den Geheimzahl-Bildschirm der Konsole zeigt, dann das Homebrew, sobald die Geheimzahl stimmt; B dort führt zurück ins HOME-Menü. Um den Geheimzahl-Bildschirm herum das eigene des Tors: Symbol und Name des Homebrews, *Protected by PlayGuard* und wie es ausging (Start, in seinen freien Zeiten, Geheimzahl nicht eingegeben), aufgebaut wie der Ladebildschirm von PlayGuard, in seiner Sprache und seinem Design (*Optionen*) (`make gate-preview` zeichnet es auf einem Computer). Er behält seine Programm-ID und sein Symbol, und der Änderungsverlauf hält es fest. Seine Zeile sagt *Geheimzahl* oder *Geheimzahl, mit eigenen Regeln*, sobald er welche hat; *Details* (Ⓐ) listet sie auf. Er braucht eine Geheimzahl auf der Konsole. *Nicht mehr nach der Geheimzahl fragen* fragt zuerst nach ihr, egal was *PlayGuard mit der Geheimzahl schützen* vorsieht, und ebenso das Löschen und das erneute Erstellen ohne Geheimzahl (*Forwarder hinzufügen* für dieselbe `.nro`). Er schützt nur das Symbol im HOME-Menü: Die `.nro` startet weiterhin über das Homebrew-Menü, außer es ist gesperrt (unten). Ein Forwarder, den ein früheres PlayGuard geschützt hat, startet PlayGuard selbst als sein Tor, was weiterhin funktioniert; *Alle neu installieren* stellt ihn auf das kleine Tor um.
  - **Zeiten ohne Geheimzahl** (Ⓐ auf einem geschützten): jeden Tag, Montag bis Freitag oder am Wochenende, von einer Uhrzeit bis zu einer anderen (auch über Mitternacht), oder *Montag bis Freitag, und das Wochenende getrennt* (ein Zeitraum für jedes); *Details* sagt, wann. Sie festzulegen fragt nach der Geheimzahl. Sie folgen der Uhr der Konsole, die die Systemeinstellungen ändern können: Sobald sie mehr als 5 Minuten von der Netzwerkuhr abweicht, fragt das Tor in ihnen trotzdem nach der Geheimzahl (*Keine freien Zeiten: Die Uhr der Konsole weicht von der Netzwerkuhr ab*), und ebenso, wenn die Netzwerkuhr nicht gelesen werden kann, um sie zu prüfen (*Keine freien Zeiten: Netzwerkuhr nicht lesbar*); *Spielzeit › Netzwerkuhr* stellt beide richtig, auch auf einer Konsole ohne Internet.
  - **Zeiten, in denen es nie öffnet** (Ⓐ auf einem geschützten), genauso festgelegt: Dann sagt das Tor *Nicht zu dieser Zeit* und die Zeiten und führt zurück ins HOME-Menü, selbst mit eingegebener Geheimzahl (Schlafenszeit für Homebrew). Sie gehen den Zeiten ohne Geheimzahl vor. Weicht die Uhr der Konsole mehr als 5 Minuten von der Netzwerkuhr ab, bleibt er geschlossen, sobald eine der beiden Uhren in ihnen liegt, und eine Pause nach Ablehnungen zählt nach der Netzwerkuhr und nach der stetigen Uhr der Konsole (die keine Einstellung verstellt), sodass das Verstellen der Zeit sie nicht umgeht.
  - **Geschlossen, sobald die heutige Spielzeit aufgebraucht ist** (Ⓐ auf einem geschützten): Wenn der Timer der Konsole heute keine Zeit mehr übrig hat, sagt das Tor *Die Spielzeit von heute ist aufgebraucht* und führt zurück ins HOME-Menü, mit oder ohne Geheimzahl. Aus, solange nicht festgelegt.
  - **Die Regeln stehen im Forwarder, nicht auf der SD-Karte:** Die Zeiten, das Tageslimit und die Pause nach Ablehnungen kommen in die eigenen Daten des Forwarders (im Speicher der Konsole), sodass ein Computer keine freien Zeiten hinzufügen kann, indem er eine Datei bearbeitet; eine davon zu ändern erstellt den Forwarder neu, in wenigen Sekunden. Der Forwarder behält auch den SHA-256 des Tors (`config/playguard/gate-<hash>.nro`): Ein auf der SD-Karte verändertes Tor wird nicht gestartet (Fehler 2347-0100, [Fehlerbehebung](troubleshooting.md#ein-geschützter-forwarder-zeigt-fehler-2347-0100)). Einer, den ein früheres PlayGuard geschützt hat, liest seine Regeln von der Karte: Seine Zeiten ohne Geheimzahl gelten dann nicht, und die Glocke bietet *Neu erstellen* an.
  - **Eine Pause nach abgelehnten Geheimzahlen** (*Regeln › Pause nach abgelehnten Geheimzahlen*): fünf Ablehnungen hintereinander (B auf dem Geheimzahl-Bildschirm), und der Forwarder fragt 15 Minuten lang nicht mehr, wobei das Tor sagt, bis wann; 3, 5 oder 10 Versuche und 15 Minuten oder eine Stunde, oder nie. Die Glocke sagt, welcher Forwarder pausiert, seine Zeile ebenfalls (bis wann); *Pause aufheben* (Ⓐ darauf, nach der Geheimzahl gefragt) lässt ihn sofort wieder fragen. Jede Pause und jede aufgehobene steht im Änderungsverlauf.
  - **Jeder Versuch steht im Änderungsverlauf**: mit der Geheimzahl geöffnet, in seinen Zeiten geöffnet oder abgelehnt (B auf dem Geheimzahl-Bildschirm), zu der Uhrzeit, zu der es geschah; die Versuche einer Art an einem Tag für einen Forwarder ergeben einen Eintrag, mit ihren Uhrzeiten. Das Tor notiert sie auf der SD-Karte; PlayGuard liest sie bei seinem nächsten Start. *Sicherungen › Anzeigen › Homebrew und Forwarder* listet nur diese, die Forwarder und die Sperre auf.
  - **Versuche dieser Woche** (in *Sicherungen › Änderungsverlauf* und unter *Regeln*): für die letzten sieben Tage die Öffnungen jedes Forwarders, seine Ablehnungen und an welchen Tagen, und die Male, an denen er nicht geöffnet hat; vier Wochen lang aufbewahrt. Wenn die Ablehnungen dieser Woche mehr als doppelt so viele sind wie die der Woche davor (mindestens fünf), sagt es die Glocke.
  - **Der Bildschirm des Tors sagt mehr:** seine Zeiten ohne Geheimzahl, während er fragt, und die bisherigen Ablehnungen des Tages (in Bernstein), während er fragt und nach einer Ablehnung, unter *Bitte einen Elternteil, die Geheimzahl einzugeben*. Nach *Protected by PlayGuard* ein Symbol für jede Regel, die er mitbringt: ein offenes Vorhängeschloss (Zeiten ohne Geheimzahl), ein Quadrat (Zeiten, in denen er nie öffnet), ein Timer (die heutige Spielzeit). Nach einer Ablehnung versucht Ⓐ es erneut, und Ⓑ führt zurück ins HOME-Menü (ebenso 15 Sekunden Warten), bis die Pause nach Ablehnungen beginnt. Er sagt auch, bis wann er ohne Geheimzahl öffnet, wann eine Pause endet (*in 12 Min.*), die verbleibende heutige Spielzeit (mit *Geschlossen, sobald die heutige Spielzeit aufgebraucht ist*) und den Fehlercode, wenn sich der Geheimzahl-Bildschirm nicht öffnen lässt. Der Rahmen des Symbols nimmt die Farbe dessen an, wie es ausging. Sollte das Tor einmal auf dem Weg zum Homebrew stehen bleiben, endet es nach 10 Sekunden, zurück ins HOME-Menü, statt die Konsole auf seinem Bildschirm zu lassen.
  - **Der Startbildschirm** (*Regeln › Startbildschirm*): Über das HOME-Menü gestartet, öffnet das Tor das Homebrew zuerst so, wie PlayGuard sich selbst öffnet: zentriert auf dem Nachtblau mit dem Zifferblatt von Cadran rechts, das Symbol des Homebrews über einem sanften Petrol-Schein, sein Name, *Protected by PlayGuard*, ein sich füllender Balken und unten das Zeichen von PlayGuard mit seinem drehenden Ring. Dann der Geheimzahl-Bildschirm der Konsole, und das Homebrew sofort, sobald die Geheimzahl stimmt (in seinen freien Zeiten direkt nach dem Balken). Er dauert 0,8 Sekunden, wie das Intro, sofern er nicht auf 2, 3 oder 5 Sekunden oder auf *Aus* (sofort der Geheimzahl-Bildschirm) gestellt ist; Ⓐ oder Ⓑ überspringen den Rest, und ein erneuter Versuch nach einer Ablehnung zeigt ihn nicht noch einmal. Er wird bei jedem Start von der SD-Karte gelesen (`config/playguard/gate_wait.txt`), sodass eine Änderung die Forwarder nicht neu erstellt.
- **Sein Symbol aus der Bibliothek von PlayGuard oder aus dem Album** (Ⓐ › *Symbol ändern*): zuerst das der `.nro` und die 35 Symbole von PlayGuard, eines pro Art von Homebrew (Emulatoren, Spiele, Spielstände, Dateien, Installer, Overlays, Cheats, Mods, Streaming, Video, Musik …, in den Farben von PlayGuard), vorneweg das, das sein Name nahelegt (*Spielstände* für JKSV, *Emulatoren* für RetroArch); dann die neuesten 30 Screenshots des Albums als Raster der Symbole, die sie ergäben, das verwendete abgehakt, X wechselt zwischen beiden Teilen; daneben das Symbol, das das HOME-Menü jetzt zeigt, und das, das es zeigen wird, das Spiel, in dem der Screenshot entstand, und wann (*Heute*, *Gestern*, auf die Sekunde, wenn zwei in derselben Minute entstanden). L und R verschieben das Quadrat des Symbols auf dem Screenshot (fünf Stellen, vom linken bis zum rechten Rand), Y nimmt wieder das der `.nro`, A das ausgewählte: Es wird zum JPEG mit 256 × 256 des HOME-Menüs. Neu installieren behält es, samt Ausschnitt. Ein mit der Geheimzahl geschützter Forwarder trägt in der Ecke seines Symbols den Schild von PlayGuard mit einem Schlüsselloch, welches Symbol es auch ist, auf einer vom Polarlicht beleuchteten Ecke und mit einem feinen Rahmen in seinen Farben, sodass das HOME-Menü zeigt, welche PlayGuard schützt; die Vorschau zeigt ihn ebenfalls.
- **Sein Symbol aus dem Cover eines Spiels** (Ⓐ › *Symbol ändern*, der Teil *Spielecover (Atlas)*, nach den Symbolen von PlayGuard): die Cover, die [Atlas](https://atlas.boreale.dev/de/?utm_source=github&utm_medium=docs) von den auf dieser Konsole gespielten Spielen kennt, die meistgespielten zuerst (höchstens 40, eines pro Spiel). Vor *Cover anzeigen* wird nichts angefragt, und zuerst steht da, was gesendet wird: PlayGuard liest die ganze Coverliste bei jsDelivr (eine Woche behalten), ohne ein Spiel zu nennen; dann fragt es diese Cover bei [wsrv.nl](https://wsrv.nl/), einem Bilderdienst, an. wsrv.nl sieht die IP-Adresse der Konsole und die angefragten Cover, also um welche Spiele es geht; kein Konto, keine Spielzeit, keine Konsolen-ID. Jedes Cover wird einmal heruntergeladen und auf der SD-Karte behalten (`config/playguard/cache/atlas_covers`, höchstens 32 MB, die ältesten gehen zuerst): Vorhandene erscheinen beim nächsten Mal sofort. Das gewählte wird nach `config/playguard/icons/atlas` kopiert und bleibt so beim erneuten Installieren erhalten, auch mit geleertem Cache. Ein Homebrew hat in Atlas kein eigenes Cover. Die Cover werden nur hier angeboten: Aktivität, installierte Spiele und ihre Prüfungen behalten die ursprünglichen Symbole. Daten von [IGDB.com](https://www.igdb.com/).
- **Sein Symbol aus einem Bild der SD-Karte** (Ⓐ › *Symbol ändern*, der letzte Teil, *Bilder der SD-Karte*): Legen Sie JPEG- oder PNG-Dateien in `config/playguard/icons` auf der SD-Karte ab (vom PC oder per FTP); sie erscheinen nach dem Album als Raster, nach Namen sortiert. Ein Bild wird zum Symbol, mit seinem aus der Mitte geschnittenen Quadrat (L und R verschieben es entlang eines nicht quadratischen Bildes), auf 256 × 256 skaliert und als JPEG des HOME-Menüs geschrieben; die Vorschau zeigt das Ergebnis, bevor A es übernimmt, Y holt das der `.nro` zurück. Bis zu 40 Bilder mit höchstens 8 MB und 4096 Pixeln Kantenlänge werden gelesen; jede andere Datei (WebP, GIF, ein Dokument) bleibt außen vor und wird unter dem Raster gezählt, ein nicht lesbares Bild sagt es. Der Ordner wird beim Öffnen des Blatts angelegt, und solange er leer ist, sagt das Blatt, wohin die Dateien gehören.
- **Symbole und Sprachen:** Ein Symbol einer anderen Größe, ein PNG oder ein JPEG mit EXIF-Daten oder progressiver Kodierung (das HOME-Menü zeigt diese als „?“) wird zu einem einfachen JPEG mit 256 × 256. Die Steuerdaten des Forwarders führen nur amerikanisches Englisch auf, die Sprache seines einzigen Symbols: So erscheint das Symbol auf einer Konsole, die auf eine beliebige Sprache eingestellt ist.
- **Beim Start** (Ⓐ auf einem Forwarder, wie die Forwarder-Optionen von sphaira): *Beim Start einen Nutzer auswählen* (standardmäßig aus) fragt beim Start, wer spielt, wie es ein Spiel tut, sodass seine Spielzeit in *Aktivität* die dieses Nutzers ist (das eigene Profil eines Elternteils lässt die Statistik des Kindes, wie sie ist); das Spielzeitlimit der Konsole zählt ihn trotzdem, wer auch immer spielt, wie es jedes Spiel zählt. *Screenshots* und *Videoaufnahme* (standardmäßig an) lassen die Aufnahmetaste sie machen. Jeder Schalter fragt nach der Geheimzahl, erstellt den Forwarder neu (dieselbe Programm-ID) und steht im Änderungsverlauf; *Details* listet sie auf.
- **Alle Forwarder mit der Geheimzahl schützen** und **Alle neu installieren** (Symbol und Version einer neuen `.nro`, das Tor, wie dieses PlayGuard es mitbringt, ein aus dem HOME-Menü gelöschter wieder da): mit je einem Druck.
- **Homebrew-Menü sperren** (*Homebrew-Menü ›*): Weder das Album noch ein Spiel, das bei gedrückter R-Taste gestartet wird, öffnet noch das Homebrew-Menü, sodass ein Homebrew nur noch über seinen Forwarder startet, der nach der Geheimzahl fragen kann.
  - **Schritt für Schritt:** Solange es nicht gesperrt werden kann, listet Ⓐ die Schritte auf, nummeriert, den nächsten in Bernstein und einen Druck entfernt (*Nächster Schritt*): eine Geheimzahl, die Signatur-Patches, der Forwarder von PlayGuard, ein mit der Geheimzahl geschütztes Homebrew-Menü (sphaira, in `/switch` gefunden, sonst hbmenu, in einem Zug geschützt erstellt), einmal über das HOME-Menü gestartet; die Liste kommt nach jedem Schritt zurück, der einen Forwarder erstellt.
  - Es braucht zwei Rückwege zu PlayGuard aus dem HOME-Menü: seinen eigenen Forwarder und einen mit der Geheimzahl geschützten Forwarder eines Homebrew-Menüs (sphaira oder hbmenu, nach dem Namen der `.nro`), der jedes Homebrew, einen Homebrew-Store eingeschlossen, hinter der Geheimzahl hält. Dazu eine Geheimzahl auf der Konsole und die Signatur-Patches, die Forwarder brauchen. Bis dahin sagt Ⓐ, was fehlt.
  - Der Rückweg über das Menü zählt, sobald er nachweislich funktioniert hat: einmal über das HOME-Menü gestartet, die Geheimzahl an seinem Tor eingegeben (das Protokoll des Tors sagt es, gelesen, wenn PlayGuard öffnet oder sperrt). Ein geschütztes, nie so gestartetes Menü wird als solches aufgeführt.
  - Sperren zeigt die Prüfungen als Liste (ein türkises Häkchen für das, was bereit ist, ein bernsteinfarbenes oder korallenrotes Dreieck für das, was es nicht ist) und verlangt, Ⓐ 2 Sekunden lang auf *Sperren* zu halten (oder einen Finger darauf), während sich ein Balken füllt; früher losgelassen, ändert sich nichts. Dann kommt das **Notfallblatt** (auch in `config/playguard/rescue.html` geschrieben, eine Seite zum Öffnen und Drucken auf einem Computer, in der angezeigten Sprache, mit dem QR-Code): wie man es von einem Computer aus rückgängig macht, oder mit dem Wiederherstellungs-Sysmodul, wenn es installiert ist, und ein QR-Code zur Hilfe ([unten](troubleshooting.md#homebrew-menü-gesperrt)); *Homebrew-Menü prüfen* hat es auch.
  - Auf emuMMC (oder einem sysMMC mit eingerichtetem emuMMC) warnt es, dass die Sperre auf der SD-Karte liegt, also beide Systeme sie lesen, während die Forwarder zum jeweiligen System gehören: Das andere System hat keinen dieser Rückwege.
  - Solange es gesperrt ist, wird das Löschen des eigenen Forwarders von PlayGuard oder des letzten geschützten Menüs (oder das Entfernen seiner Geheimzahl) abgelehnt: zuerst entsperren. Das Löschen eines von mehreren geschützten Menüs fragt zuerst nach, in Korallenrot, und nennt die, die bleiben.
  - Vor dem Sperren bietet es an, die von PlayGuard erstellten, noch nicht geschützten Forwarder in einem Zug zu schützen, und sagt, welche noch ohne Geheimzahl Homebrew starten würden (ein nicht geschütztes Menü oder eines, das eine andere App erstellt hat), welche auf die SD-Karte schreiben (ein Dateimanager, ein Installationsprogramm wie Cyberfoil oder Goldleaf, ein FTP-Server: Sie könnten die Datei der Sperre ändern) und wann uLaunch installiert ist (es startet Homebrew auf eigenem Weg, den die Sperre nicht erreicht).
  - Die Geheimzahl, die an einem Tag dreimal oder öfter am Tor eines Forwarders abgelehnt wurde, meldet die Glocke (welcher Forwarder, der Tag, wie oft).
  - Wenn das Schreiben einer Datei fehlschlägt, sagt der Fehler, warum, wenn er es erkennen kann: die SD-Karte voll, oder gar nichts darauf geschrieben (ihr Schreibschutzschalter, oder das Archiv-Bit, das *Tools* von hekate korrigiert). Auch eine Datei der Fernverbindung, die die SD-Karte ablehnt, oder die Version eines gerade installierten Moduls wird gemeldet und mit ihrem Grund protokolliert.
  - *Homebrew-Menü prüfen* zeigt, was Atmosphère lesen wird (ob das Album und ein mit R gestartetes Spiel das Homebrew-Menü öffnen), die Rückwege, die Signatur-Patches, die Atmosphère-Version, unter der gesperrt wurde, und das Wiederherstellungs-Sysmodul; der Diagnosebericht enthält dasselbe. Nicht gesperrt, sagt es das zuerst und bietet *Sperren* an, mit den noch zu erledigenden Schritten (das Notfallblatt bleibt); bei einem veralteten Wiederherstellungs-Sysmodul das PlayGuard, mit dem es kam, und wie man es ersetzt (*Modul aktualisieren*, wenn dieser Build es mitbringt). Auf emuMMC, oder auf sysMMC mit eingerichtetem emuMMC, sagt es, dass das andere System die Sperre ebenfalls liest, ohne die hier installierten Forwarder.
  - Es sind ein paar Zeilen am Ende von `atmosphere/config/override_config.ini`, zwischen zwei Kommentaren von PlayGuard; der Rest der Datei bleibt, wie er ist, und wird so, wie er war, in `config/playguard/override_config.ini.backup` aufbewahrt. Atmosphère liest die Datei bei jedem Start eines Programms: kein Neustart. Entsperren entfernt die Zeilen und schreibt die eigenen Werte von Atmosphère für die Schlüssel zurück, die der Rest der Datei nicht festlegt (Atmosphère behält, was es gelesen hat, bis die Konsole neu startet).
  - Sperren und Entsperren fragen nach der Geheimzahl, egal was *PlayGuard mit der Geheimzahl schützen* vorsieht, und stehen im Änderungsverlauf. Solange es gesperrt ist, prüft PlayGuard bei jedem Start, dass beide Rückwege noch da sind; die Glocke sagt, wenn einer fehlt. Eine außerhalb von PlayGuard aus der Datei entfernte Sperre (ein Computer, ein Homebrew) meldet die Glocke und der Änderungsverlauf; PlayGuard setzt sie nie von selbst wieder, denn das Löschen der Datei ist der Rückweg von einem Computer aus. Das Löschen eines Forwarders (Systemeinstellungen › Datenverwaltung, wo keine Geheimzahl abgefragt wird) hebt die Sperre nie auf: Es nimmt nur einen Rückweg weg.
  - Von einem Computer aus: `atmosphere/config/override_config.ini` löschen (oder die Sicherung zurücklegen), dann die Konsole neu starten.
  - Mit installiertem Wiederherstellungs-Sysmodul (optional, [sysmodule/README.md](../../sysmodule/README.md), auf Englisch) hebt eine `RESCUE`-Anfrage sie ebenfalls beim Start auf, und ebenso ein Update von Atmosphère seit dem Sperren (seine Signatur-Patches können hinterherhinken, und ohne sie startet kein Forwarder): Der nächste Start von PlayGuard sagt es und bietet an, wieder zu sperren.
- **Ein außerhalb von PlayGuard gelöschter Forwarder** (in den Systemeinstellungen): einmal im Änderungsverlauf gemeldet, und in der Glocke, solange es andauert, mit *Neu installieren* oder *Vergessen* in seiner Zeile.
- **Signatur-Patches:** Die Konsole startet einen Forwarder nur mit Signatur-Patches für fs und loader (sys-patch oder sigpatch-Dateien), wobei jedes Muster angewendet ist, das sys-patch für diese Firmware hat. Fehlen sie oder hat sys-patch eines ausgelassen (ein älteres sys-patch auf einer neueren Firmware), sagt der Bildschirm das über der Liste und nennt, was nicht gepatcht ist, und Hinzufügen, den eigenen von PlayGuard erstellen oder alle neu installieren sagt zuerst, dass der Forwarder noch nicht starten würde: trotzdem hinzufügen (er startet, sobald die Patches vorhanden sind) oder abbrechen. Das Sperren des Homebrew-Menüs wartet ebenfalls auf sie (*Konsole › Informationen › Spiel-Patches* hat die Details). Neben sys-patch zurückgelassene sigpatch-Dateien werden gemeldet, und *Konsole › Informationen › Spiel-Patches* legt sie beiseite (verschoben, nie gelöscht). Jeder Forwarder behält den Loader, mit dem er gebaut wurde, und ein geschützter das Abzeichen, das er trägt: Für die von einem älteren PlayGuard mit einem anderen Loader oder Abzeichen erstellten wird angeboten, sie neu zu erstellen (die Glocke, *Schutz › Geschützte Homebrews*). Die `.nro` bleibt, wo sie ist; das Löschen eines Forwarders berührt sie nie.
- **Spielzeit:** Von seinem Symbol aus gestartet, läuft ein Homebrew wie ein Spiel: Der Timer zählt es und unterbricht es wie jedes Spiel, sobald die Zeit um ist, und *Aktivität* führt es auf. PlayGuard bleibt über das Homebrew-Menü erreichbar.
- **In den Sicherungen der Einstellungen** (*Sicherungen*): was PlayGuard erstellt hat und ob das Homebrew-Menü gesperrt war. Eine Sicherung wiederherzustellen bietet nach dem Rest an, die Forwarder zurückzulegen, die nicht mehr im HOME-Menü sind (geschützt wie zuvor, mit ihren Zeiten und ihrem Symbol); eine Sperre wird nur gemeldet und ist von hier aus erneut zu setzen.
- Jede Änderung fragt nach der Geheimzahl, wenn *PlayGuard mit der Geheimzahl schützen* das vorsieht, wird im schreibgeschützten Modus abgelehnt und steht im Änderungsverlauf. Was PlayGuard erstellt hat, wird pro System (sysMMC / emuMMC) in `forwarders.json` gespeichert.

## Konsole — die installierten Spiele, was auf der Konsole läuft

*[Im Simulator ausprobieren ›](https://guard.boreale.dev/simulator/?tab=console&utm_source=github&utm_medium=docs)*

Drei Zeilen, jede mit ihrem Zustand am Ende, in Bernstein, wenn etwas einen Blick braucht:

- **Systemversionen**: die Firmware oder das, wofür es eine neuere Version gibt. Ein eigener Bildschirm: die Firmware, Atmosphère, hekate, wenn es auf der SD-Karte ist, und sys-patch, wenn es installiert ist; Ⓐ öffnet jeweils die Versionshinweise.
- **Installierte Spiele**: wie viele Spiele die letzte Prüfung angesehen hat (*208 Spiele, alle in Ordnung*), oder was einen Blick braucht, mit der Anzahl.
- **Informationen**: der Speicher oder das, was einen Blick braucht. Ein eigener Bildschirm: Kompatibilität, Speicher, Seriennummer und Spiel-Patches.

### Installierte Spiele

Eine Zeile am Ende des Bildschirms öffnet *Alle Spiele* (jedes gespielte Spiel, alle Benutzerkonten, gesamt).

*Installierte Spiele* findet die Spiele, die das HOME-Menü nicht starten oder darstellen kann — ein Symbol, das ewig lädt, ein „!“, ein gestrichelter Rahmen — mit dem, was nicht stimmt, und was zu tun ist, unter dem Symbol des Spiels, und der Anzahl der installierten Spiele, die ein Problem haben.

**Ein Spiel auf Spielkarte**, dessen Karte die Konsole nicht sieht, ist kein Problem: Es wird nicht aufgeführt, und eine Zeile über der Liste bittet, die Karte einzulegen (steckt sie schon in der Konsole, herausnehmen und wieder einsetzen). Ist die Karte eingelegt und die Konsole verweigert das Spiel trotzdem, oder ist ein Update oder Zusatzinhalt auf der SD-Karte oder im Konsolenspeicher beschädigt, wird es wie jedes andere aufgeführt, aber PlayGuard bietet nie an, das ganze Spiel zu entfernen: höchstens sein Update oder einen Zusatzinhalt.

**Was es findet:** Name und Symbol unlesbar, das Spiel selbst fehlt hinter seinem Update, nichts mehr installiert, fehlende Dateien, von der Konsole gefundene beschädigte Daten, eine neuere Firmware, die das Spiel oder nur sein Update braucht, Schlüssel zu neu für die Firmware, eine fehlende Lizenz (Ticket), die Konsole verlangt ein entferntes Update, die SD-Karte nicht lesbar, ein Start, den die Konsole ablehnt. Lehnt die Konsole eine eigene Anfrage von PlayGuard zu einem Spiel ab, wird das Spiel als *Prüfung unvollständig* angezeigt (eine Warnung, als einziges Angebot eine erneute Prüfung): Ein fehlgeschlagener Aufruf gilt nie als etwas Fehlendes und führt nie zum Entfernen.

**Die Liste hat einen Abschnitt pro Lösungsweg**, jeder mit seiner Anzahl und was zu tun ist, die Spiele mit demselben Problem zusammen (zwei Spiele mit demselben Namen werden an ihrer Version oder Title-ID unterschieden):

| Abschnitt | Was er enthält |
|---|---|
| **Hier reparierbar** | Was PlayGuard repariert |
| **Zu prüfen** | Daten, denen die Konsole misstraut: Die Prüfung sagt, ob das Spiel neu zu installieren ist |
| **Neu installieren** | Dateien weg oder unbrauchbar, oder Daten beschädigt gefunden: entfernen, dann neu installieren |
| **Firmware oder SD-Karte** | Das Spiel ist in Ordnung, die Konsole nicht |

- **Daten prüfen:** Was die Datenprüfung gefunden hat, bleibt beim Spiel, bis eine andere Version installiert wird: beschädigt, wandert es nach *Neu installieren* als *Beschädigt (geprüft)*, mit dem Datum und dem Code der Konsole; intakt, verlässt es die Liste. *Diese Spiele prüfen* prüft den ganzen Abschnitt *Zu prüfen*, ein Spiel nach dem anderen in einem Dialog, ihre Cover darüber (*Spiel 2 von 5*), und sagt dann, wie viele beschädigt, intakt oder nicht prüfbar waren, mit dem Entfernen der beschädigten gleich zur Hand.
- **Mehrere Spiele auf einmal:** Ⓨ wählt Spiele aus (ein Häkchen davor); ab dem ersten ausgewählten sagt eine Zeile über den Abschnitten, wie viele, und A darauf wählt auch einen ganzen Abschnitt, dann eine Aktion für alle: ihre Daten prüfen oder sie entfernen (ihre Liste zuerst gespeichert, eine Frage, eine Geheimzahl).
- **Mehrere entfernen:** Die Cover schweben davon, sobald ein Spiel nach dem anderen geht (ein korallenrotes „!“ auf einem, das bleibt), der Balken ein Segment pro Spiel (bis zu 20); am Ende, wie viele entfernt wurden und wie viel Platz das freigegeben hat, und der Dialog schließt sich von selbst. Sind welche übrig: ihre Cover korallenrot umrandet, und *Erneut versuchen* für sie.
- **Unter *Neu installieren*** kann ihre Liste gespeichert werden (JSON und Text, im Export-Ordner: Name, Title-ID, Version, Problem), und alle auf einmal entfernt werden, nach einer Frage und einer Geheimzahl: Die Liste wird zuerst gespeichert, dann werden die Spiele entfernt, damit ein Installationsprogramm sie nicht mehr als installiert zählt.
- **Die Aktionen:** Wenn eine Aktion die Lösung ist, ist sie die erste Schaltfläche des Dialogs; die anderen folgen: die installierte Version wieder akzeptieren (wenn die Konsole ein entferntes Update verlangt), nur das Update oder einen Zusatzinhalt entfernen, die Daten auf Beschädigung prüfen (die eigene Prüfung der Konsole, mit ihrem Fortschritt und Abbrechen) oder das Spiel entfernen.
- Versionen werden so angezeigt, wie das Spiel sie zeigt (*Version 1.4.0*, *Update Nr. 4*); nach einer Reparatur sagt eine Meldung, ob das Spiel wieder funktioniert. Spielstände bleiben immer erhalten; jede Änderung steht im Änderungsverlauf.
- **Wann es prüft:** Die letzte Prüfung wird sofort angezeigt; dann werden nur die Spiele erneut geprüft, deren Eintrag sich geändert hat (jedes Spiel einmal am Tag, nach einem Firmware-Update oder mit Ⓧ *Erneut prüfen*), jedes angezeigt, sobald es geprüft ist. Ⓧ *Erneut prüfen* öffnet einen Dialog: die Cover der Spiele, die durchgeblättert werden, ein Balken und die Anzahl; *Abbrechen* hält nach dem laufenden Spiel an, was geprüft wurde, bleibt. Ist noch kein Spiel aufgelistet, ziehen die Cover während der Prüfung in der Karte vorbei.
- **Alles in Ordnung:** Eine Karte sagt, wie viele Spiele in Ordnung aussehen und wann sie geprüft wurden, mit einem *Erneut prüfen* (die Fußzeile wiederholt es nicht) und darunter *Alle Spiele* (was der Tab Aktivität auflistet). Wie lange die Prüfung gedauert hat, geht in den Diagnosebericht, nicht auf den Bildschirm.
- Mehrere defekte Spiele auf einmal deuten auf die SD-Karte oder auf ein Spiel, das aus dem anderen Speicher installiert wurde (sysMMC / emuMMC).
- Ⓡ zeigt die Spiele als **Liste** oder als **Cover** (Symbol, Name und Problem; die Wahl wird gemerkt), wie *Alle Spiele*.

### Systemversionen und Informationen

- **Firmware, Atmosphère, hekate** (wenn seine `bootloader/update.bin` auf der SD-Karte liegt) **und sys-patch** (wenn es installiert ist; seine Version aus seiner `config/sys-patch/log.ini`), jedes eine Zeile von *Systemversionen* mit der installierten Version, die bernsteinfarben wird, wenn die letzte Update-Suche eine neuere Version gefunden hat (auf der SD-Karte in `cache/sys_latest.json` gespeichert, sodass die Zeile sie beim Öffnen von PlayGuard sofort zeigt, vor jeder neuen Prüfung), die danach genannt wird (*23.0.1 · 23.1.0 verfügbar*, mit der Zahl der Versionen zurück, wenn es mehr als eine ist); Braucht die neueste Firmware zuerst ein neueres Atmosphère oder hekate oder wird sie von ihnen noch nicht unterstützt, sagen die Versionshinweise der Firmware (Ⓐ) und die Glocke, warum. Auf dem Bildschirm der Versionshinweise erscheint die Warnung der Firmware (warum sie ein neueres Atmosphère oder hekate braucht) nur auf dem Tab der Version, die sie braucht, und eine neuere Version der Firmware, von Atmosphère oder hekate hat eine Schaltfläche, um **AIO Switch Updater** (zum Herunterladen oder Aktualisieren) und, für die Firmware, **Daybreak** (zum Installieren) zu öffnen, jede nur, wenn ihre `.nro` auf der SD-Karte liegt; PlayGuard übergibt an sie (wie *Die Welt von Boréale*), wenn es aus dem Homebrew-Menü gestartet wurde, sonst sagt es, dass man sie von dort öffnen soll.
- **Versionshinweise:** Ⓐ auf jedem öffnet sie: ein Tab für die installierte Version, einer für jede neuere (höchstens fünf) und ältere in den übrigen Tabs (sechs insgesamt; Ⓛ / Ⓡ wechseln zwischen ihnen), geöffnet bei der nächsten, mit Etiketten (ein Häkchen für die installierte Version, ein Funkeln für eine neuere, die neueste unterstützte Firmware, Sicherheitskorrekturen, Jugendschutz geändert), den Hinweisen wie veröffentlicht (auf Englisch), *Online ansehen* (ein QR-Code) und wann sie abgerufen wurden. Die von Atmosphère, hekate und sys-patch kommen aus ihren GitHub-Releases (die von sys-patch aus `impeeza/sys-patch`), die der Firmware von switchbrew; sie werden auf der SD-Karte zum Offline-Lesen aufbewahrt und einmal am Tag neu abgerufen (Ⓧ sofort).
- **Kompatibilität**, in *Informationen*: ob PlayGuard auf dieser Firmware geprüft wurde, in Bernstein, wenn nicht (Ⓐ sagt mehr). Dann der **Speicher** (emuMMC oder sysMMC: Ⓐ sagt, wenn das andere System einen eigenen Jugendschutz hat).
- Die **echte Seriennummer** der Konsole, ihre Mitte maskiert, in einer einzigen Zeile (bernsteinfarben auf emuMMC, wenn Atmosphère sie nicht anonymisiert, was Ⓐ zuerst erklärt): wenn anonymisiert, gelesen aus der PRODINFO-Sicherung, die Atmosphère in `atmosphere/automatic_backups/` aufbewahrt (der dieser Konsole, nach ihrer Geräte-ID, wenn die SD-Karte mehrere enthält). Ⓐ zeigt sie ganz und woher sie stammt.
- **Spiel-Patches** (sys-patch oder Sigpatch-Dateien, mit der Empfehlung von sys-patch, wenn nur Dateien verwendet werden: in Bernstein, wenn etwas einen Blick braucht, was Ⓐ erklärt).

## Verbindungen — Home Assistant, Ihr Server, die Komponenten, die anderen Homebrews

*[Im Simulator ausprobieren ›](https://guard.boreale.dev/simulator/?tab=connections&utm_source=github&utm_medium=docs)*

Was diese Konsole mit etwas anderem verbindet, je eine Zeile mit ihrem Zustand am Ende: *Home Assistant*, ein eigener *Lantern-Server*, die *Komponenten*, die PlayGuard installiert, und *Die Welt von Boréale*.

### Home Assistant

*Home Assistant ›*, die erste Zeile des Tabs *Verbindungen*: eine optionale Verbindung zu einem MQTT-Broker und Home Assistant in Ihrem lokalen Netzwerk, aus der App eingerichtet und standardmäßig aus ([die Home-Assistant-Anleitung](../home-assistant.md), auf Englisch). Bis sie eingerichtet ist, bietet der Bildschirm nur *Diese Konsole verbinden* und *Home-Assistant-Integration* an (QR-Codes, die die PlayGuard-Integration aus dem Marketplace installieren und die Konsole hinzufügen; einmal installiert, ihre Version und ihre neuere Version). Danach je eine Zeile:

- **Verbindung**: wie es um die Verbindung steht, live. Dahinter die Adresse, der Benutzer und das Passwort des Brokers sowie der Name der Konsole: der Bildschirm, den sich die anderen Boréale-Homebrews teilen.
- **Veröffentlichte Daten**: was neben dem Jugendschutz an den Broker geht, je ein Schalter (Spielzeit, Spiele und ihre Symbole, die Konsole, das Netzwerk, die Hardware, die Seriennummer, die Diagnoseberichte).
- **Empfangene Befehle**: an der Konsole nachfragen, sie ausführen oder ablehnen; und ob sie die Spielzeit ändern dürfen (standardmäßig ja).
- **Jetzt synchronisieren**: Alles wird erneut veröffentlicht.
- **Erweitert**: der vollständige Status, das Protokoll (ein eigener Bildschirm: filtern, exportieren), die ID der Konsole, die MQTT-Version, das Präfix der Topics, die Erkennung durch Home Assistant (ausgegraut, sobald die Home-Assistant-Integration da ist: Dann entscheidet deren eigene Option, Ⓐ sagt welche) und, solange sie an ist, ihr Präfix.

### Verknüpfte Konsolen

Verknüpfe die Konsolen, auf denen dasselbe Kind spielt, zum Beispiel eine Switch und eine Switch 2: Sie behalten dieselben Spielzeit-Einstellungen und teilen sich das Limit jedes Tages. Eine Verknüpfung wird hier angefragt und auf der anderen Konsole angenommen, jeweils mit deren Geheimzahl.

- **Wer spielt**: Gibt an, welches Konto einer Konsole dieselbe Person ist wie welches Konto einer anderen. PlayGuard schlägt Konten mit gleichem Namen vor; ohne Ihre Bestätigung wird nichts zugeordnet. Bei verschiedenen Namen bietet Ⓐ auf einem Konto *Dieselbe Person wie…* oder *Für sich lassen* an, und Ⓐ auf einer zugeordneten Person trennt sie. Die Konten einer anderen Konsole erscheinen, sobald sie ihre Spielzeit gesendet hat. Beim Aufheben der Verknüpfung wird die Zuordnung gelöscht.
- **Einstellungen der Gruppe**: Tageslimits, Schlafenszeit, Wochenlimit und Pausen sind auf jeder verknüpften Konsole dieselben. Ändere sie auf einer beliebigen Konsole oder in Home Assistant: Die Änderung gilt für alle, sobald PlayGuard dort verlassen wird. Heute gegebene Zusatzzeit gilt für die Gruppe und zählt nur einmal; *Heute nicht mehr spielen* bleibt auf der Konsole, auf der du es wählst. Was auf einer Konsole gespielt wird, wird den anderen abgezogen: Bei 2 h pro Tag bleiben nach 40 min auf der Switch noch 1 h 20 auf der Switch 2.
- **Offline-Puffer**: Was eine Konsole von der gemeinsamen Zeit noch spielen darf, wenn sie die anderen verloren hat (kein Netzwerk, Broker aus). Solange legen die anderen Konsolen dieselbe Zeit für sie zurück, damit die Gruppe nie mehr als die gemeinsame Zeit spielt. Eine Konsole im Standby oder ausgeschaltet kostet die anderen also ihren Puffer, bis sie zurück ist. Bei 0 wird nichts zurückgelegt, und eine Konsole allein spielt nichts mehr.
- **Anteil für eine Konsole, die nie online ist**: Ein Teil der gemeinsamen Zeit für eine Konsole, die nie online ist und deshalb nicht verknüpft werden kann: Sie behält ihr eigenes festes Limit, und dieser Teil wird von der gemeinsamen Zeit der anderen abgezogen.
- Die Schlafenszeit darf sich je Tag unterscheiden; auch was am Ende der Zeit passiert (Software angehalten oder nur eine Warnung) und der Alarm *„Zeit ist um“* werden geteilt. *Gruppeneinstellungen* auf diesem Bildschirm zeigt alle drei. Sie bleibt auf der Konsole, auf der sie gegeben wird, wenn diese für heute angehalten oder gesperrt ist oder an einem Tag ohne Limit.
- **Befehle aus Home Assistant für die ganze Gruppe** (Zusatzzeit, Offline-Puffer) werden sofort ausgeführt, wenn die empfangende Konsole Befehle ohne Nachfrage ausführt. Mit *Auf der Konsole fragen* zeigt PlayGuard, was der Befehl auf allen verknüpften Konsolen ändert, und verlangt die Geheimzahl; wird abgelehnt, ändert sich nirgends etwas. Zusatzzeit, die an eine einzelne verknüpfte Konsole gesendet und dort bestätigt wird, gilt ebenfalls für die Gruppe. Der Befehl wartet, bis PlayGuard auf dieser Konsole geöffnet ist.
- Eine Verknüpfung gilt, sobald beide Konsolen sie bestätigt haben. Bei drei Konsolen wird jedes Paar verknüpft: Nimm die hier angezeigten Anfragen an.
- Eine Konsole im Standby, ausgeschaltet oder ohne Netzwerk kostet die anderen ihren Offline-Puffer, bis sie zurück ist. Die Geheimzahl wird nie geteilt.
- Lehnt die andere Konsole ab, steht in der Zeile dieser Konsole *Anfrage abgelehnt*; Ⓐ fragt erneut an. Eine vollständige Sicherung stellt die Verknüpfung nie wieder her: War die Konsole der Sicherung verknüpft und diese ist es nicht, sagt das die Wiederherstellung. Frage dann die Verknüpfung von einer Konsole aus an, die noch in der Gruppe ist, damit deren Einstellungen erhalten bleiben; ersetzt diese Konsole eine andere, trenne dort die alte.

### Auf Ihrem eigenen Server

- **Auf Ihrem eigenen Server** (*Lantern-Server*): Mit einem eigenen Lantern-Server, der Sicherungen von Apps aufbewahrt (Lantern ist noch ein Entwurf), sendet PlayGuard ihm dieselbe vollständige Sicherung, zuvor auf der Konsole verschlüsselt: Der Server kann sie nicht lesen. *Server verbinden*, dann *In diesem Netzwerk suchen* oder *Adresse eingeben* (nur `https://`), dann wird die Anmeldung am Smartphone oder mit einem Einladungscode bestätigt. *Verschlüsselte Sicherungen* erscheint nur, wenn der Server sie anbietet.
- Beim ersten Mal bittet PlayGuard um Ihre Zustimmung und zeigt eine **Wiederherstellungsphrase**, die Sie auf Papier schreiben; drei ihrer Gruppen werden noch einmal abgefragt. Ohne sie und ohne eine Konsole, die sie noch hat, kann niemand diese Sicherungen öffnen. Danach geht höchstens eine pro Tag ab, beim Start von PlayGuard, wenn sich etwas geändert hat, oder sofort mit *Jetzt sichern*. Lehnt der Server eine ab, sagt es die Glocke. Das Wiederherstellen folgt denselben Schritten wie bei einer Datei, nach Eingabe der Phrase auch auf einer anderen Konsole.
- Eine Konsole, die angemeldet wurde, bevor ihr Server Sicherungen von Apps aufbewahrte, meldet sich einmal neu an, um dieses Recht zu erhalten: PlayGuard sagt es. *Sicherungen beenden* behält oder löscht die auf dem Server; *Diesen Server trennen* vergisst den Server, der den Zugang dieser Konsole entzieht und löscht, was sie geteilt hat; antwortet er nicht, sagt PlayGuard, wo der Zugang zu entfernen ist.
- **Nachrichten** der Personen, die diesen Server betreiben, wenn er welche hat: *Nachrichten* erscheint ebenfalls dort, hinter der Geheimzahl, zum Lesen, Antworten und Schreiben. PlayGuard sucht beim Start und danach alle paar Minuten nach neuen und meldet sie in der Glocke; eine Nachricht kann auch als kurzer Hinweis oder Banner auf dem Hauptbildschirm erscheinen, oder beim Start von PlayGuard im Vollbild, sobald Sie es für diesen Server erlauben. Nie über einem Spiel, dem Sperrbildschirm, dem Kinderbildschirm oder den Einstellungen der Altersbeschränkungen. *Nachrichteneinstellungen* bestimmt all das, und der Server erfährt nur mit Ihrer Zustimmung, welche Sie gesehen haben. Eine früher angemeldete Konsole meldet sich dafür erneut an: Ihr alter Zugang wird dann vom Server zurückgezogen. Die Antwort auf eine Spielanfrage bleibt in dieser Liste, ohne Hinweis.
- **Teilen mit dem Server**, wenn der Server danach fragt: Ein Bildschirm sagt, was die Konsole senden würde, was der Server damit macht und wie lange, dann *Alles einschalten*, *Auswählen* oder *Nein danke*. PlayGuard kann das System nennen (seine Version, das Modell der Konsole, Atmosphère und den Boréale-Agenten), die gespielten Minuten pro Woche und Spiel, alle Spieler zusammen, und welche Nachrichten Sie gesehen haben. Nie den Tag oder die Uhrzeit, wer gespielt hat, ein Homebrew oder die Seriennummer. Nichts geht ohne Ihre Zustimmung ab; danach höchstens einmal am Tag und nach einer Änderung. Die PIN wird zum Zustimmen verlangt, nie zum Beenden, und was Sie ausschalten, wird auf dem Server gelöscht.
- **Was ein Server verlangt**: Wer ihn betreibt, kann einen Teil des Teilens verlangen oder vorschlagen. PlayGuard zeigt dann die Liste, bevor ein Code angefordert wird: Verlangtes ist gesperrt, Vorgeschlagenes steht auf *Ja*, und nichts gilt als zugestimmt, bevor Sie antworten. Bei Ablehnung wird nichts gesendet und die Konsole verbindet sich nicht. Während der Code wartet, zeigt der Bildschirm den Stand und die verbleibende Zeit. Verlangt ein Server später mehr von einer verbundenen Konsole, sagt er es mit dem Datum, ab dem es gilt; danach meldet sein Bildschirm, dass er auf Ihre Zustimmung wartet, Nachrichten und Sicherungen sind ausgeblendet, und *Ansehen, was er verlangt* stellt ihn wieder her. Lehnen Sie ab oder beenden Sie etwas Verlangtes, ruft PlayGuard diesen Server nicht mehr auf, ohne eine Störung zu melden; dieselbe Zeile stellt ihn wieder her.
- **Wartung**: Kündigen die Betreiber des Servers eine an, sagt sein Bildschirm das und bis wann, mit ihren Worten. Auch die Glocke sagt es, und eine Viertelstunde vorher erscheint ein kurzer Hinweis. Verloren geht dabei nichts: Zugang, Nachrichten und Sicherungen bleiben erhalten, PlayGuard fragt von selbst wieder nach, und *Erneut versuchen* fragt sofort.

### Komponenten

Die Zeile *Komponenten* des Tabs *Verbindungen* nennt die kleinen Module, die PlayGuard installiert hat, oder sagt in Bernstein, welches etwas braucht. Ⓐ öffnet ihre Liste: den **Boréale-Agenten**, von allen Boréale-Homebrews gemeinsam genutzt, der die Verbindung zum Broker hält, wenn PlayGuard geschlossen ist, Befehle empfängt und nach Updates sucht; das **Wiederherstellungsmodul**, für eine vergessene Geheimzahl bei einem Limit von 0 Minuten; und, im Entwicklermodus, das Messwerkzeug von Boréale. *Jetzt prüfen* sucht nach neuen Versionen, *Jeden Tag prüfen* tut es von selbst. Ist der Agent installiert, legt *Boréale-Agent: Netzwerkprüfungen* fest, was er nachsieht, während PlayGuard geschlossen ist: neuere Versionen und einmal am Tag die Uhr im Vergleich mit einem Zeitserver (beides standardmäßig an); der Zeitserver ist derselbe wie in *Spielzeit › Netzwerkuhr*, und ihn an einer Stelle zu wählen ändert beide.

Jede Komponente hat ihre Seite:

- **was installiert ist und was angeboten wird**: die Kopie in PlayGuard (kein Computer und keine Verbindung nötig) oder eine neuere Version von GitHub, gegen ihre Prüfsumme geprüft, bevor sie irgendetwas ersetzt;
- **ob sie zu diesem PlayGuard passt**: *Kompatibel*, *Kompatibel, noch nicht getestet* oder die Version von PlayGuard, die sie braucht. Braucht die neueste ein neueres PlayGuard, wird stattdessen die passende angeboten, und *PlayGuard aktualisieren* steht auf derselben Seite. *Versionen und Kompatibilität* listet die bekannten auf ([die ganze Matrix](https://github.com/boreale-labs/boreale-link/blob/main/docs/compatibility.md), auf Englisch);
- **zurück zur vorherigen Version**, nach einem Update auf der SD-Karte aufbewahrt, den Agenten starten oder anhalten, entfernen.

Der Agent wird an Ort und Stelle ersetzt: Antwortet der neue nicht innerhalb von 10 Sekunden, kommt der vorherige zurück. Das Wiederherstellungsmodul wirkt erst beim Start der Konsole: *Neustart nötig* bleibt, bis sie neu gestartet wurde. Jede Änderung fragt nach der Geheimzahl, wenn *PlayGuard mit der Geheimzahl schützen* das vorsieht. Ein Agent aus einem Entwicklungs-Build zeigt seinen Commit (*main 2bef168*), nie die Nummer einer Version.

### Die Welt von Boréale

*Die Welt von Boréale ›* öffnet den Bildschirm, den alle Boréale-Homebrews gemeinsam haben. Er listet die anderen Homebrews der Familie auf, die auf der Konsole installiert sind, wie sich jedes beim Start selbst einträgt (`config/boreale/apps/`), mit seiner Version, danach die Websites von Boréale, jede mit ihrem Zweck und, solange sie noch nicht erschienen ist, ihrem Stand (Vorschau, Entwurf, demnächst). Neben der Liste steht die Adresse der ausgewählten Zeile als QR-Code, den man mit dem Telefon scannt; Ⓐ auf einer Website vergrößert ihn. Ⓐ auf einem Homebrew startet es, sobald PlayGuard geschlossen ist; wurde PlayGuard nicht aus dem Homebrew-Menü gestartet, sagt eine Meldung, dass man es von dort öffnen soll. Ein von der SD-Karte gelöschtes Homebrew verschwindet aus der Liste. Die Zeile nennt die installierten Homebrews.

## Sicherungen — die Kopien der Einstellungen, und was PlayGuard geändert hat

*[Im Simulator ausprobieren ›](https://guard.boreale.dev/simulator/?tab=backups&utm_source=github&utm_medium=docs)*

Fünf Zeilen: *Änderungsverlauf* (wie viele Änderungen festgehalten sind), *Einstellungen sichern* (der Tag der letzten Sicherung, in Bernstein, wenn es keine oder seit 30 Tagen keine gibt), *Sicherung wiederherstellen…*, *Vollständige Sicherung* und *Aufbewahrte Sicherungen*.

### Änderungsverlauf

- Die neuesten 500 Änderungen von PlayGuard (Limits, Einschränkungskategorie, Geheimzahl, Aufheben, Trennen, die Uhr, Wiederherstellungen, Pausieren oder Fortsetzen des Countdowns …) und was es außerhalb von sich geändert gesehen hat, nach Tag gruppiert (*Heute*, *Gestern*, dann Wochentag und Datum), mit der Uhrzeit und woher; ein Limit, das für einen Tag geändert wurde, nennt diesen Tag.
- Eine Änderung, die die Konsole **abgelehnt** hat, steht auch da, in Bernstein, mit dem Fehler der Konsole und dem, was versucht wurde (nie wiederherstellbar: Es hat sich nichts geändert).
- *Anzeigen* behält eine Art (Spielzeit, Einschränkungen, Sicherheit und App, außerhalb von PlayGuard bemerkt, von der Konsole abgelehnt); *Angezeigtes exportieren* schreibt sie nach `exports/` als CSV, JSON, XLSX oder PDF.
- Ⓐ auf einer Änderung zeigt sie und **stellt** bei einem Wert **den vorherigen wieder her** — mit demselben Aufheben und derselben Geheimzahl wie jede Änderung, und sagt, ob er sich inzwischen geändert hat.
- Jede Änderung behält die PlayGuard-Version, die sie gemacht hat (ein Entwicklungs-Build: als solcher genannt, mit seinem Commit und, beim Build eines Pull Requests, dessen Nummer); eine Änderung, die von einer neueren Version von PlayGuard aufgezeichnet wurde, erscheint als *Andere Änderung*.

### Sicherungen

- **Einstellungen sichern / wiederherstellen** auf der SD-Karte: Einschränkungskategorie, nutzerdefinierte Einstellungen, VR-Modus, Alterseinstufungssystem, Tageslimits, der Alarm „Zeit ist um“ (mit eingeschalteten erweiterten Aktionen) und der rohe Block des Timers zur Dokumentation — nie die Geheimzahl.
- Eine Wiederherstellung listet auf, was die Sicherung enthält, jede Einstellung mit „jetzt → Sicherung“, und lässt wählen, was zurückgeschrieben wird (was sich unterscheidet, ist zunächst gewählt; was schon gleich ist, wird nur aufgelistet). Eine einzige Bestätigung nennt, was geschrieben wird; die Tageslimits laufen weiter über die Aufhebung der Spielzeit-Sperre. Die Forwarder, die nicht mehr im HOME-Menü sind, sind ein weiterer Eintrag. Nichts zu ändern: Sie sagt es einfach, ohne Aufhebung und ohne etwas zu schreiben. Ein Gute-Nacht-Alarm, der in der Sicherung aktiv war, wird als nicht zurückgeschrieben aufgeführt.
- **Aufbewahrte Sicherungen**: wie viele Sicherungen der Einstellungen auf der SD-Karte bleiben; nach jeder neuen wird die älteste gelöscht. Die vollständigen Sicherungen zählen nicht mit.
- **Alles in einer Datei** (*Vollständige Sicherung › Alles in einer Datei sichern*): die Einstellungen von PlayGuard, die Altersbeschränkungen, der Spielverlauf jedes Systems und jedes Kontos mit den Gesamtzeiten der Konsole, die Homebrews und wer sie spielt, die gewählten Namen und Bilder, die Profile, die Pausen und das Wochenlimit. Eine `.zip` in `config/playguard/full_backups/`, nach dem Schreiben geprüft, zum Kopieren auf einen Computer. Nie enthalten: die Geheimzahl und wie PlayGuard danach fragt, die Server, die Tokens von Home Assistant, Lantern und GitHub.
- **Aus einer Datei wiederherstellen…** prüft zuerst die ganze Datei: Ist sie beschädigt oder von einem neueren PlayGuard, wird sie abgelehnt und nichts ändert sich. PlayGuard sagt, was sich ändern würde, lässt die Teile ankreuzen, fragt nach der Geheimzahl und sichert vor dem Schreiben den jetzigen Stand im selben Ordner (die drei neuesten bleiben). Auf der Konsole, die die Datei erstellt hat (verlorene SD-Karte), gehört der Spielverlauf wieder ihr; auf einer anderen oder nach einem Zurücksetzen kommt er als Import, den *Aktivität › Importieren* auf einmal entfernt. Sie sagen, welches Konto hier welches ist; ein schon vorhandener Tag bleibt, und dieselbe Datei zweimal ändert nichts.
- Die Zeit vor dem täglichen Verlauf kommt als eine Zahl pro Spiel zurück und zählt nur in der Gesamtzeit.
- **Auf Ihrem eigenen Server:** Dieselbe vollständige Sicherung, zuvor auf der Konsole verschlüsselt, kann an einen Lantern-Server gehen ([Verbindungen](#auf-ihrem-eigenen-server)).

## Optionen

*[Im Simulator ausprobieren ›](https://guard.boreale.dev/simulator/?tab=preferences&utm_source=github&utm_medium=docs)*

Was PlayGuard selbst einrichtet: ein Menü aus wenigen Zeilen, jede sagt, was gerade eingestellt ist, und öffnet einen kurzen Bildschirm. Eine Einstellung, die bei den übrigen, wie sie sind, nichts bewirkt, wird nicht gezeigt und behält ihren Wert. **?** neben einem Namen: seine Hilfe (**ZL**).

- **Erscheinungsbild**:
  - **Erscheinungsbild**: das Aussehen, das PlayGuard trägt, sofort angewendet. *Horizont* ist das einer Neuinstallation; ein Update behält das verwendete Aussehen. Jedes Aussehen kommt mit seinen Farben: *Horizont* mit seiner eigenen Landschaft, *Boréale* und *Mosaik* mit der Palette *Landschaft*, es sei denn, mit diesem Aussehen wurde zuvor eine andere Palette gewählt: Dann kommt sie mit ihm zurück. Die Paletten, die nicht zu einem Aussehen passen, fehlen in der Liste: die mit einem Bild, *Landschaft* oder ein eigenes Design, unter *Horizont* und dem Aussehen des Systems. Einstellungen: `look_extra` und `theme_file` in [config.md](../config.md) (auf Englisch).
    - *Boréale* hat eine Seitenleiste mit allen Tabs.
    - *Mosaik* zeigt den Tag, die Woche und die Regeln als große Kacheln über einer Landschaft.
    - *Horizont* (der Standard) zeigt die ganze App über einer Landschaft, im hellen Design in der Morgendämmerung, im dunklen bei Nacht. **L** und **R** wechseln zwischen drei Orten. *Heute*: der Tag am Ufer entlang, was gespielt wurde und wann Schluss ist, Zusatzzeit als Vorschau. *Woche*: die letzten sieben Tage als Balken, ihr Limit gepunktet, daneben die Spiele des gewählten Tages. *Regeln*: das Limit jedes Tages als Bogen am Ufer, dort mit dem Stick geändert und mit ＋ gespeichert. **＋** öffnet die sieben Bereiche in einer Leiste, und ein geschlossener Bereich kehrt zu ihr zurück. Auf dem Kinderbildschirm zieht das Licht über den Himmel, während die Zeit abläuft; zur Schlafenszeit wird das Haus unter dem Mond dunkel.
    - *Nativ* kleidet es in das Aussehen des Systems (Switch, Windows, macOS, GNOME), wo Aurore ein Profil dafür hat.
  - **Die Farbpalette**: die eigenen Farben von PlayGuard (*Standard*), die mitgelieferten Paletten (Landschaft, die Nacht oder die Morgendämmerung der Boréale-Websites hinter jedem Bildschirm, hoher Kontrast dunkel und hell, Ozean, Amethyst, Sand, eine für jede Jahreszeit und jedes Fest, und *Nach Jahreszeit*, die dem Kalender folgt) oder ein eigenes Design, nach `config/playguard/themes/` auf die SD-Karte kopiert, sofort angewendet: eine Datei oder ein Ordner mit Bildern (ein Hintergrund hinter jedem Bildschirm, ein Logo, das Bild des Ladebildschirms, Verzierungen, Partikel, die nur schweben, wenn *Visuelle Effekte* Bewegung erlaubt). Jede Zeile der Liste zeigt die Farben der Palette und ihr Motiv. Wie man eines schreibt: [themes.md](../themes.md) (auf Englisch).
  - **Design**: standardmäßig dunkel, hell oder das der Konsole; **Visuelle Effekte**: siehe oben.
  - **Saisondekoration** (standardmäßig ein): Mit *Horizont* trägt die Landschaft die Feste des Jahres, die Ihrer Sprache: zu Weihnachten Schnee, eine beleuchtete Stadt am Fuß der Berge, der große Baum und ab und zu ein Schlitten, danach Neujahr, das Dreikönigsfest und die anderen, immer hinter den Texten. Die anderen Erscheinungsbilder haben vom 1. bis 28. Dezember eine Lichtergirlande oben, Tannen unten, Schnee und einen Schlitten. Alle zeigen am 24., 25. und 26. Dezember einen Gruß. Aus bleiben die Bildschirme schlicht, an jedem Tag.
  - **Gleiches Aussehen wie die anderen Boréale-Homebrews** (standardmäßig ein): Sprache, Design, Textgröße und visuelle Effekte werden mit den anderen Boréale-Homebrews auf der Konsole geteilt (`config/boreale/prefs.conf`). Beim Start übernimmt PlayGuard, was ein anderes Homebrew gewählt hat, und eine hier vorgenommene Änderung erreicht die anderen beim nächsten Start. Aus behält PlayGuard seine eigenen.
- **Sprache und Kalender**:
  - **Sprache**: jede Sprache der Konsole, oder die der Konsole selbst.
  - **Die Woche beginnt am**: der erste Tag der Woche, dem die Tage des Timers, die Spielzeiten der letzten 7 Tage und die Gute-Nacht-Alarme pro Tag folgen. Bis Sie wählen, ist es der Tag, den die Sprache vorgibt (Sonntag bei Englisch, kanadischem Französisch, Japanisch, Koreanisch, Portugiesisch und Chinesisch; Montag bei Deutsch, Spanisch, Französisch, Italienisch, Niederländisch und Russisch); eine Änderung verschiebt die Tage, nicht die Limits.
- **Textgröße**: automatisch, normal, größer oder sehr groß.
- **Beim Start**:
  - **Mit dem Kinderbildschirm starten**: PlayGuard öffnet mit dem Kinderbildschirm (*Der Kinderbildschirm*), standardmäßig aus; der Elternteil kommt mit Ⓐ und der Geheimzahl herein.
  - **Start-Tab**: der Tab, mit dem PlayGuard öffnet (standardmäßig *Heute*; ein Wert, den diese Version nicht kennt, fällt auf *Heute* zurück). Nicht gezeigt, solange der Kinderbildschirm zuerst kommt.
  - **Das Intro** beim Start: der Ladebildschirm (sein Symbol mit dem drehenden Ring, der Balken, das Zifferblatt von Cadran rechts) für 0,8 Sekunden (standardmäßig an; Ⓐ *Überspringen* beendet es, Ⓑ *Beenden* schließt PlayGuard, beide in den Tastenhinweisen genannt; aus öffnet PlayGuard, sobald es bereit ist).
- **Controller und Standby**:
  - **Controller-Licht (HOME-Taste)** (standardmäßig an): Solange etwas Längeres läuft (ein Update, eine Wiederherstellung, ein Aktivitätsimport), pulsiert die HOME-Leuchte eines rechten Joy-Con oder eines Pro Controllers; sie blinkt zweimal, wenn die Aufgabe gut ausgegangen ist, dreimal, wenn sie fehlgeschlagen ist, bis Sie die Meldung gesehen haben, und bleibt an, wenn die Konsole neu gestartet werden muss (das Wiederherstellungsmodul wurde aktualisiert, sigpatch-Dateien wurden beiseitegelegt), bis sie neu startet. Das Einschalten des Schalters zeigt ein Blinken. Der eigene Controller des Handheld-Modus hat keine HOME-Leuchte.
  - **Haptisches Feedback (Vibration des Controllers)** (standardmäßig an): eine kurze Vibration, wenn Sie eine wichtige Wahl bestätigen und wenn eine Aufgabe erledigt ist oder fehlschlägt. Nie beim Navigieren.
  - **Konsole wach halten (verbraucht mehr Akku)** (standardmäßig aus): Die Konsole geht nicht von selbst in den Standby-Modus, solange PlayGuard geöffnet ist. Längere Aufgaben (ein Update, eine Wiederherstellung, ein Import) halten sie unabhängig davon wach und lassen sie los, wenn sie enden.
- **Benachrichtigungen**: die Arten von Benachrichtigungen (siehe [oben](#wie-sich-einträge-verhalten)), und:
  - **Eine monatliche Erinnerung, PlayGuard zu unterstützen** (standardmäßig an, nie im ersten Monat und nicht direkt nach einem Update; *Nicht mehr anzeigen* auf der Erinnerung oder dieser Schalter schaltet sie endgültig aus, auch nach Updates).
- **Seitenleiste**, bei einem Aussehen, das eine hat (*Boréale*, *Nativ*): wie sie sich einklappt, und:
  - **Tabs in der Seitenleiste**: ein Schalter für jeden Tab außer *Heute* und *Optionen*, die immer bleiben. Aus verlässt der Tab sofort die Seitenleiste (und die Trennlinie darüber, wenn er der letzte seiner Gruppe war); seine Einstellungen und Daten bleiben erhalten, und die Glocke zählt weiterhin, was er enthält. Ein ausgeblendeter Tab, den eine Benachrichtigung, eine Abkürzung in *Heute* oder ein anderes Boréale-Homebrew öffnet, wird bis zum nächsten Start oder zur nächsten Änderung dieser Schalter angezeigt; *Start-Tab* auf einem ausgeblendeten Tab öffnet stattdessen *Heute*. Einstellung: `hidden_tabs` in [config.md](../config.md) (auf Englisch).

Während eine Wiederherstellung, ein Modul-Update, eine sigpatch-Bereinigung oder ein Import auf die SD-Karte schreibt, ist die HOME-Taste blockiert, und eine Aufforderung zum Schließen wartet auf das Ende des Schreibens, sodass die Karte nie halb beschrieben zurückbleibt.

Eine Einstellung, die eine Funktion prägt, steht bei ihr: Zusatzzeit in *Spielzeit*, das Wiederaktivieren des Jugendschutzes in *Schutz*, die Prüfung der Uhr in *Spielzeit › Netzwerkuhr*. Der Änderungsverlauf und die Sicherungen haben ihren Tab, [Sicherungen](#sicherungen--die-kopien-der-einstellungen-und-was-playguard-geändert-hat); wie es sich aktualisiert, *Erste Schritte* und *Protokolle und Berichte* sind in *Hilfe und Info*; die Fernverbindung, die Komponenten und die anderen Boréale-Homebrews in *Verbindungen*.

## Hilfe und Info

*[Im Simulator ausprobieren ›](https://guard.boreale.dev/simulator/?tab=about&utm_source=github&utm_medium=docs)*

### Version und Updates

- Oben seine Karte: das Logo, der Name, die Version.
- Das installierte PlayGuard, auf der Karte oben in *Hilfe und Info*: Version (in Bernstein, wenn eine neuere erschienen ist; Ⓐ auf der Karte öffnet ihre **Versionshinweise**).
- **Updates**: wann zuletzt gesucht wurde, oder die neuere Version, in Bernstein. Der Bildschirm hat *Nach Updates suchen* für sofort, *Täglich nach Updates suchen* beim Start und, wenn ein Store auf der SD-Karte ist, die beiden Zeilen darunter.
- *Aktualisieren mit*: in PlayGuard, das die Version herunterlädt, prüft, sich selbst ersetzt und neu startet, oder sphaira, Homebrew App Store oder von Hand (standardmäßig in PlayGuard; beim ersten Update nur gefragt, wenn die Einstellung leer ist). Die Übergabe an einen Store fragt nach der Geheimzahl wie eine Änderung (*PlayGuard mit der Geheimzahl schützen › Vor einer Änderung*), und immer, solange das Homebrew-Menü gesperrt ist: Ein Store startet jedes Homebrew. Aus dem Homebrew App Store oder dem App Store von sphaira installiert, ist der Store dort der empfohlene Weg, damit er die Version im Blick behält; wenn sein Katalog die neue Version noch nicht hat (er veröffentlicht eine nach einer Prüfung, oft ein paar Tage später), sagt PlayGuard das und bietet stattdessen an, direkt zu aktualisieren. *Eintrag im GitHub-Menü von sphaira* (standardmäßig ein) hält PlayGuard im Menü *GitHub* von sphaira, das jede Version hat, sobald sie erschienen ist: Damit verweist *Aktualisieren mit › sphaira* dorthin, ohne den Store zu fragen.
- *Bei der Installation eines Packs erhalten bleiben* (standardmäßig an; sichtbar, wenn AIO-Switch-Updater oder OQB-updater auf der SD-Karte ist): Die Installation eines Packs mit OQB-updater leert `/atmosphere/contents/` und würde die Module von PlayGuard löschen (den Agenten, das Rettungsmodul). PlayGuard trägt seine Module, seine Einstellungen und den gemeinsamen Ordner der Boréale-Homebrews in die Liste dessen ein, was diese Installer behalten (`/config/aio-switch-updater/preserve.txt`), beim Start und immer, wenn ein Modul installiert oder entfernt wird. Ihre eigenen Zeilen in dieser Datei werden nie geändert; ausgeschaltet werden nur die Zeilen entfernt, die PlayGuard hinzugefügt hat. Ein behaltenes Modul bleibt unverändert, wenn ein Pack Atmosphère ändert: Öffnen Sie danach PlayGuard und prüfen Sie, ob seine Module aktuell sind.
- Solange eine neuere Version bekannt ist, öffnet PlayGuard mit **PlayGuard X.Y.Z ist verfügbar** (ihr Datum und ihre Hinweise): *Aktualisieren*, oder *Später* für 1 Tag, 1 Woche oder höchstens 30 Tage.
- Die Versionshinweise sind die von PlayGuard selbst, auf demselben Bildschirm wie die von Atmosphère und hekate in *Konsole*: aus seinen GitHub-Releases, ein Tab pro Version (die installierte, die neueren, die älteren), jede mit ihren Highlights als Karten und allen Änderungen nach Thema sortiert, markiert als neu, verbessert oder behoben (die Chips darüber oder ZL und ZR wechseln von einem Thema zum anderen), auf der SD-Karte zum Offline-Lesen aufbewahrt (die der installierten Version sind auch in der App, für den Fall, dass noch nichts abgerufen wurde).
- Nach einem Update öffnet PlayGuard einmal mit **Neu in X.Y.Z** (dieselben Highlights, dann die QR-Codes).

### Hilfe & Diagnose

*Hilfe & Diagnose ›*, ein eigener Bildschirm:

- **Bericht senden…** (siehe [Einen Fehler melden](troubleshooting.md#einen-fehler-melden)); die Hilfe dazu (**ZL**) sagt, was gesendet wird.
- **Erste Schritte** öffnet die Anleitung erneut (mit einem Schritt *Smart-Geräte-App trennen*, solange sie verknüpft ist, einem Schritt *Alarm „Zeit ist um“ wieder einschalten*, solange er aus ist, einem Schritt *PlayGuard schützen*, sobald eine Geheimzahl festgelegt ist — die Wahl *PlayGuard mit der Geheimzahl schützen* —, und einem Schalter, damit sie beim Start nicht mehr erscheint).
- **Diagnosebericht exportieren** auf die SD-Karte.
- **GitHub-Konto**, mit dem ein Bericht gesendet wird: gezeigt, sobald Sie angemeldet sind, oder im Entwicklermodus. Eine Anmeldung gilt für alle Boréale-Apps der Konsole, und wer sich in einer abmeldet, meldet sich in allen ab.

*Protokolle und Berichte ›*, darunter: das Protokoll, was aufgezeichnet wird und wie viel davon bleibt.

### Entwickler

*Entwickler ›*, sobald der Entwicklermodus an ist (siebenmal Ⓨ auf *Hilfe und Info › Version*; der Schalter *Entwicklermodus* dort schaltet ihn aus). Der Modus gilt für alle Boréale-Apps der Konsole: Die anderen folgen bei ihrem nächsten Start. Ein eigener Bildschirm, in Abschnitten:

- **Entwickler**: *Entwicklermodus*, *Schreibschutzmodus* und das Installieren eines anderen Builds.
- **System**: die Firmware-, Atmosphère- und PlayGuard-Builds, wie PlayGuard gestartet wurde (eine Anwendung über einem Spiel oder über sein HOME-Symbol, oder ein Applet) und sein Datenordner.
- **Berichte**: der Diagnosebericht, Cache leeren und Protokolldateien löschen.
- **Messungen**: Spielzeit aufzeichnen, Bildstatistik, Hintergrundschein, Verschlüsselung und ihr Benchmark.
- **Firmware**: der Selbsttest der Konsole, der Vergleich des Spielzeit-Blocks, erneut der Firmware-Bildschirm und erneut die Migrationen. Siehe [Entwicklermodus](troubleshooting.md#entwicklermodus-eine-neue-firmware-untersuchen).

### Danksagungen

*Mitwirkende und Lizenz ›*: wer es gemacht hat, worauf es aufbaut, seine Lizenz und sein Quellcode als QR-Code, in einem Dialog. Dann, wie man **PlayGuard unterstützt** ([GitHub Sponsors](https://github.com/sponsors/JigSawFr), [Ko-fi](https://ko-fi.com/jigsawfr), als QR-Codes zum Scannen mit einem Handy) und ein kleines *Made in France* 🇫🇷.

## Sicher durch Design

**Das Spielzeitlimit sicher schreiben.** Die Konfiguration des Timers zu überschreiben, während er herunterzählt, bringt Atmosphère aus dem Gleichgewicht. Deshalb prüft PlayGuard zuerst den Zustand; ist der Timer aktiv, sagt die Bestätigung, dass der Jugendschutz vorübergehend aufgehoben wird — mit der gespeicherten Geheimzahl, **Sie müssen sie sich nicht merken**. Ein Druck hebt dann auf, prüft, dass das System das Aufheben wirklich meldet, schreibt und **aktiviert sofort wieder** (oder bietet es an, wenn *Nach einer Änderung automatisch wieder aktivieren* aus ist). Die Dienstschicht prüft den Zustand direkt vor dem Schreiben erneut, sodass kein Bildschirm die Schutzmaßnahme umgehen kann.

> [!CAUTION]
> Ein Limit unter der heute schon gespielten Zeit unterbricht das Spiel, sobald der Jugendschutz wieder aktiviert ist. Die Bestätigung sagt das, wenn es passieren würde.

**Keine Abstürze mehr mit 22.5.** `pctl:a`, der privilegierte Jugendschutzdienst, nimmt **nur eine einzige Sitzung** an. Ältere Builds der ursprünglichen App hielten sie offen, sodass die Geheimzahl-Abfrage des HOME-Menüs (oder das Geheimzahl-Applet) sie nicht bekam und Atmosphère abstürzen konnte. PlayGuard öffnet die Sitzung für jede Aktion und gibt sie sofort wieder frei; regelmäßige Aktualisierungen pausieren, während die App im Hintergrund ist. *(Diagnose durch [den Fork von anbingxi](https://github.com/anbingxi/NX-Pctl-Manager/tree/diag/fw22-5-readonly).)*

**Nichts läuft im Hintergrund.** Das Limit, die Geheimzahl, die Warnungen und die Unterbrechung sind die der Konsole; PlayGuard ändert nur ihre Einstellungen. Die optionale Fernverbindung läuft, solange PlayGuard geöffnet ist, oder ständig, sobald ihr optionaler Agent installiert ist, und führt einen Befehl genau wie eine auf der Konsole vorgenommene Änderung aus (dasselbe Aufheben und Wiederaktivieren, derselbe schreibgeschützte Modus und Verlauf); sie kann nie den Jugendschutz löschen, die Smart-Geräte-App trennen oder die Geheimzahl antasten.

## Was als Spielzeit zählt

Der Timer ist der der Konsole: PlayGuard liest ihn, es zählt selbst nichts. Was bekannt ist, und wie sicher ([parental-controls.md](../parental-controls.md#time-spent-and-time-left), auf Englisch, hat die Messungen):

| Situation | Zählt? | Wie sicher |
|---|---|---|
| Ein laufendes Spiel | Ja | Gemessen (22.0.0) |
| **Ein im HOME-Menü offen gelassenes Spiel** (im Hintergrund unterbrochen) | **Ja**: Schließen Sie es oder versetzen Sie die Konsole in den Standby-Modus | Von Eltern berichtet ([Arqade](https://gaming.stackexchange.com/questions/398954/)); passt zu den Messungen (die Konsole zählt, solange eine Anwendung offen ist) |
| Standby-Modus | Nein | Berichtet ([Arqade](https://gaming.stackexchange.com/questions/398954/)); von PlayGuard nicht gemessen |
| **PlayGuard über einem Spiel geöffnet** (als Anwendung) | **Ja**, als dieses Spiel | Gemessen (22.0.0): Öffnen Sie es mit dem Benutzer eines Elternteils, oder für einen kurzen Blick aus dem Album |
| **PlayGuard über einen Forwarder gestartet** (sein Symbol im HOME-Menü, ebenfalls eine Anwendung) | **Ja**, unter dem Namen des Symbols | Abgeleitet: eine Anwendung wie jede andere; von PlayGuard nicht gemessen |
| PlayGuard aus dem Album geöffnet (Applet-Modus) | Nein | Abgeleitet: Es ist keine Anwendung, und Zeit außerhalb von Anwendungen schien nicht zu zählen |
| Während der Jugendschutz vorübergehend aufgehoben ist (auch die Pause von PlayGuard, solange Sie darin sind) | Vielleicht nicht | Nicht gemessen: noch offen |
| Nachdem die Uhr geändert wurde | Der Tag beginnt neu; nach einem Sprung zurück hält die Zählung an, bis die Uhr die alte Uhrzeit überschreitet | Beobachtet (22.0.0); *Heute* sagt, wenn die Konsole nicht zählt |
