# NyxDS · Nintendo DS Custom Launcher

Biblioteca personal para Nintendo DSi XL con R4 y editor local para Windows. Al abrir NyxDS se entra a los juegos. La organización física de la tarjeta queda en segundo plano.

**Estado 0.2 alfa** · Companion disponible. Aún no hay ejecutable para DS, sincronización automática ni pruebas de NyxDS en consola.

## Probar Companion

Abre [Companion.html](companion/Companion.html) desde la copia local del repositorio en Edge o Chrome. Selecciona la carpeta Juegos. Importa el catálogo anterior si existe, busca, marca favoritos u oculta juegos y exporta catalog.tsv antes de salir. Los cambios en memoria se pierden al cerrar. Conserva el catálogo descargado en PC. Cambiar la ruta de un juego cambia su identidad en v1.

Los archivos de juego y las partidas quedan intactos. La aplicación actual no instala nada en la tarjeta. Para volver atrás importa el catálogo anterior sobre una sesión nueva.

## Desarrollo

- [Instrucciones para Codex](AGENTS.md)
- [Arquitectura y contrato de datos](docs/arquitectura.md)
- [Interfaz y personalización](docs/diseno.md)
- [Entregas y bitácora](docs/avance.md)

Desde la raíz, ejecuta `cd companion` y luego `node test.cjs` para la prueba simulada. Para la prueba real de navegador, con Python y Playwright instalados, ejecuta `python -m playwright install chromium` y `python test.py` en esa carpeta.
