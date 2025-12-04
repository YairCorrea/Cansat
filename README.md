# Cansat
Repositorio para el código del cansat.

Convocatoria 2026. 
## Electronica

Necesita una estacion terrea e componentes para realizar la mision en el satelite.

### Satelite
El satelite **actualmente** utiliza los componentes:

    - Microcontrolador: RP2040 zero
    - Alimentacion: Pila 9v
    - Conversor voltaje: Conversor DC-DC 9v ajustable.
    - Sensores: Sensor combo GY-91 (MPU9250+BMP280)
    - Comunicacion: Lora via RA-02 SX1278.

Todos los componentes son su version through hole actualmente. Es posible ahorrar espacio saltando a la version smd de microcontrolador, conversor y lora. Investigacion requerida sobre probabilidades del sensor combo.

#### Conexiones MCU (satelite)

| Numero de pin | Conexion | Dispositivo |
|---------------|----------|-------------|
|0|Master In Slave Out|Lora|
|1|Slave Select |Lora|
|2|Reloj|Lora|
|3|Master Out Slave In|Lora|
|4|Reset|Lora|
|5|DIO0|Lora|
|8|Linea de datos|Sensor combo|
|9|Reloj|Sensor combo|
|3.3|Corriente| Conversor DC-DC|
|gnd|Tierra|Conversor DC-DC|

### Estacion terrea

La estacion terrea consiste de un receptor lora sobre una protoboard. Usa una computadora o celular para funcionar como su interfaz serial, por lo que se compone unicamente de:

    - Microcontrolador: RP2040 zero
    - Comunicacion: Lora (RA-02 SX1278)

#### Conexiones MCU (Estacion)


| Numero de pin | Conexion | Dispositivo |
|---------------|----------|-------------|
|0|Master In Slave Out|Lora|
|1|Slave Select |Lora|
|2|Reloj|Lora|
|3|Master Out Slave In|Lora|
|4|Reset|Lora|
|5|DIO0|Lora|
|3.3|Corriente| Conversor DC-DC|
|gnd|Tierra|Conversor DC-DC|

### Faltante

Necesitamos agregar dos camaras, para ello la propuesta dominante es usar dos esp32s3 con camaras. Otra cosa mucho mas compleja que se podria hacer es usar un fpga y un esp32s3 para ello. El principal problema de la esp32 con la toma de fotos es la falta de memoria y la falta de gpio para tal cosa. Se puede agregar memoria al fpga, y soldar una interfaz para alguna camara comercial con el, de forma que todo el procesamiento de las imagenes quede a cargo de la estacion terrea.

## Software

Meh, la verdad no hay nada que contar en este frente.

Para la estacion terrea casi seguro se hara en python, django o flask pues son frameworks sencillos que usan el modelo mvc para que de esta forma se procese y se pueda ver en diferentes dispositivos, incluso se puede hacer applets (apps moviles ios/android) que funcionen con una webview para la visualizacion de los datos.