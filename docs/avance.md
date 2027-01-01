# Plan y bitácora

## Siguiente tarea · Validación física de 0.6 Bridge

Seguir la [guía de Bridge](prueba-bridge.md) en DSi XL. Comprobar el favorito local después de apagar, reexportar y restablecer el valor de PC. Registrar los resultados antes de cerrar el hito. A continuación corresponde 0.7 Gateway con homebrew de control.

## Secuencia y aceptación

| Versión | Evidencia mínima |
|---|---|
| 0.3 Foundation | Compilación repetible de NyxDS.nds, dos pantallas, lectura de botones y lápiz. Registrar emulador y consola por separado |
| 0.4 Eclipse | Biblioteca sintética navegable. Quitar último favorito, salir y abrir otra ficha. Comparar capturas a 256 × 192 y medir cuadros |
| 0.5 Archive | Escaneo real de Juegos, búsqueda, retorno a posición, modo de solo lectura, carpetas vacías y ficheros ausentes |
| 0.6 Bridge | Exportar desde PC, comprobar en DS, modificar favorito local, reexportar, reiniciar y comprobar precedencia. Simular escritura interrumpida |
| 0.7 Gateway | Tres arranques de homebrew de control en R4, errores y retorno documentados. Validar compatibilidad por separado |
| 0.8 Veil | Tema alternativo, cuadrícula, colecciones, contraste y recuperación ante tema inválido |
| 0.9 Chronicle | Historial fiable. Sesiones incompletas excluidas. Duración opcional según pruebas |
| 1.0 | Instalación limpia, actualización y reversión en DSi XL. Pruebas prolongadas y verificación de que partidas y Wood quedan intactos |

## 1 de enero de 2027 · 0.6 Bridge en pruebas

**Cambio.** `platform/nds/bridge.cpp`, `bridge.hpp` y `bridge_browser.hpp` enlazan el lector v1 y Archive. La ficha ofrece restaurar la preferencia del PC. `companion/Companion.html` muestra las excepciones sin aplicarlas a la exportación. El Makefile y el flujo `foundation.yml` generan Bridge por separado junto a los tres destinos anteriores.

**Problemas y solución.** Archive perdía todos los favoritos al apagar. Reescribir solo las rutas visibles habría perdido también las excepciones de juegos ausentes u ocultos. El nuevo adaptador conserva sus filas al transferirlas al temporal. Un corte tras una fila completa se detecta mediante un pie de control. Si el único archivo íntegro es el temporal, se protege antes de reutilizar su nombre. Las pruebas interrumpen también esta recuperación. Los avisos de guardado se retiran al navegar para evitar atribuir el guardado al título siguiente.

**Windows, GCC 15.2.0 y Node 26.14.0.** Pasaron `tests/bridge_test.cpp` y `tests/bridge.cjs`. Se probaron las interrupciones con y sin preferencias previas, copia dañada, medio no escribible, catálogo inválido, rutas ausentes, prioridad por campo y nueva exportación. La prueba usa el botón de exportación del HTML, los bytes generados por la DS simulada y otro proceso para reiniciar. También pasaron la simulación de Companion y los 37 casos comunes. Desde la raíz, con `build` creado, ejecutar en PowerShell.

```powershell
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -O2 -fno-exceptions -fno-rtti -Icore -Iplatform/nds platform/nds/bridge.cpp core/catalog.cpp tests/bridge_test.cpp -o build/bridge_test.exe
.\build\bridge_test.exe
node tests/bridge.cjs build/bridge_test.exe
Push-Location companion
node test.cjs
Pop-Location
node tests/contract.cjs build/catalog_test.exe
```

