<!-- translated from docs/features.md, sha256 9db205786c3c -->
# Funciones

Qué hace cada pestaña, cómo escribe PlayGuard sin riesgos y qué cuenta la consola como tiempo de juego. ¿Es nuevo en PlayGuard? Empieza por [primeros pasos](getting-started.md). Volver al [README](../../README.md).

<!-- github-only: the website shows each language's screenshots, in the page's theme -->

Las capturas muestran el tema oscuro, el predeterminado de PlayGuard (en inglés).

| Hoy | Consola |
|---|---|
| ![Hoy](../../images/screenshots/dashboard.png) | ![Consola](../../images/screenshots/console.png) |
| **Tiempo de juego** | **Tiempo de juego › edición de un día** |
| ![Tiempo de juego](../../images/screenshots/play_timer.png) | ![Edición de un día](../../images/screenshots/per_day.png) |
| **Actividad** | **Un juego** |
| ![Actividad](../../images/screenshots/activity.png) | ![Un juego](../../images/screenshots/activity_game.png) |
| **Protección › Restricciones de edad** | **Tiempo de juego › Reloj de red** |
| ![Restricciones de edad](../../images/screenshots/restrictions.png) | ![Reloj de red](../../images/screenshots/clock.png) |
| **Protección** | **Preferencias** |
| ![Protección](../../images/screenshots/protection.png) | ![Preferencias](../../images/screenshots/preferences.png) |

## Controles

| Botón | Qué hace |
|---|---|
| ↑/↓ | Mover |
| Ⓐ | Confirmar |
| Ⓑ | Volver o cancelar (dos veces en la barra lateral para salir) |
| Ⓧ | Actualizar (en las pestañas que leen la consola) |
| Ⓨ | Notificaciones, desde cualquier pestaña |
| **−** | *Preferencias*, desde cualquier pestaña (en el pie de página, lo primero que se omite cuando los botones propios de una pantalla necesitan el espacio) |
| **L** / **R** | La pestaña anterior o siguiente arriba, de la última a la primera |
| **L3** | Cuadrícula o lista, en las pantallas de juegos |
| **ZL**, **ZR** | En *Todos los juegos*: qué se muestra y en qué orden |
| **+** | Guarda los límites por día (y la semana editada en *Tiempo de juego*) |
| **ZL** | *Ayuda* sobre una configuración con un **?** junto a su nombre |
| **ZR** | *Deshacer*, durante unos segundos después de guardar un cambio |

La aplicación está organizada en pestañas, como la Configuración de la consola; cada una tiene su sección más abajo.

- **Lo que falló se indica en un cuadro de diálogo; lo que funcionó, en un aviso breve.** Un cuadro de diálogo solo indica lo que se aplica a esta consola en ese momento: que el juego en curso se suspendería, solo cuando hay un juego abierto; que la app para celular podría sobrescribir un cambio, solo cuando está vinculada y puede sincronizarse.
- **El encabezado** indica, en todas las pestañas, que el control parental está desbloqueado temporalmente (su píldora), y que la aplicación está en solo lectura (su píldora dice entonces *Solo lectura*, y las acciones que escribirían aparecen en gris y se rechazan indicando dónde desactivarlo); al tocarla, lleva a donde se deshace (*Hoy › Reactivar*, la pantalla del firmware o *Desarrollador*). El pie de página indica los botones que los abren desde cualquier pestaña: ⊖ para *Preferencias*, Ⓨ para las notificaciones (con su número).
- **En modo de solo lectura**, las acciones siguen en su lugar, en gris, y explican por qué al presionarlas.

## El aspecto: Cadran

El aspecto de PlayGuard se llama Cadran: una barra de íconos para las pestañas, una paleta azul marino o blanco frío (según el tema), tarjetas en lugar de listas. El encabezado muestra el nombre y la versión de la app, y la barra indica el nombre de la pestaña abierta. Cada pestaña se abre en lo más importante (un anillo, mosaicos, tarjetas, chips), con sus demás opciones debajo.

