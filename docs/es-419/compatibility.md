<!-- translated from docs/compatibility.md, sha256 a0d2ce244742 -->
# Compatibilidad

Firmware, Atmosphère y lanzadores compatibles, emuMMC y sysMMC, y cómo se compara PlayGuard con un sysmodule de reemplazo. Volver al [README](../../README.md).

## Versiones compatibles

**Probado en una consola** — PlayGuard se ejecutó en estas:

- **Firmware 23.6.0** — Atmosphère 1.12.x
- **Firmware 23.0.1** — Atmosphère 1.12.1
- **Firmware 22.0.0, 22.1.0, 22.5.0** — Atmosphère 1.11.x
- hbmenu, sphaira y el Homebrew App Store

**Debería funcionar, sin probar** — nada en PlayGuard lo impide, pero nadie lo ha reportado todavía ([se agradecen los reportes](https://github.com/boreale-labs/PlayGuard/discussions/categories/console-reports)). Cada firmware necesita un Atmosphère que lo inicie: el indicado o cualquiera más reciente. La página de compatibilidad del sitio muestra estos reportes junto con los que se dejan en la [ficha de PlayGuard en Bivouac](https://bivouac.boreale.dev/app/playguard/).

- **Firmware 23.0.0** — Atmosphère 1.12.0. Los mismos comandos que 23.0.1 en la tabla de [switchbrew](https://switchbrew.org/wiki/Parental_Control_services) (en inglés).
- **Firmware 21.0.0 → 21.2.0** — Atmosphère 1.10.x. Todas las funciones.

**Antes de 21.0.0, todo menos el temporizador de juego** — funcionan las restricciones, el PIN, el desbloqueo temporal, la actividad, el reloj de red, la app para celular y el historial. El bloque de configuración del temporizador de juego (0x44 bytes) solo tiene esta estructura desde 21.0.0, así que PlayGuard desactiva lo que depende de él: los límites diarios, la alarma de hora de dormir, el tiempo extra y *Bloquear todos los juegos*.

- **Firmware 20.0.0 → 20.5.0** — Atmosphère 1.9.x
- **Firmware 19.0.x** — Atmosphère 1.8.0
- **Firmware 18.0.0 → 18.1.0** — Atmosphère 1.7.x
- **Firmware 17.0.x** — Atmosphère 1.6.x
- **Firmware 16.0.0 → 16.1.0** — Atmosphère 1.5.x
- **Firmware 15.0.x** — Atmosphère 1.4.x
- **Firmware 14.x** — Atmosphère 1.3.x
- **Firmware 13.x** — Atmosphère 1.1.0 → 1.2.6
- **Firmware 12.x y anteriores** — Atmosphère 1.0.0 y anteriores

PlayGuard comprueba que Atmosphère esté en ejecución, no su versión: lo que cuenta es el firmware que inicia. *Consola* muestra ambos.

## Para tener en cuenta

### Lanzadores

Se recomienda iniciarlo sobre un juego (title override). La aplicación indica si se ejecuta como aplicación (sobre un juego, o desde su propio forwarder en el menú HOME) o como applet (Álbum). Sobre un juego, la consola cuenta el tiempo en PlayGuard como tiempo de ese juego. En la actividad, se asigna al usuario elegido al iniciar: ábrelo con el usuario de un adulto, no con el de un niño. El temporizador de juego es el de la consola, el mismo para todos los usuarios: cuenta ese tiempo sin importar quién abrió PlayGuard, salvo que el temporizador esté desactivado o que el PIN haya puesto en pausa el control parental ([detalles](features.md#el-pin-pone-en-pausa-el-control-parental-mientras-estás-en-playguard)).

### Menús HOME de reemplazo

El menú HOME es el que revisa los límites de la consola antes de iniciar un juego, así que un menú HOME de reemplazo también tiene que hacerlo. [SwitchU](https://github.com/PoloNX/SwitchU) lo hace desde su versión 1.4.2: su autor lo probó con PlayGuard y respeta los límites de tiempo de juego, las restricciones al iniciar y al reanudar, el desbloqueo de un padre o madre con el PIN y el bloqueo cuando se acaba el tiempo. Otros menús de reemplazo no se han probado ([se agradecen los reportes](https://github.com/boreale-labs/PlayGuard/discussions/categories/console-reports)).

### Nintendo Switch 2

Experimental, desde la 1.5.0, y mucho menos probada que en una Switch: guarda una copia de tu tarjeta SD. Las versiones publicadas incluyen `playguard-switch2.zip` para una Switch 2 con kaiHEN; no existe Atmosphère para ella. Escribe como en una Switch 1, sin modo desarrollador: el PIN (en la pantalla de la propia consola), el nivel y sus restricciones, el tiempo de juego, el tiempo extra, las órdenes a distancia y la eliminación del control parental. El reloj de la consola, desvincular la aplicación del celular y eliminar juegos no están disponibles allí. Una sonda de consola verificó la mayoría de estas escrituras con el firmware 23.0.1; las del propio PlayGuard no se han verificado en ninguna consola, y con otro firmware pregunta antes de escribir. Allí no se comprueba ni se muestra nada sobre Atmosphère (sus versiones, los parches de firma, los forwarders, la redirección DNS). *Conexiones › Boreale Link* instala, inicia, detiene y quita allí el agente, como complemento de kaiHEN; Pulka lleva el mismo complemento y muestra la misma pantalla, y ninguna de las dos aplicaciones pone su copia encima de una más reciente; necesita kaiHEN 1.0.0 o posterior (ouncebrew/kaihen): con una versión anterior lo dice, o pide reiniciar la consola cuando la tarjeta ya está al día, y el resto de PlayGuard sigue funcionando. Tampoco se ha probado en ninguna consola. En ella, el agente también puede mostrar un breve aviso sobre el juego (quedan 10 minutos, tiempo agregado, límite o hora de dormir con la alarma desactivada): desactivado por defecto, se activa en la pantalla del agente y todavía no se ha probado en una consola. Su agente compartido es un complemento de kaiHEN que se inicia con kaiHEN, lo cual se puede desactivar en su pantalla. En modo desarrollador, *Conexiones › Componentes* ofrece además la versión para Switch 2 de la sonda de consola de Boréale; allí no aparecen ni el agente de Switch ni el módulo de recuperación. Si la consola se congela al lanzar kaiHEN, borra la carpeta `kaihen/plugins/boreale-link/` de la tarjeta SD, o vuelve a poner en ella un archivo vacío `flags/manual.flag`.

### Firmware más reciente

Por encima del firmware más reciente probado en una consola, PlayGuard se abre en **solo lectura** y comprueba si una versión más reciente es compatible con él. Si la hay, ofrece actualizar (en el propio PlayGuard, con sphaira o con el Homebrew App Store). Si no, tú eliges: solo lectura, solo lectura con las herramientas de desarrollo (para investigar el firmware) o todas las funciones bajo tu propia responsabilidad. La elección se puede recordar para ese firmware y esa versión de la aplicación; *Consola › Compatibilidad* vuelve a mostrar la pantalla. Esa pantalla también cuenta los reportes de otros jugadores para este firmware y este modelo de consola (cuántos dicen que funciona, con o sin un ajuste del control parental cambiado, cuántos tuvieron problemas): solo informan y no desbloquean nada. Se leen de un archivo en GitHub al abrir la pantalla; sin conexión, la pantalla lo dice y todo lo demás funciona igual.

**Firmware validado.** Cuando suficientes jugadores reportan que cambiar un ajuste del control parental funciona en un firmware más reciente, sin ninguna falla, el autor de PlayGuard puede agregarlo a una [lista validada](../../validated-firmware.json) pública para ese modelo de consola. En cada inicio con un firmware más reciente, PlayGuard lee esa lista en GitHub (no se guarda nada en la consola): si tu firmware está en ella, para tu versión de PlayGuard o una anterior, todas las funciones están disponibles como en un firmware verificado, sin la pantalla. Una elección que pediste recordar se sigue aplicando. Sin conexión, o si la lista no se puede leer, PlayGuard es de solo lectura y eliges tú, como arriba. Un firmware retirado de la lista vuelve a ser de solo lectura en el siguiente inicio; hasta entonces el agente sigue como PlayGuard lo dejó.

### emuMMC y sysMMC

Cada una tiene su propio control parental, y PlayGuard solo ve el del sistema en el que se ejecuta. En emuMMC, *Consola* y *Primeros pasos* lo indican; en sysMMC también, cuando hay una emuMMC configurada en la tarjeta SD. Configura el control parental en ambas, u oculta el menú de arranque de hekate para que un niño no pueda elegir el otro sistema. PlayGuard guarda por separado el historial, los respaldos y el estado de cada sistema (la sysMMC y la emuMMC, en `nand/`); las preferencias y los perfiles son compartidos.

### ¿Puede hacer que baneen la consola?

PlayGuard nunca se comunica con Nintendo: en línea, solo se conecta a servidores de hora públicos, a GitHub (los reportes de otros jugadores sobre un firmware más reciente, actualizaciones, y los informes que envíes), a switchbrew (el firmware más reciente y sus notas de la versión) y a la CDN del Homebrew App Store, `switch.cdn.fortheusers.org` (la versión de PlayGuard que ofrece). Lo que hace que baneen una consola es un firmware personalizado o una emuMMC que se conecta en línea con Nintendo ([preguntas frecuentes de switchbrew](https://switchbrewdocs.readthedocs.io/en/latest/faq.html), en inglés). No hay ningún baneo documentado relacionado con cambios en el control parental o en el reloj; eso no es una garantía.

### Una consola sin Internet

Para eso está PlayGuard, y el temporizador de juego igual necesita un reloj de red ajustado. Sin un servidor de hora al que consultar, *Tiempo de juego › Reloj de red › Medir la diferencia horaria* ofrece ajustarlo al reloj de la consola: verifica primero el reloj de la consola, con *Sincronizar el reloj por Internet* desactivado, y activa esa opción solo después (consulta [reloj de red](features.md#ningún-servidor-responde)).

### Notificaciones en el celular

Desde 22.0.0, una consola que sigue vinculada a la app para celular puede avisar al adulto cuando se ingresa el PIN en la consola ([switchbrew](https://switchbrew.org/wiki/22.0.0), en inglés). No se sabe si los desbloqueos de PlayGuard lo activan.

## Por qué PlayGuard

A los niños les encantan los videojuegos, y los videojuegos son pantallas: ponerles un límite es parte de cuidarlos. En una Switch sin modificar, la app para celular de Nintendo se encargaba de eso. Cuando la consola usa un firmware personalizado, se abre todo un mundo nuevo, y el control parental se pierde, porque la app para celular ya no llega a la consola. Saber cuánto tiempo jugaron, poner un límite, lograr que el juego se detenga sin pelear ni otros "cinco minutitos más" se volvió difícil.

Las pocas herramientas que existían no cumplían: reportes de actividad poco mantenidos y poco detallados, controles parentales básicos e incompletos. Tampoco quería un reemplazo hecho a medida, ni un sysmodule siempre en ejecución en segundo plano. La idea era **reutilizar al máximo el control parental de la propia consola**, con todo lo que ya hace —el límite, el PIN, los avisos, la suspensión— y traer de vuelta su configuración a la consola. Eso es PlayGuard.

Manejar el control parental de la propia consola también abre la puerta a mucho más: enviar el tiempo de juego a un servidor en casa, recibir órdenes de él, Home Assistant, automatizaciones. El primer paso ya está aquí, un enlace opcional con Home Assistant por MQTT ([guía](../home-assistant.md), en inglés); hacia dónde podría ir después está en el [horizonte de la hoja de ruta](../../ROADMAP.md#horizon) (en inglés).

## ¿PlayGuard o un sysmodule de reemplazo?

PlayGuard maneja el control parental integrado en la consola (el servicio `pctl`), sin conexión. El otro enfoque lo reemplaza con un sysmodule, por ejemplo [NS Parental Control](https://github.com/TristanIsrael/NSParentalControl) (un sysmodule y un overlay de Tesla / Ultrahand).

| | PlayGuard | Un sysmodule de reemplazo |
|---|---|---|
| **Límite de tiempo de juego** | Uno para la consola (el temporizador de la propia consola) | Uno por cuenta de usuario |
| **PIN, avisos, suspensión** | Los de la consola | Los suyos propios |
| **En segundo plano** | Nada (el sysmodule de recuperación opcional solo actúa al arrancar, cuando un archivo `RESCUE` se lo pide; el agente del enlace con Home Assistant, también opcional, solo funciona una vez instalado) | Un sysmodule, desde el arranque |
| **Después de una actualización del firmware** | El control parental de la consola sigue funcionando; PlayGuard se abre en solo lectura hasta que una versión sea compatible con el firmware | El control depende de que el sysmodule siga funcionando |
| **Eliminado de la tarjeta SD** | Los límites siguen en la consola | El control desaparece con él |

**¿Necesitas un límite distinto para cada niño?** Elige un sysmodule de reemplazo: el temporizador de la consola tiene un solo límite para toda la consola. Si no, PlayGuard conserva el control parental de Nintendo y simplemente lleva su configuración a la consola.
