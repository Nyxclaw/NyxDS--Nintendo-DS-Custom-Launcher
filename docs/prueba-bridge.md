# Bridge 0.6 en DSi XL con R4

Haz una copia de la microSD en el PC con la consola apagada. Si existe `NyxDS`, respalda también su contenido. No desconectes la tarjeta ni apagues mientras esté guardando. Las pruebas de interrupción se hacen con datos sintéticos en PC.

1. Extrae el ZIP. Copia solo `NyxDS-Bridge.nds` a la raíz de la R4, junto a `Juegos`. Conserva Wood, las partidas y Archive 0.5.
2. Abre `Companion.html` en Edge o Chrome desde el PC. Elige **Abrir Juegos** y selecciona directamente la carpeta de la R4. Si ya existe `NyxDS/catalog.tsv`, impórtalo. Para ver excepciones previas usa **Ver favoritos DS** con `NyxDS/user/overrides.tsv` si existe.
3. Marca un título A como favorito. Deja otro B visible y sin estrella. Exporta y copia el archivo como `/NyxDS/catalog.tsv`. Crea la carpeta si falta. Evita nombres como `catalog (1).tsv`. Nunca reemplaces la carpeta `user`.
4. Expulsa la tarjeta, abre Bridge desde Wood y comprueba la estrella de A. Pulsa **X** sobre A. Espera **GUARDADO EN DS**. Apaga, vuelve a encender y comprueba que A sigue sin estrella con la indicación DS.
5. Apaga y vuelve al PC. Importa el catálogo y consulta las excepciones como en el paso 2. A debe figurar marcado en PC y sin marcar en DS. Marca B, exporta y sustituye únicamente `catalog.tsv`. Al volver a abrir Bridge, A debe seguir sin estrella y B debe tenerla.
6. Abre la ficha de A con **A**. Pulsa **Y** o toca **Usar valor de PC**. La estrella de A debe volver y mantenerse tras reiniciar. **Y** en la lista sigue abriendo Buscar.

**Avisos.** Si ves «Cambio sin guardar», conserva la tarjeta y toma nota del mensaje. Los cambios de esa sesión pueden perderse. Si se recuperó una copia, respalda los archivos antes de seguir. Si el catálogo se rechaza revisa la línea indicada. Bridge no ejecuta juegos.

**Volver atrás.** Con la consola apagada, retira solo el ejecutable de Bridge y usa Archive. Guarda una copia de los nuevos datos antes de restaurar, si lo necesitas, los archivos previos de NyxDS. No borres partidas ni archivos de Wood.