- **La píldora del encabezado** indica de qué trata la pestaña (*Control parental activo*, *Temporizador activo*…); mientras el control parental está desbloqueado, lo indica en todas las pestañas, y al tocarla se abre *Hoy › Reactivar*; mientras está en pausa para ti (ve [más abajo](#el-pin-pone-en-pausa-el-control-parental-mientras-estás-en-playguard)), indica *Control parental en pausa*, sin alarmas, y al tocarla explica qué es. El texto secundario nunca baja de 15 px, para poder leerlo desde el sillón en una TV. El reloj del pie de página muestra las horas y los minutos (*16:00*).
- **Los cuadros de diálogo** son tarjetas con los botones en forma de píldora, la confirmación en turquesa (en coral cuando elimina o detiene algo).
  - Las opciones se abren como una tarjeta encima de las indicaciones de los botones, con la actual sobre un turquesa suave con su marca de verificación. El contorno turquesa es solo del foco, en todas partes: un nivel, una cuenta, una opción vigente conserva el fondo suave.
  - Un cuadro de diálogo largo se difumina en su parte inferior mientras hay más, y su advertencia (un juego a punto de suspenderse) va primero, en una tarjeta ámbar.
  - Un fallo lleva como título lo que falló, el código de error en pequeño debajo del motivo, y ofrece *Enviar un informe* cuando ayuda.
  - Los mensajes aparecen como tarjetas debajo del encabezado, con una marca de verificación turquesa para lo que se hizo y una marca ámbar para lo que se rechazó.
- **Las demás pantallas** adoptan el mismo aspecto: el editor por día de un perfil muestra la semana como en *Tiempo de juego* (se edita de la misma forma, con el relleno rápido como mosaicos); *Juegos instalados* y *Todos los juegos* presentan sus líneas en tarjetas; *Perfiles* y *Ayuda y diagnóstico* le dan a cada línea su ícono.
- **Tamaño del texto** (*Preferencias*, o **AA** en el encabezado):
  - *Automático*, la opción predeterminada, agranda todos los textos un 25 % mientras la consola está en la base, en la TV, y los devuelve a su tamaño en modo portátil; *Más grande* los mantiene agrandados, *Muy grande* los agranda un 50 %, *Normal* nunca.
  - Los nombres de las pestañas de la barra lateral también crecen, un 25 % igualmente; el título, la etiqueta y la fecha del encabezado y las indicaciones de botones y el reloj del pie de página crecen un poco menos (del 15 al 20 %), porque sus filas ya están llenas. Un nombre demasiado largo para su lugar en un idioma se dibuja un poco más chico, nunca más que en tamaño normal, en vez de cortarse. Los nombres de los niveles de restricción conservan su tamaño, que ya es grande.
  - Cambia de inmediato, en todas las pantallas, sin reiniciar.
  - El 25 % sale de una TV de 55" en 4K: el texto más pequeño (15 px) mide entonces 14.6 mm de alto en mayúsculas, 20′ de arco a 2.5 m, donde la lectura es cómoda (16′ en tamaño normal, el mínimo indispensable).
- **Efectos visuales** (*Preferencias › Apariencia*): *Automático: completos en la TV* mantiene el halo de fondo y cada movimiento de la interfaz mientras la consola está en la base: las pantallas y sus líneas que suben a su lugar, el anillo que se dibuja y se desliza hasta un nuevo valor, el latido del anillo de la pantalla del niño en sus últimos minutos, las pequeñas respuestas a una pulsación. En la mano (en modo portátil o sobremesa, cargando o no) omite todos ellos, y vuelven en cuanto se coloca la consola en la base. *Siempre completos*, la opción predeterminada, los mantiene también en la mano. *Menos movimiento* omite todo movimiento decorativo, también en la base, y mantiene el halo: para quienes se cansan con el movimiento.
- **Barra lateral** (*Preferencias*): *Automático: abierta al elegir una pestaña*, la opción predeterminada, deja la barra lateral reducida a sus íconos mientras una pestaña tiene el foco, para que la pestaña tenga el espacio; al volver a la barra (Ⓑ o ← desde una pestaña, o al tocar un ícono), se abre por encima de la pestaña con los nombres, y se vuelve a plegar en cuanto se entra en una pestaña (→, Ⓐ o al tocar la pestaña). La pestaña conserva su ancho en ambos casos: nada se mueve debajo. *Siempre abierta* mantiene los nombres junto a los íconos, como antes; *Solo íconos* deja solo los íconos, con las pestañas más anchas. Plegada, la insignia ámbar de una pestaña se ubica en la esquina de su ícono.
- **Registros y reportes** (*Ayuda e info*): *Abrir el registro de la app* abre el registro como una terminal (el del agente o el de la app: hora, nivel, módulo, texto; desplazamiento, filtro por nivel, módulo o búsqueda, exportación). *Nivel registrado* es Error, Advertencia, Info, Depuración o Detallado (Depuración y Detallado solo mientras el modo desarrollador está activado): Error y Advertencia indican lo que falló o se rechazó; Info, cada cambio hecho a un ajuste, un perfil, un respaldo o un forwarder; Depuración, las decisiones (qué juegos se comprobaron, qué archivo se conservó o se apartó); Detallado, cada lectura y escritura. *Tamaño de un archivo de registro* y *Archivos anteriores conservados* definen la rotación de los archivos de registro de la app y del agente. *Reportes conservados*, *Borrar reportes después de* y *Espacio para reportes* definen cuántos informes guardados, archivos de fallo, registros de sesión y enlaces de informes enviados en línea se conservan.
- **Ayuda sobre una configuración:** un **?** junto al nombre de una configuración indica que hay más que leer. **ZL** (*Ayuda* en el pie de página) o un toque en la marca la abre: qué hace la configuración, qué cambia en la práctica, un consejo y lo que conviene saber. Abrirla no cambia nada; ZL, Ⓑ o *Aceptar* la cierra. Las configuraciones cuyo nombre lo dice todo no la tienen.
- **Deshacer:** después de guardar un cambio, **ZR** *Deshacer* queda unos segundos en el pie de página: abre ese cambio en el historial de cambios, para restablecer el valor anterior. Un historial de cambios vacío lo indica en una tarjeta.

## Notificaciones — lo que requiere tu atención, desde cualquier pestaña

Una campana en el encabezado, a la izquierda de la versión, reúne lo que requiere la intervención del adulto; Ⓨ abre la lista desde cualquier pestaña. Su contador cuenta todas las entradas de la lista, pendientes o informativas (*5* para dos cosas pendientes y tres versiones más recientes): ámbar mientras haya una pendiente, gris cuando solo hay información. Marcar una entrada como leída, o ignorar una, la quita de la cuenta. Las insignias de las pestañas solo cuentan las entradas pendientes que pertenecen a una pestaña, así que su suma puede ser menor que el número de la campana: la lista lo indica en su primera línea (*7 notificaciones, 4 en las pestañas*).

A la izquierda de la campana, el idioma (su código, *FR*, *EN*…) y el tema (un sol para el claro, una luna para el oscuro, un círculo medio lleno cuando sigue a la consola), y luego el tamaño del texto (**AA**, con su A grande en turquesa mientras el texto está agrandado): al tocarlos se abre la misma lista que en *Preferencias*, y **−** abre *Preferencias* desde cualquier pestaña. Un nuevo tema o una nueva paleta se aplica de inmediato en todas las pantallas, sin volver a crear nada; un nuevo idioma también, y cada pantalla se vuelve a crear en la misma pestaña con el foco en la misma línea, chino y su propia fuente incluidos. La lista de temas termina con la paleta ([más abajo](#preferencias)).

### Pendiente

Cada uno con una señal de advertencia ámbar, contado en ámbar en la campana; se mantiene hasta que se resuelve:

- todavía no hay PIN, o un PIN que cualquiera probaría primero (0000, 1234, 1212, 2580…: se evalúa en la consola, nunca se muestra);
- un PIN en la consola mientras PlayGuard se abre sin él (*Proteger PlayGuard con el PIN* en *Nunca*);
- el control parental desbloqueado temporalmente (*Reactivar*);
- tiempo extra de un día anterior que falta restablecer;
- la alarma de “Se acabó el tiempo” desactivada;
- cambios hechos fuera de PlayGuard;
- la consola que no cuenta el tiempo de juego;
- un reloj de red impreciso.

### Para tu información

Cada uno con una “i”, contado en la campana; se puede marcar como leído:

- un límite que sigue reducido por *No jugar más hoy* de un día anterior (*Restablecer*);
- una nueva versión instalada (*Novedades*; tras una actualización en su lugar, la compilación anterior conservada), o una versión más reciente de PlayGuard;
- un informe enviado en línea (*Mostrar el enlace*), o PlayGuard cerrado de forma inesperada la última vez (*Enviar un informe*);
- el tiempo de juego de la semana (cada 7 días hasta que se lea; con la comparación por día con la semana anterior), y un límite superado dos o más de los últimos 7 días cuando la consola solo avisa;
- un respaldo de la configuración por hacer (ninguno todavía, o ninguno en 30 días);
- todos los juegos bloqueados durante una semana;
- una nueva cuenta de usuario;
- la app para celular vinculada;
- el reloj de red desajustado al iniciar.

### Consola

Las entradas sobre la consola más que sobre el control parental van al final, en una línea que Ⓐ abre (abierta de entrada cuando no hay nada más). Se cuentan en la campana como las demás (la insignia de la pestaña Consola solo cuenta las pendientes):

- juegos instalados que no pueden iniciarse (*Comprobar los juegos instalados*), parches de juegos que hay que revisar;
- la tarjeta SD casi llena (menos de 500 MB);
- un archivo propio de PlayGuard que no se pudo apartar o escribir en la tarjeta SD;
- un componente con algo pendiente: un agente o un módulo de recuperación más reciente por instalar, o la consola que hay que reiniciar para el módulo de recuperación, hasta que se reinicie (*Abrir* lo muestra en *Conexiones › Componentes*);
- una compilación que no terminó de iniciarse y de la que se volvió atrás (*Enviar un informe*).

Las informativas: una compilación de la que se volvió atrás, un firmware no probado con esta versión, una versión más reciente de Atmosphère, hekate o el firmware (leída de las comprobaciones del agente cuando las hace (activadas de forma predeterminada, *Conexiones › Componentes*); si no, comprobada por PlayGuard en segundo plano al iniciar cuando la última comprobación tiene más de un día; la entrada del firmware aconseja esperar a que Atmosphère sea compatible), una versión más reciente de la integración de Home Assistant (una vez que esta indicó qué versión tiene Home Assistant: *Novedades* muestra lo que cambió desde entonces y el código QR que la abre en el Marketplace), el número de serie no ocultado en emuMMC, el control parental propio del otro sistema, un archivo propio de PlayGuard encontrado dañado y apartado (un aviso breve al iniciar lo indica). También ahí: el agente Boréale desaparecido de la tarjeta SD sin haberse eliminado desde PlayGuard (con el último día en que se vio); Ⓐ abre la pestaña *Conexiones* para volver a instalarlo. Si otro homebrew o tú lo quitaron a propósito, márcalo como leído.

### Los otros homebrews de Boréale

Debajo de las entradas propias de PlayGuard, cada otro homebrew de Boréale instalado en la consola que tenga algo que decir obtiene una sección con su nombre: lo que está descargando, lo que falló, lo que te espera ahí (lo pendiente o fallido, en ámbar). Ⓐ en una inicia ese homebrew en la pantalla que indica en cuanto se cierra PlayGuard; cuando PlayGuard no se inició desde el menú homebrew, un mensaje dice que lo abras desde ahí. Nada del otro homebrew se ejecuta dentro de PlayGuard. Lo pendiente o fallido ahí se cuenta en la campana junto con lo de PlayGuard, y se vuelve a leer cada minuto mientras la pantalla principal está abierta; *Preferencias › Notificaciones › Las notificaciones de los otros homebrews de Boréale* desactiva las secciones y su conteo. A cambio, las entradas propias de PlayGuard se muestran en sus campanas, y al abrir una ahí se inicia PlayGuard en la pestaña donde se atiende. Una vez al día, la búsqueda de actualizaciones del propio PlayGuard también busca una versión más reciente de cada otro homebrew de Boréale instalado, y guarda la respuesta en `config/boreale/updates.conf`: un homebrew con una versión más reciente tiene su propia línea en esa lista (*Pulka 1.4 está disponible*), y Ⓐ en ella abre *Ayuda e info*. Los homebrews leen ese archivo en lugar de consultar la red cada uno; una comprobación que no puede llegar a la red deja la última respuesta.

### Cómo se comportan las entradas

- Cada sección enumera sus entradas en un orden fijo, sin importar qué comprobación terminó primero.
- **En la barra lateral**, una insignia ámbar junto al nombre de una pestaña cuenta sus entradas pendientes, ahí donde se resuelven: la pestaña Protección (sin PIN, un PIN débil, PlayGuard sin su PIN, desbloqueado temporalmente), Tiempo de juego (la alarma desactivada, la consola que no cuenta, el reloj de red), Hoy (cambios hechos fuera de PlayGuard, tiempo extra por restablecer), la Consola (sus entradas de arriba). Las entradas ignoradas y las informativas no se cuentan.
- Dentro de la pestaña, la misma insignia está en la fila donde se resuelve cada una (*Reloj de red*, *Juegos instalados*, *Almacenamiento*, *Parches de juegos*; *PIN ›* (en Protección: abre *Definir o cambiar el PIN*, *Proteger PlayGuard con el PIN*); *Avanzado* de Tiempo de juego para la alarma), y la pestaña se abre en la primera de ellas. Una fila sin valor propio indica antes, en ámbar, para qué es la insignia (*Fácil de adivinar*, *Impreciso*).
- **Ⓐ** en una entrada aplica la solución (*Activarla*, *Ajustarlo*, *Actualizar*…) o abre la pestaña donde se hace. Una entrada desaparece sola una vez que se resuelve lo que indica.
- **Ⓧ** marca una entrada informativa como leída; **Ⓨ** las marca todas. Una entrada marcada como leída sigue leída en el siguiente inicio, hasta que su texto cambie.
- **Ignorar:** algunas entradas pendientes se pueden ignorar con Ⓧ, tras una confirmación y el PIN: un PIN que cualquiera probaría primero, PlayGuard que se abre sin el PIN, la alarma de “Se acabó el tiempo” desactivada, la tarjeta SD casi llena (nunca la falta de PIN, el control desbloqueado, el reloj, el temporizador de juego que no cuenta ni los archivos propios de PlayGuard). Una entrada ignorada deja de contarse y aparece al final, en *Ignorados*, donde Ⓐ la vuelve a contar. Vuelve sola 30 días después (salvo que *Volver a contar los avisos ignorados después de 30 días* esté desactivado), cuando lo que indica se resuelve y luego vuelve a ocurrir, o, para el PIN, con un PIN nuevo de otra longitud.
- **Mensajes recientes**, al final de la lista: los últimos diez mensajes que PlayGuard mostró un momento desde que se inició, cada uno con su hora; Ⓐ vuelve a mostrar uno. Nunca se cuentan, y la lista queda vacía de nuevo en el siguiente inicio.
- *Preferencias › Notificaciones* desactiva tres tipos: versiones de Atmosphère, hekate y el firmware; el tiempo de juego de la semana; los avisos (copias, segundo sistema de la consola, juegos bloqueados).
- El estado detrás de todo esto se lee al iniciar PlayGuard, cada minuto en la pantalla principal y cada 5 s mientras se muestra *Hoy*.

## Hoy — el día de un vistazo

*[Probarlo en el simulador ›](https://guard.boreale.dev/simulator/?utm_source=github&utm_medium=docs)*

### El anillo y la línea

**El tiempo restante** en un anillo: un día sin juego indica *Sin jugar*, no *0 min*; el tiempo extra dado hoy aparece como un segmento más claro en su extremo, y el anillo se desplaza hasta cada nuevo valor.

Debajo, lo que detiene el juego primero:

- antes del final del tiempo o de la alarma de hora de dormir, el resto del día como una línea, con el momento actual a su izquierda, y cada uno de ellos como una marca con su hora (*16:40 tiempo agotado*, *21:00 hora de dormir*), en turquesa hasta la primera, en ámbar en sus últimos 15 minutos;
- si no, en palabras: la alarma de hora de dormir una vez agotado el tiempo del día, la hora en que se puede volver a jugar; mientras el control parental está desbloqueado, el límite de hoy en pausa y por qué.

### Las acciones

- **Tiempo extra**, sus cantidades en una fila (+15 min, +30 min, +1 h), cada una a una pulsación, y luego **…** para cualquier otra (una duración, otro día): una cantidad seleccionada desplaza el final del tiempo en la línea (*con 15 min más*), o indica en la marca de la alarma de hora de dormir que esta sigue llegando antes; la primera se destaca en turquesa cuando quedan 15 min o menos, o nada. El tiempo extra de un día anterior que nunca se restableció se restablece con el siguiente tiempo extra o *No jugar más hoy*, en la misma escritura, para que no quede subido.
- **Terminar por hoy**, **Mostrar al niño**.
- **Límite de hoy…**: el límite de hoy elegido en el momento, escrito tras una confirmación.
- **El perfil vigente**, por su nombre, una vez guardado un perfil (*Perfiles…* cuando ninguno coincide): Ⓐ los enumera, con el vigente marcado, para aplicar otro tras una confirmación (los días que cambian), o *Administrar los perfiles…*.
- Mientras el control parental está desbloqueado, **Reactivar** va primero, a todo el ancho de la fila, y *Tiempo extra* se hace a un lado.
- Si no hay límite ningún día, **Definir los límites de la semana** abre la semana en *Tiempo de juego*.

### Las tarjetas y las píldoras

- La **alarma de hora de dormir** (la hora en que se puede volver a jugar, o en cuánto tiempo suena cuando la consola no lo indica; desactivada, *Desactivada* en grande y Ⓐ *Configurarla*), el **control parental** y el **reloj de red**, como tarjetas.
- El estado de la consola como **píldoras**:
  - una indica si la redirección DNS de Atmosphère bloquea los servidores de Nintendo, y Ⓐ en ella, cuáles y qué cambia eso: la app para celular no se sincroniza y el reloj de red ya no se ajusta solo;
  - otra, al abrirlo como aplicación, que el tiempo que se pasa en PlayGuard cuenta: como ese juego cuando se abre sobre un juego (*Abierto desde un juego*), con el nombre de su ícono cuando se inicia desde un forwarder del menú HOME (*Abierto desde su ícono de HOME*), y Ⓐ explica cómo;
  - un juego que se deja abierto en el menú HOME aparece como una píldora ámbar (*sigue contando*, y Ⓐ explica por qué), cuando la píldora sobre el tiempo del propio PlayGuard no lo indica ya;
  - ninguna de las dos mientras el control parental está en pausa para ti: el tiempo que se pasa aquí entonces no es el del niño.
- Las píldoras muestran primero lo que requiere la intervención del adulto (ámbar, con un triángulo), luego lo que está activado (turquesa, con una marca de verificación) y después el resto (gris, con un punto): la forma lo indica tanto como el color.
- Lo que está bien y lo que solo se informa se agrupan en una sola píldora después de las que requieren la intervención del adulto (*✓ 3 comprobaciones correctas*); Ⓐ sobre ella las muestra, mientras la pestaña siga abierta.
- Debajo de las píldoras, el tiempo extra que falta restablecer (Ⓐ lo restablece) y la alarma de “Se acabó el tiempo” mientras está desactivada (Ⓐ la vuelve a activar).

### El aspecto para empezar

El primer inicio pregunta qué aspecto usar: *Horizonte* (elegido de antemano), *Boréale* o *Mosaico*, cada uno con una imagen de su pantalla principal, en el tema en uso. Ⓐ elige el que tiene el foco y después se abre *Primeros pasos*; Ⓑ lo deja para más tarde, con Horizonte. El aspecto nativo de la Switch sigue en *Preferencias › Apariencia*, junto con los otros tres.

Tras una actualización desde una versión que no lo preguntaba (1.4.0 o anterior), la misma pantalla aparece una vez, después de *Novedades*: el aspecto en uso está marcado, *Horizonte* aparece como nuevo, y Ⓑ conserva el aspecto y los colores como estaban. Cuando varias de estas pantallas se suceden, una línea arriba muestra los pasos y en cuál estás.

### Primeros pasos

Hasta que se definan el PIN y los límites de la semana, una tarjeta encima de las demás enumera los tres pasos (el PIN, un límite diario, el reloj de red), cada uno marcado en turquesa una vez hecho o rodeado en ámbar, con cuántos se completaron (*1 de 3*); Ⓐ en uno lo hace ahí mismo.

### ¿La consola está contando?

El tiempo del propio PlayGuard cuenta mientras se ejecuta como aplicación, así que, con un límite hoy, el tiempo restante debería bajar mientras está abierto. Cuando no se movió durante unos 90 s en pantalla (temporizador activado, un límite hoy, sin desbloqueo ni pausa para ti, sin abrir desde el Álbum), una línea ámbar debajo del tiempo jugado indica *La consola no está contando el tiempo de juego en este momento*, con las causas probables:

- el reloj se atrasó (volverá a contar más tarde);
- el reloj de red nunca se ajustó (*Tiempo de juego › Reloj de red*);
- se acaba de escribir un límite (inicia un juego un minuto y vuelve a revisar).

Desaparece en cuanto el tiempo restante vuelve a moverse. Tiempo de juego también lo indica.

### Cambios fuera de PlayGuard

El tiempo de juego de hoy que vuelve a empezar el mismo día (un cambio de reloj lo provoca), el reloj de la consola movido más de 5 minutos, límites distintos de los que PlayGuard vio la última vez (la app para celular, otra herramienta): una tarjeta ámbar encima del anillo hasta que se descarte (Ⓐ) o hasta el día siguiente, y una entrada en el historial de cambios. PlayGuard no se ejecuta en segundo plano: solo ve lo que cambió mientras estaba abierto, o desde la última vez que lo estuvo, cuando vuelve a leer la consola.

### Los ajustes cambiaron de lugar

La configuración de PlayGuard está en siete secciones, las mismas en todos los aspectos: Tiempo de juego, Protección, Consola, Conexiones, Respaldos, Preferencias, Ayuda e info. *Boréale* y *Nativo* las tienen en la barra lateral, bajo *Hoy* y *Actividad*; *Mosaico*, en mosaicos; *Horizonte*, en el panel de **＋**, cada una con unas palabras sobre lo que contiene.

Tras una actualización desde una versión que la tenía en otro lugar, una pantalla dice una sola vez adónde se movió, después de *Novedades* y de la elección del aspecto: solo aparece lo que cambió de lugar desde la versión que tenías, bajo el nombre de su sección. Una primera instalación nunca la muestra. La pestaña con la que se abre PlayGuard, las pestañas ocultas de la barra lateral y los accesos directos se adaptan solos.

### Al llegar al límite

La consola muestra “Se acabó el tiempo” y luego suspende el juego (sin “continuar”) o solo avisa: *Cuando se acabe el tiempo* indica cuál de las dos y permite cambiarlo, una vez que hay un límite o una hora de dormir configurados ([detalles](../parental-controls.md#when-the-time-runs-out), en inglés).

### Tiempo extra y no jugar más hoy

- **Tiempo extra hoy**: +15 min, +30 min, +1 h de forma predeterminada.
- **No jugar más hoy**: límite 0 solo por hoy, *ahora* o *en 5 minutos* cuando se conoce el tiempo jugado (el límite pasa a ser el tiempo jugado + 5 min, tiempo para guardar). Al bloquearse, aparece el “Se acabó el tiempo” de la consola, y el progreso no guardado puede perderse: la confirmación lo indica.
- **Al día siguiente** —al iniciar, o a la medianoche si la aplicación está abierta— PlayGuard restablece el límite habitual:
  - después de tiempo extra, solo, sin preguntar ni pedir el PIN (solo baja el límite, como al reactivar el control parental), desbloqueando un momento si el temporizador está contando y volviendo a bloquear de inmediato. Espera mientras no puede escribir (modo de solo lectura, un firmware no compatible, *Bloquear todos los juegos* activado) y, una semana después el mismo día, mientras el límite más bajo detendría el juego en curso (entonces, al día siguiente). Para conservar más tiempo un día, cambia el límite de ese día;
  - después de *No jugar más hoy*, pregunta si mantener 0 o restablecer el límite (con el PIN, como cualquier cambio que sube un límite), o lo restablece como cualquier cambio (*Tiempo de juego › Tiempo extra › Tras “No jugar más hoy”, restablecer el límite*); restablecer “sin límite” siempre se pregunta.
- **Tiempo extra otro día** (*Tiempo extra › Otro día…*, al final de su lista): mañana o uno de los cinco días siguientes, cada uno con su límite, y luego la cantidad. El límite de ese día se sube de inmediato, solo para esa fecha, y se restablece solo (solo baja el límite) la próxima vez que se abre PlayGuard una vez terminado el día; no en una consola en la que no se abre PlayGuard, donde el mismo día de la semana siguiente también lo conserva. Uno a la vez: la lista ofrece entonces quitarlo (su límite se restablece de inmediato). Si mientras tanto cambia el límite de ese día (la semana, un perfil…), ese cambio prevalece: no se restablece nada.
- **La pantalla «se acabó el tiempo» de la consola**, con una hora de dormir configurada: después de un cambio que devuelve tiempo, la consola la deja puesta. PlayGuard la cierra desactivando 5 segundos la hora de dormir de hoy y volviéndola a poner, una vez que el control parental se bloquea de nuevo (no durante esas horas). Antes la anota en la tarjeta SD, así que vuelve aunque PlayGuard se cierre mientras tanto.

### La pantalla del niño

*Mostrar al niño* en *Hoy*, para entregar la consola:

- solo el tiempo restante (mientras el control parental está desbloqueado, el límite de hoy, en pausa), cuándo termina el juego (*Termina hacia las 16:40*; cuando la alarma de hora de dormir llega antes, el anillo hace la cuenta regresiva hasta ella, *45 min antes de dormir*, como en la última hora de un día sin límite), la hora de dormir y lo que pasa cuando se acaba el tiempo;
- pensada para leerse desde el otro lado de la habitación, en la TV; su texto conserva su tamaño, sea cual sea el tamaño del texto (solo el título y el pie de página lo siguen, como en todas las pantallas);
- en los últimos 5 minutos (de juego o antes de la hora de dormir), el final se vuelve ámbar y el anillo late lentamente; la hora de dormir se vuelve ámbar en sus últimos 30;
- Ⓐ y Ⓨ, los botones del adulto, aparecen en pequeño arriba a la derecha, para que el pie de página muestre solo el del niño;
- Ⓐ abre PlayGuard, las pantallas del adulto, con el PIN; Ⓨ da tiempo extra desde ahí, tras el PIN (las cantidades de *Tiempo extra*, sin salir de la pantalla del niño); Ⓑ sale de PlayGuard, sin preguntar nada;
- Ⓧ *Pedir más tiempo*, el botón del niño: elige una de las cantidades de *Tiempo extra* y el adulto recibe la petición en Home Assistant, para concederla o rechazarla desde cualquier lugar. Antes hay que activar *Peticiones de tiempo* (desactivado de forma predeterminada) con el PIN (*Home Assistant › Órdenes recibidas*): hasta entonces el botón lo explica y no envía nada. La pantalla muestra cómo va la petición (en espera, concedida, rechazada, sin respuesta). Una petición a la vez, solo en un día con límite; vence a los 30 minutos o a medianoche, y después de un rechazo o un vencimiento hay que esperar 5 minutos para pedir otra.
- mientras el control parental siga desbloqueado temporalmente (*Desbloquear temporalmente*), la pantalla se abre ofreciendo reactivarlo cuando PlayGuard se cierre (*Reactivar al salir*) o dejarlo desbloqueado: se pregunta al aparecer la pantalla del niño, no cuando el niño sale;
- con *Preferencias › Al iniciar › Iniciar en la pantalla del niño*, PlayGuard se abre en ella, en lugar de la pantalla de bloqueo de *Para abrir PlayGuard* (su PIN lo piden Ⓐ y Ⓨ): las comprobaciones de inicio y sus pantallas (una versión nueva, el firmware, los primeros pasos) esperan a que entre el adulto.

Con el texto más grande, la pestaña Hoy sigue cabiendo en una sola pantalla: la línea encima del título solo indica el día y su límite (*JUEVES · 2 h*), y los botones y las tarjetas se ajustan un poco. Se actualiza cada 5 s (Ⓧ actualiza ahora).

## Actividad — quién jugó a qué, y cuánto tiempo

*[Probarlo en el simulador ›](https://guard.boreale.dev/simulator/?tab=activity&utm_source=github&utm_medium=docs)*

Tiempo por juego **hoy**, en los **últimos 7 días** y **en total**, a partir del propio registro de actividad de la consola, para todas las cuentas o para **una cuenta de usuario** (las cuentas como chips arriba, cuando la consola tiene varias). PlayGuard se abre en la última cuenta que se mostró, o en la elegida en *Cuenta que se muestra primero* (todas las cuentas, o una; al final de la pestaña, con *Todos los juegos*).

### Arriba

- Las cuentas como chips, el período y *Exportar*.
- Hoy, los últimos 7 días y el total como cifras. Debajo de los últimos 7 días, la comparación con los 7 anteriores, por día: ▲ *20 min más al día que la semana anterior* en ámbar, ▼ menos en turquesa, *como la semana anterior* con un margen de 5 minutos.
- Los cuatro juegos más jugados como tarjetas (Ⓐ abre uno); en los últimos 7 días, el que más aumentó respecto de la semana anterior indica cuánto, a partir de media hora (▲ *2 h más que la semana anterior*).
- Si no se jugó nada en el período, una tarjeta lo indica, con *Ver el total* cuando hay algo que ver.

Debajo, dos líneas abren cada una su propia pantalla: *Resumen* y *Horas de juego, últimos 7 días*.

### Gráficos y resumen

- **Un gráfico de los últimos siete días** (hoy a la derecha, con una leyenda debajo), con el límite de esta semana para cada día como una línea y el tiempo que lo supera en ámbar, marcado con !; los totales de hoy, de la semana y de siempre.
- **Un resumen** del período elegido (hoy, los últimos 7 días, los **últimos 30 días** o el total), para la cuenta que se muestra: promedio por día, el juego más jugado, los días jugados y el de más actividad (últimos 7 días), la sesión promedio (en total).
- **Horas de juego, últimos 7 días**: un cuadrado por cada hora de cada día, a partir del día en que empieza la semana (*Preferencias › Idioma y calendario*; el lunes de forma predeterminada en la mayor parte de Europa), más intenso cuanto más se jugó (todos los juegos, la cuenta que se muestra); luego las sesiones (el juego con pausas de menos de 5 minutos cuenta como una sola sesión, aunque se cambie de juego) y su duración promedio, la más larga y su día, las dos horas seguidas con más juego, y el tiempo jugado entre las 21:00 y las 06:00.

### Todos los juegos y la página de un juego

- **Todos los juegos**, en una pantalla propia: cada juego jugado en el período, los más jugados primero, como **cuadrícula de portadas** o como **lista** (L3 alterna, y la elección se conserva), con los datos del juego seleccionado siempre arriba: su ícono y su nombre, el tiempo de juego del período, el total, los inicios y la última partida. Ⓧ elige el período (la pestaña Actividad lo sigue). Una línea debajo abre *Consola › Juegos instalados*. **ZL** muestra todo, solo los juegos o solo los homebrews, cada uno con su número; **ZR** los ordena por tiempo jugado, última partida o nombre (un título sin nombre va al final). La pantalla dice ambas cosas, con *Predeterminado* cuando una cambió; siempre se abre con todo, en el orden elegido en *Preferencias*.
- Los íconos se leen alrededor del juego seleccionado (no en modo applet, para ahorrar memoria); un control gris los reemplaza hasta que llegan, y para un juego que no tiene ícono.
- Una biblioteca grande muestra sus primeros 50 juegos y luego *Mostrar todos los juegos* (100 juegos como máximo en modo applet); la exportación siempre los incluye todos. PlayGuard lee 256 juegos como máximo (primero los de esta semana): más allá de eso, la pestaña Actividad, Todos los juegos y la exportación (salvo CSV) indican que faltan algunos, y el total los deja fuera.
- **Ⓐ en un juego:** última y primera partida, inicios y clasificación por edad, las cifras de hoy, de los últimos siete días y de siempre, y los siete días en barras. Después, una línea para cada cosa: *Sesiones*, *Mes a mes* y *Por cuenta de usuario* (sus listas, cada una en su pantalla), *Nombre e imagen*; un homebrew tiene primero *Jugado por*. Los juegos eliminados conservan sus totales, incluso uno eliminado antes de instalar PlayGuard mientras el registro de juego de la consola todavía lo mencione, y su nombre una vez que PlayGuard lo vio (si no, *Juego eliminado* y su Title ID). Los programas de la propia consola (el menú HOME, el Álbum, Nintendo eShop…) nunca cuentan como juegos: si aparece el Title ID de alguno de ellos, se le llama por su nombre y no como un juego desconocido, y un applet que agregue un firmware más reciente y que PlayGuard todavía no conozca aparece como *Applet del sistema* con su Title ID.
- **Sesiones** (Ⓐ en un juego, luego *Sesiones*): cuándo se jugó, sesión por sesión. El número de sesiones y su duración media, la más larga, el tiempo por día de la semana en barras y después las 50 últimas, cada una con su día, su hora de inicio y de fin, su duración y la cuenta que jugó. En los datos de una cuenta solo están sus propias sesiones, sin el nombre de nadie más; un homebrew asignado a una cuenta cuenta como suyo. Las pausas de menos de 5 minutos siguen en la sesión, salvo que otra cuenta tome el relevo. Se lee del registro de juego de la consola al abrir la pantalla, con un porcentaje que indica el avance: la consola borra con el tiempo sus entradas más antiguas, así que la pantalla dice cuándo empieza el registro, y las importaciones y los días más antiguos no tienen sesiones.
- **Cambiar el nombre** (Ⓐ en un juego y luego *Nombre e imagen › Cambiar el nombre*): un nombre propio para un juego o un homebrew, por ejemplo uno eliminado que se quedó sin nombre. La Actividad, los juegos instalados, la campana y las exportaciones de lo que muestran esas pantallas lo usan (las exportaciones conservan al lado el ID de título). *Restaurar el nombre original*, que muestra ese nombre, lo recupera con una pulsación. Se pide el PIN como para cualquier cambio. No se escribe nada en la consola: el menú HOME, los forwarders, el historial de cambios, el registro por día y *Home Assistant* conservan el nombre original. Un homebrew mantiene el nombre elegido cuando se vuelve a crear su forwarder, y dos homebrews con el mismo nombre elegido aparecen en una sola línea.
- **Cambiar la imagen** (Ⓐ en un juego y luego *Nombre e imagen › Cambiar la imagen*): una imagen propia en lugar del ícono de un juego o un homebrew, por ejemplo uno eliminado que se quedó sin ícono. Deja archivos JPEG o PNG (8 MB, 4096 píxeles de lado y 8 megapíxeles como máximo) en `config/boreale/playguard/icons` en la tarjeta SD, o elige una captura del álbum; los archivos con el nombre del juego o su ID de título aparecen primero. L y R mueven el cuadrado que se conserva cuando la imagen no es cuadrada. La Actividad, los juegos instalados y sus comprobaciones la usan. PlayGuard guarda una copia pequeña (256 × 256): una imagen grande no ralentiza ninguna lista y el archivo se puede borrar; si la copia falta o está dañada, el ícono original vuelve solo. *Restaurar el ícono original* lo recupera con una pulsación. Se pide el PIN como para cualquier cambio. No se escribe nada en la consola: el menú HOME, los forwarders y *Home Assistant* conservan el ícono original. Un homebrew mantiene su imagen cuando se vuelve a crear su forwarder. No está en el modo applet, que no muestra íconos.
- **Los homebrews** (un forwarder del menú HOME: el del propio PlayGuard, los que creó, los que creó otra app) cuentan en la Actividad igual que los juegos, ya que el temporizador de juego de la consola cuenta su tiempo: cada uno con el nombre de su homebrew, *PlayGuard* para el suyo, el último nombre que vio PlayGuard para uno que se eliminó después o, si no, *Homebrew* y su Title ID. El enlace con Home Assistant solo publica los juegos por su nombre; el tiempo de los homebrews se envía como un solo total. La consola no abre ninguna cuenta en un forwarder, así que ese tiempo está en *Todas las cuentas*, pero en las cifras de nadie. En una consola con varias cuentas, *Actividad › Quién juega a los homebrews* (o *Jugado por* en la pantalla del homebrew) asigna cada homebrew a la cuenta que lo juega: todo su tiempo, pasado y futuro, cuenta entonces en la Actividad de esa cuenta. Dos forwarders con el mismo nombre (uno creado de nuevo, o por otra app) aparecen en una sola línea. Esto solo cambia lo que muestra la Actividad: los límites, el límite semanal, los datos de la consola y el registro por día siguen igual. Home Assistant sigue esta elección y también muestra el tiempo del homebrew en esa cuenta, hoy y esta semana. Una cuenta eliminada de la consola ya no tiene ningún homebrew. También se puede elegir al crear un forwarder en *Protección › Homebrews protegidos* (*¿Quién juega a …?*, después del nombre) o en su ficha; si un homebrew con ese nombre ya está asignado, no se vuelve a preguntar. *Elegir un usuario al iniciar* evita elegir aquí: la consola anota entonces quién jugó. Al activarlo se quita la asignación, para que ningún tiempo cuente dos veces.

### Cuentas

- El tiempo de un juego que no tiene ninguna cuenta de usuario (algunos juegos nunca piden una, o la cuenta se eliminó después) aparece como *Sin cuenta (o una cuenta eliminada)*, a partir de un minuto.
- Una cuenta de usuario que PlayGuard nunca había visto se marca en ámbar en la pestaña durante 30 días (*Cuenta nueva desde el …*: crear una cuenta nueva es una forma conocida de empezar de cero) y se registra en el historial de cambios; las cuentas que ya estaban cuando PlayGuard las lista por primera vez no se marcan.

### Exportar

- **Exportar a la tarjeta SD** (*Exportar*) en CSV, JSON, XLSX (Excel) o PDF, una columna por día, y luego los últimos 7 días, los últimos 30 días y el total.
- **El registro por día** (*Exportar › El registro por día*): cada día que PlayGuard conservó, una fila por día, juego y cuenta, en los mismos cuatro formatos. PlayGuard agrega los seis días completos anteriores a hoy a su propio historial (en la tarjeta SD, un archivo por año y por sistema) cada vez que lee los datos de juego. También lee todo el registro de juego de la consola una primera vez, y después una vez por semana, y agrega los días más antiguos que faltan en su historial, también para cada cuenta: un día en que no se abrió la app no se pierde, mientras la consola todavía lo tenga (con el tiempo borra sus entradas más antiguas). CSV y JSON usan el [formato `activity-daily`](../config.md#activity-daily-the-play-time-history-to-exchange) (en inglés), legible en una hoja de cálculo o en otra herramienta.
- **Importar** (*Importar*, a la izquierda de *Exportar*): lee un archivo día por día, un JSON o un CSV en el [formato `activity-daily`](../config.md#activity-daily-the-play-time-history-to-exchange) (en inglés), de `sd:/config/boreale/playguard/import/` (una hoja de cálculo de otra consola, una exportación anterior, un script), o el historial propio del otro sistema (*Desde el otro sistema*, en una consola con sysMMC y emuMMC). Una vista previa indica cuántas líneas se leyeron, el período y los juegos que abarcan, cuántas son nuevas, cuántos días ya tienen datos y qué líneas se omiten y por qué; no se escribe nada hasta que confirmes. Las lecturas propias de la consola siempre prevalecen sobre un archivo; entre dos importaciones se queda la primera. Una importación es un solo lote: *Importaciones hechas* las enumera, y cada una se quita de un solo paso. Los días importados alimentan el archivo de historial y su exportación; nunca cambian un límite.
- **Este año** y **Todo el historial** (en la lista de períodos, con *Últimos 30 días*): las mismas tarjetas, el mismo resumen y *Todos los juegos* sobre el historial con fechas que PlayGuard guarda en la tarjeta SD (los días completos de la consola, leídos cada vez que se abre la app, y lo que importaste), con el juego de hoy sumado. Llega tan atrás como el registro de la consola la primera vez que PlayGuard lo leyó. La pantalla propia de un juego enumera sus últimos doce meses. *Total* sigue siendo el total de la consola más lo que agregaron las importaciones, con la parte importada indicada aparte (*de ellas 3 h importadas*): una importación que cubre días que la consola ya contó en su total cuenta dos veces, así que importa lo que la consola nunca vio. Una importación sin cuenta solo aparece en *Todas las cuentas*. Ninguno de los dos períodos se exporta ni se envía a Home Assistant.
- Se abre de inmediato con los últimos datos leídos (guardados en la tarjeta SD entre una sesión y otra), que se actualizan en segundo plano cuando tienen más de un minuto; Ⓧ los vuelve a leer ahora, con un indicador de carga.
- Los tiempos son aproximados si se cambió el reloj de la consola.

### La actividad de las consolas vinculadas

Con [consolas vinculadas](#consolas-vinculadas), junto a las cuentas aparece una etiqueta **Esta consola**. Ofrece *Esta consola*, *Todas las consolas vinculadas*, una consola o una persona (las cuentas emparejadas en *Quién juega*). Una consola sola no muestra nada de esto.

- Las cifras, las barras de la semana, *Por consola*, *Quién jugó* y los juegos son los de todo el grupo en el período elegido. Cada cifra dice qué parte viene de cada consola; un juego jugado en dos consolas es una sola línea.
- Nada se cuenta dos veces: el día de una consola viene solo de ella, y el tiempo importado de un archivo no entra en las cifras del grupo.
- Una consola ausente se indica en ámbar con la fecha de sus últimas noticias: cuenta lo que jugó hasta entonces. Los días que una consola nunca envió se dan por faltantes, no por no jugados.
- Ⓐ sobre una consola muestra solo esa; otra vez, todas. Ⓐ sobre un juego jugado en varias consolas dice cuánto en cada una.
- En un día leído del broker, los juegos no se distinguen por persona: los totales están completos y la pantalla lo dice.

Cuánto historial de las otras consolas se conserva se elige en [Consolas vinculadas](#consolas-vinculadas) (*Tiempo de juego de las otras consolas*).

## Tiempo de juego — la semana es el editor

*[Probarlo en el simulador ›](https://guard.boreale.dev/simulator/?tab=play_timer&utm_source=github&utm_medium=docs)*

### Editar la semana

Ⓐ en un día lo edita:

| Botón | En la edición |
|---|---|
| ↑/↓ | Lo cambia de 15 en 15 min, de hora en hora al mantenerlos presionados |
| ←/→ | Pasa al día siguiente |
| Ⓛ | Lo copia de lunes a viernes |
| Ⓡ | Lo copia al fin de semana |
| Ⓨ | Sin límite |
| Ⓧ | Una duración exacta (*Ingresar una duración…*: ↑/↓ de 15 en 15 min, de hora en hora al mantenerlos presionados, Ⓛ/Ⓡ de 5 en 5 min, con OK seleccionado) |
| Ⓐ o Ⓑ | Termina la edición (Ⓐ indica qué día: *Listo el lunes*; todavía no se guarda nada) |

- En la pantalla táctil, al tocar un día se edita, y luego un toque en su parte de arriba o de abajo lo cambia en 15 min.
- Los cambios se guardan juntos, con **+** o *Guardar*, como en el editor por día (la confirmación enumera los días cambiados, antes → después); *Descartar* los deshace. Los cambios se conservan al pasar a otra pantalla, incluido el editor por día; al salir de PlayGuard con cambios pendientes, pregunta si guardarlos.
- Dentro de la barra de cada día, el tiempo jugado la última vez que tocó ese día (incluido hoy, todas las cuentas). Pasado el límite, la barra está llena y su parte superior en coral, en la misma proporción que el tiempo por encima del límite respecto del tiempo jugado; una leyenda debajo de la semana lo indica (*límite superado*), y el límite también está en coral. Los días posteriores a hoy muestran el juego de la semana pasada, más tenue (seleccionado: *El viernes pasado: 2 h 10 jugado de 2 h*).
- Un día cambiado y todavía sin guardar tiene su límite en ámbar y su barra rodeada de ámbar; debajo de la semana, los datos del día seleccionado (*jueves: 1 h 20 jugado de 2 h*).
- Encima de la semana, en ámbar, un límite alcanzado y lo que hace entonces la consola, o la consola que no cuenta el tiempo de juego.
- `0` minutos significa *no jugar ese día*; *Quitar el límite de tiempo de juego* desactiva el temporizador.

### Las reglas, una línea cada una

Cada línea dice lo que está definido y abre su propia pantalla corta; lo que ahora no tiene efecto no se muestra. Con una barra lateral (*Boréale*, *Nativo*), la semana va primero, encima de las líneas; los otros aspectos la tienen en *Límites por día*, y *Horizonte* también en sus *Reglas*.

- **Límites por día ›** la semana, que se edita como arriba, con sus opciones rápidas: *Mismo límite todos los días*, *De lunes a viernes…*, *Fin de semana…* (una lista rápida o una duración exacta, *Ingresar una duración…*), y los **perfiles**. No se escribe nada antes de *Guardar*. Mientras *Bloquear todos los juegos* está activado, la línea lo dice y abre *Protección*, donde se desactiva.
- **Límite semanal ›** un presupuesto para toda la semana ([más abajo](#límite-semanal)). De él y de las pausas para los ojos se encarga el agente Boréale: cuando no está instalado, la línea dice *Instalar el agente* y abre *Conexiones › Componentes*; un límite o unas pausas definidos antes se conservan e indican *no se aplica* en ámbar.
- **Hora de dormir ›** la alarma, por día de la semana, y a partir de cuándo se puede volver a jugar ([más abajo](#alarma-de-hora-de-dormir)).
- **Cuando se acabe el tiempo**: suspender el programa o solo avisar; aparece cuando hay un límite o una hora de dormir. Lo que hace cada opción está en su ayuda. Elegir *Suspender el programa* con las pausas para los ojos activadas avisa de que dejarán de funcionar.
- **Pausas para los ojos ›** ([más abajo](#pausas-para-los-ojos)): no aparece mientras el control de tiempo suspende el programa, salvo si están activadas (en ámbar: entonces no hacen nada).
- **Tiempo extra ›** las cantidades que se ofrecen y el restablecimiento del límite habitual.
- **Reloj de red ›** y si es preciso, ya que los límites dependen de él ([más abajo](#reloj-de-red)).
- **Avanzado ›** las acciones de depuración y *Quitar el límite* (el historial permite deshacerlo).

Cada confirmación enumera los días que cambian, antes → después. Mientras el control parental está desbloqueado temporalmente, es *posible* que el tiempo de juego no se cuente: todavía es una pregunta abierta ([documentación](../parental-controls.md#still-open), en inglés).

### Pausas para los ojos

*Tiempo de juego › Pausas para los ojos* pide un descanso tras un rato de juego seguido (*Recordarme tras*: desactivado, 30, 45, 60 o 90 min, u otra duración de 5 min a 4 h), por una pausa que cuenta a partir de una duración mínima (*Una pausa dura al menos*: 5, 10 o 15 min, u otra de 1 min a 1 h, siempre más corta que el rato de juego). Un día típico: dos horas en cuatro bloques de 30 minutos, con 5 minutos entre ellos. En modo desarrollador las listas agregan valores cortos (2, 5 y 10 min para el rato de juego, 1 y 2 min para la pausa) y *Otro…* acepta un rato de juego desde 2 min, para probar las pausas sin esperar; la consola guarda sus límites en minutos enteros, así que nada por debajo de un minuto.

- **Cómo funciona.** La consola tiene un límite por día y no se puede dibujar nada sobre un juego, así que el recordatorio es el propio mensaje de *Se acabó el tiempo* de la consola: el agente Boréale pone el límite del día al final del bloque actual, y luego lo devuelve una vez que se hizo una pausa o que el juego siguió más allá (otro recordatorio llega un rato de juego después). Una pausa es que el tiempo de juego no avance durante al menos la duración de la pausa, por el motivo que sea: el menú HOME, el modo de suspensión o la consola apagada. El tiempo en suspensión no cuenta como juego, así que un descanso en suspensión no cuesta nada. El límite real del día, cuando llega primero, es el límite como siempre.
- **Necesita *Cuando se acabe el tiempo › Solo avisar*,** o la consola detendría el juego en cada recordatorio (la pantalla lo dice), y la alarma de *Se acabó el tiempo* activada (*Tiempo de juego › Avanzado*), o la consola no muestra ningún mensaje. El agente tiene que estar instalado (*Conexiones › Componentes*): PlayGuard no se ejecuta mientras se juega en la consola.
- **La app Control parental de Nintendo Switch ve cambiar el límite** en cada bloque: más o menos una escritura por bloque, cuatro para dos horas en bloques de 30 minutos.
- **Dónde se guarda:** en `rules.json` de la carpeta del sistema (`breaks`, [formatos](../contributing/formats.md), en inglés), que se vuelve a leer cada vez, así que un cambio hecho desde Home Assistant (*Pause interval*, *Pause length*) es el que se muestra. La primera vez, el archivo se inicia a partir de la semana actual de la consola como la semana que definió el adulto.

### Perfiles

- **Perfiles** guardados en la tarjeta SD: aplicar (un perfil que ya está vigente simplemente lo indica), editar, cambiar el nombre o eliminar uno; guardar los límites actuales o crear uno nuevo.
- Cualquier nombre, en cualquier escritura (*École*, *周末*, *Выходные* …): un nombre sin letras latinas recibe su propio nombre de archivo, y se detectan dos nombres que darían el mismo archivo.
- **Perfil programado** (*Perfiles › Perfil programado*): *Con Home Assistant*. PlayGuard solo funciona mientras está abierto, así que no puede cambiar de perfil el día adecuado por sí solo: lo hace Home Assistant, a partir de un calendario o de las vacaciones escolares, una vez que *Conexiones › Home Assistant* enlaza la consola con él (una automatización que cambia su selector *Perfil*; [la guía de Home Assistant](../home-assistant.md), en inglés). Un perfil programado con una versión anterior se sigue ofreciendo cuando empieza su período, y la línea lo sigue cambiando, quitando o terminando.

### Alarma de hora de dormir

- La hora de la alarma (de 16:00 a 23:45, o *Desactivado*) y la hora en que se puede volver a jugar (de 05:00 a 09:00), la misma todos los días, configuradas con la palanca: arriba y abajo un cuarto de hora, L y R una hora.
- O, con *Por día* (Ⓨ también en el cuadro de diálogo de la alarma), de lunes a viernes, el fin de semana o un solo día, y los demás días conservan la suya (cada grupo de días aparece con su hora). Cuando los días difieren, la línea indica cada grupo de días, y la semana en *Tiempo de juego* muestra la alarma de cada día bajo su nombre.
- Su lugar en la configuración del temporizador de juego, deducido de la configuración de la app para celular, está verificado en una consola (22.0.0); aun así, PlayGuard solo la cambia una vez que la consola informa lo que PlayGuard lee ahí, comprueba la respuesta de la consola después del cambio y restablece la configuración anterior si no coincide.

### Ajustes del tiempo extra y Avanzado

- **Tiempo extra:** las cantidades que se ofrecen (+15/+30/+1 h, +10/+20/+30 min …) y restablecer el límite habitual sin preguntar después de *No jugar más hoy* (el tiempo extra siempre se restablece sin preguntar). Ambas cosas se hacen la próxima vez que se abre PlayGuard, a partir del día siguiente: una consola en la que no se abre conserva el límite de ese día.
- **Avanzado ›**, una pantalla propia: *Quitar el límite*, al final y aparte, en cuanto un día tiene uno; el interruptor de las acciones de depuración y, mientras está activado, activar o desactivar la alarma de “Se acabó el tiempo” y pausar / reanudar la cuenta regresiva. El mismo interruptor permite que un respaldo o el historial restablezcan la alarma. Con *Cuando se acabe el tiempo › Solo avisar*, esa alarma es lo único que avisa de que se acabó el tiempo: no tiene interruptor y sigue activada. PlayGuard la activa cuando eliges *Solo avisar*, y por sí solo si la encuentra desactivada (lo indica, y el historial lo conserva).

### Límite semanal

*Límite semanal ›*, una pantalla propia, define un presupuesto de tiempo de juego para toda la semana además del límite de cada día: 1 h al día como máximo y 5 h en la semana, por ejemplo, con los días elegidos libremente. No se supera ninguno de los dos límites.

- El presupuesto es *Desactivado*, 3 h, 5 h, 7 h, 10 h o cualquier duración; cambiarlo pide el PIN como cualquier cambio que sube un límite. La semana empieza el día que indica *Preferencias › Idioma y calendario › La semana empieza el*.
- La pantalla muestra lo jugado esta semana (todas las cuentas) frente al presupuesto, lo que queda y los días que el presupuesto reduce (*jueves: 40 min en lugar de 1 h*). Cuando no queda nada, el juego se detiene hasta el primer día de la semana.
- La consola solo guarda un límite por día de la semana, así que el presupuesto actúa bajando el límite de un día: el límite de hoy es el menor entre el propio del día y lo que queda de la semana, y los días por venir se bajan de antemano para que quede cubierta la medianoche. Lo hace el agente (el módulo en segundo plano), una vez al día y cada vez que cambia el presupuesto; sin él, nada mantiene la semana dentro del presupuesto: la pantalla lo dice y ofrece instalarlo, guardar el presupuesto para más adelante o desactivarlo, pero no elegir otro.
- Mientras hay un presupuesto, la semana en *Tiempo de juego* es la semana que definiste, no la que bajó el presupuesto; al guardarla también se guarda la semana que el presupuesto retiene para ella (los límites nunca superan el presupuesto). *Desactivado* devuelve tu semana de inmediato. Una semana definida de cualquier otra forma (*Mismo límite todos los días*, el límite de hoy, un perfil, un respaldo, un cambio deshecho desde el historial, *Quitar el límite*) también pasa a ser la semana que definiste, y la pregunta dice lo que deja el límite semanal. La app Control parental de Nintendo Switch ve cambiar el límite del día.
- La configuración está en `nand/<system>/rules.json` (`week_budget_min`, `week_first_day`), que lee el agente; Historial registra las escrituras como *Límite semanal*.
- Home Assistant lo define con el número *Weekly limit* (minutos, 0 = ninguno) y ve *Played this week* y *Left this week*. La orden solo cambia el presupuesto, tanto si PlayGuard está abierto como si la toma el agente; los límites se actualizan en la siguiente lectura del agente (en menos de un minuto). Un límite diario, una semana o un perfil enviado por Home Assistant pasa a ser la semana que definiste, igual que en la consola, y el límite semanal sigue manteniendo los días por debajo.

### Reloj de red

*Reloj de red ›*, una pantalla propia: el reloj del que depende el temporizador de juego. Una consola que nunca llega a los servidores de Nintendo mantiene este reloj impreciso, lo que altera el temporizador de juego.

- **Relojes de la consola y de red**, zona horaria, precisión. Cuando la redirección DNS de Atmosphère (`atmosphere/hosts`) desvía a otro lugar el servidor de hora de Nintendo (`aauth-lp1.ndas.srv.nintendo.net`), la consola ya no puede ajustar su reloj de red por sí misma: esta pantalla, la entrada de la campana y la tarjeta de *Hoy* lo indican y remiten a la medición de abajo.
- **Elegir un servidor NTP público** (≈ 50 incluidos, por región, o uno propio).
- **Medir** con 3 servidores (mediana; un aviso ámbar cuando no coinciden): un cuadro de diálogo muestra el resultado (cuánto está adelantado o atrasado el reloj de red, en grande, la hora de los servidores junto a la del reloj de red, la respuesta de cada servidor) y ajusta el reloj de red desde ahí. Una medición sigue siendo válida durante 2 minutos, con una cuenta regresiva debajo de *Ajustar el reloj de red* (no se ofrece mientras la consola no siga la hora de Internet, porque lo rechazaría). La confirmación lo indica: cambiar el reloj pone a cero el tiempo de juego de hoy, así que vuelve a estar disponible todo el límite.
- **Una comprobación del reloj de red al iniciar**, activada de forma predeterminada (*Reloj de red › Verificar el reloj de red al iniciar*): un pendiente en la campana y un aviso breve cuando tiene un minuto o más de diferencia, solo una información en la campana a partir de 5 s; nunca ajusta el reloj. *Reloj de red* muestra esa misma lectura al abrirse, sin necesidad de volver a medir. Bajo el reloj de red se ve cuánto se aleja del servidor de hora que nombra, en ámbar a partir de 5 s, y a la derecha la hora de ese servidor, que avanza a su lado (un guion hasta que se mide). El reloj de la consola sigue al reloj de red mientras *Sincronizar el reloj por Internet* está activado: entonces forman una sola tarjeta, *Consola*. Si está desactivado, o si difieren, cada uno tiene la suya. *sin sincronizar* es otra cosa: lo dice la propia consola cuando su reloj de red no lo ajustó ni el servidor de Nintendo ni PlayGuard, por muy cerca que esté. *Tiempo de juego › Reloj de red* también dice si es preciso.

#### Ningún servidor responde

En una consola sin Internet, *Usar el reloj de la consola* se ofrece en el cuadro de diálogo del resultado, y *Ajustar el reloj de red al reloj de la consola* debajo de la medición (y en la tarjeta del reloj de red de *Hoy*, cuando falla su medición), detrás de la misma confirmación.

- PlayGuard no tiene nada más con qué comparar el reloj de la consola: la confirmación muestra su hora y te pide que primero la compares con un celular o un reloj, y se rechaza un reloj de consola anterior a 2026 (nunca ajustado).
- Con *Sincronizar el reloj por Internet* desactivado, el reloj de la consola se queda donde está, y activar esa opción después ya no lo hace saltar; con la opción activada, el reloj de la consola ya sigue al reloj de red, así que la confirmación indica que la desactives y ajustes la hora a mano si es incorrecta.
- Solo escribe el reloj, no el control parental, así que no necesita desbloqueo (el PIN de *Proteger PlayGuard con el PIN* sigue aplicándose); como cualquier cambio de reloj, pone a cero el tiempo de juego de hoy.
- Todavía no se probó en una consola.

## Protección — restricciones de edad, el PIN, el desbloqueo, los homebrews

*[Probarlo en el simulador ›](https://guard.boreale.dev/simulator/?tab=protection&utm_source=github&utm_medium=docs)*

Una línea para cada cosa, con su estado al final; cada una abre su propia pantalla corta, y lo que ahora no tiene efecto no se muestra.

- **Restricciones de edad ›** el nivel vigente ([más abajo](#restricciones-de-edad)).
- **PIN ›** definido o no; en ámbar cuando te necesita (ninguno, uno fácil de adivinar, PlayGuard que se abre sin él).
  - **En la pantalla del PIN:** definirlo o cambiarlo (pantalla de PIN del sistema), mostrarlo, proteger PlayGuard con él, volver a pedirlo, pausar el control parental mientras estás en PlayGuard. Sin PIN, solo la forma de definir uno.
  - **Mostrar el PIN**: tras un aviso y el propio PIN, que se pide cada vez; queda registrado en el historial y después se ofrece un PIN nuevo.
- **Bloquear todos los juegos**, un interruptor ([más abajo](#bloquear-todos-los-juegos)).
- **Homebrews protegidos ›** los homebrews del menú HOME, cuáles piden el PIN y el bloqueo del propio menú homebrew ([más abajo](#forwarders)). La línea dice *Menú bloqueado* o *Menú abierto*; nada sin PIN.
- **App Control parental ›** solo mientras está vinculada; en ámbar cuando su próxima sincronización sobrescribiría los límites.
- **Desbloquear temporalmente:** levanta todas las restricciones hasta que las reactives o hasta que la consola se reinicie. No aparece sin PIN ni mientras ya está desbloqueado.
- **Avanzado ›** *Reactivar el control parental tras un cambio* (si PlayGuard reactiva solo el control parental justo después de un cambio que necesitó el desbloqueo, activado de forma predeterminada; si está desactivado, la línea dice *Sigue desactivado tras un cambio* en ámbar) y, al final y aparte, [*Eliminar todo el control parental*](#eliminar-todo-el-control-parental).

### Restricciones de edad

*Protección › Restricciones de edad*, una pantalla propia: lo que los juegos pueden ser y hacer, sea cual sea el tiempo.

- **El nivel de restricción:** Niños pequeños, Niños, Adolescentes y Personalizado, uno al lado del otro como mosaicos, cada uno con lo que restringe (un candado coral para lo restringido, una marca de verificación verde en los demás casos, y los juegos instalados que bloquea; Ⓐ lo aplica; en *Personalizado* ya vigente, Ⓐ abre sus opciones); *Ninguno* debajo. El nivel vigente indica *✓ Actual*; el contorno turquesa solo está donde está el foco. Lo que restringe un nivel (límite de edad, publicaciones, comunicación) se vuelve a indicar antes de aplicarlo; *Ninguno* lo pregunta en coral, ya que quita todas las restricciones.
- **Ajustes personalizados ›** clasificación por edad, publicación en redes sociales y comunicación con otros, en una pantalla corta propia; la línea está ahí mientras *Personalizado* es el nivel vigente (los de un nivel predefinido están en su mosaico y solo cambian con el nivel). *Personalizado* vuelve con las opciones que tenía: se enumeran antes de aplicarlo y después se abre su pantalla.
- **Sistema de clasificación** (PEGI, ESRB, USK, CERO …): la lista indica los países para los que clasifica cada uno (PEGI: la mayor parte de Europa, ESRB: Estados Unidos, Canadá y Latinoamérica, USK: Alemania, PEGI BBFC: Reino Unido…).
- **Juegos instalados que bloquea:** cuántos de los juegos instalados bloquea el nivel vigente por su clasificación por edad (*3 de 15*), y Ⓐ los enumera con su clasificación (*PEGI 16*); el mosaico de cada nivel también lo indica (*Juegos bloqueados · 3*).
  - Las clasificaciones son las de cada juego (sus datos de control, leídos por la comprobación de los juegos instalados al iniciar o desde *Consola › Juegos instalados*), según el sistema de clasificación que usa la consola.
  - Un juego que ese sistema no clasifica no se cuenta, ni tampoco las excepciones configuradas en la app para celular.
  - La pantalla de un juego en Actividad muestra su clasificación, y *bloqueado en el nivel actual* cuando lo está.
- **Modo RV.** Los juegos autorizados a comunicarse están en el informe de diagnóstico, sin procesar, hasta que se entienda su lista.

### Bloquear todos los juegos

*Protección › Bloquear todos los juegos*: un interruptor que pone en 0 el límite de cada día, así que se necesita un PIN para iniciar un juego: un bloqueo ligero, sin clasificaciones por edad ni límites de comunicación.

- Bloquea el inicio de los juegos, no el menú HOME, y necesita un PIN: sin él, o antes del firmware 21.0.0, no aparece.
- Los límites anteriores vuelven cuando se desactiva.
- Mientras está activado, *tiempo extra* y *no jugar más hoy* se rechazan, y los límites configurados de otra forma (un perfil, un respaldo, el historial…) lo reemplazan.

### Proteger PlayGuard con el PIN

El PIN en el propio PlayGuard:

| Opción | Efecto |
|---|---|
| *Nunca* | Sin PIN en PlayGuard (la campana lo señala mientras la consola tiene uno) |
| *Antes de un cambio* | Cualquiera puede mirar, solo el adulto cambia algo |
| *Para abrir PlayGuard* (predeterminado en una instalación nueva) | Una pantalla de bloqueo al iniciar |

- Una vez ingresado, el PIN vale hasta que se cierra PlayGuard; *Volver a pedir el PIN tras 5 minutos* (activado de forma predeterminada) lo vuelve a pedir pasado ese tiempo, y vuelve a mostrar la pantalla de bloqueo de *Para abrir PlayGuard* cuando PlayGuard regresa tras 5 min o más en segundo plano.
- Se comprueba en la capa de servicio, así que ningún cambio lo omite; volver a bloquear nunca lo pide. *Mostrar el PIN* lo pide cada vez, en todos los modos e incluso justo después de ingresarlo, y un `config.json` ausente o dañado cuenta como *Para abrir PlayGuard*.
- La consola muestra la última imagen de la aplicación, desenfocada, sobre su pantalla del PIN: PlayGuard dibuja una lisa para ella, con los colores de su tema y el motivo por el que se pide el PIN (*Para abrir PlayGuard*, *Para cambiar una configuración*, *Para mostrar el PIN*), así que la pantalla protegida no se ve detrás.
#### El PIN pone en pausa el control parental mientras estás en PlayGuard

- Solo con *Protección › PIN › Pausar el control parental mientras estoy en PlayGuard* activado (activado de forma predeterminada; desactivado, ingresar el PIN deja el control parental como está, y el tiempo que se pasa en PlayGuard cuenta como tiempo de juego). Activarlo pide el PIN.
- Una vez ingresado el PIN (la pantalla de bloqueo de *Para abrir PlayGuard*, el primer cambio con *Antes de un cambio*, el regreso desde la pantalla del niño…), PlayGuard desbloquea temporalmente el control parental, para que el tiempo que se pasa en él no se descuente del tiempo de juego del niño; *Abierto desde un juego* desaparece de Hoy.
- La píldora del encabezado dice *Control parental en pausa*, en turquesa; al tocarla explica qué es, con *Reactivar ahora* (y entonces no vuelve a pausarse hasta que se vuelva a ingresar el PIN). Hoy muestra el día tal como es para el niño, y el mosaico de Seguridad dice *Control parental en pausa*, sin advertencia.
- Se reactiva solo en cuanto se sale de PlayGuard (menú HOME, modo de suspensión) o se cierra, también desde el menú HOME (la salida lo espera), y mientras está abierta la pantalla del niño o la pantalla de bloqueo. De regreso en PlayGuard con el PIN todavía válido, vuelve a pausarse.
- No desde el Álbum (ahí el tiempo no cuenta, y puede quedar un juego abierto detrás), no en modo de solo lectura, y nunca sobre un desbloqueo hecho con *Desbloquear temporalmente*, que queda como está.
- Se registra como cualquier desbloqueo: si PlayGuard se detuviera sin volver a bloquear, su siguiente inicio vuelve a bloquear, y un reinicio de la consola lo hace por sí solo. Se basa en que el tiempo no cuenta mientras está desbloqueado, algo deducido pero aún no medido ([más abajo](#qué-cuenta-como-tiempo-de-juego)).
- **El bloqueo del menú homebrew** se hace en *Protección › Homebrews protegidos › Menú homebrew*, tras sus comprobaciones (ve [Forwarders](#forwarders)); se ofrece cuando hay un PIN definido, ya que el bloqueo lo pide.
- **Salir** mientras el control parental sigue desbloqueado pregunta si volver a bloquearlo (*Reactivar y salir* también cierra el juego sobre el que se abrió PlayGuard, y vuelve al menú HOME en lugar de a hbmenu); si en cambio se cierra desde el menú HOME, PlayGuard lo vuelve a bloquear la próxima vez que se inicia, y un reinicio de la consola lo bloquea por sí solo. La pausa propia de PlayGuard no pregunta nada: termina al cerrarse PlayGuard.

### App para celular

- En su propia pantalla (*Protección › App Control parental*): si la app Control parental de Nintendo Switch está vinculada, su última sincronización, y **desvincular** (si no, su próxima sincronización sobrescribe los límites configurados aquí: mientras está vinculada, cada cambio que PlayGuard pide confirmar lo indica).
- Cuando la redirección DNS de Atmosphère (`atmosphere/hosts`) desvía a otro lugar el servidor del control parental de Nintendo, la app no puede sincronizarse: PlayGuard indica entonces aquí *sincronización bloqueada (DNS)* y no menciona la app en ningún otro lugar (ninguna nota en los cuadros de diálogo, ninguna entrada en la campana, ningún paso en los primeros pasos, ninguna píldora en *Hoy*, ninguna ayuda para descifrar, y la desvinculación se confirma sin decir qué sobrescribiría la app).
- Mientras está vinculada y puede sincronizarse, *Antes de desvincular: ayuda a descifrar…* abre la comparación del bloque (consulta [CONTRIBUTING.md](../../CONTRIBUTING.md#no-code-needed), en inglés).

### Eliminar todo el control parental

*Protección › Avanzado*. Dos confirmaciones, irreversible; antes se guarda un respaldo de la configuración.

### Forwarders

*Protección › Homebrews protegidos*: un homebrew en el menú HOME, con su ícono y su nombre, que se inicia desde ahí como un juego (un forwarder de NRO, como los que crea sphaira), y lo que pide el PIN.

- **La lista por grupos:** el de PlayGuard, los demás que creó (protegidos o no, en una sola tarjeta), los creados por otra app, los que ya no están en el menú HOME. Una palabra al final de cada línea: *PIN*, *PIN, con sus propias reglas* (un horario o el límite del día), *Sin PIN*, o lo que hay que mirar, en ámbar (en pausa, sin su `.nro`, por rehacer). Uno protegido tiene un candado en su ícono (una marca de verificación para un menú que se vio funcionar a través de su puerta de acceso), y uno creado aquí sin el PIN, un candado abierto en ámbar.
- **Dos líneas debajo, una pantalla cada una:** *Menú homebrew ›* (bloqueado o abierto, en ámbar cuando está bloqueado y algo falla) y *Reglas ›*, en cuanto un homebrew pide el PIN. Sin PIN en la consola, *Definir un PIN* aparece primero.
- **La pantalla del menú homebrew** empieza con una tarjeta: bloqueado o abierto, sus caminos de vuelta (el forwarder de PlayGuard, los menús protegidos, los que todavía no se iniciaron desde el menú HOME), lo que todavía lo abre sin el PIN y si el sysmodule de recuperación está instalado. Ⓐ en ella enumera qué hacer, cada cosa a una pulsación (el siguiente paso hacia el bloqueo, proteger o eliminar un forwarder que lo abre sin el PIN, *Reinstalar todos*). Debajo: *Bloquear el menú homebrew*, *Proteger todos los forwarders con el PIN* mientras alguno creado aquí se inicie sin él, *Comprobar el menú homebrew* y *Hoja de rescate*.
- **Ⓨ** abre esta parte de la guía (un código QR). Después de eliminar u olvidar un forwarder, o de cambiar su horario sin el PIN, *Pedir el PIN* o *Cerrado al agotarse el tiempo de juego de hoy*, **ZR** lo restablece durante unos segundos (reinstalado con el mismo ID de programa, o el ajuste como estaba).
- **PlayGuard** con una sola pulsación, mientras no esté en el menú HOME: su propio ícono y su nombre, y el forwarder inicia el `.nro` desde el que se abrió PlayGuard.
- **Otro homebrew**: cualquier `.nro` de la carpeta `/switch` de la tarjeta SD (y una carpeta más abajo), en una lista de la A a la Z con su editor, su versión y su carpeta, marcados los que ya están en el menú HOME, con su nombre preguntado primero (el del `.nro`, para conservarlo o cambiarlo), y luego se confirma con lo que mostrará el menú HOME: su ícono, su nombre y su editor. Su ícono es el del `.nro`, convertido al JPEG de 256 × 256 que muestra el menú HOME cuando tiene otro tamaño o es un PNG (un control en su lugar cuando el `.nro` no tiene), como hace sphaira. Una ruta con un espacio se pasa al homebrew entre comillas. Un `.nro` de **32 bits** (uno que empieza con un salto A32, poco común: el cargador del forwarder solo inicia programas de 64 bits) se rechaza de inmediato, con su motivo, antes de que PlayGuard pregunte nada: su forwarder quedaría en el menú HOME y nunca se abriría. Eso incluye las tres disposiciones de 32 bits de los homebrews de Xenosphere (un registro `XEN0` en el MOD0 del `.nro`: Vita32, Ctr32, Big32), que necesitan un cargador de 32 bits que el forwarder de PlayGuard no tiene. La cuarta, **Low39** (un programa de 64 bits en un espacio de direcciones de 39 bits), se acepta, y su forwarder se crea para ella: un espacio de direcciones de 39 bits y cuatro núcleos. Un homebrew configurado para tres núcleos se inicia directamente desde un forwarder de cuatro, y al revés: el cargador inicia el `.nro` en su propio proceso y no vuelve a lanzar nada.
- **Los forwarders del menú HOME**, cada uno con su ícono: los que creó PlayGuard (Ⓐ: detalles, cambiar el nombre, cambiar el editor, cambiar la versión, volver a usar el nombre, el editor y la versión del `.nro`, reinstalar, eliminar) y los de otra app (detalles, eliminar). Ⓐ abre una hoja por secciones (*Este forwarder*, *Al iniciar*, *Protección*, *Instalar y eliminar*) bajo su ícono y su estado, cada línea con su ícono y lo que está configurado ahora (su horario; un interruptor para *Pedir el PIN*, *Cerrado al agotarse el tiempo de juego de hoy* y cada opción de inicio), *Eliminar* en rojo; B o un toque fuera de ella la cierra. *Detalles* enumera sus reglas de la misma forma, y luego su editor, su versión, su `.nro` y su ID de programa; Ⓐ en una regla (o en el editor) la cambia, como en la hoja. Uno cuyo `.nro` ya no está lo indica; uno eliminado en la Configuración de la consola sigue en la lista hasta que se reinstala o se olvida. Reinstalar conserva su ID de programa, así que la entrada del menú HOME se reemplaza, no se duplica; un forwarder creado por otra herramienta para el mismo `.nro` también se reemplaza. *Cambiar la versión* define la versión que el menú HOME muestra para él (caracteres imprimibles, 15 como máximo; si se vacía, vuelve la del `.nro`), y *Usar el nombre, el editor y la versión del .nro* devuelve lo que el `.nro` dice de sí mismo después de cambiar el nombre; ambos conservan el ID de programa, el ícono, la protección y sus reglas, y cada uno queda en el registro.
- **Guardar como archivo NSP** (Ⓐ › *Guardar como archivo NSP*, para uno creado por PlayGuard): el forwarder tal como está ahora (su ícono, nombre, editor, protección y reglas) escrito como un `.nsp` en `config/boreale/playguard/nsp/`, con su nombre y su ID de programa, para guardarlo o abrirlo en otra herramienta. No se instala ni se recuerda nada; un NSP instalado en otro lugar solo se inicia con los mismos parches de firma. Se escribe completo y luego se renombra, para que un archivo cortado por un corte de energía nunca quede con su nombre.
- **Protegido con el PIN** (Ⓐ › *Proteger con el PIN*, para uno creado por PlayGuard que no sea el suyo): iniciado desde el menú HOME, el forwarder abre primero una pequeña puerta de acceso (`config/boreale/playguard/gate.nro`, unos cientos de kilobytes que PlayGuard escribe a partir de sus propios archivos), que muestra de inmediato la pantalla del PIN de la consola, y luego el homebrew una vez ingresado el PIN correcto; B ahí regresa al menú HOME. Alrededor de la pantalla del PIN, la de la puerta: el ícono y el nombre del homebrew, *Protected by PlayGuard* y cómo resultó (iniciando, en su horario libre, PIN no ingresado), con el diseño de la pantalla de carga de PlayGuard, en su idioma y su tema (*Preferencias*) (`make gate-preview` la dibuja en una computadora). Conserva su ID de programa y su ícono, y queda en el historial de cambios. Su fila dice *PIN*, o *PIN, con sus propias reglas* cuando las tiene; *Detalles* (Ⓐ) las enumera. Necesita un PIN en la consola. *Dejar de pedir el PIN* lo pide primero, diga lo que diga *Proteger PlayGuard con el PIN*, igual que eliminarlo o volver a crearlo sin el PIN (*Agregar un forwarder* para el mismo `.nro`). Solo protege el ícono del menú HOME: el `.nro` todavía se inicia desde el menú homebrew, salvo que esté bloqueado (más abajo). Un forwarder protegido por un PlayGuard anterior inicia el propio PlayGuard como puerta, lo que sigue funcionando; *Reinstalar todos* lo pasa a la pequeña puerta.
  - **Horas sin PIN** (Ⓐ en uno protegido): todos los días, de lunes a viernes o el fin de semana, de una hora a otra (también pasada la medianoche), o *De lunes a viernes, y el fin de semana aparte* (una franja para cada uno); *Detalles* indica cuándo. Configurarlo pide el PIN. Sigue el reloj de la consola, que la Configuración de la consola puede cambiar: en cuanto se aleja más de 5 minutos del reloj de red, la puerta pide el PIN de todos modos en ese horario (*Sin horario libre: el reloj de la consola no coincide con el de la red*), y lo mismo cuando no se puede leer el reloj de red para verificarlo (*Sin horario libre: reloj de red no disponible*); *Tiempo de juego › Reloj de red* pone los dos en hora, también en una consola sin Internet.
  - **Horas en que nunca se abre** (Ⓐ en uno protegido), configurado de la misma forma: entonces la puerta dice *No a esta hora* y el horario, y regresa al menú HOME, incluso con el PIN ingresado (la hora de dormir para los homebrew). Tiene prioridad sobre el horario sin el PIN. Con el reloj de la consola a más de 5 minutos del reloj de red, sigue cerrado cuando cualquiera de los dos relojes está en ese horario, y una pausa tras los rechazos se cuenta con el reloj de red y con el reloj continuo de la consola (que ningún ajuste mueve), así que cambiar la hora no lo evita.
  - **Cerrado al agotarse el tiempo de juego de hoy** (Ⓐ en uno protegido): cuando al temporizador de juego de la consola no le queda tiempo hoy, la puerta dice *El tiempo de juego de hoy se agotó* y regresa al menú HOME, con o sin el PIN. Desactivado salvo que se configure.
  - **Las reglas están en el forwarder, no en la tarjeta SD:** el horario, el límite del día y la pausa tras los rechazos van en los propios datos del forwarder (en la memoria de la consola), así que una computadora no puede agregar horario libre editando un archivo; cambiar uno rehace el forwarder, en unos segundos. El forwarder también guarda el SHA-256 de la puerta (`config/boreale/playguard/gate-<hash>.nro`): una puerta modificada en la tarjeta SD no se inicia (error 2347-0100, [solución de problemas](troubleshooting.md#un-forwarder-protegido-muestra-el-error-2347-0100)). Uno protegido por un PlayGuard anterior lee sus reglas de la tarjeta: entonces su horario sin el PIN no se respeta, y la campana ofrece *Rehacer*.
  - **Una pausa tras PIN rechazados** (*Reglas › Pausa tras PIN rechazados*): cinco rechazos seguidos (B en la pantalla del PIN) y el forwarder deja de pedirlo durante 15 minutos, y la puerta indica hasta cuándo; 3, 5 o 10 intentos y 15 minutos o una hora, o nunca. La campana indica qué forwarder está en pausa, y su fila también (hasta cuándo); *Quitar la pausa* (Ⓐ en él, con el PIN) hace que lo vuelva a pedir de inmediato. Cada pausa y cada pausa quitada quedan en el historial de cambios.
  - **Cada intento queda en el historial de cambios**: abierto con el PIN, abierto en su horario o rechazado (B en la pantalla del PIN), a la hora en que ocurrió; los intentos de un mismo tipo, un mismo día, para un mismo forwarder forman una sola entrada, con sus horas. La puerta los anota en la tarjeta SD; PlayGuard los lee la siguiente vez que se inicia. *Respaldos › Mostrar › Homebrew y forwarders* muestra solo estos, los forwarders y el bloqueo.
  - **Intentos de la semana** (en *Respaldos › Historial de cambios* y en *Reglas*): de los últimos siete días, las aperturas de cada forwarder, sus rechazos y en qué días, y las veces que no se abrió; se conservan cuatro semanas. Cuando los rechazos de esta semana superan el doble de los de la semana anterior (cinco como mínimo), la campana lo indica.
  - **La pantalla de la puerta dice más:** su horario sin el PIN mientras lo pide, y los rechazos del día hasta el momento (en ámbar) mientras lo pide y una vez rechazado, debajo de *Pide a un adulto que ingrese el PIN*. Después de *Protected by PlayGuard*, un ícono por cada regla que lleva: un candado abierto (horario sin el PIN), un cuadrado (horario en el que nunca se abre), un temporizador (el tiempo de juego de hoy). Una vez rechazado, Ⓐ lo vuelve a intentar y Ⓑ regresa al menú HOME (lo mismo que esperar 15 segundos), hasta que empieza la pausa después de los rechazos. También indica hasta cuándo se abre sin el PIN, cuándo termina una pausa (*en 12 min*), el tiempo de juego que queda hoy (con *Cerrado al agotarse el tiempo de juego de hoy*) y el código de error cuando la pantalla del PIN no puede abrirse. El marco del ícono toma el color del resultado. Si la puerta llegara a detenerse camino al homebrew, termina a los 10 segundos y regresa al menú HOME, en lugar de dejar la consola en su pantalla.
  - **La pantalla de apertura** (*Reglas › Pantalla de apertura*): iniciada desde el menú HOME, la puerta abre primero el homebrew igual que PlayGuard se abre a sí mismo: centrado sobre el azul noche con la esfera de Cadran a la derecha, el ícono del homebrew sobre un suave halo turquesa, su nombre, *Protected by PlayGuard*, una barra que se llena y, abajo, la marca de PlayGuard con su anillo girando. Luego la pantalla del PIN de la consola, y el homebrew en cuanto el PIN es correcto (en su horario libre, justo después de la barra). Dura 0,8 segundos, como la intro, salvo que se configure en 2, 3 o 5 segundos, o en *Desactivada* (la pantalla del PIN de inmediato); Ⓐ o Ⓑ saltan el resto, y volver a intentarlo tras un rechazo no la muestra otra vez. Se lee de la tarjeta SD en cada inicio (`config/boreale/playguard/gate_wait.txt`), así que cambiarla no rehace los forwarders.
- **Su ícono desde la biblioteca de PlayGuard o desde el álbum** (Ⓐ › *Cambiar el icono*): primero el del `.nro` y los 35 íconos de PlayGuard, uno por tipo de homebrew (emuladores, juegos, partidas guardadas, archivos, instaladores, overlays, trucos, mods, streaming, video, música…, con los colores de PlayGuard), encabezados por el que sugiere su nombre (*Partidas guardadas* para JKSV, *Emuladores* para RetroArch); luego las 30 capturas más recientes del álbum en una cuadrícula, cada una como el ícono que daría, marcado el que está en uso, y X pasa de una parte a la otra; al lado, el ícono que muestra ahora el menú HOME y el que mostrará, el juego en el que se tomó la captura y cuándo (*Hoy*, *Ayer*, al segundo cuando dos se tomaron en el mismo minuto). L y R mueven el cuadrado del ícono a lo largo de la captura (cinco posiciones, de su borde izquierdo al derecho), Y vuelve al del `.nro`, A elige el seleccionado: se convierte en el JPEG de 256 × 256 del menú HOME. Volver a instalarlo lo conserva, con su encuadre. Un forwarder protegido con el PIN lleva el escudo de PlayGuard con una cerradura en la esquina de su ícono, sea cual sea, sobre una esquina iluminada por la aurora y un marco fino con sus colores, para que el menú HOME muestre cuáles protege PlayGuard; la vista previa también lo muestra.
- **Su ícono desde la carátula de un juego** (Ⓐ › *Cambiar el icono*, la parte *Carátulas de juegos (Atlas)*, tras los íconos de PlayGuard): las carátulas que [Atlas](https://atlas.boreale.dev/es-419/?utm_source=github&utm_medium=docs) conoce de los juegos jugados en esta consola, primero los más jugados (40 como máximo, una por juego). No se pide nada antes de *Ver las carátulas*, que dice primero qué se envía: PlayGuard lee la lista completa de carátulas en jsDelivr (guardada una semana), sin nombrar ningún juego; luego pide esas carátulas a [wsrv.nl](https://wsrv.nl/), un servicio de imágenes. wsrv.nl ve la dirección IP de la consola y las carátulas pedidas, es decir, de qué juegos se trata; ninguna cuenta, tiempo de juego ni identificador de la consola. Cada carátula se descarga una sola vez y se guarda en la tarjeta SD (`config/boreale/playguard/cache/atlas_covers`, 32 MB como máximo, las más antiguas se van primero): las que ya están aparecen al instante las veces siguientes. La elegida se copia en `config/boreale/playguard/icons/atlas`, así que se conserva al reinstalar, incluso con la caché vaciada. Un homebrew no tiene carátula propia en Atlas. Las carátulas solo se ofrecen aquí: la actividad, los juegos instalados y sus comprobaciones conservan los íconos originales. Datos de [IGDB.com](https://www.igdb.com/).
- **Su icono desde una imagen de la tarjeta SD** (Ⓐ › *Cambiar el icono*, la última parte, *Imágenes de la tarjeta SD*): copia archivos JPEG o PNG en `config/boreale/playguard/icons` de la tarjeta SD (desde una PC o por FTP); aparecen en una cuadrícula tras el álbum, por nombre. Una imagen se convierte en el icono con su cuadrado recortado del centro (L y R lo mueven a lo largo de una imagen que no es cuadrada), escalado a 256 × 256 y escrito como el JPEG del menú HOME; la vista previa muestra el resultado antes de que A lo conserve, Y recupera el del `.nro`. Se leen hasta 40 imágenes de 8 MB y 4096 píxeles de lado como máximo; cualquier otro archivo (WebP, GIF, un documento) se descarta y se cuenta bajo la cuadrícula, y una imagen ilegible lo dice. La carpeta se crea al abrir la hoja, que indica dónde copiar los archivos mientras esté vacía.
- **Íconos e idiomas:** un ícono de otro tamaño, un PNG, o un JPEG con datos EXIF o codificación progresiva (el menú HOME los muestra como un “?”) se convierte en un JPEG de 256 × 256 simple. Los datos de control del forwarder solo declaran el inglés americano, el idioma de su único ícono: así el ícono se muestra en una consola configurada en cualquier idioma.
- **Al iniciar** (Ⓐ en un forwarder, como las opciones de forwarder de sphaira): *Elegir un usuario al iniciar* (desactivado de forma predeterminada) pregunta qué usuario juega cuando se inicia, como lo hace un juego, para que su tiempo de juego sea el de ese usuario en *Actividad* (el propio perfil de un adulto deja las estadísticas del niño como están); el límite de tiempo de juego de la consola lo sigue contando, sin importar quién juegue, como cuenta cualquier juego. *Capturas de pantalla* y *Captura de video* (activados de forma predeterminada) permiten que el botón de captura las tome. Cada interruptor pide el PIN y vuelve a crear el forwarder (con el mismo ID de programa), y queda en el historial de cambios; *Detalles* los enumera.
- **Proteger todos los forwarders con el PIN** y **Reinstalar todos** (el ícono y la versión de un `.nro` nuevo, la puerta tal como la trae este PlayGuard, uno eliminado del menú HOME restablecido): con una pulsación cada uno.
- **Bloquear el menú homebrew** (*Menú homebrew ›*): ni el álbum ni un juego iniciado manteniendo R vuelven a abrir el menú homebrew, así que un homebrew solo se inicia desde su forwarder, que puede pedir el PIN.
  - **Paso a paso:** mientras no se pueda bloquear, Ⓐ enumera los pasos, numerados, el siguiente en ámbar y a una pulsación (*Siguiente paso*): un PIN, los parches de firma, el forwarder de PlayGuard, un menú homebrew protegido con el PIN (sphaira si está en `/switch`, si no hbmenu, creado ya protegido de una vez), iniciado una vez desde el menú HOME; la lista vuelve después de cada paso que crea un forwarder.
  - Requiere dos caminos de vuelta a PlayGuard desde el menú HOME: su propio forwarder, y un forwarder de un menú homebrew (sphaira o hbmenu, según el nombre del `.nro`) protegido con el PIN, que mantiene todos los homebrew, incluida una tienda de homebrew, a un PIN de distancia. Y un PIN en la consola, y los parches de firma que necesitan los forwarders. Mientras tanto, Ⓐ indica lo que falta.
  - El camino de vuelta del menú cuenta una vez que se vio funcionar: iniciado una vez desde el menú HOME, con el PIN ingresado en su puerta (lo indica el registro de la puerta, que se lee cuando PlayGuard se abre o bloquea). Un menú protegido que nunca se inició así aparece como tal.
  - Al bloquear se muestran las comprobaciones como una lista (una marca de verificación turquesa para lo que está listo, un triángulo ámbar o coral para lo que no), y se pide mantener Ⓐ 2 segundos en *Bloquear* (o un dedo sobre el botón), mientras se llena una barra; si se suelta antes, nada cambia. Luego viene la **hoja de rescate** (también escrita en `config/boreale/playguard/rescue.html`, una página para abrir e imprimir en una computadora, en el idioma que se muestra, con el código QR): cómo deshacerlo desde una computadora, o con el sysmodule de recuperación cuando está instalado, y un código QR a la ayuda ([más abajo](troubleshooting.md#menú-homebrew-bloqueado)); *Comprobar el menú homebrew* también la ofrece.
  - En emuMMC (o en una sysMMC con una emuMMC configurada), advierte que el bloqueo está en la tarjeta SD, así que ambos sistemas lo leen, mientras que los forwarders son de cada sistema: el otro sistema no tiene ninguno de estos caminos de vuelta.
  - Mientras está bloqueado, se rechaza eliminar el forwarder de PlayGuard o el último menú protegido (o quitarle su PIN): desbloquea primero. Eliminar uno de varios menús protegidos pide confirmación, en coral, nombrando los que quedan.
  - Antes de bloquear, ofrece proteger de una vez los forwarders creados por PlayGuard que todavía no están protegidos, e indica cuáles seguirían iniciando homebrew sin el PIN (un menú sin proteger, o uno creado por otra app), cuáles escriben en la tarjeta SD (un administrador de archivos, un instalador como Cyberfoil o Goldleaf, un servidor FTP: podrían cambiar el archivo del bloqueo) y cuándo está instalado uLaunch (inicia los homebrew a su manera, y el bloqueo no llega hasta ahí).
  - El PIN rechazado tres veces o más en un mismo día en la puerta de un forwarder se indica en la campana (qué forwarder, el día, cuántas veces).
  - Cuando falla la escritura de un archivo, el error dice por qué cuando puede saberlo: la tarjeta SD está llena, o no se puede escribir nada en ella (su interruptor de bloqueo, o el bit de archivo que corrige *Tools* de hekate). También se indica un archivo del enlace remoto que la tarjeta SD rechaza, o la versión de un módulo recién instalado, y queda registrado con su motivo.
  - *Comprobar el menú homebrew* muestra lo que leerá Atmosphère (si el álbum y un juego iniciado con R abren el menú homebrew), los caminos de vuelta, los parches de firma, la versión de Atmosphère con la que se bloqueó y el sysmodule de recuperación; el informe de diagnóstico incluye lo mismo. Si no está bloqueado, lo indica primero y ofrece *Bloquear*, con los pasos que faltan (la hoja de rescate se queda); con un sysmodule de recuperación desactualizado, el PlayGuard con el que vino y cómo reemplazarlo (*Actualizar el módulo* cuando esta compilación lo incluye). En emuMMC, o en sysMMC con una emuMMC configurada, indica que el otro sistema también lee el bloqueo, sin los forwarders instalados aquí.
  - Son unas pocas líneas al final de `atmosphere/config/override_config.ini`, entre dos comentarios de PlayGuard; el resto del archivo se deja como está, y se guarda tal como estaba en `config/boreale/playguard/override_config.ini.backup`. Atmosphère lee el archivo cada vez que se inicia un programa: no hace falta reiniciar. Desbloquear quita esas líneas y vuelve a escribir los valores propios de Atmosphère para las claves que el resto del archivo no define (Atmosphère conserva lo que leyó hasta que se reinicia la consola).
  - Bloquear y desbloquear piden el PIN, diga lo que diga *Proteger PlayGuard con el PIN*, y quedan en el historial de cambios. Mientras está bloqueado, PlayGuard comprueba cada vez que se inicia que los dos caminos de vuelta siguen ahí; la campana indica cuando falta uno. Un bloqueo quitado del archivo fuera de PlayGuard (desde una computadora, un homebrew) se indica en la campana y en el historial de cambios; PlayGuard nunca lo vuelve a poner por sí solo, ya que eliminar el archivo es el camino de vuelta desde una computadora. Eliminar un forwarder (Configuración de la consola › Gestión de datos, donde no se pide ningún PIN) nunca quita el bloqueo: solo elimina un camino de vuelta.
  - Desde una computadora: elimina `atmosphere/config/override_config.ini` (o vuelve a poner el respaldo) y luego reinicia la consola.
  - Con el sysmodule de recuperación instalado (opcional, [sysmodule/README.md](../../sysmodule/README.md), en inglés), una solicitud `RESCUE` también lo quita al arrancar, igual que una actualización de Atmosphère desde que se bloqueó (sus parches de firma pueden ir con retraso, y ningún forwarder se inicia sin ellos): la siguiente vez que se inicia PlayGuard lo indica y ofrece volver a bloquearlo.
- **Un forwarder eliminado fuera de PlayGuard** (en la Configuración de la consola): se indica una vez en el historial de cambios, y en la campana mientras dure, con *Volver a instalar* u *Olvidar* en su fila.
- **Parches de firma:** la consola solo inicia un forwarder con parches de firma de fs y del loader (sys-patch, o archivos sigpatch), con todos los patrones que sys-patch tiene para este firmware aplicados. Cuando faltan, o sys-patch omitió uno (un sys-patch antiguo en un firmware más reciente), la pantalla lo indica arriba de la lista, nombrando lo que no está parcheado, y al agregar, crear el de PlayGuard o reinstalarlos todos advierte primero que el forwarder todavía no se iniciaría: agregarlo de todos modos (se inicia en cuanto los parches estén en su lugar) o cancelar. Bloquear el menú homebrew también los espera (*Consola › Información › Parches de juegos* da los detalles). Se advierte de los archivos sigpatch que quedan junto a sys-patch, y *Consola › Información › Parches de juegos* los aparta (los mueve, nunca los elimina). Cada forwarder conserva el cargador con el que se creó, y uno protegido la insignia que lleva: se ofrece volver a crear los creados por un PlayGuard anterior con otro cargador o insignia (la campana, *Protección › Homebrews protegidos*). El `.nro` se queda donde está; eliminar un forwarder nunca lo toca.
- **Tiempo de juego:** iniciado desde su ícono, un homebrew funciona como un juego: el temporizador lo cuenta y lo suspende como a cualquier juego cuando se acaba el tiempo, y *Actividad* lo muestra. PlayGuard sigue a la mano desde el menú de homebrew.
- **En los respaldos de la configuración** (*Respaldos*): lo que creó PlayGuard y si el menú homebrew estaba bloqueado. Al restaurar un respaldo, después del resto, ofrece volver a poner los forwarders que ya no están en el menú HOME (protegidos como estaban, con su horario y su ícono); un bloqueo solo se indica, y hay que volver a hacerlo desde aquí.
- Cada cambio pide el PIN cuando *Proteger PlayGuard con el PIN* lo indica, se rechaza en modo de solo lectura y queda en el historial de cambios. Lo que creó PlayGuard se guarda por sistema (sysMMC / emuMMC), en `forwarders.json`.

## Consola — los juegos instalados, lo que ejecuta la consola

*[Probarlo en el simulador ›](https://guard.boreale.dev/simulator/?tab=console&utm_source=github&utm_medium=docs)*

Tres líneas, cada una con su estado al final, en ámbar cuando hay algo que revisar:

- **Versiones del sistema**: el firmware, o aquello que tiene una versión más reciente. Una pantalla propia: el firmware, Atmosphère, hekate si está en la tarjeta SD y sys-patch si está instalado; Ⓐ abre las notas de la versión de cada uno.
- **Juegos instalados**: cuántos juegos miró la última comprobación (*208 juegos, todos correctos*), o lo que hay que revisar, con el número.
- **Información**: el almacenamiento, o lo que hay que revisar. Una pantalla propia: compatibilidad, almacenamiento, número de serie y parches de juegos.

### Juegos instalados

Una línea al final de la pantalla abre *Todos los juegos* (todos los juegos jugados, todas las cuentas, el total).

*Juegos instalados* encuentra los juegos que el menú HOME no puede iniciar ni mostrar —un ícono que no termina de cargar, un “!”, un marco punteado— con lo que falla y qué hacer, debajo del ícono del juego, y cuántos juegos instalados tienen un problema.

**Un juego en tarjeta** cuya tarjeta la consola no ve no es un problema: no aparece en la lista, y una línea sobre ella pide insertar la tarjeta (si ya está en la consola, sácala y vuelve a meterla). Cuando la tarjeta está puesta y la consola sigue rechazando el juego, o una actualización o contenido adicional suyo en la tarjeta SD o en la memoria de la consola está dañado, aparece como cualquier otro, pero PlayGuard nunca ofrece eliminar el juego entero: como mucho su actualización o un contenido adicional.

**Lo que encuentra:** nombre e ícono ilegibles, el juego en sí ausente detrás de su actualización, nada instalado ya, archivos faltantes, datos dañados que encontró la consola, un firmware más reciente que exige el juego o solo su actualización, claves demasiado nuevas para el firmware, una licencia (ticket) faltante, la consola que pide una actualización que se eliminó, la tarjeta SD ilegible, un inicio que la consola rechaza. Cuando la consola rechaza una de las preguntas del propio PlayGuard sobre un juego, el juego aparece como *Comprobación incompleta* (una advertencia, con volver a comprobar como única opción): una llamada fallida nunca se toma como que falta algo, y nunca lleva a una eliminación.

**La lista tiene una sección por cada salida**, cada una con su cantidad y qué hacer, con los juegos que tienen el mismo problema juntos (dos juegos con el mismo nombre se distinguen por su versión o su Title ID):

| Sección | Qué contiene |
|---|---|
| **Reparables aquí** | Lo que PlayGuard repara |
| **Por comprobar** | Datos de los que la consola sospecha: la comprobación indica si hay que reinstalar el juego |
| **Reinstalar** | Archivos que ya no están o no se pueden usar, o datos que resultaron dañados: eliminar y luego volver a instalar |
| **Firmware o tarjeta SD** | El juego está bien, la consola no |

- **Comprobar los datos:** lo que encontró la comprobación de datos se guarda con el juego hasta que se instale otra versión: si están dañados, pasa a *Reinstalar* como *Dañado (comprobado)*, con la fecha y el código de la consola; si están intactos, sale de la lista. *Comprobar estos juegos* comprueba toda la sección *Por comprobar*, un juego tras otro en un solo cuadro de diálogo, con sus portadas arriba (*juego 2 de 5*), y luego indica cuántos están dañados, intactos o no se pudieron comprobar, con la opción de eliminar los dañados al alcance de la mano.
- **Varios juegos a la vez:** Ⓨ selecciona juegos (una marca de verificación delante); desde el primero seleccionado, una línea encima de las secciones indica cuántos, y A en ella también selecciona una sección entera; luego, una sola acción para todos: comprobar sus datos o eliminarlos (antes se guarda su lista, con una sola pregunta y un solo PIN).
- **Eliminar varios:** las portadas se alejan flotando a medida que se elimina cada juego (un “!” coral en el que queda), la barra, un segmento por juego (hasta 20); al final, cuántos se eliminaron y cuánto espacio se liberó, y el cuadro de diálogo se cierra solo. Si quedan algunos: sus portadas con un borde coral, y *Reintentar* para ellos.
- **En *Reinstalar*,** se puede guardar su lista (JSON y texto, en la carpeta de exportaciones: nombre, Title ID, versión, problema), y eliminarlos todos juntos tras una sola pregunta y un solo PIN: primero se guarda la lista y luego se eliminan los juegos, para que un instalador ya no los cuente como instalados.
- **Las acciones:** cuando una acción es la solución, es el primer botón del cuadro de diálogo; las demás vienen después: volver a aceptar la versión instalada (cuando la consola pide una actualización que se eliminó), eliminar solo la actualización o un contenido adicional, comprobar si los datos están dañados (la comprobación propia de la consola, con su progreso y Cancelar) o eliminar el juego.
- Las versiones se muestran como las muestra el juego (*versión 1.4.0*, *actualización n.º 4*); después de una reparación, un aviso breve indica si el juego vuelve a funcionar. Los datos de guardado siempre se conservan; cada cambio queda en el historial de cambios.
- **Cuándo comprueba:** la última comprobación se muestra de inmediato; luego solo se vuelven a comprobar los juegos cuya entrada cambió (todos los juegos una vez al día, después de una actualización del firmware, o con Ⓧ *Comprobar de nuevo*), cada uno en cuanto se comprueba. Ⓧ *Comprobar de nuevo* abre un cuadro de diálogo: las portadas de los juegos pasando una tras otra, una barra y el conteo; *Cancelar* se detiene después del juego en curso, y lo ya comprobado se conserva. Si todavía no hay ningún juego en la lista, las portadas van pasando en la tarjeta mientras comprueba.
- **Todo bien:** una tarjeta dice cuántos juegos se ven bien y cuándo se comprobaron, con un solo *Comprobar de nuevo* (el pie de página no lo repite) y, debajo, *Todos los juegos* (lo que enumera la pestaña Actividad). Cuánto tardó la comprobación va al informe de diagnóstico, no a la pantalla.
- Varios juegos dañados a la vez apuntan a la tarjeta SD o a un juego instalado desde la otra memoria (sysMMC / emuMMC).
- Ⓡ muestra los juegos como **lista** o como **portadas** (ícono, nombre y problema; la elección se conserva), como lo hace *Todos los juegos*.

### Versiones del sistema e información

- **Firmware, Atmosphère, hekate** (cuando su `bootloader/update.bin` está en la tarjeta SD) **y sys-patch** (cuando está instalado; su versión, de su `config/sys-patch/log.ini`), cada uno una línea de *Versiones del sistema* con la versión instalada, que se vuelve ámbar cuando la última búsqueda de actualizaciones encontró una más reciente (guardada en la tarjeta SD en `cache/sys_latest.json`, para que la línea la muestre de inmediato al abrirse PlayGuard, antes de cualquier búsqueda nueva), nombrada a continuación (*23.0.1 · 23.1.0 disponible*, con cuántas versiones de atraso cuando son más de una); cuando el firmware más reciente necesita primero un Atmosphère o un hekate más reciente, o todavía no es compatible con ellos, las notas de la versión del firmware (Ⓐ) y la campana de notificaciones explican por qué. En la pantalla de notas de la versión, la advertencia del firmware (por qué necesita un Atmosphère o un hekate más reciente) solo aparece en la pestaña de la versión que lo necesita, y una versión más reciente del firmware, Atmosphère o hekate tiene un botón para abrir **AIO Switch Updater** (para descargar o actualizar) y, para el firmware, **Daybreak** (para instalar), cada uno solo cuando su `.nro` está en la tarjeta SD; PlayGuard le pasa el relevo (como hace *El universo Boréale*) cuando se inició desde el menú homebrew; si no, dice que lo abras desde ahí.
- **Notas de la versión:** Ⓐ en cada uno las abre: una pestaña para la versión instalada, una por cada versión más reciente (cinco como máximo) y versiones más antiguas en las pestañas restantes (seis en total; Ⓛ / Ⓡ pasan de una a otra), que se abre en la siguiente, con etiquetas (una marca de verificación para la versión instalada, un destello para una más reciente, el firmware más reciente que admite, correcciones de seguridad, control parental modificado), las notas tal como se publicaron (en inglés), *Ver en línea* (un código QR) y cuándo se obtuvieron. Las de Atmosphère, hekate y sys-patch vienen de sus versiones en GitHub (las de sys-patch, de `impeeza/sys-patch`), las del firmware de switchbrew; se guardan en la tarjeta SD para leerlas sin conexión y se vuelven a obtener una vez al día (Ⓧ ahora).
- **Compatibilidad**, en *Información*: si PlayGuard se comprobó con este firmware, en ámbar si no (Ⓐ dice más). Después, el **almacenamiento** (emuMMC o sysMMC: Ⓐ indica si el otro sistema tiene su propio control parental).
- El **número de serie real** de la consola, con su parte central oculta, en una sola línea (ámbar en emuMMC cuando Atmosphère no lo oculta, lo que Ⓐ explica primero): cuando está oculto, se lee del respaldo de PRODINFO que Atmosphère guarda en `atmosphere/automatic_backups/` (el de esta consola, por su ID de dispositivo, cuando la tarjeta SD tiene varios). Ⓐ lo muestra completo e indica de dónde viene.
- **Parches de juegos** (sys-patch o archivos sigpatch, con la recomendación de sys-patch cuando solo se usan archivos: en ámbar cuando hay algo que revisar, que Ⓐ explica).

## Conexiones — Home Assistant, tu servidor, los componentes, los otros homebrews

*[Probarlo en el simulador ›](https://guard.boreale.dev/simulator/?tab=connections&utm_source=github&utm_medium=docs)*

Lo que une esta consola con otra cosa, una línea para cada una con su estado al final: *Home Assistant*, un *Servidor Lantern* propio, los *Componentes* que instala PlayGuard y *El universo Boréale*. También están las *Aplicaciones vinculadas* de otros autores y las *Apps y complementos* que acompañan a PlayGuard.

### Home Assistant

*Home Assistant ›*, la primera línea de la pestaña *Conexiones*: un enlace opcional con un broker MQTT y Home Assistant en tu red local, configurado desde la app y desactivado de forma predeterminada ([la guía de Home Assistant](../home-assistant.md), en inglés). Hasta que se configura, la pantalla solo ofrece *Conectar esta consola* y *Integración de Home Assistant* (códigos QR que instalan la integración de PlayGuard desde el Marketplace y agregan la consola; una vez instalada, su versión y la más reciente). Después, una línea para cada cosa:

- **Conexión**: cómo está el enlace, en vivo. Detrás, la dirección, el usuario y la contraseña del broker y el nombre de la consola: la pantalla que comparten los otros homebrews de Boréale.
- **Datos publicados**: lo que se envía al broker además del control parental, con un interruptor para cada cosa (tiempo de juego, juegos y sus íconos, la consola, la red, el hardware, el número de serie, los reportes de diagnóstico).
- **Órdenes recibidas**: preguntar en la consola, ejecutarlas o rechazarlas; y si pueden cambiar el tiempo de juego (sí, de forma predeterminada).
- **Peticiones de tiempo** (desactivado de forma predeterminada, se activa con el PIN): permite que el niño pida más tiempo desde la pantalla del niño. Una vez activado, tu respuesta desde Home Assistant se aplica sin preguntar en la consola, incluso con *Preguntar en la consola*; solo con un broker en Internet sin TLS se sigue confirmando ahí. Si se rechazan las órdenes, las peticiones también.
- **Sincronizar ahora**: se vuelve a publicar todo.
- **Avanzado**: el estado completo, el registro (una pantalla propia: filtrar, exportar), el identificador de la consola, la versión de MQTT, el prefijo de los topics, el descubrimiento de Home Assistant (en gris cuando la integración de Home Assistant está presente: decide su propia opción, Ⓐ dice cuál) y, mientras está activado, su prefijo.

### Consolas vinculadas

Vincula las consolas en las que juega un mismo niño, por ejemplo una Switch y una Switch 2: tienen los mismos ajustes de tiempo de juego y comparten el límite de cada día. Un vínculo se pide aquí y se acepta en la otra consola, cada una con su PIN parental.

- **Quién juega**: indica qué cuenta de una consola es la misma persona que qué cuenta de otra. PlayGuard propone las cuentas con el mismo nombre y no asocia nada sin tu confirmación. Si los nombres son distintos, Ⓐ sobre una cuenta ofrece *La misma persona que…* o *Dejar aparte*, y Ⓐ sobre una persona asociada la separa. Las cuentas de otra consola aparecen cuando esta ha enviado su tiempo de juego. La tabla se borra al desvincular las consolas.
- **Ajustes del grupo**: los límites diarios, la hora de dormir, el límite semanal y las pausas son los mismos en cada consola vinculada. Cámbialos en cualquiera de ellas o desde Home Assistant: el cambio vale para todas en cuanto se sale de PlayGuard en ellas. El tiempo extra dado hoy vale para el grupo y cuenta una sola vez; *No jugar más hoy* se queda en la consola donde se elige. Lo que se juega en una se descuenta a las otras: con 2 h al día, 40 minutos en la Switch dejan 1 h 20 en la Switch 2.
- **Margen sin conexión**: Lo que una consola puede jugar todavía del tiempo común cuando ha perdido a las demás (sin red, broker parado). Mientras tanto, las demás consolas le reservan ese mismo tiempo, para que el grupo nunca juegue más que el tiempo común. Una consola en reposo o apagada cuesta por tanto su margen a las demás hasta que vuelve. Con 0 no se reserva nada, y una consola sola no juega más.
- **Parte guardada para una consola nunca en línea**: Una parte del tiempo común guardada para una consola que nunca está en línea y por eso no puede vincularse: conserva su propio límite fijo, y esa parte se descuenta del tiempo común de las demás.
- La hora de dormir puede variar según el día, y lo que pasa al acabarse el tiempo (software suspendido o solo un aviso) y la alarma de *tiempo agotado* también se comparten; *Ajustes del grupo*, en esta pantalla, muestra las tres cosas. Se queda en la consola donde se da cuando esta se ha detenido por hoy o está bloqueada o en un día sin límite.
- **Las órdenes de Home Assistant para todo el grupo** (tiempo extra, margen sin conexión) se ejecutan al momento cuando la consola que las recibe ejecuta órdenes sin preguntar. Con *Preguntar en la consola*, PlayGuard dice qué cambia la orden en todas las consolas vinculadas y pide el PIN parental; si se rechaza, nada cambia en ninguna. El tiempo extra enviado a una sola consola vinculada y confirmado en ella también es del grupo. La orden espera a que PlayGuard esté abierto en esa consola.
- Un vínculo vale cuando las dos consolas lo han confirmado. Con tres consolas, cada par se vincula: acepta las solicitudes que aparecen aquí.
- Una consola en reposo, apagada o sin red cuesta a las otras su margen sin conexión hasta que vuelve. El PIN nunca se comparte.
- Si la otra consola rechaza, la línea de esa consola dice *Rechazó la solicitud*; Ⓐ vuelve a solicitarlo. Un respaldo completo nunca restaura el vínculo: si la consola del respaldo estaba vinculada y esta no, la restauración lo indica. Solicita entonces el vínculo desde una consola que siga en el grupo, para conservar sus ajustes; si esta consola reemplaza a otra, desvincula allí la anterior.

### En tu propio servidor

- **En tu propio servidor** (*Servidor Lantern*): con un servidor Lantern propio que guarda los respaldos de las aplicaciones (Lantern todavía es un borrador), PlayGuard le envía este mismo respaldo completo, cifrado antes en la consola: el servidor no puede leerlo. *Conectar un servidor* y después *Buscar en esta red* o *Escribir su dirección* (solo `https://`); después el inicio de sesión se aprueba desde un teléfono o con un código de invitación. *Respaldos cifrados* solo aparece si el servidor los ofrece. En la página del servidor, en *Servicios*: Ahí también están los *Mensajes*: en el servidor en uso, la línea abre la conversación (los ajustes de mensajes quedan a un botón); en otro, esos ajustes. Los *Servidores asociados*, cuando el servidor indica otros, también se pueden desactivar ahí.
- **Recuperar solo una parte**: al restaurar una copia que contiene dos tipos de datos o más, primero se pregunta cuáles recuperar, con su tamaño. Solo se descargan esos; después PlayGuard muestra lo que cambiaría, como con un archivo.
- La primera vez, PlayGuard pide tu consentimiento y muestra una **frase de recuperación** para escribir en papel; vuelve a pedir tres de sus grupos. Sin ella, y sin una consola que aún la tenga, nadie puede abrir estos respaldos. Después sale uno al día como máximo, al iniciar PlayGuard si algo cambió, o al momento con *Hacer una copia ahora*. La campana avisa si el servidor rechaza uno. Restaurarlo sigue los mismos pasos que un archivo, también en otra consola una vez escrita la frase. Con el agente instalado (Switch 1), el agente termina un respaldo que todavía se está enviando cuando se cierra PlayGuard, y la pantalla dice cuándo puedes cerrarlo. El que no pudo salir espera en *Mis copias de seguridad*, con *Enviar ahora*; en el siguiente inicio, PlayGuard dice si el agente lo envió, y este desiste a los tres días. Se necesita un servidor cuyo certificado avale una autoridad pública, no uno cuya clave se haya fijado.
- Una consola que inició sesión antes de que su servidor guardara respaldos de aplicaciones vuelve a hacerlo una vez para obtener ese derecho: PlayGuard lo dice. *Detener las copias* conserva o borra los del servidor; *Desconectar este servidor* olvida el servidor, que retira el acceso de esta consola y borra lo que compartía; si no responde, PlayGuard dice dónde retirar el acceso.
- **Mensajes** de quienes administran ese servidor, cuando los tiene: *Mensajes* aparece también ahí, detrás del PIN, para leerlos, responder y escribir. PlayGuard busca los nuevos al iniciarse y luego cada pocos minutos, y los indica en la campana; un mensaje también puede mostrarse como aviso breve o banner en la pantalla principal, o a pantalla completa al iniciarse PlayGuard si lo permites para ese servidor. Nunca sobre un juego, la pantalla de bloqueo, la pantalla del niño o la configuración del control parental. *Configuración de los mensajes* lo decide todo, y el servidor solo sabe cuáles viste si estás de acuerdo. Una consola conectada antes vuelve a iniciar sesión para tenerlos: su acceso anterior se retira entonces del servidor. La respuesta a un pedido de juego se queda en esa lista, sin aviso.
- **Compartir con el servidor**, cuando el servidor lo pide: una pantalla dice qué enviaría la consola, qué hace el servidor con ello y durante cuánto tiempo, y luego *Activar todo*, *Elegir* o *No, gracias*. PlayGuard puede decir el sistema (su versión, el modelo de la consola, Atmosphère y el agente Boréale), los minutos jugados por semana y por juego, todos los jugadores juntos, y qué mensajes viste. Nunca el día ni la hora, quién jugó, un homebrew ni el número de serie. Nada sale antes de tu acuerdo; después, una vez al día como mucho y tras un cambio. El PIN se pide para aceptar, nunca para parar, y lo que apagas se borra del servidor.
- **Lo que un servidor exige**: quienes lo administran pueden exigir parte de lo compartido, o proponerlo. PlayGuard muestra entonces la lista antes de pedir un código: lo exigido está bloqueado, lo propuesto empieza en *Sí*, y nada se acepta hasta que respondes. Si rechazas, no se envía nada y la consola no se conecta. Mientras el código espera, la pantalla dice en qué punto está y cuánto queda. Un servidor que empieza a exigir más a una consola conectada lo avisa, con la fecha desde la que cuenta; después, su pantalla indica que espera tu aceptación, los mensajes y las copias se ocultan, y *Ver lo que pide* lo recupera. Si rechazas, o detienes algo que exige, PlayGuard deja de llamar a ese servidor, sin avisar de ningún fallo; la misma línea lo recupera.
- **En mantenimiento**: cuando quienes administran el servidor anuncian uno, su pantalla lo dice y hasta cuándo, con sus palabras. La campana también lo dice, y un aviso breve aparece un cuarto de hora antes. Mientras tanto no se pierde nada: el acceso, los mensajes y los respaldos se conservan, PlayGuard vuelve a preguntar por sí solo y *Reintentar* pregunta de inmediato.

### Componentes

La línea *Componentes* de la pestaña *Conexiones* nombra los pequeños módulos que PlayGuard instaló, o dice en ámbar cuál necesita algo. Ⓐ abre su lista: el **agente Boréale**, compartido por todos los homebrews de Boréale, que mantiene la conexión con el broker mientras PlayGuard está cerrado, recibe órdenes y busca actualizaciones; el **módulo de recuperación**, para un PIN olvidado con un límite de 0 minutos; y, en modo desarrollador, la herramienta de medición de Boréale. *Verificar ahora* busca versiones nuevas, y *Verificar cada día* lo hace solo. Con el agente instalado, *Agente Boréale: comprobaciones de red* define lo que consulta mientras PlayGuard está cerrado: versiones más recientes y, una vez al día, el reloj frente a un servidor de hora (ambas activadas de forma predeterminada); el servidor de hora es el mismo que en *Tiempo de juego › Reloj de red*, y elegirlo en un lugar cambia los dos.

Cada componente tiene su página:

- **lo que está instalado y lo que se ofrece**: la copia que lleva PlayGuard (no hace falta computadora ni conexión), o una versión más reciente de GitHub, verificada contra su suma de comprobación antes de reemplazar nada;
- **si es compatible con este PlayGuard**: *Compatible*, *Compatible, aún sin probar*, o la versión de PlayGuard que necesita. Cuando la última necesita un PlayGuard más reciente, se ofrece en su lugar la que sí encaja, y *Actualizar PlayGuard* está en la misma página. *Versiones y compatibilidad* enumera las conocidas ([la matriz completa](https://github.com/boreale-labs/boreale-link/blob/main/docs/compatibility.md), en inglés);
- **volver a la versión anterior**, que se conserva en la tarjeta SD tras una actualización, iniciar o detener el agente, eliminar.

El agente se reemplaza en el momento: cuando el nuevo no responde en 10 segundos, se vuelve a poner el anterior. El módulo de recuperación solo actúa al arrancar la consola: *Reinicio necesario* se queda hasta que se reinicie. Cada cambio pide el PIN cuando *Proteger PlayGuard con el PIN* lo indica. Un agente que viene de una compilación de desarrollo muestra su commit (*main 2bef168*), nunca el número de una versión publicada.

### Aplicaciones vinculadas

*Aplicaciones vinculadas ›* es donde decides qué aplicaciones de **otros autores** pueden usar la conexión de la consola con tu broker, a través del agente Boréale. Se pide el PIN parental antes de abrir la pantalla y antes de cada cambio. La línea dice cuántas están permitidas o, en ámbar, cuántas esperan.

Una aplicación que pide acceso por primera vez espera. Su página muestra cómo se llama, su versión y cómo se inició; eliges qué puede hacer (**Enviar información** al broker, **Recibir órdenes** de él) y después *Permitir* o *Rechazar*. *Quitar acceso* cierra su conexión y borra lo que dejó en el broker. El agente aplica la decisión en unos segundos. La página también dice qué ha hecho la aplicación con el agente: su última actividad (o *Sin actividad*), el último rechazo y sus últimas líneas en el registro del agente, con lo que envió y las órdenes que recibió. Una aplicación que se presenta de otra forma (tras algunas actualizaciones) vuelve a preguntar. La pantalla avisa además si el agente falta, está detenido o es demasiado antiguo.

Este permiso no demuestra quién es una aplicación: las que se inician desde el menú homebrew parecen todas iguales, y cualquier aplicación puede leer y modificar la tarjeta SD. Permite solo lo que hayas instalado tú. Pulka, si está instalada y publica, entra sin preguntar. Los autores encuentran la interfaz en la [documentación de Boréale Link](https://github.com/boreale-labs/boreale-link/blob/main/docs/relay.md) (en inglés).

### Apps y complementos

*Apps y complementos ›* reúne lo que acompaña a PlayGuard: homebrews y páginas web **hechos por otros**, cada uno marcado como *no es de Boréale*, y la integración de Home Assistant. Cada uno tiene su dirección en un código QR para escanear; desde esta pantalla no se descarga, instala ni permite nada. Indica si una aplicación está en la tarjeta SD o ya vinculada; cuando no puede saberlo, no dice nada. La lista viene con PlayGuard y se actualiza desde boreale.dev una vez al día como máximo.

### El universo Boréale

*El universo Boréale ›* abre la pantalla que comparten todos los homebrews de Boréale. Enumera los demás homebrews de la familia instalados en la consola, a medida que cada uno se agrega al iniciarse (`config/boreale/apps/`), con su versión, y después los sitios de Boréale, cada uno con su utilidad y, si todavía no salió, su estado (vista previa, borrador, próximamente). Junto a la lista, la dirección de la línea seleccionada aparece como código QR para escanear con el teléfono; Ⓐ sobre un sitio lo amplía. Ⓐ sobre un homebrew lo inicia en cuanto se cierra PlayGuard; si PlayGuard no se inició desde el menú homebrew, un mensaje dice que lo abras desde ahí. Un homebrew eliminado de la tarjeta SD sale de la lista. La línea nombra los homebrews instalados.

## Respaldos — los respaldos de la configuración, y lo que PlayGuard cambió

*[Probarlo en el simulador ›](https://guard.boreale.dev/simulator/?tab=backups&utm_source=github&utm_medium=docs)*

Cinco líneas: *Historial de cambios* (cuántos cambios hay registrados), *Respaldar la configuración* (el día del último respaldo, en ámbar si no hay ninguno o ninguno desde hace 30 días), *Restaurar un respaldo…*, *Respaldo completo* y *Respaldos conservados*.

### Historial de cambios

- Los 500 cambios más recientes que hizo PlayGuard (límites, nivel de restricción, PIN, desbloqueos, desvinculación, el reloj, restauraciones, pausar o reanudar la cuenta regresiva …) y lo que vio cambiar fuera de él, agrupados por día (*Hoy*, *Ayer*, y luego el día y la fecha), con la hora y el origen; un límite cambiado para un solo día nombra ese día.
- Un cambio que la consola **rechazó** también aparece, en ámbar, con el error de la consola y lo que se intentó (nunca se restablece: nada cambió).
- *Mostrar* conserva un solo tipo (tiempo de juego, restricciones, seguridad y aplicación, visto fuera de PlayGuard, rechazado por la consola); *Exportar lo que se muestra* lo escribe en `exports/` como CSV, JSON, XLSX o PDF.
- Ⓐ en un cambio lo muestra y, para un valor, **restablece el anterior**, con el mismo desbloqueo y el mismo PIN que cualquier cambio, e indica si cambió desde entonces.
- Cada cambio guarda la versión de PlayGuard que lo hizo (una compilación de desarrollo: se indica, con su commit y, para la compilación de una pull request, su número); un cambio registrado por una versión más reciente de PlayGuard aparece como *Otro cambio*.

### Respaldos

- **Respaldar / restaurar la configuración** en la tarjeta SD: nivel de restricción, ajustes personalizados, modo RV, sistema de clasificación, límites diarios, la alarma de “Se acabó el tiempo” (con las acciones avanzadas activadas) y, como registro, el bloque sin procesar del temporizador de juego; nunca el PIN.
- Una restauración enumera lo que contiene la copia, cada ajuste con “ahora → copia”, y deja marcar qué se vuelve a escribir (lo que difiere viene marcado; lo que ya es igual solo se enumera). Una sola confirmación nombra lo que se escribirá; los límites diarios siguen pasando por el desbloqueo del temporizador. Los forwarders que ya no están en el menú HOME son un elemento más. Si no hay nada que cambiar, simplemente lo dice, sin desbloquear ni escribir nada. Una alarma de hora de dormir que la copia tenía activada aparece como no restablecida.
- **Respaldos conservados**: cuántos respaldos de la configuración se quedan en la tarjeta SD; el más antiguo se borra después de cada nuevo. Los respaldos completos no cuentan.
- **Todo en un archivo** (*Respaldo completo › Guardar todo en un archivo*): la configuración de PlayGuard, el control parental, el historial de juego de cada sistema y cuenta con los totales de la consola, los homebrews y quién los juega, los nombres y las imágenes elegidos, los perfiles, las pausas y el límite semanal. Un solo `.zip` en `config/boreale/playguard/full_backups/`, comprobado una vez escrito, para copiarlo a una computadora. Nunca incluye el PIN ni cómo lo pide PlayGuard, los servidores ni los tokens de Home Assistant, Lantern y GitHub.
- **Restaurar desde un archivo…** comprueba primero todo el archivo: si está dañado o lo hizo un PlayGuard más reciente, se rechaza y nada cambia. Dice qué cambiaría, deja marcar las partes, pide el PIN y, antes de escribir, guarda lo que hay ahora en la misma carpeta (se conservan las tres últimas). En la consola que hizo el archivo (tarjeta SD perdida), el historial de juego vuelve a ser suyo; en otra consola, o tras restablecerla, vuelve como una importación que *Actividad › Importar* quita de una vez. Tú dices qué cuenta de aquí es cuál; un día que ya está aquí se queda, y el mismo archivo dos veces no cambia nada.
- El tiempo jugado antes del historial diario vuelve como una sola cifra por juego, que solo cuenta en el total de siempre.
- **En tu propio servidor:** el mismo respaldo completo, cifrado antes en la consola, puede enviarse a un servidor Lantern ([Conexiones](#en-tu-propio-servidor)).

## Preferencias

*[Probarlo en el simulador ›](https://guard.boreale.dev/simulator/?tab=preferences&utm_source=github&utm_medium=docs)*

Lo que configura el propio PlayGuard: un menú de pocas líneas; cada una dice lo que está definido ahora y abre una pantalla corta. Un ajuste que no hace nada con los demás tal como están no se muestra, y conserva su valor. **?** junto a un nombre: su ayuda (**ZL**).

- **Apariencia**:
  - **Apariencia**: el aspecto que lleva PlayGuard, aplicado al instante. *Horizonte* es el de una instalación nueva; una actualización conserva el aspecto en uso. Cada aspecto viene con sus colores: *Horizonte*, su propio paisaje; *Boréale* y *Mosaico*, la paleta *Paisaje*, salvo que antes se hubiera elegido otra paleta con ese aspecto: entonces vuelve con él. Las paletas que no van con un aspecto no están en la lista: las que tienen una imagen, *Paisaje* o un tema tuyo, con *Horizonte* y con el aspecto del sistema. Configuración: `look_extra` y `theme_file` en [config.md](../config.md) (en inglés).
    - *Boréale* tiene una barra lateral con todas las pestañas.
    - *Mosaico* pone el día, la semana y las reglas en grandes mosaicos sobre un paisaje.
    - *Horizonte* (la predeterminada) muestra toda la aplicación sobre un paisaje, al amanecer con el tema claro y de noche con el oscuro. **L** y **R** pasan entre tres lugares. *Hoy*: el día a lo largo de la orilla, lo jugado y la hora de fin, el tiempo extra visto antes de darlo. *Semana*: los últimos siete días en barras, su límite punteado y al lado los juegos del día elegido. *Reglas*: el límite de cada día como un arco en la orilla, que se cambia ahí con el stick y se guarda con ＋. **＋** abre las siete secciones en un panel, y al cerrar una sección se vuelve a él. En la pantalla del niño, la luz cruza el cielo a medida que pasa el tiempo; a la hora de dormir, la casa se apaga bajo la luna.
    - *Nativo* lo viste con el aspecto del sistema (Switch, Windows, macOS, GNOME), cuando Aurore tiene un perfil para él.
  - **La paleta**: los colores propios de PlayGuard (*Predeterminada*), las paletas que incluye (Paisaje, la noche o el amanecer de los sitios web de Boréale detrás de cada pantalla, alto contraste oscuro y claro, Océano, Amatista, Arena, una para cada estación y festividad, y *Según la estación*, que sigue el calendario) o un tema propio copiado en `config/boreale/playguard/themes/` de la tarjeta SD, aplicada de inmediato: un archivo, o una carpeta con imágenes (un fondo detrás de cada pantalla, un logo, la imagen de la pantalla de carga, decoraciones, partículas que solo flotan cuando *Efectos visuales* permite el movimiento). Cada fila de la lista muestra los colores de la paleta y su motivo. Cómo escribir uno: [themes.md](../themes.md) (en inglés).
  - **Tema**: oscuro de forma predeterminada, claro o el de la consola; **Efectos visuales**: ve más arriba.
  - **Decoración de temporada** (activada de forma predeterminada): con *Horizonte*, el paisaje se viste con las fiestas del año, las de su idioma: en Navidad, nieve, una ciudad iluminada al pie de las montañas, el gran árbol y un trineo de vez en cuando; después, el Año Nuevo, la Epifanía y las demás, siempre detrás de los textos. Las otras apariencias tienen, del 1 al 28 de diciembre, una guirnalda de luces arriba, abetos abajo, nieve y un trineo. Todas muestran un saludo el 24, 25 y 26 de diciembre. Desactivada, las pantallas quedan lisas sea cual sea el día.
  - **Mismo aspecto que los otros homebrews de Boréale** (activado de forma predeterminada): el idioma, el tema, el tamaño del texto y los efectos visuales se comparten con los otros homebrews de Boréale de la consola (`config/boreale/prefs.conf`). Al iniciar, PlayGuard toma los que eligió otro homebrew, y un cambio hecho aquí llega a los demás cuando vuelven a iniciarse. Desactivado, PlayGuard conserva los suyos.
- **Idioma y calendario**:
  - **Idioma**: todos los idiomas de la consola, o el de la propia consola.
  - **La semana empieza el**: el primer día de la semana, que siguen los días del temporizador de juego, las horas jugadas de los últimos 7 días y las alarmas de hora de dormir por día. Mientras no elijas, es el día que da el idioma (domingo para inglés, francés canadiense, japonés, coreano, portugués y chino; lunes para alemán, español, francés, italiano, neerlandés y ruso); cambiarlo mueve los días, no los límites.
- **Texto**: automático, normal, más grande o muy grande.
- **Al iniciar**:
  - **Iniciar en la pantalla del niño**: PlayGuard se abre en la pantalla del niño (*La pantalla del niño*), desactivado de forma predeterminada; el adulto entra con Ⓐ y el PIN.
  - **Abrir en**: la pestaña con la que se abre PlayGuard (*Hoy* de forma predeterminada; un valor que esta versión no conoce vuelve a *Hoy*). No aparece mientras la pantalla del niño va primero.
  - **La intro** al iniciar: la pantalla de carga (su ícono con el anillo girando, la barra, la esfera de Cadran a la derecha) durante 0,8 segundos (activada de forma predeterminada; Ⓐ *Omitir* la termina, Ⓑ *Salir* cierra PlayGuard, ambos indicados en las indicaciones; desactivada, PlayGuard se abre en cuanto está listo).
- **Controles y reposo**:
  - **Luz de los controles (botón HOME)** (activada de forma predeterminada): mientras se ejecuta algo largo (una actualización, una restauración, una importación de actividad) la luz HOME de un Joy-Con derecho o de un Pro Controller late; parpadea dos veces cuando la tarea terminó bien, tres veces cuando falló, hasta que hayas visto el mensaje, y queda encendida cuando hay que reiniciar la consola (se actualizó el módulo de recuperación, se apartaron archivos sigpatch) hasta que se reinicie. Al activar el interruptor se ve un parpadeo. El control propio del modo portátil no tiene luz HOME.
  - **Respuesta háptica (vibración del control)** (activada de forma predeterminada): una vibración corta cuando confirmas una elección importante, y cuando una tarea termina o falla. Nunca al navegar.
  - **Mantener la consola despierta (gasta más batería)** (desactivado de forma predeterminada): la consola no entra sola en modo de suspensión mientras PlayGuard está abierto. Las tareas largas (una actualización, una restauración, una importación) la mantienen despierta por sí mismas diga lo que diga esto, y la sueltan al terminar.
- **Notificaciones**: los tipos de notificaciones (ve [más arriba](#cómo-se-comportan-las-entradas)), y:
  - **Un recordatorio mensual para apoyar PlayGuard** (activado de forma predeterminada, nunca durante el primer mes ni justo después de una actualización; *No volver a mostrar* en el recordatorio o este interruptor lo desactivan para siempre, actualizaciones incluidas).
- **Barra lateral**, con un aspecto que tiene una (*Boréale*, *Nativo*): cómo se pliega, y:
  - **Pestañas de la barra lateral**: un interruptor para cada pestaña salvo *Hoy* y *Preferencias*, que siempre se quedan. Desactivada, la pestaña sale de la barra lateral de inmediato (y el separador de arriba cuando era la última de su grupo); su configuración y sus datos se conservan, y la campana sigue contando lo que contiene. Una pestaña oculta que abre una notificación, un atajo en *Hoy* u otro homebrew de Boréale se muestra hasta el siguiente inicio o el siguiente cambio de estos interruptores; *Abrir en* con una pestaña oculta abre *Hoy*. Ajuste: `hidden_tabs` en [config.md](../config.md) (en inglés).

Mientras una restauración, una actualización de módulo, una limpieza de sigpatches o una importación escribe en la tarjeta SD, el botón HOME está bloqueado y una solicitud de cierre espera a que termine la escritura, para que la tarjeta nunca quede a medio escribir.

Una opción que afecta a una sola función está junto a ella: el tiempo extra en *Tiempo de juego*, la reactivación del control parental en *Protección*, la comprobación del reloj en *Tiempo de juego › Reloj de red*. El historial de cambios y los respaldos tienen su pestaña, [Respaldos](#respaldos--los-respaldos-de-la-configuración-y-lo-que-playguard-cambió); cómo se actualiza, *Primeros pasos* y *Registros y reportes* están en *Ayuda e info*; el enlace remoto, los componentes y los otros homebrews de Boréale, en *Conexiones*.

## Ayuda e info

*[Probarlo en el simulador ›](https://guard.boreale.dev/simulator/?tab=about&utm_source=github&utm_medium=docs)*

### Versión y actualizaciones

- Arriba, su tarjeta: el logotipo, el nombre, la versión.
- El PlayGuard instalado, en la tarjeta de arriba en *Ayuda e info*: versión (en ámbar cuando hay una más reciente; Ⓐ en la tarjeta abre sus **notas de la versión**).
- **Actualizaciones**: cuándo fue la última búsqueda, o la versión más reciente, en ámbar. Su pantalla tiene *Buscar actualizaciones* para buscar ahora, *Buscar actualizaciones cada día* al iniciar y, cuando hay una tienda en la tarjeta SD, las dos líneas siguientes.
- *Actualizar con*: en PlayGuard, que descarga la versión, la verifica, se reemplaza a sí mismo y se reinicia, o con sphaira, Homebrew App Store o a mano (en PlayGuard de forma predeterminada; solo se pregunta en la primera actualización cuando el ajuste está vacío). Pasarle el relevo a una tienda pide el PIN como un cambio (*Proteger PlayGuard con el PIN › Antes de un cambio*), y siempre mientras el menú homebrew está bloqueado: una tienda inicia cualquier homebrew. Si se instaló desde el Homebrew App Store o el App Store de sphaira, la tienda es la vía recomendada ahí, para que lleve el control de la versión; cuando su catálogo todavía no tiene la nueva versión (la publica tras una revisión, a menudo unos días después), PlayGuard lo indica y ofrece actualizar en su lugar. *Entrada en el menú GitHub de sphaira* (activada de forma predeterminada) mantiene PlayGuard en el menú *GitHub* de sphaira, que tiene cada versión en cuanto sale: con ella, *Actualizar con › sphaira* lleva ahí, sin consultar a la tienda.
- *Permanecer al instalar un pack* (activado de forma predeterminada; se muestra cuando AIO-Switch-Updater u OQB-updater está en la tarjeta SD): instalar un pack con OQB-updater vacía `/atmosphere/contents/` y borraría los módulos de PlayGuard (el agente, el módulo de rescate). PlayGuard agrega sus módulos, su configuración y la carpeta común de los homebrews Boréale a la lista de lo que esos instaladores conservan (`/config/aio-switch-updater/preserve.txt`), al iniciar y cada vez que se instala o se quita un módulo. Tus propias líneas de ese archivo nunca se modifican; al desactivarlo, solo se quitan las líneas que agregó PlayGuard. Un módulo conservado queda como está cuando un pack cambia Atmosphère: abre después PlayGuard para verificar que sus módulos estén actualizados.
- Mientras se conoce una versión más reciente, PlayGuard se abre en **PlayGuard X.Y.Z está disponible** (su fecha y sus notas): *Actualizar*, o *Más tarde* por 1 día, 1 semana o 30 días como máximo.
- Las notas de la versión son las del propio PlayGuard, en la misma pantalla que las de Atmosphère y hekate en *Consola*: a partir de sus versiones en GitHub, una pestaña por versión (la instalada, las más recientes, las más antiguas), cada una con sus puntos destacados como tarjetas y todos sus cambios ordenados por tema, con una marca de nuevo, mejorado o corregido (los botones de arriba, o ZL y ZR, pasan de un tema a otro), guardadas en la tarjeta SD para leerlas sin conexión (las de la versión instalada también están en la aplicación, para cuando todavía no se obtuvo nada).
- Después de una actualización, PlayGuard se abre una vez en **Novedades de la X.Y.Z** (los mismos puntos destacados, y luego los códigos QR).

### Ayuda y diagnóstico

*Ayuda y diagnóstico ›*, una pantalla propia:

- **Enviar un informe…** (ve [Reportar un error](troubleshooting.md#reportar-un-error)); su ayuda (**ZL**) dice qué se envía.
- **Primeros pasos** vuelve a abrir la guía (con un paso *Desvincular la app para celular* mientras está vinculada, un paso *Reactivar la alarma de “Se acabó el tiempo”* mientras está desactivada, un paso *Proteger PlayGuard* una vez definido el PIN —la opción *Proteger PlayGuard con el PIN*—, y un interruptor para que deje de aparecer al iniciar).
- **Exportar un informe de diagnóstico** en la tarjeta SD.
- **Cuenta de GitHub**, con la que se envía un reporte: aparece una vez iniciada la sesión, o en modo desarrollador. Un solo inicio de sesión sirve para todas las apps Boréale de la consola, y cerrarla en una la cierra en todas.

*Registros y reportes ›*, debajo: el registro, lo que se registra y cuánto se conserva.

### Desarrollador

*Desarrollador ›*, cuando el modo desarrollador está activado (siete pulsaciones de Ⓨ en *Ayuda e info › Versión*; el interruptor *Modo desarrollador* de ahí lo desactiva). El modo es el mismo para todas las apps Boréale de la consola: las demás lo adoptan en su próximo inicio. Una pantalla propia, por secciones:

- **Desarrollador**: *Modo desarrollador*, *Modo de solo lectura* e instalar otra compilación.
- **Sistema**: las compilaciones del firmware, Atmosphère y PlayGuard, cómo se inició PlayGuard (una aplicación sobre un juego o desde su ícono de HOME, o un applet) y su carpeta de datos.
- **Informes**: el informe de diagnóstico, vaciar la caché y eliminar los archivos de registro.
- **Mediciones**: registrar el temporizador de juego, estadísticas de imagen, el halo de fondo, el cifrado y su prueba de rendimiento.
- **Firmware**: la autoprueba de la consola, la comparación del bloque del temporizador, la pantalla del firmware otra vez y las migraciones otra vez. Consulta [Modo desarrollador](troubleshooting.md#modo-desarrollador-investigar-un-firmware-nuevo).

### Créditos

*Créditos y licencia ›*: quién lo hizo, en qué se basa, su licencia y su código fuente como código QR, en un solo diálogo. Luego, cómo **apoyar PlayGuard** ([GitHub Sponsors](https://github.com/sponsors/JigSawFr), [Ko-fi](https://ko-fi.com/jigsawfr), mostrados como códigos QR para escanear con un celular) y un pequeño *Made in France* 🇫🇷.

## Seguro por diseño

**Escribir el límite de tiempo de juego sin riesgos.** Sobrescribir la configuración del temporizador mientras hace la cuenta regresiva desestabiliza Atmosphère. Por eso PlayGuard comprueba primero el estado; si el temporizador está activo, la confirmación indica que el control parental se desbloqueará temporalmente, con el PIN guardado: **no necesita recordarlo**. Luego, con una sola pulsación, desbloquea, comprueba que el sistema realmente informe el desbloqueo, escribe y **vuelve a bloquear de inmediato** (o lo ofrece, si *Reactivar el control parental tras un cambio* está desactivado). La capa de servicio vuelve a comprobar el estado justo antes de escribir, así que ninguna pantalla puede saltarse esta protección.

> [!CAUTION]
> Un límite menor que el tiempo ya jugado hoy suspende el juego en cuanto se vuelve a bloquear el control parental. La confirmación lo indica cuando eso va a ocurrir.

**Se acabaron los fallos en 22.5.** `pctl:a`, el servicio privilegiado del control parental, acepta **una sola sesión**. Las compilaciones antiguas de la aplicación original la mantenían abierta, así que la solicitud del PIN del menú HOME (o el applet del PIN) no podía obtenerla y Atmosphère podía fallar. PlayGuard abre la sesión para cada acción y la libera de inmediato; las actualizaciones periódicas se pausan mientras la aplicación está en segundo plano. *(Diagnóstico del [fork de anbingxi](https://github.com/anbingxi/NX-Pctl-Manager/tree/diag/fw22-5-readonly).)*

**Nada se ejecuta en segundo plano.** El límite, el PIN, los avisos y la suspensión son los de la propia consola; PlayGuard solo cambia su configuración. El enlace remoto opcional funciona mientras PlayGuard está abierto, o todo el tiempo una vez instalado su agente opcional, y ejecuta una orden exactamente como un cambio hecho en la consola (el mismo desbloqueo y nuevo bloqueo, el mismo modo de solo lectura y el mismo historial); nunca puede eliminar el control parental, desvincular la app para celular ni tocar el PIN.

## Qué cuenta como tiempo de juego

El temporizador de juego es el de la consola: PlayGuard lo lee, no cuenta nada por sí mismo. Lo que se sabe, y con qué certeza ([parental-controls.md](../parental-controls.md#time-spent-and-time-left), en inglés, tiene las mediciones):

| Situación | ¿Cuenta? | Con qué certeza |
|---|---|---|
| Un juego en ejecución | Sí | Medido (22.0.0) |
| **Un juego que se deja abierto en el menú HOME** (suspendido en segundo plano) | **Sí**: ciérralo, o pon la consola en modo de suspensión | Reportado por padres y madres ([Arqade](https://gaming.stackexchange.com/questions/398954/)); coincide con las mediciones (la consola cuenta mientras hay una aplicación abierta) |
| Modo de suspensión | No | Reportado ([Arqade](https://gaming.stackexchange.com/questions/398954/)); no medido por PlayGuard |
| **PlayGuard abierto sobre un juego** (como aplicación) | **Sí**, como ese juego | Medido (22.0.0): ábrelo con el usuario de un adulto, o desde el Álbum para echar un vistazo rápido |
| **PlayGuard iniciado desde un forwarder** (su ícono del menú HOME, también una aplicación) | **Sí**, con el nombre del ícono | Deducido: una aplicación como cualquier otra; no medido por PlayGuard |
| PlayGuard abierto desde el Álbum (modo applet) | No | Deducido: no es una aplicación, y el tiempo fuera de las aplicaciones no parecía contar |
| Mientras el control parental está desbloqueado temporalmente (también la pausa de PlayGuard mientras estás en él) | Quizás no | No medido: pregunta abierta |
| Después de cambiar el reloj | El día vuelve a empezar; tras un salto hacia atrás, el conteo se detiene hasta que el reloj pasa la hora anterior | Observado (22.0.0); *Hoy* indica cuando la consola no está contando |
