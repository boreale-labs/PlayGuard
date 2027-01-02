<!-- translated from docs/nintendo-app.md, sha256 17f0af417941 -->
# Van de app van Nintendo overstappen

PlayGuard is ouderlijk toezicht voor een gemodde Nintendo Switch (Atmosphère), zonder telefoon en zonder Nintendo-account: een dagelijkse limiet op de speeltijd en een pincode, ingesteld op de console zelf.

Een gemodde console wordt meestal weggehouden van de servers van Nintendo, dus de app [Nintendo Switch Parental Controls](https://apps.apple.com/app/id1190074407) kan hem niet meer bereiken. PlayGuard stuurt hetzelfde ouderlijk toezicht aan, dat in de console is ingebouwd: de console handhaaft de limiet en de pincode zelf, en er draait niets op de achtergrond. Deze pagina is voor PlayGuard 1.4.0 en een console met Atmosphère; er is geen versie voor de Switch 2.

## Voordat je begint

Is de console nog gekoppeld aan de app van Nintendo, ontkoppel die dan met *Beveiliging › Smartphone-app ontkoppelen…*. Anders overschrijft de volgende synchronisatie wat je in PlayGuard hebt ingesteld.

Op een tweedehands gekochte console kan nog een pincode staan die je niet kent: zie [Buitengesloten?](troubleshooting.md#buitengesloten).

## Wat je terugvindt

| In de app van Nintendo | In PlayGuard |
|---|---|
| Een dagelijkse limiet, elke dag dezelfde of één per dag | *Speeltijdtimer* |
| Vandaag meer tijd, of vandaag niet meer spelen | *Extra tijd vandaag* en *Vandaag niet meer spelen* |
| Alleen een alarm, of de game onderbreken als de tijd om is | *Speeltijdtimer › Als de tijd om is* |
| Bedtijdalarm | *Speeltijdtimer*, elke dag of per dag van de week |
| Leeftijdsclassificatie, beperkingsniveau, berichten plaatsen en communicatie | *Beperkingen* |
| Welke games zijn gespeeld, en hoe lang | *Activiteit*, per game en per gebruiker, met export |
| De pincode voor ouderlijk toezicht | *Beveiliging* |

## Wat anders is

- Alles wordt op de console ingesteld, met de controller. PlayGuard heeft geen eigen telefoonapp.
- [Home Assistant](../home-assistant.md) is optioneel: op je thuisnetwerk kan het de speeltijd tonen en extra tijd of nieuwe limieten sturen.
- Het tijdstip waarop na bedtijd weer gespeeld mag worden, is voor elke dag hetzelfde.
- PlayGuard biedt geen uitzonderingen voor één game, geen geschiedenis van ingevoerde pincodes en geen maandrapport.

## Instellen

1. [Installeer PlayGuard](install.md) via de Homebrew App Store of met de hand.
2. Open het boven een game, met de gebruiker van een ouder, en volg de [eerste stappen](getting-started.md).
3. Controleer de netwerkklok als PlayGuard daarom vraagt: de speeltijdtimer heeft de juiste tijd nodig om te tellen.
