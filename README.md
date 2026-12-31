# NyxDS · Nintendo DS Custom Launcher

Biblioteca personal para Nintendo DSi XL con R4 y editor local para Windows. Al abrir NyxDS se entra a los juegos. La organización física de la tarjeta queda en segundo plano.

**0.2.1 · Catálogo v1 en PC.** Companion y el núcleo C++17 comparten las reglas de importación. Aún no hay ejecutable para DS, sincronización automática ni pruebas de NyxDS en consola.

## Probar Companion

Abre [Companion.html](companion/Companion.html) desde la copia local del repositorio en Edge o Chrome. Selecciona la carpeta Juegos. Importa el catálogo anterior si existe, busca, marca favoritos u oculta juegos y exporta catalog.tsv antes de salir. Los cambios en memoria se pierden al cerrar. Conserva el catálogo descargado en PC. Cambiar la ruta de un juego cambia su identidad en v1.

Los archivos de juego y las partidas quedan intactos. La aplicación actual no instala nada en la tarjeta. Para volver atrás importa el catálogo anterior sobre una sesión nueva. Si aparece «Catálogo rechazado», revisa la línea indicada. Se conservan las preferencias que tenías antes del intento. Un archivo de 0.2 alfa válido se puede importar directamente.

## Desarrollo

- [Instrucciones para Codex](AGENTS.md)
- [Arquitectura y contrato de datos](docs/arquitectura.md)
- [Interfaz y personalización](docs/diseno.md)
- [Entregas y bitácora](docs/avance.md)

### Compilar y probar en PC

Desde la raíz, con CMake 3.16 o posterior, un compilador C++17 y Node.js 20 o posterior, ejecuta lo siguiente. Para generadores con varias configuraciones se selecciona Release.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
cd build
ctest -C Release --output-on-failure
cd ..
```

CTest ejecuta el lector nativo, la simulación de Companion y la comparación de ambos con los mismos bytes. Para repetir solo la simulación, ejecuta `cd companion` y luego `node test.cjs`.

Para comprobar además la selección de carpeta, descarga y reimportación en un navegador real, ejecuta desde la raíz en un entorno virtual de Python.

```sh
python -m pip install playwright==1.58.0
python -m playwright install chromium
python companion/test.py
```

Estas herramientas son para desarrollo. Para usar Companion basta con abrir el HTML local. Las pruebas crean datos sintéticos y no requieren una microSD.
