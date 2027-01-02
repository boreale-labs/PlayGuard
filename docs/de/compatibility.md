<!-- translated from docs/compatibility.md, sha256 a0d2ce244742 -->
# Kompatibilität

Unterstützte Firmware, Atmosphère und Launcher, emuMMC und sysMMC, und wie PlayGuard sich mit einem Ersatz-Sysmodul vergleicht. Zurück zum [README](../../README.md).

## Unterstützte Versionen

**Auf einer Konsole getestet** — PlayGuard lief auf diesen:

- **Firmware 23.6.0** — Atmosphère 1.12.x
- **Firmware 23.0.1** — Atmosphère 1.12.1
- **Firmware 22.0.0, 22.1.0, 22.5.0** — Atmosphère 1.11.x
- hbmenu, sphaira und der Homebrew App Store

**Sollte funktionieren, ungetestet** — nichts in PlayGuard schließt diese aus, aber noch niemand hat sie gemeldet ([Berichte willkommen](https://github.com/boreale-labs/PlayGuard/discussions/categories/console-reports)). Jede Firmware braucht ein Atmosphère, das sie startet: das angegebene oder ein neueres. Die Kompatibilitätsseite der Website zeigt diese Berichte zusammen mit denen auf PlayGuards [Bivouac-Seite](https://bivouac.boreale.dev/app/playguard/).

- **Firmware 23.0.0** — Atmosphère 1.12.0. Dieselben Befehle wie 23.0.1 in der Tabelle von [switchbrew](https://switchbrew.org/wiki/Parental_Control_services) (auf Englisch).
- **Firmware 21.0.0 → 21.2.0** — Atmosphère 1.10.x. Alle Funktionen.

**Vor 21.0.0 alles außer dem Timer** — Einschränkungen, Geheimzahl, vorübergehendes Aufheben, Aktivität, Netzwerkuhr, Smart-Geräte-App und Verlauf funktionieren. Der Einstellungsblock des Timers (0x44 Bytes) hat diesen Aufbau erst seit 21.0.0, daher schaltet PlayGuard aus, was darin liegt: die Tageslimits, den Gute-Nacht-Alarm, die Zusatzzeit und *Alle Spiele sperren*.

- **Firmware 20.0.0 → 20.5.0** — Atmosphère 1.9.x
- **Firmware 19.0.x** — Atmosphère 1.8.0
- **Firmware 18.0.0 → 18.1.0** — Atmosphère 1.7.x
- **Firmware 17.0.x** — Atmosphère 1.6.x
- **Firmware 16.0.0 → 16.1.0** — Atmosphère 1.5.x
- **Firmware 15.0.x** — Atmosphère 1.4.x
- **Firmware 14.x** — Atmosphère 1.3.x
- **Firmware 13.x** — Atmosphère 1.1.0 → 1.2.6
- **Firmware 12.x und älter** — Atmosphère 1.0.0 und älter

PlayGuard prüft, dass Atmosphère läuft, nicht welche Version: Was zählt, ist die Firmware, die es startet. *Konsole* zeigt beides.

## Gut zu wissen

### Launcher

Empfohlen ist das Starten über ein Spiel (Title Override). Die App sagt, ob sie als Anwendung (über einem Spiel oder über ihren eigenen Forwarder im HOME-Menü) oder als Applet (Album) läuft. Über einem Spiel zählt die Konsole die Zeit in PlayGuard als die dieses Spiels. In der Aktivität geht sie an den Benutzer, der beim Start gewählt wurde: Öffnen Sie es mit dem Benutzer eines Elternteils, nicht mit dem eines Kindes. Der Timer ist der der Konsole, für jeden Benutzer derselbe: Er zählt diese Zeit, egal wer PlayGuard geöffnet hat, außer der Timer ist aus oder die Geheimzahl hat den Jugendschutz pausiert ([Details](features.md#die-geheimzahl-pausiert-den-jugendschutz-solange-sie-in-playguard-sind)).

### Ersatz-HOME-Menüs

Das HOME-Menü prüft die Grenzen der Konsole, bevor ein Spiel startet, also muss ein Ersatz-HOME-Menü das ebenfalls tun. [SwitchU](https://github.com/PoloNX/SwitchU) tut es ab Version 1.4.2: Sein Autor hat es mit PlayGuard getestet, und es beachtet die Spielzeitgrenzen, die Einschränkungen beim Starten und Fortsetzen, die Freigabe durch ein Elternteil mit der PIN und die Sperre, wenn die Zeit abgelaufen ist. Andere Ersatzmenüs wurden nicht getestet ([Berichte willkommen](https://github.com/boreale-labs/PlayGuard/discussions/categories/console-reports)).

### Nintendo Switch 2

Experimentell, ab 1.5.0, und weit weniger erprobt als auf einer Switch: Bewahre eine Kopie deiner SD-Karte auf. Die Releases enthalten `playguard-switch2.zip` für eine Switch 2 mit kaiHEN; Atmosphère gibt es dafür nicht. Sie schreibt wie auf einer Switch 1, ohne Entwicklermodus: die PIN (auf dem Bildschirm der Konsole), die Stufe und ihre Beschränkungen, die Spielzeit, Zusatzzeit, Befehle aus der Ferne und das Löschen der Altersbeschränkungen. Die Uhr der Konsole, das Trennen der Handy-App und das Entfernen von Spielen gibt es dort nicht. Ein Testprogramm hat die meisten dieser Schreibvorgänge mit Firmware 23.0.1 geprüft; die von PlayGuard selbst wurden auf keiner Konsole geprüft, und bei anderer Firmware fragt es vor dem Schreiben. Nichts zu Atmosphère (seine Versionen, Signatur-Patches, Forwarder, DNS-Umleitung) wird dort geprüft oder angezeigt. *Verbindungen › Boreale Link* installiert, startet, stoppt und entfernt den Agenten dort als kaiHEN-Plugin; Pulka bringt dasselbe Plugin mit und zeigt denselben Bildschirm, und keine der beiden Apps überschreibt eine neuere Kopie mit ihrer eigenen. Er braucht kaiHEN 1.0.0 oder neuer (ouncebrew/kaihen): Unter einem älteren sagt er das, oder er bittet, die Konsole neu zu starten, wenn die Karte bereits aktuell ist, und der Rest von PlayGuard funktioniert weiter. Auch er wurde nicht auf einer Konsole ausprobiert. Auf einer Switch 2 kann der Agent dort außerdem kurz einen Hinweis über dem Spiel zeigen (noch 10 Minuten, Zeit hinzugefügt, Limit oder Schlafenszeit bei ausgeschaltetem Alarm): standardmäßig aus, einzuschalten im Bildschirm des Agenten und noch nicht auf einer Konsole getestet. Sein gemeinsam genutzter Agent ist ein kaiHEN-Plugin, das mit kaiHEN startet, was sich in seinem Bildschirm abschalten lässt. Im Entwicklermodus bietet *Verbindungen › Komponenten* außerdem die Switch-2-Version des Messwerkzeugs von Boréale an; weder der Switch-Agent noch das Wiederherstellungsmodul werden dort aufgeführt. Bleibt die Konsole beim Start von kaiHEN hängen, löschen Sie den Ordner `kaihen/plugins/boreale-link/` von der SD-Karte oder legen Sie wieder eine leere Datei `flags/manual.flag` hinein.

### Neuere Firmware

Oberhalb der neuesten auf einer Konsole getesteten Firmware öffnet PlayGuard **schreibgeschützt** und prüft, ob eine neuere Version sie unterstützt. Wenn ja, bietet es ein Update an (in PlayGuard selbst, über sphaira oder den Homebrew App Store). Sonst wählen Sie: schreibgeschützt, schreibgeschützt mit den Entwicklerwerkzeugen (um die Firmware zu untersuchen) oder alle Funktionen auf eigene Gefahr. Die Wahl kann für diese Firmware und App-Version gemerkt werden; *Konsole › Kompatibilität* bringt den Bildschirm zurück. Dieser Bildschirm zählt auch die Berichte anderer Spieler zu dieser Firmware und diesem Konsolenmodell (wie viele melden, dass es funktioniert, mit oder ohne geänderte Einstellung der Altersbeschränkungen, wie viele Probleme hatten): Sie informieren nur und schalten nichts frei. Sie werden beim Öffnen des Bildschirms aus einer Datei auf GitHub gelesen; ohne Verbindung sagt der Bildschirm das, und alles andere funktioniert wie gewohnt.

**Bestätigte Firmware.** Melden genug Spieler, dass das Ändern einer Jugendschutz-Einstellung auf einer neueren Firmware funktioniert, ohne einen Fehlschlag, kann der Autor von PlayGuard sie für dieses Konsolenmodell in eine öffentliche [Liste bestätigter Firmwares](../../validated-firmware.json) aufnehmen. Bei jedem Start auf einer neueren Firmware liest PlayGuard diese Liste von GitHub (auf der Konsole wird nichts gespeichert): Steht Ihre Firmware darauf, für Ihre PlayGuard-Version oder eine ältere, sind alle Funktionen wie auf einer geprüften Firmware verfügbar, ohne den Bildschirm. Eine Wahl, die PlayGuard sich merken sollte, gilt weiter. Ohne Verbindung oder wenn die Liste nicht gelesen werden kann, ist PlayGuard schreibgeschützt und Sie wählen, wie oben. Eine aus der Liste entfernte Firmware ist beim nächsten Start wieder schreibgeschützt; bis dahin arbeitet der Agent so weiter, wie PlayGuard ihn zuletzt eingestellt hat.

### emuMMC und sysMMC

Jede hat ihren eigenen Jugendschutz, und PlayGuard sieht nur den des Systems, auf dem es läuft. Auf emuMMC sagen *Konsole* und *Erste Schritte* das; auf sysMMC ebenfalls, wenn eine emuMMC auf der SD-Karte eingerichtet ist. Stellen Sie den Jugendschutz auf beiden ein oder blenden Sie das Bootmenü von hekate aus, damit ein Kind nicht das andere System wählen kann. PlayGuard hält Verlauf, Sicherungen und Zustand jedes Systems getrennt (die sysMMC und die emuMMC, in `nand/`); die Einstellungen und Profile sind gemeinsam.

### Kann die Konsole dadurch gesperrt werden?

PlayGuard kontaktiert nie Nintendo: Online erreicht es nur öffentliche Zeitserver, GitHub (Berichte anderer Spieler zu einer neueren Firmware, Updates und die Berichte, die Sie senden), switchbrew (die neueste Firmware und ihre Versionshinweise) und das CDN des Homebrew App Store, `switch.cdn.fortheusers.org` (die Version von PlayGuard, die er anbietet). Gesperrt werden Konsolen, deren Custom Firmware oder emuMMC sich mit Nintendo verbindet ([switchbrew-FAQ](https://switchbrewdocs.readthedocs.io/en/latest/faq.html), auf Englisch). Eine Sperre wegen Änderungen am Jugendschutz oder an der Uhr ist nicht dokumentiert; eine Garantie ist das nicht.

### Eine Konsole ohne Internet

Genau dafür ist PlayGuard da, und der Timer braucht trotzdem eine Netzwerkuhr, die gestellt wurde. Ohne Zeitserver, den es fragen kann, bietet *Spielzeit › Netzwerkuhr › Zeitabweichung messen* an, sie stattdessen auf die Konsolenuhr zu stellen: Prüfen Sie zuerst die Konsolenuhr, mit *Uhr mithilfe des Internets synchronisieren* aus, und schalten Sie diese Einstellung erst danach ein (siehe [Netzwerkuhr](features.md#kein-server-antwortet)).

### Benachrichtigungen auf dem Handy

Seit 22.0.0 kann eine Konsole, die noch mit der Smart-Geräte-App verknüpft ist, den Elternteil benachrichtigen, wenn die Geheimzahl an der Konsole eingegeben wird ([switchbrew](https://switchbrew.org/wiki/22.0.0), auf Englisch). Ob das Aufheben durch PlayGuard das auslöst, ist unbekannt.

## Warum PlayGuard

Kinder lieben Videospiele, und Videospiele bedeuten Bildschirme: Ein Limit gehört dazu, wenn man sich um sie kümmert. Auf einer unveränderten Switch hat sich die App von Nintendo darum gekümmert. Sobald die Konsole eine Custom Firmware nutzt, öffnet sich eine ganz neue Welt — und der Jugendschutz fällt weg, weil die App die Konsole nicht mehr erreicht. Zu wissen, wie lange sie gespielt haben, ein Limit festzulegen, das Spiel ohne Streit und ohne ein weiteres „noch fünf Minuten“ zu beenden, wurde schwierig.

Die wenigen Werkzeuge, die es gab, erfüllten den Zweck nicht: Aktivitätsberichte, die kaum gepflegt und wenig detailliert waren, ein Jugendschutz, der grob und unfertig war. Und ich wollte auch keinen selbstgebauten Ersatz und kein Sysmodul, das ständig im Hintergrund läuft. Die Idee war, **den Jugendschutz der Konsole so weit wie möglich wiederzuverwenden**, mit allem, was er schon kann — das Limit, die Geheimzahl, die Warnungen, die Unterbrechung — und seine Einstellungen zurück auf die Konsole zu bringen. Das ist PlayGuard.

Die Jugendschutzfunktionen der Konsole selbst zu steuern, öffnet auch die Tür zu viel mehr: die Spielzeit an einen Server zu Hause melden, Befehle von ihm annehmen, Home Assistant, Automatisierungen. Der erste Schritt ist da, eine optionale Verbindung zu Home Assistant über MQTT ([Anleitung](../home-assistant.md), auf Englisch); wohin es als Nächstes gehen könnte, steht im [Horizont der Roadmap](../../ROADMAP.md#horizon) (auf Englisch).

## PlayGuard oder ein Ersatz-Sysmodul?

PlayGuard steuert den in die Konsole eingebauten Jugendschutz (den Dienst `pctl`), offline. Der andere Ansatz ersetzt ihn durch ein Sysmodul, zum Beispiel [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl) (ein Sysmodul und ein Tesla- / Ultrahand-Overlay).

| | PlayGuard | Ein Ersatz-Sysmodul |
|---|---|---|
| **Spielzeitlimit** | Eines für die Konsole (der eigene Timer der Konsole) | Eines pro Benutzerkonto |
| **Geheimzahl, Warnungen, Unterbrechung** | Die der Konsole | Seine eigenen |
| **Im Hintergrund** | Nichts (das optionale Wiederherstellungs-Sysmodul wirkt nur beim Start, wenn eine Datei `RESCUE` es verlangt; der Agent der Verbindung zu Home Assistant, ebenfalls optional, läuft nur, wenn er installiert ist) | Ein Sysmodul, ab dem Start |
| **Nach einem Firmware-Update** | Der Jugendschutz der Konsole funktioniert weiter; PlayGuard öffnet schreibgeschützt, bis eine Version die Firmware unterstützt | Der Jugendschutz hängt davon ab, dass das Sysmodul weiter funktioniert |
| **Von der SD-Karte gelöscht** | Die Limits bleiben auf der Konsole | Der Jugendschutz verschwindet mit ihm |

**Brauchen Sie für jedes Kind ein anderes Limit?** Wählen Sie ein Ersatz-Sysmodul — der Timer der Konsole hat ein Limit für die ganze Konsole. Sonst behält PlayGuard den Jugendschutz von Nintendo und bringt nur seine Einstellungen auf die Konsole.
