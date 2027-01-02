# Coming from Nintendo's app

PlayGuard is parental control for a modded Nintendo Switch (Atmosphère), with no phone and no Nintendo account: a daily play-time limit and a PIN, set on the console itself.

A modded console is usually kept away from Nintendo's servers, so the [Nintendo Switch Parental Controls](https://apps.apple.com/app/id1190074407) app can no longer reach it. PlayGuard drives the same parental controls, the ones built into the console, so the console enforces the limit and the PIN itself, and nothing runs in the background. This page is for PlayGuard 1.4.0 and a console with Atmosphère; there is no Switch 2 version.

## Before you start

If the console is still linked to Nintendo's app, unlink it with *Security › Unlink the companion app*. Otherwise its next sync overwrites what you set in PlayGuard.

A console you bought second-hand may still carry a PIN you do not know: see [Locked out?](troubleshooting.md#locked-out).

## What you find again

| In Nintendo's app | In PlayGuard |
|---|---|
| A daily play-time limit, the same every day or one per day | *Play timer* |
| More time today, or no more play today | *Extra time today* and *No more play today* |
| Alarm only, or suspend the game, when the time is up | *Play timer › When the time is up* |
| Bedtime alarm | *Play timer*, every day or by day of the week |
| Age rating, restriction level, posting and communication | *Restrictions* |
| Which games were played, and for how long | *Activity*, per game and per user, with export |
| The parental controls PIN | *Security* |

## What is different

- Everything is set on the console, with the controller. PlayGuard has no phone app of its own.
- [Home Assistant](home-assistant.md) is optional: on your home network, it can show the play time and send extra time or new limits.
- The time play is allowed again after bedtime is the same for every day.
- PlayGuard does not offer exceptions for one game, a history of PIN entries or a monthly report.

## Set it up

1. [Install PlayGuard](install.md) from the Homebrew App Store or by hand.
2. Open it over a game, with a parent's user, and follow the [first steps](getting-started.md).
3. Check the network clock when PlayGuard asks: the play timer needs the right time to count.
