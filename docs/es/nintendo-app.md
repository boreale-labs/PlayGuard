<!-- translated from docs/nintendo-app.md, sha256 17f0af417941 -->
# Si vienes de la aplicación de Nintendo

PlayGuard es un control parental para una Nintendo Switch modificada (Atmosphère), sin móvil y sin cuenta Nintendo: un límite diario de tiempo de juego y un PIN, que se configuran en la propia consola.

Una consola modificada suele mantenerse alejada de los servidores de Nintendo, así que la aplicación [Control parental de Nintendo Switch](https://apps.apple.com/app/id1190074407) ya no puede llegar a ella. PlayGuard maneja el mismo control parental, el que viene integrado en la consola: es la propia consola la que aplica el límite y el PIN, y no queda nada ejecutándose en segundo plano. Esta página es para PlayGuard 1.4.0 y una consola con Atmosphère; no hay versión para Switch 2.

## Antes de empezar

Si la consola sigue vinculada a la aplicación de Nintendo, desvincúlala con *Seguridad › Desvincular la app para móvil*. Si no, su próxima sincronización sobrescribirá lo que configures en PlayGuard.

Una consola comprada de segunda mano puede tener todavía un PIN que no conoces: consulta [¿Consola bloqueada?](troubleshooting.md#consola-bloqueada).

## Lo que vas a encontrar

| En la aplicación de Nintendo | En PlayGuard |
|---|---|
| Un límite diario de tiempo de juego, el mismo todos los días o uno para cada día | *Tiempo de juego* |
| Más tiempo hoy, o no jugar más hoy | *Tiempo extra hoy* y *No jugar más hoy* |
| Solo avisar o suspender el juego cuando se acaba el tiempo | *Tiempo de juego › Cuando se acabe el tiempo* |
| Alarma de hora de dormir | *Tiempo de juego*, todos los días o según el día de la semana |
| Clasificación por edad, nivel de restricción, publicaciones y comunicación | *Restricciones* |
| A qué se ha jugado y durante cuánto tiempo | *Actividad*, por juego y por usuario, con exportación |
| El PIN del control parental | *Seguridad* |

## Lo que cambia

- Todo se configura en la consola, con el mando. PlayGuard no tiene aplicación propia para el móvil.
- [Home Assistant](../home-assistant.md) es opcional: en tu red doméstica, puede mostrar el tiempo de juego y enviar tiempo extra o nuevos límites.
- La hora a partir de la cual se puede volver a jugar después de la hora de dormir es la misma todos los días.
- PlayGuard no ofrece excepciones para un juego concreto, ni historial de introducciones del PIN, ni informe mensual.

## Configúralo

1. [Instala PlayGuard](install.md) desde la Homebrew App Store o a mano.
2. Ábrelo sobre un juego, con el usuario de un padre o una madre, y sigue los [primeros pasos](getting-started.md).
3. Comprueba el reloj de red cuando PlayGuard te lo pida: el temporizador de juego necesita la hora correcta para contar.
