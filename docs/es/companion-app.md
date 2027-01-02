<!-- translated from docs/companion-app.md, sha256 f60e26483fb5 -->
# PlayGuard y la aplicación para móvil

PlayGuard lleva estos ajustes a una Nintendo Switch modificada (Atmosphère), sin móvil y sin cuenta Nintendo: un límite diario de tiempo de juego y un PIN, que se configuran en la consola. ¿Vienes de la aplicación de Nintendo? Empieza por [la guía breve](nintendo-app.md).

PlayGuard trae a la propia consola los ajustes de la aplicación para móvil de Nintendo,
**Control parental de Nintendo Switch**
([App Store](https://apps.apple.com/app/id1190074407),
[Google Play](https://play.google.com/store/apps/details?id=com.nintendo.znma)).
Una consola con Atmosphère suele mantenerse alejada de los servidores de
Nintendo, así que la aplicación para móvil ya no puede llegar a ella: todos los
ajustes que ofrece deberían estar al alcance desde PlayGuard, sin conexión.

Esta página recoge lo que hace la aplicación para móvil (versión 2.6.0,
septiembre de 2026, según su ficha en la tienda y sus notas de versión), lo que
PlayGuard ya cubre y lo que todavía falta. Es la lista de tareas para igualarla:
cuando se cubra una carencia, se pasa a la primera tabla.

Cómo se guardan los ajustes en la consola se explica en
[parental-controls.md](parental-controls.md).

## Ya cubierto

| Aplicación para móvil | PlayGuard | Notas |
|---|---|---|
| Límite diario de tiempo de juego, el mismo todos los días o uno para cada día | *Tiempo de juego* | Además, perfiles guardados y el gráfico de la semana como editor |
| «Ampliar el tiempo de juego de hoy» (de +5 min a +1 h, añadido en la 2.4.0 para +1 h); deshacer los cambios de hoy | *Tiempo extra hoy*, *No jugar más hoy*; el límite habitual vuelve al día siguiente | Cantidades en *Tiempo de juego › Tiempo extra*, incluidos +5/+10/+15 |
| Solo alarma, o suspender el programa, cuando se acaba el tiempo | *Tiempo de juego › Cuando se acabe el tiempo* | Se muestra una vez configurado un límite o una hora de dormir (ver la carencia 1) |
| Alarma de hora de dormir y hora a la que se puede volver a jugar (2.1.0) | *Tiempo de juego › Alarma de hora de dormir* | Todos los días, o según el día de la semana; la hora a la que se puede volver a jugar, una sola para todos los días (ver la carencia 2) |
| Nivel de restricción, clasificación por edad, sistema de clasificación, publicaciones en redes sociales, comunicación con otros jugadores, modo RV (1.10.0) | *Restricciones* | |
| Historial de juego por juego | *Actividad* | Además, por cuenta de usuario, totales de siempre y exportación (CSV, JSON, XLSX, PDF) |
| PIN del control parental | *Seguridad* | Además, mostrar el PIN (pidiéndolo antes) y un PIN para abrir el propio PlayGuard; para un PIN olvidado, el sysmodule de recuperación |
| Vincular la aplicación a una consola | *Seguridad › Desvincular la app para móvil* | PlayGuard solo puede desvincular, que es lo que necesita una consola que se mantiene sin conexión |

## Lo que falta

Por orden de utilidad. Cada apartado indica qué lo bloquea.

### 1. Solo alarma, o suspender el programa

**Cubierto** por *Tiempo de juego › Cuando se acabe el tiempo*; se deja aquí
para que la numeración de las carencias siguientes no cambie.

- En la API de la aplicación es `restrictionMode`: `ALARM` o `FORCED_TERMINATION`.
- En la consola es el byte `01` de la cabecera del bloque del temporizador de juego (`0`
  `ALARM`, `1` `FORCED_TERMINATION`), según la ingeniería inversa del sysmodule
  `pctl` de la 22.5.0 (ver [la cabecera](parental-controls.md#la-cabecera-son-los-modos-más-una-regla-diaria)).
- Verificado en una consola (2026-10-14): con PlayGuard en solo aviso, la
  consola avisó al llegar al límite y el juego siguió, contando el tiempo de
  más (1454 por debajo de 0).

### 2. Hora de dormir y hora de inicio para cada día de la semana

Desde la 2.4.0, la aplicación para móvil fija una hora de inicio distinta para
cada día (*Ajustes detallados de fin de día*), y la regla de cada día tiene su
propia hora de dormir. PlayGuard configura la alarma de hora de dormir para
todos los días o según el día de la semana (de lunes a viernes, el fin de
semana o un solo día); la hora a la que se puede volver a jugar es una sola
para todos los días.

- Los bytes de la hora de dormir por día están **verificados** en la 22.0.0
  (2026-10-14: una hora de dormir configurada con PlayGuard, releída del bloque
  y con 1954–1959); PlayGuard sigue comprobando cada escritura de la hora de
  dormir contra lo que indica la consola y, si no coincide, la deshace.
- **Hace falta:** una prueba en consola: un bloque con horas de dormir
  distintas en dos días (configuradas con PlayGuard o con la aplicación para
  móvil) confirmaría que la consola hace sonar la de cada día; y el código para
  una hora de inicio por día.

### 3. Excepciones para programas concretos

La aplicación para móvil puede dejar que un juego determinado quede fuera del
nivel de restricción (por ejemplo, permitir la comunicación en un solo juego).
PlayGuard muestra cuántos juegos hay en la lista de comunicación libre (comando
1039), pero no cuáles.

- El formato de las entradas de la lista solo se conoce en parte (un ID de
  aplicación y después un byte `01` cuyo significado está por aclarar); la
  lista en bruto está en el informe de diagnóstico.
- **Hace falta:** un informe con una lista conocida (uno o dos juegos añadidos
  desde la aplicación), para descifrar las entradas. Después, mostrarlas por su
  nombre y, más tarde, añadir y quitar.

### 4. Historial de introducciones del PIN

Desde la 2.5.0, la aplicación para móvil muestra cuándo se introdujo el PIN en
la consola y puede avisar a los padres.

- **Se desconoce** si la consola lo registra en algún sitio que PlayGuard pueda
  leer: el registro de eventos de juego (`pdm:qry`, que ya se lee para
  *Actividad*) o el propio servicio de control parental.
- **Hace falta:** un volcado del registro de eventos de juego de una consola en
  la que se haya introducido el PIN, para buscar un evento a esa hora.
- Lo que PlayGuard ya tiene: su propio historial de cambios (*Preferencias ›
  Historial de cambios*) anota sus desbloqueos temporales, no los que se hacen
  desde el menú HOME.

### 5. Informe mensual

La aplicación para móvil envía un informe de actividad mensual.

- Nada lo impide: *Actividad* ya lee todo el registro de eventos de juego. Falta
  una vista por mes (por juego, por cuenta, por día) y la misma exportación.

## Fuera de alcance

| Aplicación para móvil | Por qué no |
|---|---|
| Notificaciones push, control a distancia, un segundo padre o madre, hasta ocho consolas | PlayGuard se ejecuta en la consola, sin conexión, y nada suyo se ejecuta en segundo plano |
| Ajustes de GameChat | Solo para Nintendo Switch 2, en la que Atmosphère no funciona |
| Restricciones de compra | Ajustes de la cuenta Nintendo, en los servidores de Nintendo, no en la consola |

## Lo que piden las reseñas de las tiendas

Tampoco está en la aplicación para móvil; se anota aquí porque los padres lo piden.

| Petición | Estado |
|---|---|
| Un límite por cuenta de usuario | No es posible con el temporizador de juego de la consola: un solo límite para toda la consola. Un sysmodule de sustitución lo hace ([comparación](compatibility.md)) |
| Un aviso unos minutos antes del final, en la consola | Los avisos son los de la propia consola; PlayGuard no los cambia |
| Una hora de inicio antes de la cual no se pueda usar la consola | Cubierto por la hora de «volver a jugar» de la hora de dormir; por día, es la carencia 2 |
| Ajustes cambiados con la consola apagada y aplicados más tarde | No procede: PlayGuard cambia la consola directamente |
