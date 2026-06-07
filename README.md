# Estacion Basica de Temperatura y Humedad con ESP32

Proyecto educativo con ESP32-WROVER para medir:
- Temperatura usando un termistor NTC (mas estable y sensible para este caso)
- Humedad relativa usando DHT11
- Visualizacion en LCD 16x2 por I2C

El objetivo es que cualquier persona pueda montarlo, entender el codigo y reutilizarlo en clase o autoaprendizaje.

## Foto del montaje

![Montaje del proyecto](termometro.jpg)

## Caracteristicas

- Temperatura por NTC con lectura ADC y conversion por ecuacion Beta
- Humedad por DHT11 con muestreo desacoplado del NTC
- Pantalla LCD sin parpadeos (no se limpia en cada ciclo)
- Diagnostico por monitor serie (incluye valor ADC del termistor)
- Estructura pensada para ampliar (alarmas, registro en SD, IoT)

## Hardware usado

- ESP32-WROVER
- DHT11
- Termistor NTC (tipo "lenteja" de 2 patas)
- LCD 16x2 con backpack I2C
- 2 resistencias de 10k ohm
- Protoboard y cables

## Librerias necesarias (Arduino IDE)

Instala estas librerias desde el Gestor de Librerias:

1. DHT sensor library by Adafruit
2. Adafruit Unified Sensor
3. LiquidCrystal I2C (recomendada: Frank de Brabander)

## Mapa de pines

- DHT11 DATA -> GPIO4
- Termistor (nodo ADC) -> GPIO32
- LCD SDA -> GPIO21
- LCD SCL -> GPIO22

Alimentacion:
- Sensores a 3V3 y GND
- LCD I2C normalmente a 5V y GND (segun modulo)

## Conexion del termistor (divisor de tension)

Montaje usado por defecto en el codigo:

3V3 -> Termistor NTC -> Nodo ADC -> Resistencia 10k -> GND

- El nodo ADC es el punto entre el NTC y la resistencia de 10k
- Ese nodo va a GPIO32
- El termistor no tiene polaridad

Si montas el divisor al reves, cambia la constante:

- `THERMISTOR_ON_TOP 1` para 3V3->NTC->ADC->R->GND
- `THERMISTOR_ON_TOP 0` para 3V3->R->ADC->NTC->GND

## Estructura del proyecto

- code.ino: sketch principal
- docs/DIAGRAMA_FISICO.md: distribucion fisica recomendada
- docs/DOCUMENTACION_CODIGO.md: explicacion tecnica detallada del firmware

## Carga y prueba

1. Selecciona placa ESP32-WROVER en Arduino IDE
2. Selecciona el puerto COM correcto
3. Compila y sube `code.ino`
4. Abre monitor serie a 115200 baudios
5. Verifica que cambia `ADC NTC` al tocar el termistor con los dedos

## Troubleshooting rapido

- LCD en blanco: prueba direccion I2C 0x3F en lugar de 0x27
- ADC fijo en 0 o 4095: divisor del termistor mal cableado
- Humedad no actualiza rapido: normal en DHT11 (sensor lento)
- Temperatura sin cambios: revisar que el nodo ADC sea el punto medio del divisor

## Ideas para ampliar (educativo)

- Guardado de datos en SD (CSV)
- Alertas de humedad/temperatura con buzzer
- Dashboard web local con WiFi del ESP32
- Calibracion de termistor por tabla o Steinhart-Hart

## Licencia sugerida

Puedes publicar este proyecto como MIT para facilitar uso educativo y reutilizacion.
