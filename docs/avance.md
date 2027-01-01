# Plan y bitácora

## Siguiente tarea · 0.5 Archive

Enumerar `/Juegos` y sus subcarpetas en modo de solo lectura. Separar el inventario real del orden de presentación, adaptar títulos largos y contadores, añadir búsqueda y conservar la posición al regresar. Probar 1, 100 y 1 000 entradas, la carpeta ausente o vacía y los archivos que desaparecen. Medir memoria y cuadros. Mantener la prueba de Eclipse y el diagnóstico de Foundation como controles.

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
