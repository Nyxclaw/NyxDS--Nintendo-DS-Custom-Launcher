# NyxDS 0.3 · Prueba de control en DSi XL

**Primera prueba física superada el 31 de diciembre de 2026.** Foundation registró 12/12 botones y 5/5 puntos en una DSi XL. La [bitácora](avance.md) recoge el resultado de esa sesión. La serie de arranques en frío se registra por separado.

El diagnóstico no ejecuta juegos, no guarda resultados ni instala un menú. La SD lateral de la DSi queda fuera de la prueba.

## Preparación

1. Descarga el paquete **NyxDS-0.3-Foundation** de la ejecución correcta de [Foundation](https://github.com/Nyxclaw/NyxDS--Nintendo-DS-Custom-Launcher/actions/workflows/foundation.yml) en `main`. GitHub puede pedir iniciar sesión. Extrae el ZIP en la PC. Conserva los avisos y las capturas de referencia.
2. Con la consola apagada, conecta a la PC la microSD de la R4. Identifícala por la carpeta `__rpg` y el archivo `_DSMENU.DAT`. No presupongas una letra de unidad. Conserva una copia de seguridad.
3. Copia únicamente `NyxDS.nds` en `/Juegos/`. Si ya existe, respalda primero el anterior en la PC. No reemplaces archivos de Wood. Expulsa la unidad y vuelve a montar la R4.

## Una ronda

1. Enciende y abre **NyxDS** desde Wood. La pantalla superior debe mostrar una luna sobre montañas y el contador **00 / 12**. La inferior debe mostrar cinco círculos y las coordenadas X e Y vacías.
2. Pulsa y suelta cada dirección de la cruceta, A, B, X, Y, L, R, START y SELECT. Cada botón se ilumina en azul mientras se mantiene pulsado y queda marcado en lavanda al soltarlo. Repetirlo no aumenta la cuenta.
3. Toca cada círculo y arrastra el lápiz. Comprueba que la cruz sigue al lápiz en el área de puntos. Las coordenadas cambian y se conserva la última posición al soltar. Cada acierto deja una marca verde. El orden es libre.
4. Espera **12 / 12**, **5 / 5** y **PRUEBA COMPLETA**. Apaga la consola. Esta versión permanece en el diagnóstico y no ofrece retorno por software a Wood.

## Repetibilidad del arranque

La foto confirma el resultado de una sesión, pero no indica si comenzó con la consola apagada. Usa esta tabla para registrar tres arranques en frío. Si la consola se apaga sola, detén la prueba y registra el síntoma por separado. Si queda en «Cargando…», anota si ocurrió antes de aparecer la luna. Un bloqueo no identifica por sí solo el componente responsable.

| Intento | ¿Apareció la luna? | Botones | Puntos | Incidencia y pantalla |
|---|---|---|---|---|
| 1 | Pendiente | — | — | — |
| 2 | Pendiente | — | — | — |
| 3 | Pendiente | — | — | — |

**Reversión.** Con la consola apagada, retira solo la copia añadida de `/Juegos/NyxDS.nds` y restaura la anterior si existía. Conserva cualquier archivo adicional creado por Wood para revisarlo por separado. No borres partidas.
