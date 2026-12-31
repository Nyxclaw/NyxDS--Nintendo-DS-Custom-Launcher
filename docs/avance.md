# Plan y bitácora

## Siguiente tarea · 0.2.1 Contrato compartido

Implementar el lector de catálogo v1 en core/ y alinear el importador JS con docs/arquitectura.md. Crear fixtures comunes para acentos, CRLF, duplicados, rutas peligrosas, filas excesivas, cabecera desconocida, referencias ausentes y catálogo vacío. Validar que una fila inválida al final no aplique cambios parciales. Probar exportación JS → lectura C++ y conservar compatibilidad con el catálogo de 0.2 alfa. Añadir CMake, comandos reproducibles y pruebas con 1 000 juegos. Mantener uso local por doble clic. Este hito se cierra en PC sin esperar la R4.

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

## 30 de diciembre de 2026 · 0.2 alfa

0.1 fue una maqueta independiente. Se adelanta Companion por prioridad del usuario. Se incorporan companion/Companion.html, test.cjs y test.py, junto con las decisiones de diseño y arquitectura. La alfa enumera nombres, filtra, oculta, alterna favoritos y exporta e importa TSV. El catálogo descargado solo sirve en PC por ahora.

PC simulado · node test.cjs pasó con 1 002 juegos y una partida excluida. Navegador · falta ejecutable Chromium en el entorno de prueba, queda pendiente test.py. Emulador y consola · sin ejecutar NyxDS. No hay diagnóstico concluyente del bloqueo de Wood. Reversión · cerrar la aplicación y conservar el catálogo previo. Ninguna modificación de microSD.
