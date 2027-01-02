<!-- translated from docs/companion-app.md, sha256 f60e26483fb5 -->
# PlayGuard et l'application mobile

PlayGuard apporte ces réglages à une Nintendo Switch modée (Atmosphère), sans téléphone ni compte Nintendo : une limite de temps de jeu par jour et un PIN, réglés sur la console. Vous venez de l'app de Nintendo ? Commencez par [le petit guide](nintendo-app.md).

PlayGuard apporte les réglages de l'application mobile de Nintendo,
**Contrôle parental Nintendo Switch**
([App Store](https://apps.apple.com/app/id1190074407),
[Google Play](https://play.google.com/store/apps/details?id=com.nintendo.znma)),
directement sur la console. Une console sous Atmosphère reste en général à
l'écart des serveurs de Nintendo, l'application mobile ne peut donc plus la
joindre : chaque réglage qu'elle propose devrait être accessible depuis
PlayGuard, hors ligne.

Cette page liste ce que fait l'application mobile (version 2.6.0, septembre
2026, d'après sa page sur le store et ses notes de version), ce que PlayGuard
couvre déjà et ce qui manque encore. C'est la liste de ce qu'il reste à faire
pour atteindre la parité : quand un manque est comblé, déplacez-le dans le
premier tableau.

La façon dont les réglages sont enregistrés sur la console est décrite dans
[parental-controls.md](parental-controls.md).

## Déjà couvert

| Application mobile | PlayGuard | Notes |
|---|---|---|
| Limite de temps de jeu par jour, la même chaque jour ou une par jour | *Temps de jeu* | Plus des profils enregistrés, et le graphique de la semaine comme éditeur |
| « Prolonger le temps de jeu du jour » (de +5 min à +1 h, ajouté dans la 2.4.0 pour +1 h) ; annuler les changements du jour | *Temps en plus aujourd'hui*, *Arrêter le jeu pour aujourd'hui* ; la limite habituelle revient le lendemain | Montants dans *Temps de jeu › Temps en plus*, dont +5/+10/+15 |
| Alarme seule, ou logiciel suspendu, à la fin du temps | *Temps de jeu › Quand le temps est écoulé* | Affiché dès qu'une limite ou un coucher est réglé (voir le manque 1) |
| Alarme du coucher et heure à laquelle le jeu est de nouveau permis (2.1.0) | *Temps de jeu › Alarme du coucher* | Tous les jours, ou par jour de la semaine ; l'heure à laquelle le jeu est de nouveau permis, la même tous les jours (voir le manque 2) |
| Niveau de restriction, classification par âge, organisme de classification, publication sur les réseaux sociaux, communication avec d'autres joueurs, mode VR (1.10.0) | *Restrictions* | |
| Historique de jeu par jeu | *Activité* | Plus par compte utilisateur, les totaux depuis toujours et l'export (CSV, JSON, XLSX, PDF) |
| PIN du contrôle parental | *Sécurité* | Plus l'affichage du PIN (demandé d'abord) et un PIN pour ouvrir PlayGuard lui-même ; pour un PIN oublié, le sysmodule de récupération |
| Association de l'application à une console | *Sécurité › Dissocier l'application mobile* | PlayGuard sait seulement dissocier, ce dont a besoin une console gardée hors ligne |

## Manquant

Le plus utile d'abord. Chaque point dit ce qui le bloque.

### 1. Alarme seule, ou logiciel suspendu

**Couvert** par *Temps de jeu › Quand le temps est écoulé* ; laissé ici pour que
les numéros des manques ci-dessous ne changent pas.

- Dans l'API de l'application, c'est `restrictionMode` : `ALARM` ou
  `FORCED_TERMINATION`.
- Sur la console, c'est l'octet `01` de l'en-tête du bloc du minuteur (`0`
  `ALARM`, `1` `FORCED_TERMINATION`), d'après la rétro-ingénierie du sysmodule
  `pctl` 22.5.0 (voir [l'en-tête](parental-controls.md#len-tête-contient-les-modes-et-une-règle-quotidienne)).
- Vérifié sur une console (2026-10-14) : réglée par PlayGuard sur le simple
  avertissement, la console a prévenu à la limite et le jeu a continué, le
  temps en dépassement étant compté (1454 sous 0).

### 2. Coucher et heure de reprise par jour de la semaine

Depuis la 2.4.0, l'application mobile permet une heure de reprise différente
pour chaque jour (*réglages détaillés de fin de journée*), et la règle de chaque
jour a son propre coucher. PlayGuard règle l'alarme du coucher tous les jours ou
par jour de la semaine (du lundi au vendredi, le week-end ou un seul jour) ;
l'heure à laquelle le jeu est de nouveau permis, la même tous les jours.

- Les octets du coucher par jour sont **vérifiés** en 22.0.0 (2026-10-14 : un
  coucher réglé par PlayGuard, relu dans le bloc et par 1954–1959) ; PlayGuard
  vérifie tout de même chaque écriture du coucher contre ce que la console
  indique, et l'annule sinon.
- **Il faut :** une vérification sur console : un bloc avec des couchers
  différents sur deux jours (réglés par PlayGuard ou par l'application mobile)
  confirmerait que la console sonne celui de chaque jour ; et le code pour une
  heure de reprise par jour.

### 3. Exceptions pour certains logiciels

L'application mobile peut laisser un jeu donné passer le niveau de restriction
(par exemple, autoriser la communication dans un seul jeu). PlayGuard indique
combien de jeux figurent dans la liste de communication libre (commande 1039),
mais pas lesquels.

- La structure des entrées de la liste n'est connue qu'en partie (un ID
  d'application, puis un octet `01` dont le sens reste ouvert) ; la liste brute
  est dans le rapport de diagnostic.
- **Il faut :** un rapport avec une liste connue (un ou deux jeux ajoutés depuis
  l'application), pour décoder les entrées. Puis les afficher par leur nom, puis
  en ajouter et en retirer.

### 4. Historique des saisies du PIN

Depuis la 2.5.0, l'application mobile montre quand le PIN a été saisi sur la
console, et peut prévenir le parent.

- **On ignore** si la console le consigne à un endroit que PlayGuard peut lire :
  le journal des événements de jeu (`pdm:qry`, déjà lu pour *Activité*) ou le
  service de contrôle parental lui-même.
- **Il faut :** un dump du journal des événements de jeu d'une console où le PIN
  a été saisi, en cherchant un événement à cette heure-là.
- Ce que PlayGuard a déjà : son propre historique des modifications
  (*Préférences › Historique des modifications*) enregistre ses déverrouillages
  temporaires, pas ceux faits depuis le menu HOME.

### 5. Rapport mensuel

L'application mobile envoie un rapport d'activité mensuel.

- Rien ne le bloque : *Activité* lit déjà tout le journal des événements de jeu.
  Il faut une vue par mois (par jeu, par compte, par jour) et le même export.

## Hors du périmètre

| Application mobile | Pourquoi non |
|---|---|
| Notifications push, contrôle à distance, un second parent, jusqu'à huit consoles | PlayGuard tourne sur la console, hors ligne, et rien de lui ne tourne en arrière-plan |
| Réglages de GameChat | Nintendo Switch 2 uniquement, sur laquelle Atmosphère ne tourne pas |
| Restrictions d'achat | Réglages du compte Nintendo, sur les serveurs de Nintendo, pas sur la console |

## Demandé dans les avis des stores

Pas non plus dans l'application mobile ; noté ici parce que des parents le
demandent.

| Demande | État |
|---|---|
| Une limite par compte utilisateur | Impossible avec le minuteur de la console : une seule limite pour toute la console. Un sysmodule de remplacement le fait ([comparatif](compatibility.md)) |
| Un avertissement quelques minutes avant la fin, sur la console | Les avertissements propres à la console ; PlayGuard ne les modifie pas |
| Une heure de début avant laquelle la console ne peut pas être utilisée | Couvert par l'heure « de nouveau permis » du coucher ; par jour, c'est le manque 2 |
| Des réglages changés console éteinte, appliqués plus tard | Sans objet : PlayGuard modifie la console directement |
