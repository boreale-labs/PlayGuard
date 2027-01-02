<!-- translated from docs/parental-controls.md, sha256 01167f7a9516 -->
# Cómo funciona el control parental de la Switch

PlayGuard es un control parental para una Nintendo Switch modificada (Atmosphère), sin móvil y sin cuenta Nintendo: un límite diario de tiempo de juego y un PIN, que se configuran en la consola. Esta página es la referencia técnica que hay detrás.

Lo que PlayGuard sabe del servicio de control parental de la consola (`pctl`),
del temporizador de juego y de los relojes que lo rodean: lo que dicen las
referencias públicas y lo que se descubrió en hardware al desarrollar
PlayGuard. Está pensada para crecer: cada informe de diagnóstico que enseñe
algo nuevo debería acabar aquí.

Cada dato indica su grado de certeza:

- **verificado**: visto en una consola, con el firmware en el que se vio;
- **observado**: visto en informes de diagnóstico, coherente, pero no probado de todas las maneras;
- **inferido**: deducido de la disposición de los datos o de otros hechos, no probado directamente;
- **desconocido**: sigue abierto. Se agradece un informe de diagnóstico que lo responda.

El código es la referencia para los detalles: `library/boreale-link/modules/playguard/core/pctl_ops.c` (tabla
de comandos, gestión de la sesión), `library/boreale-link/modules/playguard/core/pure.h` (el bloque del temporizador de juego),
`library/boreale-link/modules/playguard/core/time_ops.h` (relojes), `sysmodule/rescue/source/main.c` (recuperación).
Referencia pública: [switchbrew, Parental Control services](https://switchbrew.org/wiki/Parental_Control_services).

## El servicio y su sesión

- PlayGuard se ejecuta bajo Atmosphère, donde `pctlInitialize` de libnx abre
  una sesión privilegiada `pctl:a` / `pctl:s`. Los comandos privilegiados
  (ajustes, PIN, escrituras del temporizador de juego) solo funcionan ahí.
- `pctl:a` admite **una sola sesión**. Retenerla mientras el sistema la
  necesita (la petición de PIN del menú HOME, el applet `pctlauth`) volvía
  inestable a Atmosphère (verificado, 22.5.0). Por eso PlayGuard abre una
  sesión, hace una tarea y la cierra, siempre, incluso si hay errores.
- El applet del PIN (`pctlauth`, que se usa para registrar, cambiar o pedir el
  PIN) abre su propia sesión privilegiada: antes hay que cerrar la de PlayGuard.
- Una petición mal formada hace que el servicio corte la sesión (`0xF601`): el
  siguiente comando necesita una nueva (`pctl_ops_reinit`).

## Restricciones

| Comando | Qué | Notas |
|---|---|---|
| 1031 `IsRestrictionEnabled` | control parental activado | `false` mientras no hay PIN (observado, 22.0.0) |
| 1032 / 1033 `Get/SetSafetyLevel` | 0 ninguno, 1 personalizado, 2 niño pequeño, 3 niño, 4 adolescente | |
| 1034 `GetSafetyLevelSettings(level)` | qué restringe un nivel predefinido | 22.0.0: nivel 2 → edad 7, sns 1, comm 1; nivel 3 → 12, 1, 1; nivel 4 → 16, 0, 0 (observado) |
| 1035 / 1036 `GetCurrentSettings` / `SetCustomSafetyLevelSettings` | 3 bytes: edad de clasificación, publicación en redes sociales restringida, comunicación libre restringida | 1036 solo se aplica en el nivel personalizado |
| 1037 / 1038 `Get/SetDefaultRatingOrganization` | organismo de clasificación, < 13 | 6 es PEGI en una consola europea (observado) |
| 1039 / 1044 lista de aplicaciones con comunicación libre | número, después entradas de 16 bytes | entrada: ID de aplicación (u64, LE), después `01` y siete ceros (observado); se desconoce el significado del `01` |
| 1062 / 1063 restricción de la visión estereoscópica (3D) | bool | sigue al desbloqueo temporal: `false` mientras está desbloqueado, `true` al volver a bloquear (observado, 22.0.0) |
| 1903 / 1904 lista de aplicaciones exentas (depuración) | número, después entradas | siempre vacía hasta ahora |
| 1406 `GetSettingsLastUpdated` | hora POSIX | **falla siempre con `0x0001188E`** en la consola de pruebas (observado, 22.0.0 y 23.0.1); se desconoce la causa |
| 1403 `IsPairingActive` | aplicación para móvil vinculada | |
| 1043 `DeleteSettings` | borra el PIN y todas las restricciones | **no se puede deshacer** |
| 1941 `DeletePairing` | desvincula la aplicación para móvil | |
| 1601 / 1602 / 1603 | | devuelven `0x00010A8E` en una consola normal: no se pueden usar (el sysmodule de la 22.5.0 devuelve ese código cuando a la sesión le falta un bit de capacidad, según la ingeniería inversa de [NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)) |

## PIN y desbloqueo temporal

- 1206 `GetPinCodeLength`: 0 significa que no hay PIN.
- 1208 `GetPinCode`: el PIN vuelve en un **búfer de puntero HIPC**
  (`SfBufferAttr_HipcPointer`), terminado en NUL. PlayGuard nunca registra ni
  incluye en informes su contenido.
- 1201 `UnlockRestrictionTemporarily` (verificado, 22.1.0), dos trampas:
  - el búfer tiene que ser un búfer de puntero HIPC; con un búfer map-alias, o
    sin búfer, el servicio corta la sesión (`0xF601`);
  - el PIN hay que pasarlo terminado en NUL (`length + 1` bytes); los dígitos
    solos se rechazan con `0xF80E`.
  - Según el sysmodule de la 22.5.0, a partir de la ingeniería inversa de
    [NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md):
    su comprobación del PIN responde `0x0000F08E` (2142-0120) a un PIN
    erróneo o que no tenga de 4 a 8 dígitos, y `0x0001088E` (2142-0132)
    cuando no hay ningún PIN registrado. PlayGuard identifica ambos, aún sin
    comprobar en una consola.
- 1006 `IsRestrictionTemporaryUnlocked` confirma el desbloqueo. 1201 puede
  tener éxito mientras 1006 sigue devolviendo `false`: PlayGuard lo comprueba y
  vuelve a bloquear con 1007 `RevertRestrictionTemporaryUnlocked` cuando no
  puede saberlo.
- Durante el desbloqueo temporal, 1453 `IsPlayTimerEnabled` devuelve `false`
  (observado, 22.0.0).
- Reiniciar la consola pone fin a un desbloqueo temporal: la consola arranca
  bloqueada, con o sin PlayGuard (observado, 23.0.1).
- Registrar o cambiar el PIN pasa por el applet `pctlauth`; el comando directo
  `SetPinCode` se rechaza.
- El sysmodule de recuperación usa la misma secuencia 1208 → 1201 al arrancar,
  sin applet y sin pantalla, así que sigue funcionando mientras el temporizador
  de juego bloquea todos los programas.

## El temporizador de juego

### Comandos

| Comando | Qué | Notas |
|---|---|---|
| 1453 `IsPlayTimerEnabled` | temporizador activado | `true` incluso con un bloque todo a cero y sin PIN; `false` durante el desbloqueo temporal (observado, 22.0.0) |
| 1455 `IsRestrictedByPlayTimer` | el temporizador está bloqueando el juego ahora | sigue en `false` pasado el límite mientras la consola solo avisa (`ALARM`); `true` pasado el límite cuando suspende, incluso durante el desbloqueo temporal (observado, 2026-10-14) |
| 1454 `GetPlayTimerRemainingTime` | TimeSpan, **nanosegundos**, con signo | el límite de hoy menos el tiempo gastado; 0 cuando hoy no hay límite; **por debajo de 0** cuando se ha jugado más que el límite (la consola solo avisa, o control parental desbloqueado): menos el tiempo de más, 1454 + 1952 sigue siendo el límite (observado, 22.0.0, 2026-10-14: -224 s y 224 s en un día de 0 minutos) |
| 1952 `GetPlayTimerSpentTimeForTest` | TimeSpan, nanosegundos | tiempo gastado hoy, ver más abajo |
| 1459 `GetPlayTimerRemainingTimeDisplayInfo` [20.0.0+] | 0x20 bytes | disposición conocida en parte, ver más abajo |
| 1458 / 1953 alarma desactivada (leer / fijar para depuración) | bool | mientras está activado, la alarma de «se acabó el tiempo» no aparece |
| 1451 / 1452 `Start/StopPlayTimer` | | |
| 1954 `IsBedtimeAlarmEnabled` [18.0.0+] | bool | la hora de dormir de hoy |
| 1956 / 1957 hora / minuto de la alarma de hora de dormir [18.0.0+] | u8 cada uno | |
| 1958 / 1959 hora / minuto de «volver a jugar» tras la hora de dormir [20.0.0+] | u8 cada uno | |
| 1960 `GetExtraPlayingTimeForDebug` [20.0.0+] | | siempre 0 hasta ahora |
| 145601 `GetPlayTimerSettings` | 0x44 bytes [tamaño 21.0.0+] | el bloque de más abajo |
| 195101 `SetPlayTimerSettingsForDebug` | 0x44 bytes | escribe el bloque |
| 1460 `GetWatcherStatusDisplayInfo` [23.0.0+] | entrada 1 byte, salida 0x18 bytes | con 0: los primeros 0x18 bytes de 1459 (observado, 23.0.1); se desconocen el resto de su disposición y su entrada |

**No llames nunca a 1456 ni a 1951**: son las variantes «antiguas» de
18.0.0–20.5.0 y cierran la sesión en 21.0.0+.

### Escribir sin riesgos

Escribir los ajustes mientras el temporizador está en cuenta atrás desestabiliza
Atmosphère. Cada escritura del temporizador de juego que hace PlayGuard vuelve a
leer 1453 / 1455 / 1006 en su propia sesión justo antes de escribir, y se niega
mientras el temporizador está activado o restringiendo y no hay un desbloqueo
temporal.

Sin ningún PIN registrado, 195101 no escribe nada y aun así responde OK (el
sysmodule de la 22.5.0, según la ingeniería inversa de
[NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)):
las escrituras del límite, la hora de dormir y «cuando se acabe el tiempo» leen
antes 1206 y se niegan con «sin PIN» (si 1206 no se puede leer, la escritura
sigue adelante; la relectura detecta igualmente una escritura ignorada). El
mismo sysmodule responde `0x00010E8E` (2142-0135) mientras su gestor de ajustes
aún no está preparado.

### El bloque de ajustes (145601 / 195101)

0x44 bytes: cuatro bytes de modo, la regla diaria y siete días de 8 bytes, de
domingo a sábado.

```
offset  size  field
0x00     4    modos
0x04     8    regla diaria (timerMode DAILY)
0x0C     8    domingo
0x14     8    lunes
 ...
0x3C     8    sábado
```

La cabecera, según el sysmodule `pctl` de la 22.5.0, a partir de la ingeniería
inversa de
[NX-Pctl-Manager](https://github.com/tailiang2008/NX-Pctl-Manager/blob/main/docs/pctl-reverse-engineering.md)
(la tabla de campos de su propio archivo de ajustes, `enabled`, `mode`,
`weekUsed`, después las reglas, y los nombres que usa el serializador de
sincronización con el servidor para los bytes 1 y 2). Coincide con todos los
bloques que PlayGuard ha visto (`01 01 01 00`); el byte `01` a `0` (`ALARM`) se
verificó en una consola (2026-10-14), `DAILY` todavía no:

| Byte | Observado | Significado |
|---|---|---|
| `00` | `01` | `enabled`: pctl lo borra en una escritura 195101 y solo lo vuelve a activar cuando el reloj de red da la hora |
| `01` | `01` | `restrictionMode`: `0` `ALARM` (solo un aviso), `1` `FORCED_TERMINATION` (se suspende el programa) |
| `02` | `01` | `timerMode`: `0` `DAILY` (la regla diaria, todos los días), `1` `EACH_DAY_OF_THE_WEEK` (los siete días) |
| `03` | `00` | reservado |
| `04..0B` | `00 00 00 06 00 00 00 00` | la regla diaria, con el formato de un día. Su `06` (byte `07`) permanece en el bloque «desactivado», pero se vio pasar a `00` conservando los límites (observado, 22.0.0, entre las 20:10 y las 20:44 del 2026-10-09; no se sabe qué lo cambió) |

Lo que hace PlayGuard con ellos (`library/boreale-link/modules/playguard/core/pure.c`): en modo `DAILY`, los
límites y las horas de dormir que se muestran son los de la regla diaria, para
todos los días (la consola ignora los siete días). Una escritura que cambie un
bloque así lo pasa primero a `EACH_DAY_OF_THE_WEEK`, dando a cada día la regla
diaria (días todo a cero cuando no tiene nada activado), de modo que la consola
hace lo mismo que antes salvo por el cambio; volver a escribir lo que se leyó lo
deja como está. Esas escrituras conservan `restrictionMode` tal como se leyó;
*Tiempo de juego › Cuando se acabe el tiempo* lo muestra y lo cambia, solo el
byte `01`, una vez configurado un límite o una hora de dormir (el bloque
«desactivado» es todo ceros, y el siguiente límite le pone el `01 01 01 00`
observado). La escritura se relee, y el bloque se restaura si la consola no la
conserva.

La lectura byte a byte de un bloque real está en
[Cómo leer un informe de diagnóstico](#cómo-leer-un-informe-de-diagnóstico).

Un día (8 bytes):

| Byte | Campo | Estado |
|---|---|---|
| +0 | hora de dormir activada | **verificado, 22.0.0** |
| +1, +2 | hora y minuto de la alarma de hora de dormir | **verificado, 22.0.0** |
| +3, +4 | volver a jugar, hora y minuto (06:00 de forma predeterminada) | **verificado, 22.0.0** |
| +5 | indicador «este día tiene límite» | verificado |
| +6, +7 | límite de ese día en minutos, u16 LE | **verificado, 22.0.0** |

- Un día sin límite: indicador 0, minutos 0. Un día con el indicador activado y
  0 minutos es un **límite real de 0 minutos**: ese día no se juega. PlayGuard
  lo escribe para un día puesto a 0.
- Todo a cero salvo el byte `07` de la cabecera (`06`): ni límite ni hora de
  dormir. PlayGuard escribe todo ceros para «sin límite ningún día», el único
  bloque «desactivado» que se ha visto funcionar. Con ese bloque, 1453 sigue
  devolviendo `true` (observado, 22.0.0).
- Los bytes de la hora de dormir coinciden con los ajustes diarios de la
  aplicación para móvil (`timeToPlayInOneDay`, `bedtime.enabled`,
  `endingTime`, `startingTime`). Verificado en la 22.0.0 (2026-10-14): con las
  22:30 y volver a jugar a las 09:00, configurado con PlayGuard, todos los días
  muestran `01 16 1E 09 00` (activado, 22, 30, 9, 0) y 1954 / 1956 / 1957 /
  1958 / 1959 indican activado, 22:30 y 09:00. Una escritura de la hora de
  dormir se sigue comprobando contra 1954 / 1956 / 1957 y se deshace si la
  consola no coincide.

Lo que PlayGuard acepta como esta disposición (`pt_plausible`, `library/boreale-link/modules/playguard/core/pure.c`):
en cada día y en la regla diaria `04..0B`, los interruptores de hora de dormir y
de límite `0` o `1`, horas por debajo de 24, minutos por debajo de 60, el límite
de 0 a 1440 minutos (o `FFFF`). Los cuatro bytes de modo no se comprueban, así
que ahí pasa cualquier valor (un modo distinto de cero se lee como `1`). Solo se
rechaza lo que la disposición no puede contener, de modo que un ajuste de la
aplicación para móvil nunca visto no bloquea a PlayGuard. Un bloque que no la
cumple (un firmware que haya cambiado la disposición, o datos basura) no se
muestra, y toda escritura del temporizador de juego lo rechaza sin escribir
(*los ajustes del temporizador de juego de la consola están en un formato que
PlayGuard no entiende*); el informe de diagnóstico lo sigue incluyendo, byte a
byte.

Cómo se confirmó el campo de los minutos (22.0.0, 2026-10-09): se guardó el
bloque como referencia (Desarrollador › Comparar bloque del temporizador), se
cambiaron domingo y sábado de 120 a 180 minutos en PlayGuard y se volvió a leer
el bloque. Solo cambiaron dos bytes: `0x12` y `0x42`, ambos `78` → `B4`. La
cabecera, los indicadores y los bytes de la hora de dormir siguieron igual.

### La cabecera son los modos más una regla diaria

Esto era una hipótesis, ahora confirmada por el sysmodule (arriba). La API de la
aplicación para móvil, tal como la reproducen los clientes de código abierto
([pynintendoparental](https://github.com/pantherale0/pynintendoparental), que usa
Home Assistant, y
[switch-parental-controls](https://github.com/udondan/switch-parental-controls)),
describe el temporizador de juego con:

- `restrictionMode`: `ALARM` (solo una alarma) o `FORCED_TERMINATION` (se
  suspende el programa);
- `timerMode`: `DAILY` (una regla para todos los días) o `EACH_DAY_OF_THE_WEEK`;
- `dailyRegulations`: esa única regla, y `eachDayOfTheWeekRegulations`: siete,
  cada una con un límite y una hora de dormir.

Son exactamente ocho reglas y unos cuantos modos, y el bloque contiene:

- 12 bytes de cabecera = **4 bytes de modo + una regla de 8 bytes**;
- los bytes `04..0B` siguen el formato de día al byte, hasta el `06` de la hora
  predeterminada de «volver a jugar», las 06:00, en su +3, que ningún otro campo
  de cabecera explicaría;
- ese `06` permanece cuando se borra todo lo demás, como un valor
  predeterminado. También se vio pasar a `00` mientras todos los límites se
  mantenían: un valor que puede cambiar, como podría hacerlo la hora de «volver
  a jugar» de una regla que nadie usa.

Así que la suposición era: los bytes `00..03` contienen los modos y los bytes
`04..0B` la regla `DAILY`. El sysmodule los sitúa: el byte `01` es
`restrictionMode` y el byte `02`, `timerMode`.

Aún merece la pena comprobarlo en una consola (guardando antes el bloque y
restaurándolo después): poner un límite en la regla `04..0B`, poner el byte `02`
a 0 y leer 1454 / 1459: el tiempo restante debería seguir la regla diaria. Para
`restrictionMode`, dejar que el tiempo se agote una vez con cada valor del byte
`01` y anotar si se suspende el programa.

### Tiempo gastado y tiempo restante

Observado en la 22.0.0, 2026-10-09 (un viernes, límite de 120 minutos):

- 1454 + 1952 = límite de hoy, siempre: 1645 + 5555, 1560 + 5640 y
  1428 + 5772 segundos, en todos los casos 7200 s = 120 min.
- Cambiar los límites de otros días no altera el tiempo restante de hoy.
- 1952 avanza en tiempo real mientras hay una aplicación en ejecución,
  **PlayGuard incluido**: +85 s entre dos informes separados por 85 s, +132 s
  en 132 s.
- También cuenta sin ningún límite ni PIN (+370 s en 370 s, todos los días
  vacíos).
- Solo creció 354 s en dos horas, parte de ellas en desbloqueo temporal: el
  tiempo fuera de las aplicaciones, o con el control desbloqueado, no parece
  contar (inferido; no se ha medido por separado).

**Cambiar el reloj reinicia el tiempo gastado** (observado, 22.0.0,
2026-10-09, los informes de la tarde):

| Cuándo (reloj de usuario, local) | Qué pasó | 1952 gastado | 1454 restante |
|---|---|---|---|
| 20:10 | | 5772 s | 1428 s |
| entre medias | corrección automática activada: el reloj de usuario salta 1411 s **hacia delante**, hasta el reloj de red | | |
| 21:08 | | **54 s** | 7146 s |
| 21:08 → 20:45 | PlayGuard ajusta el reloj de red por NTP: el reloj de usuario lo sigue, 1387 s **hacia atrás** | | |
| 20:45:14 | | **0 s** | 7200 s |
| 20:45:27 | | 0 s | 7200 s |
| 20:46:22 | PlayGuard abierto todo el tiempo | **0 s** | 7200 s |

- Tras el salto hacia delante, el día volvió a empezar: 54 s contados desde
  entonces, en informes separados por más de 1900 s. Que lo reiniciara el propio
  salto u otra cosa ocurrida entre medias es una inferencia, no una certeza.
- El salto hacia atrás lo reinició al instante, y el tiempo **dejó de contar**
  (55 s con PlayGuard abierto, seguía en 0). Explicación probable, por
  confirmar: la consola cuenta desde una hora de referencia que ahora está en el
  futuro (21:08) y espera a que el reloj la supere.
- Ambos devuelven el tiempo restante al límite completo: cambiar el reloj es una
  forma de esquivar el temporizador de juego, y *Tiempo de juego › Reloj de red*
  del propio PlayGuard lo hace.

Aún no está confirmado cuándo se reinicia solo el tiempo gastado (a medianoche,
hora local, o a la hora de «volver a jugar»).

Lo que hace PlayGuard con esto:

- **Estado del temporizador** (`source/action/timer_health_logic.cpp`): como su
  propio tiempo cuenta mientras se ejecuta como aplicación, el tiempo restante
  tiene que bajar mientras está en pantalla. Con el temporizador activado, un
  límite superior a 0 hoy, sin alcanzar, sin desbloqueo temporal y con PlayGuard
  no abierto desde el álbum, si el tiempo restante no se ha movido 5 s en unos
  90 s en pantalla, *Hoy* y el temporizador de juego dicen que la consola no
  está contando. Las causas probables que indica proceden de lo anterior (un
  reloj atrasado) y de los usuarios de otras herramientas
  ([NX-Pctl-Manager #2](https://github.com/tailiang2008/NX-Pctl-Manager/issues/2),
  un reloj de red nunca ajustado; #3 y #7, un límite recién escrito). No se ha
  visto aún en una consola: se infiere de la tabla anterior.
- **Cambios hechos fuera de PlayGuard** ([config.md](../config.md#watchjson)):
  el tiempo gastado, tomado como el límite de hoy menos el tiempo restante
  (suman el límite), que baja en el mismo día; el reloj de usuario moviéndose
  respecto al reloj monótono; límites distintos de los que PlayGuard vio por
  última vez.

### Cuando se agota el tiempo

**La consola aplica un límite escrito por PlayGuard** (verificado, 22.0.0,
2026-10-09): una vez agotado el tiempo de hoy, el sistema mostró su mensaje a
pantalla completa de «límite de tiempo alcanzado, hoy ya no se puede jugar» (en
francés: *Vous avez atteint la limite de temps de jeu et ne pouvez plus jouer
aujourd'hui*), con solo dos opciones: *Modo de reposo* y *Desactivar el control
parental* (la segunda pide el PIN).

- Sin opción de «continuar»: el comportamiento de suspensión
  (`FORCED_TERMINATION`), que es lo que indica el byte `01` de ese bloque (`01`).
- Por eso PlayGuard dice qué hace la consola al llegar al límite a partir de ese
  byte: «Se acabó el tiempo» siempre, y después el juego suspendido, o solo un
  aviso cuando está en «solo alarma» (en la aplicación para móvil o en *Cuando se
  acabe el tiempo*; un límite inferior al tiempo ya jugado no avisa entonces de
  ninguna suspensión). `ALARM` verificado en una consola (2026-10-14): al llegar
  al límite la consola avisó y el juego siguió; 1455 se mantuvo en `false` y 1454
  bajó de 0, tanto como el tiempo que se pasó del límite, que muestran *Hoy* y la
  pestaña Tiempo de juego. La suspensión puede hacer perder el progreso no
  guardado (Nintendo: [ajustes del límite de tiempo](https://www.nintendo.com/sg/parents/switch/time/settings.html)),
  así que sus confirmaciones lo advierten, y *No jugar más hoy* puede esperar 5
  minutos.
- La petición de PIN que hay tras *Desactivar el control parental* es la del
  sistema: un niño que sepa el PIN se salta ahí el límite.

### 1459 `GetPlayTimerRemainingTimeDisplayInfo`

0x20 bytes. Observado en la 22.0.0:

| Offset | Tamaño | Valor |
|---|---|---|
| 0x00 | 1 | `02` mientras hoy hay límite, `00` sin él |
| 0x01..0x0F | | ceros |
| 0x10 | 8 | el tiempo restante en nanosegundos, el mismo valor que 1454 |
| 0x18..0x1F | | ceros |

Sin ningún límite, los 0x20 bytes son cero. Qué significa el primer byte (¿un
estado de visualización?, ¿qué mensaje muestra el menú HOME?) es
**desconocido**: un informe hecho con el tiempo agotado, o unos minutos antes,
debería aclararlo.

## Relojes

El temporizador de juego cuenta por día, así que los relojes de la consola
importan.

- El servicio `time:s` da el reloj de usuario (el que muestra el menú HOME), el
  reloj de red y el reloj local, en segundos POSIX UTC.
- 100 `IsStandardUserSystemClockAutomaticCorrectionEnabled`: cuando está
  desactivada, el reloj de usuario no sigue al reloj de red. PlayGuard se niega
  entonces a escribir una hora medida en el reloj de red, para que siga mandando
  el ajuste del propio sistema. La excepción es una consola a la que no responde
  ningún servidor de hora: *Ajustar el reloj de red al reloj de la consola*
  (`time_clock_set_to_user`, decidido por
  `source/action/offline_clock_logic.cpp`) escribe en el reloj de red el reloj de
  usuario, leído en la misma sesión, también con la corrección desactivada. El
  reloj de usuario es la fuente y no se mueve; activar después la corrección
  debería dejarlo donde está, al ser iguales los dos relojes (inferido a partir
  del salto de más abajo; aún no probado en una consola).
- 200 `IsStandardNetworkSystemClockAccuracySufficient`.
- En la consola de pruebas, el reloj de red iba 1411 s (23,5 min) por delante del
  reloj de usuario, con la corrección automática desactivada y la precisión
  insuficiente (observado, 22.0.0, 2026-10-09). El erróneo era el reloj de red:
  al activar la corrección automática, el reloj de usuario saltó hasta él, y
  ajustar el reloj de red por NTP (europe.pool.ntp.org, después fr.pool.ntp.org)
  hizo retroceder ambos 1387 s, verificado releyéndolo. 200 devolvió entonces
  `true`.
- Con la corrección automática activada, el reloj de usuario sigue de inmediato
  a un reloj de red escrito por PlayGuard (mismo valor en el informe hecho justo
  después).

## Cómo leer un informe de diagnóstico

El informe imprime en bruto lo que devuelve cada comando. Tres costumbres lo
hacen legible:

- **Little-endian.** Todos los números que envía la consola se guardan con el
  byte de menor peso primero. `78 00` es `0x0078` = 120; `00 C8 6E 7B 4C 01 00
  00` es `0x0000014C7B6EC800`.
- **TimeSpan va en nanosegundos.** Divide entre 1 000 000 000:
  `0x0000014C7B6EC800` = 1 428 000 000 000 ns = 1428 s = 23 min 48 s.
- **`rc=0x00000000` es éxito.** Cualquier otra cosa es un código de resultado de
  Horizon; el valor que le sigue no significa nada (el informe imprime `-`).

### Una entrada de la lista de comunicación libre (1044)

El informe imprime una línea por entrada: el ID de aplicación y después los ocho
bytes que le siguen tal como se devuelven (`0100C9A00ECE6000  01 00 00 00 00 00 00 00`).
Byte a byte:

```
00 60 CE 0E A0 C9 00 01   01   00 00 00 00 00 00 00
└──────── u64 LE ───────┘  │   └─────── ceros ─────┘
 aplicación 0100C9A00ECE6000  desconocido, siempre 01
```

### El bloque del temporizador de juego, byte a byte

El bloque del informe de las 20:10 (22.0.0, 2026-10-09), tal como lo imprime el
informe:

```
01 01 01 00 00 00 00 06 00 00 00 00 00 00 00 06
00 01 B4 00 00 00 00 06 00 01 00 00 00 00 00 06
00 01 00 00 00 00 00 06 00 01 00 00 00 00 00 06
00 01 00 00 00 00 00 06 00 01 78 00 00 00 00 06
00 01 B4 00
```

Cortado en sus campos en lugar de filas de 16:

```
offset  bytes                     field
0x00    01 01 01 00               modos: enabled, FORCED_TERMINATION, EACH_DAY_OF_THE_WEEK
0x04    00 00 00 06 00 00 00 00   la regla diaria (sin uso en este modo)
0x0C    00 00 00 06 00 01 B4 00   domingo    límite activado, 0x00B4 = 180 min
0x14    00 00 00 06 00 01 00 00   lunes      límite activado, 0 min: sin juego
0x1C    00 00 00 06 00 01 00 00   martes     límite activado, 0 min
0x24    00 00 00 06 00 01 00 00   miércoles  límite activado, 0 min
0x2C    00 00 00 06 00 01 00 00   jueves     límite activado, 0 min
0x34    00 00 00 06 00 01 78 00   viernes    límite activado, 0x0078 = 120 min
0x3C    00 00 00 06 00 01 B4 00   sábado     límite activado, 0x00B4 = 180 min
```

Un día, campo a campo (el domingo de arriba):

```
00   00   00   06   00   01   B4 00
│    │    │    │    │    │    └───┴── límite, minutos, u16 LE: 0x00B4 = 180    verificado
│    │    │    │    │    └─────────── indicador de límite: 1 = hay límite      verificado
│    │    │    │    └──────────────── volver a jugar, minuto: 00               verificado
│    │    │    └───────────────────── volver a jugar, hora: 06                 verificado
│    │    └────────────────────────── alarma de hora de dormir, minuto         verificado
│    └─────────────────────────────── alarma de hora de dormir, hora           verificado
└──────────────────────────────────── hora de dormir activada                  verificado
```

El código (`library/boreale-link/modules/playguard/core/pure.h`) lee el mismo bloque como 34 u16 en lugar
de bytes. El `header=0101 0001` del informe son los dos primeros: bytes `01 01`,
después `01 00`. Como la cabecera mide 12 bytes, los u16 de un día quedan a
caballo entre sus campos: el `[+0]` = `0x0600` de un día son sus bytes +2 y +3
(minuto de la alarma, hora de volver a jugar), `[+1]` = `0x0100` sus bytes +4 y
+5 (minuto de volver a jugar, indicador de límite), `[+2]` sus minutos.

Los informes de la mañana (sin PIN, sin límite) muestran el bloque con «todo
desactivado»:

```
0x00    00 00 00 00               cabecera: todo a cero
0x04    00 00 00 06 00 00 00 00   solo queda el 06
0x0C    00 00 00 00 00 00 00 00   domingo … sábado: todo a cero
 …
```

### 1459, byte a byte

Del mismo informe de las 20:10:

```
0x00  02 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
      └ 02: hoy hay límite (00 sin él; otros valores desconocidos)
0x10  00 C8 6E 7B 4C 01 00 00 00 00 00 00 00 00 00 00
      └──────── u64 LE ───────┘
       0x0000014C7B6EC800 ns = 1428 s, el valor que devolvió 1454
```

## Aún por resolver

- 1406 `GetSettingsLastUpdated` falla con `0x0001188E`: ¿por qué?
- Una consola en modo `DAILY`, para confirmar el byte `02` en hardware (viene del
  sysmodule, no de un bloque que PlayGuard haya visto).
- Horas de dormir distintas según el día, configuradas desde la aplicación para
  móvil (la respuesta de la consola solo se comprobó para la de hoy).
- El primer byte de 1459; la entrada de 1460 y en qué se diferencia de 1459
  (23.0.0+).
- Cuándo se reinicia solo el tiempo gastado; cuánto tiempo sigue congelado
  después de atrasar el reloj (¿hasta que el reloj supere la hora anterior?).
- Qué hizo pasar el byte `07` de la cabecera de `06` a `00`.
- El byte `01` de cada entrada de la lista de comunicación libre.
- Si el tiempo gastado cuenta durante el desbloqueo temporal (la aplicación dice
  que *puede* que no). La pausa de PlayGuard mientras un padre o una madre está
  en él depende de que no cuente: comparar 1454 antes y después de unos minutos
  en pausa.
- Si un juego dejado abierto en el menú HOME cuenta (los padres dicen que sí;
  encaja con «mientras hay una aplicación abierta») y el modo de reposo no:
  PlayGuard no lo ha medido.
- Si un PIN introducido desde el menú HOME queda registrado en algún sitio que
  PlayGuard pueda leer (la aplicación para móvil lo muestra desde la 2.5.0; ver
  [companion-app.md](companion-app.md)).

## Cómo añadir un hallazgo

1. Activa las herramientas de desarrollador, genera un informe de diagnóstico,
   cambia una sola cosa y genera otro. Para el bloque del temporizador de juego,
   guarda antes la referencia (Desarrollador › Comparar bloque del temporizador):
   el siguiente informe enumera todos los bytes que han cambiado.
   Para lo que cambia con el tiempo (el tiempo gastado, 1459, un reinicio a
   medianoche), activa en su lugar *Desarrollador › Registrar el temporizador de
   juego*: una línea CSV cada 30 s en `logs/play_timer/log.csv` mientras
   PlayGuard está abierto (su propio tiempo cuenta, así que el tiempo baja solo
   con PlayGuard). Las dos columnas hexadecimales solo se escriben cuando
   cambian. La última columna, `event`, dice por qué se escribió una línea fuera
   del intervalo de 30 s: `recording started`, cada cambio que hace PlayGuard,
   tal como lo formula su historial de cambios (`limits per_day [120 …]
   -> [180 …]`, `clock`, `unlock` …), escrita justo después, y
   `play not counted for 1800 s` cuando el tiempo gastado (1952) avanzó al menos
   60 s menos que el reloj de usuario desde la línea anterior: la consola en
   reposo, el juego cerrado o el menú HOME entre medias, ya que PlayGuard no se
   está ejecutando entonces. Las dos lecturas que siguen al hueco son la prueba.
   Un reloj adelantado en la Configuración de la consola se lee igual. Para
   probar que el reposo no cuenta: anota 1952, pon la consola en reposo unos
   minutos, vuelve a abrir PlayGuard y lee la primera línea posterior. No hay
   línea para el reinicio del día (1952 bajando). Lo que se hace fuera de
   PlayGuard (la Configuración de la consola, el PIN tecleado en el menú HOME) no
   se identifica: anótalo. Sus últimos 48 KB se incluyen en *Enviar un informe en
   línea*. PlayGuard no se ejecuta en segundo plano: el registro se detiene
   mientras hay un juego abierto y mientras la consola está en reposo.
2. Anota el firmware, la fecha y exactamente qué cambió entre ambos.
3. Añade aquí el dato con su estado y actualiza el comentario junto al código que
   lo utiliza.