**Primera validación de la solicitud #6.** En [Ubuntu 24.04 y Chromium 145](https://github.com/Nyxclaw/NyxDS--Nintendo-DS-Custom-Launcher/actions/runs/53168239315) pasaron 8/8 pruebas y Companion. En [melonDS 1.1](https://github.com/Nyxclaw/NyxDS--Nintendo-DS-Custom-Launcher/actions/runs/53168239365) pasaron la doble compilación con el entorno de 0.5, el catálogo de tres archivos sintéticos, la escritura con X, la ficha y la restauración táctil. Se usó otra tarjeta de PC con el segundo catálogo y preferencias previas. La prueba ampliada de `tests/eclipse_melonds.py` añade la reapertura de la imagen DLDI escrita por ARM antes de restablecer el favorito. Ver comandos de CMake, Chromium y compilación en README y `.github/workflows/foundation.yml`.

**Prueba de reinicio.** Al [reabrir la misma imagen de disco](https://github.com/Nyxclaw/NyxDS--Nintendo-DS-Custom-Launcher/actions/runs/53168684890), la selección de favorito sobrevivió, pero apareció «Copia recuperada». El cierre del proceso podía forzarse al cabo de tres segundos y la aplicación solo releía el temporal. Se añadió la verificación del archivo definitivo antes de confirmar y se exige cerrar el emulador desde su menú antes de reutilizar el disco. La primera automatización de salida agotó su espera al enviar la tecla Fin. La prueba selecciona ahora la última opción por la geometría del menú y registra una captura si no termina. Se mantiene la comparación completa de pantalla.

**Límites y reversión.** DSi XL pendiente para 0.6. No se evalúa la durabilidad eléctrica de la tarjeta ni se ejecutan juegos. El guardado es síncrono y su latencia física queda por medir. Para volver a Archive, retirar el nuevo ejecutable con la consola apagada y conservar los datos de NyxDS respaldados. La rama parte de `5248673`.

## 1 de enero de 2027 · Prueba física de Archive 0.5

Nyxclaw confirmó el funcionamiento en DSi XL. La fotografía muestra la biblioteca real en ambas pantallas, 33 entradas, la segunda seleccionada y un favorito visible en modo de solo lectura. No se incorporan imágenes, nombres ni datos personales. La evidencia no mide tiempos ni demuestra persistencia.

## 31 de diciembre de 2026 · 0.5 Archive

**Cambio.** Nuevo ejecutable `NyxDS-Archive.nds`. El adaptador de almacenamiento en `platform/nds/storage.*` lee la R4 por DLDI. `core/library.*` y `core/search.*` gestionan orden, filtros y selección sin depender de libnds. `platform/nds/keyboard.cpp`, `archive.hpp` y las vistas y controles de Eclipse incorporan el teclado, el salto por inicial y las fichas de archivos. Se actualizaron Make, CMake, el flujo de Nintendo DS, las guías y los avisos de licencias. Se mantiene la compilación separada de Foundation y Eclipse.

**PC local.** Apple Clang 21.0.0 en macOS ARM64, Node.js 24.21.0. `tests/archive_test.cpp` crea una carpeta temporal y comprueba la raíz con mayúsculas mixtas, extensión, exclusión de partidas y enlaces, subcarpetas, nombres repetidos y largos, títulos con tildes, orden 2 antes de 10, límite de profundidad, inventario lleno, carpeta ausente o vacía, archivo desaparecido y pulsaciones. La prueba de Eclipse conserva la comprobación de arrastre. Compara el dibujo incremental con el completo. Se ejecutaron también el lector, la prueba de Eclipse y las pruebas de Companion. Comandos desde la raíz en Bash o Zsh.

```sh
mkdir -p build
clang++ -std=c++17 -O2 -Wall -Wextra -Werror -pedantic -fno-exceptions -fno-rtti -Icore -Iplatform/nds platform/nds/{eclipse,controls,storage,keyboard}.cpp core/{catalog,library,search}.cpp tests/archive_test.cpp -o build/archive_test
(cd build && ./archive_test)
clang++ -std=c++17 -O1 -g -fsanitize=address,undefined -Icore -Iplatform/nds platform/nds/{eclipse,controls,storage,keyboard}.cpp core/{catalog,library,search}.cpp tests/archive_test.cpp -o build/archive-sanitize
(cd build && ./archive-sanitize)
clang++ -std=c++17 -O2 -Icore -Iplatform/nds platform/nds/{eclipse,controls}.cpp core/{library,search}.cpp tests/eclipse_test.cpp -o build/eclipse_test
./build/eclipse_test
clang++ -std=c++17 -O2 -Icore core/catalog.cpp tests/catalog_test.cpp -o build/catalog_test
./build/catalog_test
(cd companion && node test.cjs)
node tests/contract.cjs build/catalog_test
```

**Incidencias.** El primer caso sin coincidencias usaba Z, presente en «Brújula azul». Se corrigió el dato de prueba a ZZ. La medición inicial continuaba pulsando derecha al llegar al final de la lista, lo que incluía cuadros sin movimiento. La nueva prueba recorre la lista en ambos sentidos y separa el caso de un solo título. El ensayo del teclado numérico se corrigió para tocar el cero en la tercera fila.

**Compilación y licencias.** El flujo de DS compila los tres destinos por separado y luego juntos. Compara los ejecutables byte a byte con `cmp`. Usa devkitARM r68-1, GCC ARM 16.1.0, libnds 2.0.2-1, Calico 1.2.0-1, ndstool 2.3.1-1 y GNU Make 4.3. Solo Archive necesita `libfat-nds 2.1.0-4` de devkitPro para enumerar la tarjeta de la R4. El [paquete](https://github.com/devkitPro/pacman-packages/blob/master/libfat/PKGBUILD) usa libdvm y FatFs. El ZIP contiene sus avisos. Los comandos exactos están en el [flujo de Nintendo DS](../.github/workflows/foundation.yml) y el [README](../README.md).

**Emulador.** `tests/melonds.py` y `tests/eclipse_melonds.py` arrancan el ejecutable real en melonDS 1.1 con carpetas sintéticas aisladas, DLDI en modo de solo lectura y comparación de ambas superficies de 256 × 192. Se verifica también que los archivos de entrada no hayan cambiado. El recorrido incluye abrir la segunda página, buscar BRU con botones y lápiz, obtener «Brújula azul», abrir la ficha, regresar, quitar el filtro y limpiar una búsqueda vacía. El orden esperado sitúa «Luna 2» antes de «Luna 10» y diferencia dos copias por carpeta. Foundation y Eclipse conservan sus pruebas independientes.

**Medición.** La [primera medición con 1 000 archivos](https://github.com/Nyxclaw/NyxDS--Nintendo-DS-Custom-Launcher/actions/runs/53074105770) registró un pico de 36,155 ms al aplicar la consulta completa en un cuadro. Se dividió el trabajo en lotes y se reservaron 1 000 bytes para reutilizar las coincidencias. El ensayo de regresión exige que cada cuadro de las búsquedas de escala se mantenga dentro de 16,67 ms.

**[PC y navegador](https://github.com/Nyxclaw/NyxDS--Nintendo-DS-Custom-Launcher/actions/runs/53074455113).** En Ubuntu 24.04, CMake 3.31.6, GCC 13.3.0 y Node.js 22.23.5 pasaron 6/6 pruebas de CTest y la de Companion en Chromium 145.0.7632.6 con Playwright 1.58.0. Pasaron también los sanitizadores de memoria y comportamiento indefinido en macOS.

**[Resultados de referencia en melonDS 1.1 y Ubuntu](https://github.com/Nyxclaw/NyxDS--Nintendo-DS-Custom-Launcher/actions/runs/53074455057).** En la tarjeta de ocho títulos se registraron 200 cuadros, 15 acciones y un pico de 11,562 ms. Cada ensayo de escala arrancó con su propia tarjeta y buscó el último título por su número. La columna de PC corresponde a 600 cuadros de navegación por tamaño. Con una entrada el foco se mantiene inmóvil.

| Entradas | Cuadros en melonDS | Pico en melonDS | Cuadros sobre 16,67 ms | Media en PC | Bytes de rutas |
|---|---:|---:|---:|---:|---:|
| 1 | 54 | 9,395 ms | 0 | 0,04 µs | 20 |
| 100 | 71 | 12,557 ms | 0 | 23,48 µs | 2 090 |
| 1 000 | 92 | 13,619 ms | 0 | 22,75 µs | 21 890 |

El proceso de pruebas en Ubuntu registró un máximo acumulado de 4 580 KiB de memoria residente para los tres tamaños. La capacidad reservada del inventario en PC fue de 1 054 016 bytes. En el ejecutable ARM, `arm-none-eabi-size` informó de 155 652 bytes de texto, 5 704 de datos y 1 045 672 de BSS. SHA-256 de `NyxDS-Archive.nds` en esta ejecución de referencia, `39cb6b823dbbae50dfbb384b5f0375ac8ed87876739904e4162e2721909b7701`.

**Límites y DSi XL.** Pendiente la [prueba física de Archive](prueba-archive.md). La confirmación recibida corresponde a Eclipse 0.4. La búsqueda de esta versión admite 24 caracteres del teclado y hasta 1 000 entradas. Los tiempos medidos excluyen el escaneo inicial y la espera vertical. No se ha medido el consumo máximo total de la consola. No se han probado el lanzamiento de juegos ni el guardado.

**Reversión.** Con la consola apagada, retirar de la raíz de la microSD solo la copia añadida de `NyxDS-Archive.nds` y restaurar la anterior si existía. No hay archivos de usuario de Archive que migrar. Para revertir el código, revertir el merge de la solicitud #5.

## 31 de diciembre de 2026 · 0.4 Eclipse

**Interfaz.** La biblioteca arranca en Todos con cinco filas visibles, doce nombres ficticios y una estrella. Mantiene la selección y el inicio de la lista por colección durante la sesión. El botón A o un toque abre una ficha. B regresa y X alterna la estrella. Al quitar el último favorito desde su ficha, se cierra la ficha y se ofrece volver a Todos. La pantalla superior muestra reloj, portada generada, título, carpeta y posición. START abre la medición de cuadros.

**Archivos.** `core/library.*` separa la navegación del adaptador de entrada `platform/nds/controls.*` y las vistas `platform/nds/eclipse.*`. `demo.hpp` contiene los ejemplos y `eclipse_main.cpp` conecta libnds. Foundation conserva su propio punto de entrada y comparte la tabla de glifos de `font.hpp`. Se actualizaron CMake, Make, la guía de uso, la arquitectura y el flujo de Nintendo DS.

**PC local.** En macOS ARM64 se usaron Apple Clang 21.0.0 y Node.js 24.21.0. Pasaron el dibujo parcial frente al completo, los casos de interacción, Foundation, el lector, la simulación de Companion y 37 casos compartidos. También pasó Eclipse con `-fsanitize=address,undefined`. La descarga local de CMake se interrumpió. Se ejecutaron directamente los binarios y se comprobó CMake en Ubuntu.

```sh
mkdir -p build
clang++ -std=c++17 -O2 -Wall -Wextra -Werror -pedantic -fno-exceptions -fno-rtti -Icore -Iplatform/nds platform/nds/eclipse.cpp platform/nds/controls.cpp core/library.cpp tests/eclipse_test.cpp -o build/eclipse_test
(cd build && ./eclipse_test --frames)
clang++ -std=c++17 -O2 -Iplatform/nds platform/nds/display.cpp tests/display_test.cpp -o build/display_test
./build/display_test
clang++ -std=c++17 -O2 -Icore core/catalog.cpp tests/catalog_test.cpp -o build/catalog_test
./build/catalog_test
(cd companion && node test.cjs)
node tests/contract.cjs build/catalog_test
```

**[PC y navegador en GitHub Actions](https://github.com/Nyxclaw/NyxDS--Nintendo-DS-Custom-Launcher/actions/runs/53052108664).** En Ubuntu 24.04 con CMake 3.31.6, GCC 13.3.0 y Node.js 22.23.5 pasaron 5/5 pruebas de CTest. Companion pasó con Playwright 1.58.0 en Chromium 145.0.7632.6. Los comandos de compilación y del navegador están en el [README](../README.md).

**Compilación DS.** Mismo contenedor que Foundation con devkitARM r68-1, GCC ARM 16.1.0, libnds 2.0.2-1, Calico 1.2.0-1, ndstool 2.3.1-1 y GNU Make 4.3. La primera compilación intentó enlazar objetos de ambos programas al generar Foundation. Se asignó `OFILES` por destino. El [flujo](../.github/workflows/foundation.yml) comprueba ahora `make clean foundation` y `make clean eclipse` por separado y compara los dos resultados byte a byte con `make clean all`.

**Incidencias en el emulador.** La lista ya se había desplazado cuando la automatización comenzó el siguiente toque sin esperar una lectura del lápiz levantado. En `tests/eclipse_melonds.py` se separaron ambos contactos por 120 ms. Después, los contadores indicaron 187 cuadros y 15 acciones, pero un pico de 0 µs. La prueba rechazó ese resultado. Se añadió `tickInit()` antes de consultar el reloj monotónico de Calico. La comparación de imágenes mantiene la tolerancia de Foundation de 9 niveles por canal y valida los dígitos variables del reloj y de los contadores por separado.

**Rendimiento.** [Antes de optimizar](https://github.com/Nyxclaw/NyxDS--Nintendo-DS-Custom-Launcher/actions/runs/53051888425), 10 de 181 cuadros superaron 16,67 ms, con un pico de 29 687 µs. Se sustituyó el bucle de escritura de rectángulos grandes por transferencias DMA de libnds. En la [ejecución de referencia de melonDS 1.1](https://github.com/Nyxclaw/NyxDS--Nintendo-DS-Custom-Launcher/actions/runs/53052108679), hubo 15 acciones y 191 cuadros con un pico de 13 027 µs y ninguno por encima de 16,67 ms. La prueba exige que el contador avance y que ese recorrido se mantenga dentro del presupuesto. Se mide el trabajo entre sincronizaciones, no la tasa sostenida de presentación en hardware.

**Pantallas y controles.** En esa ejecución se compararon ambas pantallas de 256 × 192 con la referencia de PC al abrir y cerrar fichas, quitar el último favorito, regresar a Todos, cambiar de título y recuperar el foco. Se verificaron por separado los botones, el arrastre sin apertura, el toque en otra fila, los cambios de estrella y el panel de tiempos. Foundation también completó los 12 botones y 5 objetivos. SHA-256 de `NyxDS-Eclipse.nds` en la ejecución de referencia, `8e2642fd606bac66997d3099284275ee1acb4322024c91d84603f6ce41ee35f1`.

**Escala en PC.** `tests/eclipse_test.cpp` midió 600 cuadros por tamaño en Ubuntu. Para 1, 100 y 1 000 entradas sintéticas se obtuvieron medias de 0,10, 25,15 y 25,30 µs, respectivamente. Con una sola entrada la selección no cambia. El inventario y el índice ocuparon 28, 2 800 y 28 000 bytes respectivamente, sin contar las cadenas compartidas. En ARM, `arm-none-eabi-size` informó de 90 052 bytes de texto, 4 448 de datos y 2 624 de BSS. Estas cifras no estiman el pico total de RAM de la consola.

**DSi XL real · 31 de diciembre de 2026.** Nyxclaw confirmó que las pruebas físicas de Eclipse funcionaron correctamente. No se comunicaron tiempos ni recuentos por control. La [guía física](prueba-eclipse.md) reúne botones, lápiz, favoritos y rendimiento en una sola ronda. El resultado físico registrado para 0.3 corresponde a Foundation. No se evaluó el bloqueo de Wood al ejecutar juegos, el guardado ni la lectura de la microSD.

**Reversión.** Apagar, retirar la copia añadida de `NyxDS-Eclipse.nds` y restaurar su versión anterior si existía. Foundation sigue en `NyxDS.nds`. No hay preferencias persistentes que migrar. Para revertir el código, revertir el merge de la solicitud #4.

## 31 de diciembre de 2026 · 0.3 Foundation

**Implementación.** `platform/nds/Makefile` compila el diagnóstico. `main.cpp` conecta libnds con `display.hpp` y `display.cpp`. La pantalla superior conserva las pulsaciones detectadas y marca los botones mantenidos. La inferior permite comprobar el lápiz, ver las coordenadas y acertar cinco objetivos. El paisaje y las letras se dibujan desde código propio. Los avisos de libnds y Calico se incluyen en `NOTICES.txt`.

**PC.** En Windows con GCC 15.2.0 y Node.js 26.14.0 pasaron las pruebas locales de 0.2.1 y la prueba de pantallas. En Ubuntu 24.04 con CMake 3.31.6, GCC 13.3.0 y Node.js 22.23.5 pasaron 4/4 pruebas de CTest y la de Companion en Chromium 145.0.7632.6. `tests/display_test.cpp` compara cada cambio parcial con el redibujo completo, incluidas pulsación, liberación, arrastre, coordenadas fuera de rango y bordes.

```powershell
New-Item -ItemType Directory -Force build
g++.exe -std=c++17 -O2 -Wall -Wextra -Werror -pedantic -fno-exceptions -fno-rtti -Iplatform/nds platform/nds/display.cpp tests/display_test.cpp -o build/display_test.exe
Push-Location build
.\display_test.exe --frames
Pop-Location
```

**Compilación DS.** El flujo `.github/workflows/foundation.yml` fija la imagen de devkitPro por digest. Entorno verificado con devkitARM r68-1, GCC ARM 16.1.0, libnds 2.0.2-1, Calico 1.2.0-1, ndstool 2.3.1-1 y GNU Make 4.3. Dos ejecuciones de `make clean all` generaron archivos idénticos según `cmp`. La primera consulta del compilador falló porque faltaba `$DEVKITARM/bin` en PATH. La compilación y las instrucciones reproducibles están en el README.

**Emulador.** [Prueba de Foundation en melonDS 1.1](https://github.com/Nyxclaw/NyxDS--Nintendo-DS-Custom-Launcher/actions/runs/52991047597) aprobada. `tests/melonds.py` ejecutó el binario compilado bajo Xvfb y comprobó ambas pantallas de 256 × 192, 12 pulsaciones con sus liberaciones, cinco contactos y el mensaje final. La comparación admite una diferencia de hasta 9 niveles por canal por la conversión del color. Al final se comprueba que los dos valores de posición cambien, sin exigir cifras idénticas tras el redondeo del emulador. SHA-256 del ejecutable probado en esa ejecución de referencia: `1a497e97c6d563784ea46c7dc73d64809d8aa4a62a081db7ce540e1f103e7785`.

**Incidencias resueltas.** Se añadieron EGL y OpenGL al entorno virtual, se separó la copia temporal de la carpeta de compilación para la comprobación de permisos de guardado de melonDS y se declaró la tabla TOML de la instancia antes de sus secciones. La comparación de imágenes detectó cambios en los reflejos del agua. Dos llamadas al generador de números dentro de una misma expresión se evaluaban en orden distinto en ARM y PC. Ahora se calcula primero la longitud y después la posición. Se conservó la comparación de pantalla completa.

**DSi XL real · 31 de diciembre de 2026.** Primera ejecución física documentada de Foundation 0.3. La fotografía aportada por Nyxclaw muestra la luna y **12/12 botones** en la pantalla superior. En la inferior se ven **5/5 puntos**, «PRUEBA COMPLETA» y «LÁPIZ EN ESPERA» con la última posición X 035, Y 052. El resultado coincide con el estado final esperado. La fotografía se mantiene fuera del repositorio público.

**Alcance.** Se verificaron el arranque de Foundation, ambas pantallas y la detección de los controles en una sesión. Falta documentar la serie de tres arranques en frío de la [guía de Wood](prueba-wood.md). El bloqueo previo en «Cargando…» con juegos sigue abierto. Esta prueba no evalúa guardado, rendimiento sostenido ni estabilidad de la alimentación. El registro actualiza solo la documentación y conserva el ejecutable de la solicitud #2.

## 30 de diciembre de 2026 · 0.2.1 Contrato compartido

**Completado en PC.** `core/catalog.hpp` y `core/catalog.cpp` validan un flujo de bytes contra un inventario ya descubierto. `companion/Companion.html` conserva el uso local y el formato de la alfa. Se comprueba el contenido antes de aplicar cambios. Una importación lenta pierde prioridad si se elige otra, se cambia de carpeta o se edita un juego.

**Problema y solución.** La alfa eliminaba los retornos de carro indiscriminadamente, toleraba rutas peligrosas y podía sustituir caracteres UTF-8 inválidos. Los dos lectores ahora distinguen LF y CRLF, comprueban hasta 1 024 bytes por fila y devuelven línea y motivo. Una ruta ausente se omite, un duplicado válido conserva el último valor y una fila errónea descarta toda la importación. Se documentó el uso de memoria en `docs/arquitectura.md`.

**PC local · Windows, GCC 15.2.0 y Node.js 26.14.0.** Pasaron la simulación de Companion con 1 002 juegos, las lecturas en bloques de 1 a 64 bytes con fallos de E/S, los 37 casos comunes y el intercambio con 1, 100 y 1 000 juegos. Se comprobó además que el HTML de la revisión 26286c6 exporta dos rutas sintéticas que ambos lectores actuales importan con sus indicadores intactos.

```powershell
New-Item -ItemType Directory -Force build
g++.exe -std=c++17 -O2 -Wall -Wextra -Werror -pedantic -fno-rtti -fno-exceptions -Icore core/catalog.cpp tests/catalog_test.cpp -o build/catalog_test.exe
.\build\catalog_test.exe
Push-Location companion
node test.cjs
Pop-Location
node tests/contract.cjs build/catalog_test.exe
```

**Compilación y navegador · [ejecución de GitHub Actions](https://github.com/Nyxclaw/NyxDS--Nintendo-DS-Custom-Launcher/actions/runs/52909084521).** CMake 3.31.6, GCC 13.3.0, Node.js 22.23.5 y CTest 3/3 en Ubuntu 24.04. `companion/test.py` pasó en Chromium 145.0.7632.6 con Playwright 1.58.0. Se verificaron selección, búsqueda, favoritos, ocultos, descarga, reimportación, rechazo en línea 3 y contenido intacto de los archivos sintéticos. Edge local no inició y faltaba CMake en Windows. La primera ejecución remota falló al instalar Chromium en Ubuntu 26.04 con Playwright 1.52.0. Se fijaron las versiones reproducibles en `.github/workflows/contract.yml`. Ver comandos de CMake y navegador en README.

**Límites y reversión.** Emulador y DSi XL sin ejecutar. El lector no enumera la tarjeta ni lanza archivos. No se modificaron Wood, la microSD ni partidas reales. Para volver al editor anterior, abrir el HTML de 26286c6 y cargar el catálogo respaldado en una sesión nueva. Para revertir el código integrado, revertir el merge de la solicitud #1.

## 30 de diciembre de 2026 · 0.2 alfa

0.1 fue una maqueta independiente. Se adelanta Companion por prioridad del usuario. Se incorporan companion/Companion.html, test.cjs y test.py, junto con las decisiones de diseño y arquitectura. La alfa enumera nombres, filtra, oculta, alterna favoritos y exporta e importa TSV. El catálogo descargado solo sirve en PC por ahora.

PC simulado · node test.cjs pasó con 1 002 juegos y una partida excluida. Navegador · falta ejecutable Chromium en el entorno de prueba, queda pendiente test.py. Emulador y consola · sin ejecutar NyxDS. No hay diagnóstico concluyente del bloqueo de Wood. Reversión · cerrar la aplicación y conservar el catálogo previo. Ninguna modificación de microSD.
