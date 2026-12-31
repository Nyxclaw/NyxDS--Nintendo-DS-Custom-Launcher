# NyxDS · Nintendo DS Custom Launcher

Biblioteca personal en desarrollo para Nintendo DSi XL con R4 y editor local para Windows.

**0.4 · Eclipse.** Explora doce títulos ficticios en las dos pantallas, abre una ficha y marca favoritos con la cruceta o el lápiz. La selección y las estrellas se conservan durante la sesión. Esta versión no lee la microSD ni ejecuta juegos. Companion 0.2.1 sigue disponible en PC.

## Probar Eclipse

En [las compilaciones de Nintendo DS](https://github.com/Nyxclaw/NyxDS--Nintendo-DS-Custom-Launcher/actions/workflows/foundation.yml), abre una ejecución correcta de `main` y descarga **NyxDS-0.4-Eclipse** desde Artifacts. GitHub puede pedir iniciar sesión. El ZIP incluye `NyxDS-Eclipse.nds`, capturas de melonDS, los avisos y la [guía para DSi XL](docs/prueba-eclipse.md). Los paquetes se conservan 30 días.

| Acción | Botones | Pantalla inferior |
|---|---|---|
| Mover la selección | Arriba y abajo, izquierda y derecha por página | Arrastrar la lista |
| Cambiar entre Todos y Favoritos | L o R | Tocar la pestaña |
| Abrir una ficha | A | Tocar una fila |
| Volver | B | Tocar Volver |
| Marcar o quitar favorito | X | Tocar la acción inferior derecha |
| Consultar tiempos de cuadro | START | Tocar START |

Al quitar el último favorito, pulsa B o toca **Volver a Todos**. La búsqueda y el inventario real están previstos para Archive 0.5.

## Probar Foundation por separado

El diagnóstico 0.3 completó una [prueba en una DSi XL real](docs/avance.md) el 31 de diciembre de 2026. Para repetirla, descarga **NyxDS-0.3-Foundation** de la misma ejecución. Abre el ejecutable en melonDS o sigue la [prueba de control en Wood](docs/prueba-wood.md). En el emulador asigna los botones en la configuración de entrada y usa el ratón en la pantalla inferior. La prueba termina con **12/12**, **5/5** y **PRUEBA COMPLETA**. El estado se pierde al cerrar.

## Probar Companion

Abre [Companion.html](companion/Companion.html) desde la copia local del repositorio en Edge o Chrome. Selecciona la carpeta Juegos. Importa el catálogo anterior si existe, busca, marca favoritos u oculta juegos y exporta catalog.tsv antes de salir. Los cambios en memoria se pierden al cerrar. Conserva el catálogo descargado en PC. Cambiar la ruta de un juego cambia su identidad en v1.

Los archivos de juego y las partidas quedan intactos. La aplicación actual no instala nada en la tarjeta. Para volver atrás importa el catálogo anterior sobre una sesión nueva. Si aparece «Catálogo rechazado», revisa la línea indicada. Se conservan las preferencias que tenías antes del intento. Un archivo de 0.2 alfa válido se puede importar directamente.

## Desarrollo

- [Instrucciones para Codex](AGENTS.md)
- [Arquitectura y contrato de datos](docs/arquitectura.md)
- [Interfaz y personalización](docs/diseno.md)
- [Entregas y bitácora](docs/avance.md)

### Compilar para Nintendo DS

En una terminal de devkitPro con `nds-dev`, ejecuta `make -C platform/nds clean all` desde la raíz. La carpeta `platform/nds/build/` contendrá `NyxDS-Eclipse.nds` y `NyxDS.nds` (Foundation). Para generar solo uno, sustituye `all` por `eclipse` o `foundation`. Para reproducir el entorno exacto de integración continua desde PowerShell con Docker para Linux, usa lo siguiente.

```powershell
$image = "devkitpro/devkitarm@sha256:116afba8df8453961de2936ffab20dd441edf4d682856c1ec8b0e53d7ed0bbf5"
docker pull $image
docker run --rm --network none -v "${PWD}:/src" -w /src/platform/nds $image make clean all
```

[El flujo de Nintendo DS](.github/workflows/foundation.yml) compila cada destino por separado, repite la compilación conjunta, compara los archivos byte a byte y prueba ambos en melonDS 1.1. El entorno de prueba usa una configuración temporal, sin BIOS ni juegos aportados por el usuario. La guía de Wood es independiente.

### Compilar y probar en PC

Desde la raíz, con CMake 3.16 o posterior, un compilador C++17 y Node.js 20 o posterior, ejecuta lo siguiente. Para generadores con varias configuraciones se selecciona Release.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
cd build
ctest -C Release --output-on-failure
cd ..
```

CTest ejecuta el lector nativo, las pruebas de dibujo e interacción, la simulación de Companion y la comparación de ambos lectores con los mismos bytes. Para guardar los estados de las pantallas a 256 × 192, ejecuta `./eclipse_test --frames` dentro de `build` con un generador de configuración única. Para repetir solo la simulación, ejecuta `cd companion` y luego `node test.cjs`.

Para comprobar además la selección de carpeta, descarga y reimportación en un navegador real, ejecuta desde la raíz en un entorno virtual de Python.

```sh
python -m pip install playwright==1.58.0
python -m playwright install chromium
python companion/test.py
```

Estas herramientas son para desarrollo. Para usar Companion basta con abrir el HTML local. Las pruebas crean datos sintéticos y no requieren una microSD.
