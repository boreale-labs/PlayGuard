<!-- translated from docs/parental-controls.md, sha256 01167f7a9516 -->
# Comment fonctionne le contrôle parental de la Switch

PlayGuard est un contrôle parental pour une Nintendo Switch modée (Atmosphère), sans téléphone ni compte Nintendo : une limite de temps de jeu par jour et un PIN, réglés sur la console. Cette page est la référence technique qui le sous-tend.

Ce que PlayGuard sait du service de contrôle parental de la console (`pctl`), du
minuteur de jeu et des horloges qui l'entourent : ce que disent les références
publiques, et ce qui a été trouvé sur le matériel pendant le développement de
PlayGuard. La page est faite pour grandir : chaque rapport de diagnostic qui
apprend quelque chose de nouveau devrait finir ici.

Chaque fait indique son degré de certitude :

- **vérifié** : vu sur une console, avec le firmware sur lequel il a été vu ;
- **observé** : vu dans des rapports de diagnostic, cohérent, mais pas essayé de toutes les façons ;
- **déduit** : tiré de la structure ou d'autres faits, pas testé directement ;
- **inconnu** : encore ouvert. Un rapport de diagnostic qui y répond est bienvenu.

Le code fait référence pour les détails : `library/boreale-link/modules/playguard/core/pctl_ops.c` (table des
commandes, gestion de la session), `library/boreale-link/modules/playguard/core/pure.h` (le bloc du minuteur),
`library/boreale-link/modules/playguard/core/time_ops.h` (horloges), `sysmodule/rescue/source/main.c` (récupération).
Référence publique : [switchbrew, Parental Control services](https://switchbrew.org/wiki/Parental_Control_services).

## Le service et sa session

- PlayGuard tourne sous Atmosphère, où le `pctlInitialize` de libnx aboutit à
  une session privilégiée `pctl:a` / `pctl:s`. Les commandes privilégiées
  (réglages, PIN, écritures du minuteur) ne fonctionnent que là.
- `pctl:a` n'accepte **qu'une seule session**. La garder pendant que le système
  la veut (la demande de PIN du menu HOME, l'applet `pctlauth`) rendait
  Atmosphère instable (vérifié, 22.5.0). PlayGuard ouvre donc une session, fait
  un travail et la referme, à chaque fois, y compris en cas d'erreur.
- L'applet du PIN (`pctlauth`, qui sert à enregistrer, changer ou demander le
  PIN) ouvre sa propre session privilégiée : celle de PlayGuard doit d'abord
  être fermée.
- Une requête mal formée fait abandonner la session au service (`0xF601`) : la
  commande suivante en exige une neuve (`pctl_ops_reinit`).

## Restrictions

| Commande | Quoi | Notes |
|---|---|---|
| 1031 `IsRestrictionEnabled` | contrôle parental activé | `false` tant qu'aucun PIN n'est réglé (observé, 22.0.0) |
| 1032 / 1033 `Get/SetSafetyLevel` | 0 aucun, 1 personnalisé, 2 jeune enfant, 3 enfant, 4 adolescent | |
| 1034 `GetSafetyLevelSettings(level)` | ce que restreint un niveau prédéfini | 22.0.0 : niveau 2 → âge 7, sns 1, comm 1 ; niveau 3 → 12, 1, 1 ; niveau 4 → 16, 0, 0 (observé) |
| 1035 / 1036 `GetCurrentSettings` / `SetCustomSafetyLevelSettings` | 3 octets : âge de classification, publication sur les réseaux restreinte, communication libre restreinte | 1036 ne s'applique qu'au niveau personnalisé |
| 1037 / 1038 `Get/SetDefaultRatingOrganization` | organisme de classification, < 13 | 6 est PEGI sur une console européenne (observé) |
| 1039 / 1044 liste des applications à communication libre | nombre, puis entrées de 16 octets | entrée : ID d'application (u64, LE), puis `01` et sept zéros (observé) ; le sens du `01` est inconnu |
| 1062 / 1063 restriction de la vision stéréoscopique (3D) | bool | suit le déverrouillage temporaire : `false` tant qu'il est déverrouillé, `true` une fois reverrouillé (observé, 22.0.0) |
| 1903 / 1904 liste des applications exemptées (debug) | nombre, puis entrées | toujours vide jusqu'ici |
| 1406 `GetSettingsLastUpdated` | heure POSIX | **échoue toujours avec `0x0001188E`** sur la console de test (observé, 22.0.0 et 23.0.1) ; la cause est inconnue |
| 1403 `IsPairingActive` | application mobile associée | |
| 1043 `DeleteSettings` | efface le PIN et toutes les restrictions | **irréversible** |
| 1941 `DeletePairing` | dissocie l'application mobile | |
| 1601 / 1602 / 1603 | | renvoient `0x00010A8E` sur une console normale : inutilisables (le sysmodule 22.5.0 renvoie ce code quand il manque à la session un bit de capacité, d'après la rétro-ingénierie de [NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)) |

## PIN et déverrouillage temporaire

- 1206 `GetPinCodeLength` : 0 signifie aucun PIN.
- 1208 `GetPinCode` : le PIN revient dans un **tampon pointeur HIPC**
  (`SfBufferAttr_HipcPointer`), terminé par NUL. PlayGuard ne journalise ni ne
  rapporte jamais son contenu.
- 1201 `UnlockRestrictionTemporarily` (vérifié, 22.1.0), deux pièges :
  - le tampon doit être un tampon pointeur HIPC ; un tampon map-alias, ou pas de
    tampon, fait abandonner la session au service (`0xF601`) ;
  - le PIN doit être passé terminé par NUL (`length + 1` octets) ; les seuls
    chiffres sont refusés avec `0xF80E`.
  - D'après le sysmodule 22.5.0, par rétro-ingénierie de
    [NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md) :
    sa vérification du PIN répond `0x0000F08E` (2142-0120) pour un PIN erroné ou
    qui ne fait pas de 4 à 8 chiffres, et `0x0001088E` (2142-0132) quand aucun
    PIN n'est enregistré. PlayGuard nomme les deux, pas encore vérifiés sur une
    console.
- 1006 `IsRestrictionTemporaryUnlocked` confirme le déverrouillage. 1201 peut
  réussir alors que 1006 lit encore `false` : PlayGuard vérifie, et reverrouille
  avec 1007 `RevertRestrictionTemporaryUnlocked` quand il ne peut pas trancher.
- Pendant un déverrouillage temporaire, 1453 `IsPlayTimerEnabled` lit `false`
  (observé, 22.0.0).
- Un redémarrage de la console met fin à un déverrouillage temporaire : la
  console revient verrouillée, avec ou sans PlayGuard (observé, 23.0.1).
- L'enregistrement ou le changement du PIN passe par l'applet `pctlauth` ; la
  commande directe `SetPinCode` est refusée.
- Le sysmodule de récupération utilise la même séquence 1208 → 1201 au
  démarrage, sans applet ni écran, il fonctionne donc même quand le minuteur
  bloque tous les programmes.

## Le minuteur de jeu

### Commandes

| Commande | Quoi | Notes |
|---|---|---|
| 1453 `IsPlayTimerEnabled` | minuteur activé | `true` même avec un bloc entièrement à zéro et sans PIN ; `false` pendant un déverrouillage temporaire (observé, 22.0.0) |
| 1455 `IsRestrictedByPlayTimer` | le minuteur bloque le jeu en ce moment | reste `false` au-delà de la limite quand la console ne fait qu'avertir (`ALARM`) ; `true` au-delà quand elle suspend, même pendant un déverrouillage temporaire (observé, 2026-10-14) |
| 1454 `GetPlayTimerRemainingTime` | TimeSpan, **nanosecondes**, signé | la limite du jour moins le temps passé ; 0 quand le jour n'a pas de limite ; **sous 0** une fois joué plus que la limite (la console ne fait qu'avertir, ou contrôle parental déverrouillé) : moins le temps en dépassement, 1454 + 1952 valant toujours la limite (observé, 22.0.0, 2026-10-14 : -224 s et 224 s un jour à 0 minute) |
| 1952 `GetPlayTimerSpentTimeForTest` | TimeSpan, nanosecondes | temps passé aujourd'hui, voir plus bas |
| 1459 `GetPlayTimerRemainingTimeDisplayInfo` [20.0.0+] | 0x20 octets | structure connue en partie, voir plus bas |
| 1458 / 1953 alarme désactivée (lecture / réglage pour debug) | bool | tant qu'il est actif, l'alarme « temps écoulé » ne s'affiche pas |
| 1451 / 1452 `Start/StopPlayTimer` | | |
| 1954 `IsBedtimeAlarmEnabled` [18.0.0+] | bool | le coucher du jour |
| 1956 / 1957 heure / minute de l'alarme du coucher [18.0.0+] | u8 chacun | |
| 1958 / 1959 heure / minute « de nouveau permis » du coucher [20.0.0+] | u8 chacun | |
| 1960 `GetExtraPlayingTimeForDebug` [20.0.0+] | | toujours 0 jusqu'ici |
| 145601 `GetPlayTimerSettings` | 0x44 octets [taille 21.0.0+] | le bloc ci-dessous |
| 195101 `SetPlayTimerSettingsForDebug` | 0x44 octets | écrit le bloc |
| 1460 `GetWatcherStatusDisplayInfo` [23.0.0+] | en entrée 1 octet, en sortie 0x18 octets | avec 0 : les 0x18 premiers octets de 1459 (observé, 23.0.1) ; le reste de sa structure et son entrée sont inconnus |

**N'appelez jamais 1456 ni 1951** : ce sont les « anciennes » variantes de
18.0.0–20.5.0, et elles ferment la session à partir de 21.0.0.

### Écrire sans risque

Écrire les réglages pendant que le minuteur décompte déstabilise Atmosphère.
Chaque écriture du minuteur par PlayGuard relit 1453 / 1455 / 1006 dans sa propre
session juste avant d'écrire, et refuse tant que le minuteur est activé ou
restreint et qu'il n'y a pas de déverrouillage temporaire.

Sans PIN enregistré, 195101 n'écrit rien et répond quand même OK (le sysmodule
22.5.0, d'après la rétro-ingénierie de
[NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)) :
les écritures de la limite, du coucher et de « quand le temps est écoulé » lisent
d'abord 1206 et refusent avec « no PIN » (un 1206 illisible laisse l'écriture se
faire ; sa relecture détecte quand même une écriture sautée). Le même sysmodule
répond `0x00010E8E` (2142-0135) tant que son gestionnaire de réglages n'est pas
encore prêt.

