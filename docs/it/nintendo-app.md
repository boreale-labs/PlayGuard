<!-- translated from docs/nintendo-app.md, sha256 17f0af417941 -->
# Arrivi dall'app di Nintendo?

PlayGuard è un filtro famiglia per una Nintendo Switch modificata (Atmosphère), senza telefono e senza Nintendo Account: un limite giornaliero di tempo di gioco e un PIN, impostati direttamente sulla console.

Di solito una console modificata viene tenuta lontana dai server di Nintendo, quindi l'app [Filtro famiglia per Nintendo Switch](https://apps.apple.com/app/id1190074407) non può più raggiungerla. PlayGuard gestisce lo stesso filtro famiglia, quello integrato nella console: è quindi la console ad applicare il limite e il PIN, e niente resta in esecuzione in background. Questa pagina vale per PlayGuard 1.4.0 e una console con Atmosphère; non esiste una versione per Switch 2.

## Prima di iniziare

Se la console è ancora collegata all'app di Nintendo, scollegala con *Sicurezza › Scollega l'app Filtro famiglia*. Altrimenti la sua prossima sincronizzazione sovrascrive ciò che imposti in PlayGuard.

Una console comprata usata può avere ancora un PIN che non conosci: vedi [Console bloccata?](troubleshooting.md#console-bloccata).

## Cosa ritrovi

| Nell'app di Nintendo | In PlayGuard |
|---|---|
| Un limite giornaliero di tempo di gioco, uguale ogni giorno o uno per giorno | *Tempo di gioco* |
| Più tempo oggi, o basta giocare per oggi | *Tempo extra oggi* e *Basta giocare per oggi* |
| Solo avviso, o gioco sospeso, quando il tempo è scaduto | *Tempo di gioco › Quando il tempo è scaduto* |
| Avviso dell'ora di andare a letto | *Tempo di gioco*, ogni giorno o per giorno della settimana |
| Classificazione per età, livello di limitazioni, pubblicazione e comunicazione | *Limitazioni* |
| Quali giochi sono stati usati, e per quanto | *Attività*, per gioco e per utente, con esportazione |
| Il PIN del filtro famiglia | *Sicurezza* |

## Cosa cambia

- Si imposta tutto sulla console, con il controller. PlayGuard non ha un'app per telefono.
- [Home Assistant](../home-assistant.md) è facoltativo: sulla tua rete di casa può mostrare il tempo di gioco e inviare tempo extra o nuovi limiti.
- L'ora dalla quale si può di nuovo giocare dopo l'ora di andare a letto è la stessa tutti i giorni.
- PlayGuard non offre eccezioni per un singolo gioco, una cronologia degli inserimenti del PIN né un rapporto mensile.

## Configuralo

1. [Installa PlayGuard](install.md) dall'Homebrew App Store o a mano.
2. Aprilo sopra un gioco, con l'utente di un genitore, e segui i [primi passi](getting-started.md).
3. Controlla l'orologio di rete quando PlayGuard te lo chiede: al timer serve l'ora giusta per contare.
