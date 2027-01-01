# Eclipse · diseño aprobado

Dos superficies de 256 × 192. La superior responde a la selección. La inferior controla la biblioteca. Iniciar en Todos con el último juego visible seleccionado. Si ya no existe, seleccionar el vecino válido o el primero. Nunca abrir el explorador al inicio.

## Pantalla superior

Franja superior de 24 px con hora y nombre de colección. Zona central de 136 px con portada de hasta 88 × 120 a la izquierda, título en varias líneas y estado a la derecha. Pie de 32 px para posición dentro de resultados y ruta abreviada si hay nombres repetidos. Sin portada, mostrar una luna geométrica original y las iniciales. Omitir estadísticas sin datos fiables.

## Pantalla inferior

Barra de 24 px con Todos, Favoritos y Buscar. Cinco filas de 28 px y pie de 28 px con acciones. Lista predeterminada por velocidad. Cuadrícula opcional de 3 × 2 en el mismo espacio. Galería queda para después de medir rendimiento. Mantener el foco marcado por contorno, indicador lateral y color. Fuentes bitmap de 12 px para texto principal, incluir ñ y vocales acentuadas. Sin desplazamiento automático permanente.

| Control | Función |
|---|---|
| Arriba y abajo | Mover foco. Repetición al mantener pulsado |
| Izquierda y derecha | Página en lista, columna en cuadrícula |
| L y R | Colección anterior y siguiente |
| A | Abrir ficha. Elegir Jugar explícitamente dentro de ella |
| B | Volver conservando selección, filtro y posición |
| X | Alternar favorito |
| Y | Buscar mediante teclado en pantalla y salto por letra |
| START | Menú de acciones, ocultar, colecciones, vista y ajustes |
| SELECT | Orden alfabético o recientes cuando exista historial fiable |

Un toque en una fila selecciona y abre ficha. Arrastrar desplaza sin abrir. Toda acción esencial tiene ruta por botones y táctil. El juego oculto se recupera en Ajustes → Ocultos. Sin borrado físico. Al quitar el último favorito mostrar «Aún no hay favoritos» y acción Volver a Todos. Si falta Juegos, explicar dónde crearla. Si no hay coincidencias ofrecer Limpiar búsqueda.

Buscar sin distinguir mayúsculas ni tildes, conservar nombre original. Orden natural para secuelas numeradas. Mostrar carpetas solo como contexto. En PC ofrecer búsqueda, filtros, edición por lotes y previsualización a escala entera. La edición de nombres cambia etiquetas, nunca archivos.

## Bridge 0.6

En la lista, Y mantiene la búsqueda y X guarda el favorito. La etiqueta DS distingue una excepción local. En la ficha, Y o el botón táctil **Usar valor de PC** restablecen el valor de Companion, indicado a la derecha. La advertencia de lectura o guardado ocupa el pie superior. En Companion las estrellas y el filtro de favoritos representan los valores de PC. Al abrir las excepciones se muestra junto a cada ruta afectada el valor que tendrá prioridad en la consola.

## Temas

Eclipse usa fondo #080810, panel #101426, selección #B49AFF, interacción #79CFFF, texto #EAEAFF y alerta #E45470. Inspiración nocturna compartida con NyxOS, símbolo propio. Bordes limpios y transiciones de 6 cuadros como máximo. Activar movimiento reducido y contraste alto desde Ajustes. Sonido de navegación desactivado inicialmente.

Los temas serán datos, sin código ejecutable. Companion validará dimensiones y convertirá imágenes en PC. La DS rechazará recursos fuera de presupuesto y usará Eclipse si falta un recurso esencial. Mantener geometría y controles estables entre temas. No depender de color o audio para comunicar estados.
