# NyxDS · Nintendo DS Custom Launcher

Biblioteca personal en desarrollo para Nintendo DSi XL con R4 y editor local para Windows.

**0.3 · Foundation.** El primer `NyxDS.nds` completó una [prueba en una DSi XL real](docs/avance.md) el 31 de diciembre de 2026. Ambas pantallas mostraron el diagnóstico y se registraron 12/12 botones y 5/5 puntos táctiles. Todavía no lee el catálogo en la consola ni ejecuta juegos. Companion 0.2.1 sigue disponible en PC.

## Probar NyxDS.nds

Abre [las compilaciones de Foundation](https://github.com/Nyxclaw/NyxDS--Nintendo-DS-Custom-Launcher/actions/workflows/foundation.yml), elige una ejecución correcta de `main` y descarga **NyxDS-0.3-Foundation** de la sección Artifacts. Extrae el ZIP. Incluye el ejecutable, la guía de prueba, los avisos de las bibliotecas y las capturas inicial y final de melonDS. Los paquetes se conservan 30 días.

Abre el ejecutable en melonDS o sigue la [prueba de control en Wood](docs/prueba-wood.md). En el emulador asigna los botones en la configuración de entrada y usa el ratón en la pantalla inferior. La prueba termina con **12/12**, **5/5** y **PRUEBA COMPLETA**. El estado se pierde al cerrar.

## Probar Companion

Abre [Companion.html](companion/Companion.html) desde la copia local del repositorio en Edge o Chrome. Selecciona la carpeta Juegos. Importa el catálogo anterior si existe, busca, marca favoritos u oculta juegos y exporta catalog.tsv antes de salir. Los cambios en memoria se pierden al cerrar. Conserva el catálogo descargado en PC. Cambiar la ruta de un juego cambia su identidad en v1.

Los archivos de juego y las partidas quedan intactos. La aplicación actual no instala nada en la tarjeta. Para volver atrás importa el catálogo anterior sobre una sesión nueva. Si aparece «Catálogo rechazado», revisa la línea indicada. Se conservan las preferencias que tenías antes del intento. Un archivo de 0.2 alfa válido se puede importar directamente.

## Desarrollo

- [Instrucciones para Codex](AGENTS.md)
- [Arquitectura y contrato de datos](docs/arquitectura.md)
- [Interfaz y personalización](docs/diseno.md)
- [Entregas y bitácora](docs/avance.md)

### Compilar para Nintendo DS

En una terminal de devkitPro con `nds-dev`, ejecuta `make -C platform/nds clean all` desde la raíz. El archivo generado es `platform/nds/build/NyxDS.nds`. Para reproducir el entorno exacto de integración continua desde PowerShell con Docker para Linux, usa lo siguiente.

```powershell
$image = "devkitpro/devkitarm@sha256:116afba8df8453961de2936ffab20dd441edf4d682856c1ec8b0e53d7ed0bbf5"
docker pull $image
docker run --rm --network none -v "${PWD}/platform/nds:/src" -w /src $image make clean all
```

[Foundation en GitHub Actions](.github/workflows/foundation.yml) repite la compilación limpia, compara los archivos byte a byte y prueba el segundo en melonDS 1.1. El entorno de prueba usa una configuración temporal, sin BIOS ni juegos aportados por el usuario. La guía de Wood es independiente.

### Compilar y probar en PC

Desde la raíz, con CMake 3.16 o posterior, un compilador C++17 y Node.js 20 o posterior, ejecuta lo siguiente. Para generadores con varias configuraciones se selecciona Release.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
cd build
ctest -C Release --output-on-failure
cd ..
```

CTest ejecuta el lector nativo, las pruebas de dibujo e interacción, la simulación de Companion y la comparación de ambos lectores con los mismos bytes. Para repetir solo la simulación, ejecuta `cd companion` y luego `node test.cjs`.

Para comprobar además la selección de carpeta, descarga y reimportación en un navegador real, ejecuta desde la raíz en un entorno virtual de Python.

```sh
python -m pip install playwright==1.58.0
python -m playwright install chromium
python companion/test.py
```

Estas herramientas son para desarrollo. Para usar Companion basta con abrir el HTML local. Las pruebas crean datos sintéticos y no requieren una microSD.
