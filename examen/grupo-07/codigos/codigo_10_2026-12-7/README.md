# código 10 - ilustraciones v2

Esta versión mantiene el funcionamiento del código 9. El cambio corresponde a las ilustraciones que se muestran en la pantalla.

## Cambios

- `Ilustraciones.h`: reemplazar las imágenes anteriores por los datos rasterizados de los cinco SVG nuevos. La conversión es necesaria porque la Pico 2 W no interpreta SVG directamente.
- `Pantallita.cpp`: mantener las mismas funciones y cambiar solamente la ilustración asociada a cada estado.

## Estados de pantalla

- Inicio y regreso desde reposo: `personajes_amiguitos_v2.svg`, con Leo, Pio y Mensaje juntos.
- Categoría cuentos: `personajes_leo_v2.svg`.
- Categoría música: `personajes_pio_v2.svg`.
- Mensaje guardado: `personajes_mensaje_v2.svg`.
- Botón de mensaje sin grabación disponible: `personajes_nomensaje_v1.svg`.

No se modifican `main.cpp`, `Sonidito.cpp`, `Grabadora.cpp`, los pines ni la lógica de botones. La reproducción, grabación, reemplazo del mensaje y los tiempos quedan igual que en el código 9.
