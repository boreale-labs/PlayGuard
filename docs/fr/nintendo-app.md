<!-- translated from docs/nintendo-app.md, sha256 17f0af417941 -->
# Venir de l'app de Nintendo

PlayGuard est un contrôle parental pour une Nintendo Switch modée (Atmosphère), sans téléphone ni compte Nintendo : une limite de temps de jeu par jour et un PIN, réglés sur la console.

Une console modée reste en général à l'écart des serveurs de Nintendo : l'application [Contrôle parental Nintendo Switch](https://apps.apple.com/app/id1190074407) ne peut donc plus la joindre. PlayGuard pilote le même contrôle parental, celui intégré à la console : la console applique elle-même la limite et le PIN, et rien ne tourne en arrière-plan. Cette page vaut pour PlayGuard 1.4.0 et une console avec Atmosphère ; il n'y a pas de version Switch 2.

## Avant de commencer

Si la console est encore associée à l'application de Nintendo, dissociez-la avec *Sécurité › Dissocier l'application mobile*. Sinon, sa prochaine synchronisation écrase ce que vous réglez dans PlayGuard.

Une console achetée d'occasion peut encore avoir un PIN que vous ne connaissez pas : voyez [Console bloquée ?](troubleshooting.md#console-bloquée-).

## Ce que vous retrouvez

| Dans l'app de Nintendo | Dans PlayGuard |
|---|---|
| Limite de temps de jeu, la même chaque jour ou une par jour | *Temps de jeu* |
| Du temps en plus aujourd'hui, ou plus de jeu aujourd'hui | *Temps en plus aujourd'hui* et *Arrêter le jeu pour aujourd'hui* |
| Alarme seule, ou logiciel suspendu, à la fin du temps | *Temps de jeu › Quand le temps est écoulé* |
| Alarme du coucher | *Temps de jeu*, chaque jour ou par jour de la semaine |
| Classification par âge, niveau de restriction, publication et communication | *Restrictions* |
| Les jeux joués et leur durée | *Activité*, par jeu et par utilisateur, avec export |
| Le PIN du contrôle parental | *Sécurité* |

## Ce qui change

- Tout se règle sur la console, à la manette. PlayGuard n'a pas d'application mobile à lui.
- [Home Assistant](../home-assistant.fr.md) est facultatif : sur votre réseau, il peut afficher le temps de jeu et envoyer du temps en plus ou de nouvelles limites.
- L'heure à laquelle le jeu est de nouveau autorisé après le coucher est la même tous les jours.
- PlayGuard ne propose ni exception pour un jeu précis, ni historique des saisies du PIN, ni rapport mensuel.

## Le mettre en place

1. [Installez PlayGuard](install.md) depuis le Homebrew App Store ou à la main.
2. Ouvrez-le par-dessus un jeu, avec le compte d'un parent, et suivez les [premiers pas](getting-started.md).
3. Vérifiez l'horloge réseau quand PlayGuard le demande : le temps de jeu a besoin de la bonne heure pour compter.