### Le bloc des réglages (145601 / 195101)

0x44 octets : quatre octets de mode, la règle quotidienne et sept jours de 8
octets, du dimanche au samedi.

```
offset  size  field
0x00     4    modes
0x04     8    daily rule (timerMode DAILY)
0x0C     8    Sunday
0x14     8    Monday
 ...
0x3C     8    Saturday
```

L'en-tête, d'après le sysmodule `pctl` 22.5.0 par rétro-ingénierie de
[NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)
(la table des champs de son propre fichier de réglages, `enabled`, `mode`,
`weekUsed`, puis les règles, et les noms que le sérialiseur de synchronisation
avec le serveur donne aux octets 1 et 2). Il correspond à tous les blocs vus par
PlayGuard (`01 01 01 00`) ; l'octet `01` à `0` (`ALARM`) a été vérifié sur une
console (2026-10-14), `DAILY` pas encore :

| Octet | Observé | Sens |
|---|---|---|
| `00` | `01` | `enabled` : pctl l'efface à une écriture 195101, et ne le remet que quand l'horloge réseau donne l'heure |
| `01` | `01` | `restrictionMode` : `0` `ALARM` (un simple avertissement), `1` `FORCED_TERMINATION` (le logiciel est suspendu) |
| `02` | `01` | `timerMode` : `0` `DAILY` (la règle quotidienne, tous les jours), `1` `EACH_DAY_OF_THE_WEEK` (les sept jours) |
| `03` | `00` | réservé |
| `04..0B` | `00 00 00 06 00 00 00 00` | la règle quotidienne, au format d'un jour. Son `06` (octet `07`) reste dans le bloc « éteint », mais on l'a vu passer à `00` alors que les limites étaient conservées (observé, 22.0.0, entre 20:10 et 20:44 le 2026-10-09 ; ce qui l'a changé est inconnu) |

Ce que PlayGuard en fait (`library/boreale-link/modules/playguard/core/pure.c`) : en mode `DAILY`, les limites
et couchers affichés sont ceux de la règle quotidienne, pour tous les jours (la
console ignore les sept jours). Une écriture qui modifie un tel bloc le fait
d'abord passer en `EACH_DAY_OF_THE_WEEK`, chaque jour recevant la règle
quotidienne (des jours entièrement à zéro quand rien n'y est activé), de sorte que
la console fait comme avant, à la modification près ; réécrire ce qui a été lu le
laisse tel quel. `restrictionMode` est conservé tel que lu par ces écritures ;
*Temps de jeu › Quand le temps est écoulé* l'affiche et le change, le seul octet
`01`, une fois une limite ou un coucher réglé (le bloc « éteint » est tout à
zéro, et la limite suivante lui donne le `01 01 01 00` observé). L'écriture est
relue, et le bloc remis en place quand la console ne la garde pas.

La lecture octet par octet d'un vrai bloc se trouve sous
[Lire un rapport de diagnostic](#lire-un-rapport-de-diagnostic).

Un jour (8 octets) :

| Octet | Champ | État |
|---|---|---|
| +0 | coucher activé | **vérifié, 22.0.0** |
| +1, +2 | heure, minute de l'alarme du coucher | **vérifié, 22.0.0** |
| +3, +4 | jeu de nouveau permis, heure, minute (06:00 par défaut) | **vérifié, 22.0.0** |
| +5 | indicateur « ce jour a une limite » | vérifié |
| +6, +7 | limite de ce jour en minutes, u16 LE | **vérifié, 22.0.0** |

- Un jour sans limite : indicateur 0, minutes 0. Un jour avec l'indicateur activé
  et 0 minute est une vraie **limite de 0 minute** : pas de jeu ce jour-là.
  PlayGuard l'écrit pour un jour réglé à 0.
- Tout à zéro sauf l'octet `07` de l'en-tête (`06`) : ni limite ni coucher.
  PlayGuard écrit tout à zéro pour « aucune limite aucun jour », le seul bloc
  « éteint » qu'on a vu fonctionner. 1453 lit toujours `true` avec ce bloc
  (observé, 22.0.0).
- Les octets du coucher correspondent aux réglages quotidiens de l'application
  mobile (`timeToPlayInOneDay`, `bedtime.enabled`, `endingTime`,
  `startingTime`). Vérifié en 22.0.0 (2026-10-14) : avec 22:30, jeu de nouveau
  permis à 09:00, réglés par PlayGuard, chaque jour lit `01 16 1E 09 00`
  (activé, 22, 30, 9, 0) et 1954 / 1956 / 1957 / 1958 / 1959 indiquent activé,
  22:30 et 09:00. Une écriture du coucher est tout de même vérifiée contre 1954 /
  1956 / 1957 et annulée quand la console n'est pas d'accord.

Ce que PlayGuard accepte comme étant cette structure (`pt_plausible`, `library/boreale-link/modules/playguard/core/pure.c`) :
dans chaque jour et dans la règle quotidienne `04..0B`, les interrupteurs du
coucher et de la limite à `0` ou `1`, des heures inférieures à 24, des minutes
inférieures à 60, la limite de 0 à 1440 minutes (ou `FFFF`). Les quatre octets de
mode ne sont pas vérifiés, n'importe quelle valeur y passe donc (un mode non nul
est lu comme `1`). Seul ce que la structure ne peut pas contenir est refusé, pour
qu'un réglage de l'application mobile jamais vu ne bloque pas PlayGuard. Un bloc
qui échoue (un firmware qui a changé la structure, ou des données incohérentes)
n'est pas affiché, et toute écriture du minuteur le refuse sans rien écrire
(*the console's play-timer settings are in a format PlayGuard does not
understand*) ; le rapport de diagnostic le contient quand même, octet par octet.

Comment le champ des minutes a été confirmé (22.0.0, 2026-10-09) : le bloc a été
enregistré comme référence (Développeur › Comparer le bloc du temps de jeu), le
dimanche et le samedi ont été passés de 120 à 180 minutes dans PlayGuard, puis le
bloc a été relu. Seuls deux octets ont changé : `0x12` et `0x42`, tous deux `78`
→ `B4`. L'en-tête, les indicateurs et les octets du coucher sont restés tels
quels.

### L'en-tête contient les modes et une règle quotidienne

C'était une hypothèse, désormais confirmée par le sysmodule (ci-dessus). L'API de
l'application mobile, telle que reproduite par des clients open source
([pynintendoparental](https://github.com/pantherale0/pynintendoparental),
utilisé par Home Assistant, et
[switch-parental-controls](https://github.com/udondan/switch-parental-controls)),
décrit le minuteur avec :

- `restrictionMode` : `ALARM` (une alarme seule) ou `FORCED_TERMINATION` (le
  logiciel est suspendu) ;
- `timerMode` : `DAILY` (une règle pour tous les jours) ou
  `EACH_DAY_OF_THE_WEEK` ;
- `dailyRegulations` : cette règle unique, et `eachDayOfTheWeekRegulations` :
  sept, chacune avec une limite et un coucher.

Cela fait exactement huit règles et quelques modes, et le bloc contient :

- 12 octets d'en-tête = **4 octets de mode + une règle de 8 octets** ;
- les octets `04..0B` suivent le format d'un jour à l'octet près, jusqu'au `06`
  de l'heure « de nouveau permis » par défaut de 06:00 à leur +3, qu'aucun autre
  champ d'en-tête n'expliquerait ;
- ce `06` reste quand tout le reste est effacé, comme une valeur par défaut. On
  l'a aussi vu passer à `00` alors que toutes les limites restaient : une valeur
  qui peut changer, comme pourrait le faire l'heure « de nouveau permis » d'une
  règle que personne n'utilise.

L'hypothèse était donc : les octets `00..03` contiennent les modes et les octets
`04..0B` la règle `DAILY`. Le sysmodule les situe : l'octet `01` est
`restrictionMode`, l'octet `02` `timerMode`.

Il reste utile de vérifier sur une console (en enregistrant d'abord le bloc et en
le remettant après) : mettre une limite dans la règle `04..0B`, mettre l'octet
`02` à 0, puis lire 1454 / 1459 : le temps restant devrait suivre la règle
quotidienne. Pour `restrictionMode`, laisser le temps s'écouler une fois avec
chaque valeur de l'octet `01` et noter si le logiciel est suspendu.

### Temps passé et temps restant

Observé en 22.0.0, le 2026-10-09 (un vendredi, limite de 120 minutes) :

- 1454 + 1952 = la limite du jour, à chaque fois : 1645 + 5555, 1560 + 5640 et
  1428 + 5772 secondes, soit toujours 7200 s = 120 min.
- Changer la limite d'autres jours ne touche pas le temps restant du jour.
- 1952 avance en temps réel pendant qu'une application tourne, **PlayGuard
  compris** : +85 s entre deux rapports à 85 s d'écart, +132 s en 132 s.
- Il compte aussi sans limite réglée et sans PIN (+370 s en 370 s, tous les jours
  vides).
- Il n'a augmenté que de 354 s en deux heures, dont une partie déverrouillée
  temporairement : le temps hors des applications, ou pendant le déverrouillage,
  ne semble pas compter (déduit ; pas mesuré séparément).

**Changer l'horloge remet le temps passé à zéro** (observé, 22.0.0, 2026-10-09,
les rapports du soir) :

| Quand (horloge utilisateur, locale) | Ce qui s'est passé | 1952 passé | 1454 restant |
|---|---|---|---|
| 20:10 | | 5772 s | 1428 s |
| entre-temps | correction automatique activée : l'horloge utilisateur saute de 1411 s **en avant**, sur l'horloge réseau | | |
| 21:08 | | **54 s** | 7146 s |
| 21:08 → 20:45 | PlayGuard règle l'horloge réseau depuis NTP : l'horloge utilisateur suit, 1387 s **en arrière** | | |
| 20:45:14 | | **0 s** | 7200 s |
| 20:45:27 | | 0 s | 7200 s |
| 20:46:22 | PlayGuard ouvert tout du long | **0 s** | 7200 s |

- Après le saut en avant, la journée a recommencé : 54 s comptées depuis, sur
  plus de 1900 s d'écart entre les rapports. Que ce soit le saut lui-même ou
  autre chose entre-temps qui l'ait remise à zéro est déduit, pas certain.
- Le saut en arrière l'a remise à zéro aussitôt, puis le temps a **cessé de
  compter** (55 s avec PlayGuard ouvert, toujours 0). Explication probable, à
  confirmer : la console compte à partir d'une heure de référence désormais dans
  le futur (21:08) et attend que l'horloge la dépasse.
- Les deux ont ramené le temps restant à la limite complète : changer l'horloge
  permet de contourner le minuteur, et la fonction *Temps de jeu › Horloge
  réseau* de PlayGuard le fait aussi.

Quand le temps passé se remet à zéro tout seul (à minuit, heure locale, ou à
l'heure « de nouveau permis ») n'est pas encore confirmé.

Ce que PlayGuard en fait :

- **Santé du minuteur** (`source/action/timer_health_logic.cpp`) : comme son
  propre temps compte quand il tourne en application, le temps restant doit
  diminuer tant qu'il est à l'écran. Avec le minuteur activé, une limite
  supérieure à 0 aujourd'hui non atteinte, sans déverrouillage temporaire et
  PlayGuard non ouvert depuis l'album, un temps restant qui n'a pas bougé de 5 s
  en environ 90 s à l'écran fait dire à *Aujourd'hui* et à Temps de jeu que la
  console ne compte pas. Les causes probables qu'il donne viennent de ce qui
  précède (une horloge reculée) et des utilisateurs d'autres outils
  ([NX-Pctl-Manager #2](https://github.com/tailiang2008/NX-Pctl-Manager/issues/2),
  une horloge réseau jamais réglée ; #3 et #7, une limite qui vient d'être
  écrite). Pas encore vu sur une console : déduit du tableau ci-dessus.
- **Modifications faites en dehors de PlayGuard** ([config.md](../config.md#watchjson)) :
  le temps passé, calculé comme la limite du jour moins le temps restant (les deux
  s'additionnent pour faire la limite), qui diminue le même jour ; l'horloge
  utilisateur qui bouge par rapport à l'horloge monotone ; des limites
  différentes de celles que PlayGuard a vues en dernier.

### Quand le temps est écoulé

**Une limite écrite par PlayGuard est appliquée par la console** (vérifié,
22.0.0, 2026-10-09) : une fois le temps du jour épuisé, le système a affiché son
message plein écran de limite atteinte (*Vous avez atteint la limite de temps de
jeu et ne pouvez plus jouer aujourd'hui*), avec deux choix seulement : *Mode
veille* et *Désactiver le contrôle parental* (le second demande le PIN).

- Pas de choix « continuer » : c'est le comportement de suspension
  (`FORCED_TERMINATION`), ce que dit l'octet `01` de ce bloc (`01`).
- PlayGuard tire donc de cet octet ce que fait la console à la limite : « temps
  écoulé » toujours, puis le jeu suspendu, ou un simple avertissement une fois
  réglé sur « alarme seule » (dans l'application mobile, ou *Quand le temps est
  écoulé* ; une limite inférieure au temps déjà joué n'annonce alors aucune
  suspension). `ALARM` vérifié sur une console (2026-10-14) : à la limite, la
  console a prévenu et le jeu a continué ; 1455 est resté `false` et 1454 est
  passé sous 0, du temps au-delà de la limite, qu'*Aujourd'hui* et l'onglet Temps
  de jeu affichent. La suspension peut faire perdre la progression non
  enregistrée (Nintendo :
  [réglages de limite de temps](https://www.nintendo.com/sg/parents/switch/time/settings.html)),
  ses confirmations le disent donc, et *Arrêter le jeu pour aujourd'hui* peut
  attendre 5 minutes.
- La demande de PIN derrière *Désactiver le contrôle parental* est celle du
  système : un enfant qui connaît le PIN y passe la limite.

### 1459 `GetPlayTimerRemainingTimeDisplayInfo`

0x20 octets. Observé en 22.0.0 :

| Décalage | Taille | Valeur |
|---|---|---|
| 0x00 | 1 | `02` quand le jour a une limite, `00` sans |
| 0x01..0x0F | | zéros |
| 0x10 | 8 | le temps restant en nanosecondes, la même valeur que 1454 |
| 0x18..0x1F | | zéros |

Sans aucune limite, les 0x20 octets sont tous à zéro. Ce que signifie le premier
octet (un état d'affichage ? quel message montre le menu HOME ?) est **inconnu** :
un rapport pris avec le temps épuisé, ou quelques minutes avant, devrait le dire.

## Horloges

Le minuteur compte par jour, les horloges de la console comptent donc.

- Le service `time:s` donne l'horloge utilisateur (celle que montre le menu
  HOME), l'horloge réseau et l'horloge locale, en secondes POSIX UTC.
- 100 `IsStandardUserSystemClockAutomaticCorrectionEnabled` : quand elle est
  désactivée, l'horloge utilisateur ne suit pas l'horloge réseau. PlayGuard
  refuse alors d'écrire une heure mesurée dans l'horloge réseau, pour que le
  réglage propre du système reste maître. L'exception est une console à laquelle
  aucun serveur de temps ne répond : *Régler l'horloge réseau sur l'horloge de la
  console* (`time_clock_set_to_user`, décidé par
  `source/action/offline_clock_logic.cpp`) écrit l'horloge utilisateur, lue dans
  la même session, dans l'horloge réseau, correction désactivée comprise.
  L'horloge utilisateur est la source et ne bouge pas ; activer la correction
  ensuite devrait alors la laisser en place, les deux horloges étant égales
  (déduit du saut ci-dessous ; pas encore essayé sur une console).
- 200 `IsStandardNetworkSystemClockAccuracySufficient`.
- Sur la console de test, l'horloge réseau avait 1411 s (23,5 min) d'avance sur
  l'horloge utilisateur, correction automatique désactivée et précision
  insuffisante (observé, 22.0.0, 2026-10-09). C'était l'horloge réseau qui était
  fausse : une fois la correction automatique activée, l'horloge utilisateur a
  sauté dessus, et le réglage de l'horloge réseau depuis NTP
  (europe.pool.ntp.org, puis fr.pool.ntp.org) a ramené les deux en arrière de
  1387 s, vérifié par relecture. 200 a alors lu `true`.
- Correction automatique activée, l'horloge utilisateur suit immédiatement une
  horloge réseau écrite par PlayGuard (même valeur dans le rapport pris juste
  après).

## Lire un rapport de diagnostic

Le rapport affiche ce que chaque commande renvoie, brut. Trois habitudes le
rendent lisible :

- **Little-endian.** Chaque nombre envoyé par la console est stocké octet de
  poids faible en premier. `78 00` vaut `0x0078` = 120 ;
  `00 C8 6E 7B 4C 01 00 00` vaut `0x0000014C7B6EC800`.
- **TimeSpan est en nanosecondes.** Divisez par 1 000 000 000 :
  `0x0000014C7B6EC800` = 1 428 000 000 000 ns = 1428 s = 23 min 48 s.
- **`rc=0x00000000` est un succès.** Toute autre valeur est un code de résultat
  Horizon ; la valeur qui suit n'a alors pas de sens (le rapport affiche `-`).

### Une entrée de la liste de communication libre (1044)

Le rapport affiche une ligne par entrée : l'ID d'application, puis les huit
octets qui le suivent tels que renvoyés (`0100C9A00ECE6000  01 00 00 00 00 00 00 00`).
Octet par octet :

```
00 60 CE 0E A0 C9 00 01   01   00 00 00 00 00 00 00
└──────── u64 LE ───────┘  │   └─────── zéros ─────┘
 application 0100C9A00ECE6000  inconnu, toujours 01
```

### Le bloc du minuteur, octet par octet

Le bloc du rapport de 20:10 (22.0.0, 2026-10-09), tel que le rapport l'affiche :

```
01 01 01 00 00 00 00 06 00 00 00 00 00 00 00 06
00 01 B4 00 00 00 00 06 00 01 00 00 00 00 00 06
00 01 00 00 00 00 00 06 00 01 00 00 00 00 00 06
00 01 00 00 00 00 00 06 00 01 78 00 00 00 00 06
00 01 B4 00
```

Découpé en champs plutôt qu'en lignes de 16 :

```
offset  bytes                     field
0x00    01 01 01 00               modes : enabled, FORCED_TERMINATION, EACH_DAY_OF_THE_WEEK
0x04    00 00 00 06 00 00 00 00   la règle quotidienne (inutilisée dans ce mode)
0x0C    00 00 00 06 00 01 B4 00   dimanche    limite activée, 0x00B4 = 180 min
0x14    00 00 00 06 00 01 00 00   lundi       limite activée, 0 min : pas de jeu
0x1C    00 00 00 06 00 01 00 00   mardi       limite activée, 0 min
0x24    00 00 00 06 00 01 00 00   mercredi    limite activée, 0 min
0x2C    00 00 00 06 00 01 00 00   jeudi       limite activée, 0 min
0x34    00 00 00 06 00 01 78 00   vendredi    limite activée, 0x0078 = 120 min
0x3C    00 00 00 06 00 01 B4 00   samedi      limite activée, 0x00B4 = 180 min
```

Un jour, champ par champ (le dimanche ci-dessus) :

```
00   00   00   06   00   01   B4 00
│    │    │    │    │    │    └───┴── limite, minutes, u16 LE : 0x00B4 = 180  vérifié
│    │    │    │    │    └─────────── indicateur : 1 = ce jour a une limite   vérifié
│    │    │    │    └──────────────── jeu de nouveau permis, minute : 00      vérifié
│    │    │    └───────────────────── jeu de nouveau permis, heure : 06       vérifié
│    │    └────────────────────────── alarme du coucher, minute               vérifié
│    └─────────────────────────────── alarme du coucher, heure                vérifié
└──────────────────────────────────── coucher activé                          vérifié
```

Le code (`library/boreale-link/modules/playguard/core/pure.h`) lit le même bloc comme 34 u16 au lieu d'octets.
Le `header=0101 0001` du rapport correspond aux deux premiers : octets `01 01`,
puis `01 00`. Comme l'en-tête fait 12 octets, les u16 d'un jour chevauchent ses
champs : le `[+0]` d'un jour = `0x0600` correspond à ses octets +2 et +3 (minute
de l'alarme, heure « de nouveau permis »), `[+1]` = `0x0100` à ses octets +4 et
+5 (minute « de nouveau permis », indicateur de limite), `[+2]` à ses minutes.

Les rapports du matin (sans PIN, sans limite) montrent le bloc « tout éteint » :

```
0x00    00 00 00 00               en-tête : tout à zéro
0x04    00 00 00 06 00 00 00 00   seul le 06 reste
0x0C    00 00 00 00 00 00 00 00   dimanche … samedi : tout à zéro
 …
```

### 1459, octet par octet

Tiré du même rapport de 20:10 :

```
0x00  02 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
      └ 02 : le jour a une limite (00 sans ; autres valeurs inconnues)
0x10  00 C8 6E 7B 4C 01 00 00 00 00 00 00 00 00 00 00
      └──────── u64 LE ───────┘
       0x0000014C7B6EC800 ns = 1428 s, la valeur renvoyée par 1454
```

## Encore ouvert

- 1406 `GetSettingsLastUpdated` échoue avec `0x0001188E` : pourquoi ?
- Une console en mode `DAILY`, pour confirmer l'octet `02` sur le matériel (il
  vient du sysmodule, pas d'un bloc que PlayGuard a vu).
- Des couchers différents d'un jour à l'autre, réglés depuis l'application mobile
  (la réponse de la console n'a été vérifiée que pour celui du jour).
- Le premier octet de 1459 ; l'entrée de 1460 et ce qui le distingue de 1459
  (23.0.0+).
- Quand le temps passé se remet à zéro tout seul ; combien de temps il reste figé
  après un recul de l'horloge (jusqu'à ce que l'horloge dépasse l'ancienne
  heure ?).
- Ce qui a fait passer l'octet `07` de l'en-tête de `06` à `00`.
- L'octet `01` de chaque entrée de la liste de communication libre.
- Si le temps passé compte pendant un déverrouillage temporaire (l'application
  dit qu'il *peut* ne pas compter). La pause de PlayGuard pendant que le parent
  s'y trouve suppose qu'il ne compte pas : comparer 1454 avant et après quelques
  minutes de pause.
- Si un jeu laissé ouvert sur le menu HOME compte (des parents disent que oui ;
  cela concorde avec « tant qu'une application est ouverte ») et le mode veille
  non : pas mesuré par PlayGuard.
- Si un PIN saisi depuis le menu HOME est consigné quelque part où PlayGuard peut
  le lire (l'application mobile le montre depuis la 2.5.0 ; voir
  [companion-app.md](companion-app.md)).

## Comment ajouter une découverte

1. Activez les outils développeur, prenez un rapport de diagnostic, changez une
   seule chose, prenez-en un autre. Pour le bloc du minuteur, enregistrez d'abord
   la référence (Développeur › Comparer le bloc du temps de jeu) : le rapport
   suivant liste chaque octet qui a changé.
   Pour ce qui change avec le temps (le temps passé, 1459, une remise à zéro à
   minuit), activez plutôt *Développeur › Enregistrer le temps de jeu* : une
   ligne CSV toutes les 30 s dans `logs/play_timer/log.csv` tant que PlayGuard est
   ouvert (son propre temps compte, le temps s'écoule donc avec PlayGuard seul).
   Les deux colonnes hexadécimales ne sont écrites que quand elles changent. La
   dernière colonne, `event`, dit pourquoi une ligne a été écrite hors du rythme
   de 30 s : `recording started`, chaque changement que fait PlayGuard, dans les
   termes de son historique des modifications (`limits per_day [120 …]
   -> [180 …]`, `clock`, `unlock` …), écrite juste après, et
   `play not counted for 1800 s` quand le temps passé (1952) a avancé d'au moins
   60 s de moins que l'horloge utilisateur depuis la ligne précédente : la console
   en veille, le jeu fermé ou le menu HOME entre les deux, puisque PlayGuard
   lui-même ne tourne pas alors. Les deux relevés qui suivent le trou en sont la
   preuve. Une horloge avancée dans les Paramètres de la console se lit de la même
   façon. Pour vérifier que la veille ne compte pas : notez 1952, mettez la
   console en veille quelques minutes, rouvrez PlayGuard et lisez la première
   ligne qui suit. Il n'y a pas de ligne pour la remise à zéro du jour (1952 qui
   redescend). Ce qui est fait hors de PlayGuard (Paramètres de la console, le PIN
   saisi dans le menu HOME) n'est pas nommé : notez-le. Ses 48 derniers Ko partent
   avec *Envoyer un rapport en ligne*. PlayGuard ne tourne pas en arrière-plan :
   l'enregistrement s'arrête quand un jeu est ouvert, et quand la console est en
   veille.
2. Notez le firmware, la date et exactement ce qui a changé entre les deux.
3. Ajoutez le fait ici avec son état, et mettez à jour le commentaire à côté du
   code qui l'utilise.
