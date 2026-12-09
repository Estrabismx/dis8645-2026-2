# Código 9

Esta versión revisa la salida de audio porque la grabación se escuchaba con un ruido adicional en el parlante, en el archivo guardado también sonaba al reproducirlo en el computador.

Se modifican Sonidito.cpp, Sonidito.h y main.cpp para aumentar el margen de los buffers, reducir el volumen de los archivos y limitar la muestra antes de enviarla por I2S.

El ruido debe comprobarse con el montaje físico completo.
