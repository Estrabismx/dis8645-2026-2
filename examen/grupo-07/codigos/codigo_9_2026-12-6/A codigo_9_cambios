codigo 9 (cambios desde el codigo 8)

Esta versión revisa la salida de audio porque la grabación se escuchaba con un ruido adicional en el parlante, aunque el archivo guardado sonaba bien al reproducirlo en el computador.

Se modifican Sonidito.cpp, Sonidito.h y main.cpp para aumentar el margen de los buffers, reducir el volumen de los archivos y limitar la muestra antes de enviarla por I2S. La salida se configura considerando el amplificador MAX98357A.

El ruido todavía debe comprobarse con el amplificador correcto y con el montaje físico completo. También hay que confirmar que el BOM y la configuración del código coincidan, porque anteriormente aparecía el PAM8403, que no recibe audio I2S directamente.
