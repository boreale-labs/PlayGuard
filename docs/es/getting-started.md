<!-- translated from docs/getting-started.md, sha256 6203a8f9b0c7 -->
# Guía de inicio

De la tarjeta SD a una consola configurada para tu hijo o tu hija, en unos diez minutos, y después las tareas de cada día. Volver al [README](../../README.md).

## Antes de empezar

- **Una consola con Atmosphère.** PlayGuard maneja el control parental de la propia consola a través de un servicio restringido: necesita un firmware personalizado. ¿Consola sin modificar? No puede ayudar ([solución de problemas](troubleshooting.md#consola-sin-modificar)).
- **Un firmware compatible.** De 21.0.0 a 23.6.0 para todas las funciones; con los anteriores, todo menos el temporizador de juego; uno más reciente se abre en solo lectura hasta que una versión lo admita ([compatibilidad](compatibility.md)).
- **Un solo límite para toda la consola.** El temporizador de juego es el de la consola: es el mismo para todos los usuarios. Para tener límites distintos para cada niño hace falta otra herramienta ([por qué](compatibility.md#playguard-o-un-sysmodule-de-sustitución)).

¿Quieres echar un vistazo antes? [Prueba PlayGuard en el navegador](https://guard.boreale.dev/simulator/?not_set_up=1&utm_source=github&utm_medium=docs), con una consola simulada en su primer inicio.

## 1. Instálalo

Busca *PlayGuard* en la Homebrew App Store o en la App Store de sphaira e instálalo. O a mano: extrae `playguard.zip` de la [última versión](https://github.com/boreale-labs/PlayGuard/releases/latest) en la raíz de la tarjeta SD ([instalación](install.md)).

> [!TIP]
> Extrae también `playguard-rescue.zip`, el sysmodule de recuperación opcional. No hace nada hasta que lo necesitas, y es la única forma de volver a entrar si un límite de 0 minutos lo bloquea todo y has olvidado el PIN ([¿Consola bloqueada?](troubleshooting.md#consola-bloqueada)).

## 2. Ábrelo de la forma correcta

Abre PlayGuard **sobre un juego** (mantén pulsado R al iniciar un juego, con hbmenu, sphaira o la Homebrew App Store), con **el usuario de un padre o una madre**:

- sobre un juego, PlayGuard se ejecuta como aplicación, con toda su memoria; desde el álbum se ejecuta como applet, con menos;
- la consola cuenta el tiempo pasado en PlayGuard como tiempo de ese juego y lo asigna al usuario elegido al iniciarlo: el de un adulto, no el de un niño;
- ese tiempo cuenta como tiempo de juego del niño, salvo que *Protección › PIN › Pausar el control parental mientras estoy en PlayGuard* esté activado (activado por defecto): entonces, una vez introducido el PIN, PlayGuard pone en pausa el control parental mientras estás en él, y se reactiva al salir.

## 3. Sigue *Primeros pasos*

En el primer inicio, PlayGuard pregunta qué apariencia prefieres (*Horizonte*, *Boréale* o *Mosaico*; se puede cambiar cuando quieras en *Preferencias › Apariencia*) y después aparece la guía *Primeros pasos* (más adelante: *Ayuda e info › Ayuda y diagnóstico › Primeros pasos*). *Hoy* muestra los mismos pasos en una tarjeta hasta que se completan (*1 de 3*):

1. **El PIN.** El PIN de la propia consola, que el menú HOME pide para iniciar un juego pasado el límite o para cambiar los ajustes. Evita 0000, 1234 o 2580: PlayGuard señala un PIN que cualquiera probaría primero.
2. **Un límite diario.** El mismo todos los días, o uno para entre semana y otro para el fin de semana. Cambia cualquier día suelto más adelante en *Tiempo de juego*.
3. **El reloj de red.** El temporizador de juego cuenta con él. Una consola que nunca llega a los servidores de Nintendo lo mantiene impreciso: consulta el paso 5.

## 4. Desvincula la aplicación móvil

¿Sigue vinculada a la aplicación *Control parental* de Nintendo (o, en una consola de segunda mano, a la de otra persona)? *Protección › App Control parental*. Si no, la próxima sincronización de la aplicación sobrescribe lo que hayas configurado en PlayGuard. Funciona sin conexión.

## 5. Ajusta el reloj de red

*Tiempo de juego › Reloj de red › Medir el desfase del reloj* consulta tres servidores de hora públicos, y luego *Ajustar el reloj de red*. Ajustar el reloj pone a cero el tiempo de juego de hoy, así que hazlo antes de que juegue el niño.

Una consola sin Internet: cuando ningún servidor responde, PlayGuard ofrece ajustar el reloj de red al reloj de la consola. Comprueba antes el reloj de la consola con un móvil o un reloj, con *Configuración de la consola › Consola › Fecha y hora › Sincronizar el reloj por Internet* desactivado ([detalles](features.md#reloj-de-red)).

## 6. Elige qué pasa cuando se acaba el tiempo

*Tiempo de juego › Cuando se acabe el tiempo*: la consola muestra «Se acabó el tiempo» y luego **suspende el juego** o **solo avisa**. Suspender detiene el juego sin pelea, pero se puede perder el progreso sin guardar; avisar se lo deja al niño. Añade una **alarma de hora de dormir** en la misma pestaña si quieres.

## 7. Protege el propio PlayGuard

*Protección › PIN › Proteger PlayGuard con el PIN*:

- **Antes de un cambio** — cualquiera puede mirar, solo el padre o la madre cambia algo;
- **Para abrir PlayGuard** (predeterminado en una instalación nueva) — una pantalla de bloqueo al iniciar;
- **Nunca** — PlayGuard lo señala en la campana mientras haya un PIN definido.

## 8. Entrega la consola

*Hoy › Mostrar al niño* muestra solo el tiempo restante y cuándo termina el juego, lo bastante grande para leerlo desde el otro lado de la habitación. Ⓐ y el PIN devuelven las pantallas del padre o la madre.

> [!IMPORTANT]
> **Un juego que se deja abierto en el menú HOME sigue contando.** Ciérralo o pon la consola en modo de reposo ([qué cuenta](features.md#qué-cuenta-como-tiempo-de-juego)).

## Tareas de cada día

| Para… | Dónde |
|---|---|
| Dar más tiempo hoy | *Hoy › Tiempo extra* (+15 min, +30 min, +1 h). Se retira solo al día siguiente. |
| Dar más tiempo otro día | *Hoy › Tiempo extra › Otro día…* |
| Terminar por hoy | *Hoy › Terminar por hoy*: ahora, o dentro de 5 minutos para guardar. |
| Cambiar el límite de un día | *Tiempo de juego › Límites por día*: Ⓐ en el día, ↑/↓, y luego **+** para guardar. |
| Pasar del curso escolar a las vacaciones | *Tiempo de juego › Límites por día › Perfiles*. |
| Ver quién ha jugado a qué | *Actividad*: por juego, por cuenta, hoy, 7 días, desde siempre; exportación. |
| Bloquear todos los juegos por ahora | *Protección › Bloquear todos los juegos*. Al desactivarlo, vuelven los límites anteriores. |
| Pedir una pausa tras un rato de juego | *Tiempo de juego › Pausas para los ojos* ([pausas para la vista](features.md#pausas-para-la-vista)). |
| Poner un tope a toda la semana | *Tiempo de juego › Límite semanal ›* ([detalles](features.md#límite-semanal)). |
| Compartir un tiempo de juego entre una Switch y una Switch 2 | *Conexiones › Consolas vinculadas ›* ([detalles](features.md#consolas-vinculadas)). |
| Poner una hora de dormir, o una por día | *Tiempo de juego › Hora de dormir* (*Por día* para entre semana, el fin de semana o un día). |
| Proteger un homebrew del menú HOME | *Protección › Homebrews protegidos ›* ([detalles](features.md#forwarders)). |
| Consultar el registro | *Ayuda e info › Registros e informes › Abrir el registro de la app* (el nivel registrado se elige debajo). |
| Deshacer un cambio | **ZR** *Deshacer* justo después, o *Copias › Historial de cambios* en cualquier momento. |
| Guardar una copia de los ajustes | *Copias › Hacer una copia de los ajustes* (nunca el PIN). |
| Saber qué requiere tu atención | La campana (Ⓨ): lo que hay que hacer en ámbar, lo que conviene saber con una «i». |

## Y después

- Cada pestaña y cada ajuste: [funciones](features.md).
- Algo no funciona como se espera: [solución de problemas](troubleshooting.md#problemas-habituales).
- Lo que hace la consola, y con qué certeza lo sabemos: [cómo funciona el control parental](../parental-controls.md) (en inglés).
