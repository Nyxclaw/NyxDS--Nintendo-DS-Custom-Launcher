# Plan y bitácora

## Siguiente tarea · 0.3 Foundation

Preparar `platform/nds/` con devkitARM, libnds y Make. Registrar versiones y repetir una compilación limpia de NyxDS.nds. Mostrar una superficie distinta en cada pantalla e indicar botones y coordenadas del lápiz. Comprobar en melonDS y documentar la prueba de control para Wood por separado. Mantener las pruebas del núcleo en PC.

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
