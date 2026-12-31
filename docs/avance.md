# Plan y bitácora

## Siguiente tarea · 0.4 Eclipse

Implementar la biblioteca sintética de cinco filas, la selección y la ficha en las dos pantallas. Separar navegación de entrada y dibujo. Probar botones y lápiz en melonDS, quitar el último favorito, volver a Todos, abrir una ficha distinta y regresar a la misma posición. Comparar capturas de 256 × 192 y medir cuadros. Mantener Foundation como prueba de control independiente.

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
