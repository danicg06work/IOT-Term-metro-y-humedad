# Documentacion del Codigo

Archivo principal: `code.ino`

## Objetivo del firmware

- Leer temperatura desde un termistor NTC por ADC (GPIO32)
- Leer humedad desde DHT11 (GPIO4)
- Mostrar datos en LCD I2C 16x2 sin parpadeos
- Exponer diagnostico por puerto serie a 115200

## Librerias usadas

- `Wire.h`: bus I2C para LCD
- `LiquidCrystal_I2C.h`: control del display 16x2
- `DHT.h`: lectura de humedad del DHT11
- `math.h`: logaritmo para conversion del NTC

## Constantes de hardware

- `DHT_PIN`: GPIO del DHT11
- `THERMISTOR_PIN`: GPIO ADC del termistor
- `LCD_ADDR`: direccion I2C del LCD (0x27 o 0x3F)
- `THERMISTOR_ON_TOP`: orientacion del divisor resistivo

## Temporizaciones

El firmware usa tiempos desacoplados para mejorar respuesta:

- `THERM_READ_INTERVAL_MS = 250`
- `DHT_READ_INTERVAL_MS = 2000`
- `SCREEN_INTERVAL_MS = 500`

Esto evita que la lentitud del DHT11 limite la reaccion de la temperatura del NTC.

## Flujo principal

1. `setup()`:
- Inicializa serie, I2C, ADC y LCD
- Configura atenuacion del ADC para rango util con 3V3
- Inicializa DHT

2. `loop()`:
- Toma temperatura NTC por promedio de 8 lecturas ADC
- Toma humedad DHT11 a menor frecuencia
- Refresca LCD cada 500 ms sin limpiar pantalla completa
- Emite datos y alertas por puerto serie

## Conversion de ADC a temperatura

Se usa modelo Beta del NTC:

- Se calcula la resistencia equivalente del termistor desde el divisor
- Se aplica la ecuacion Beta para obtener temperatura en Kelvin
- Se convierte a grados Celsius

Ecuacion:

T(K) = 1 / (1/T0 + (1/B) * ln(R/R0))

donde:
- `T0 = 298.15 K` (25 C)
- `R0 = 10k`
- `B = 3950` (valor comun de NTC)

## Diagnostico serie

Salida tipica:

- `Temp(NTC): xx.xx C`
- `Humedad(DHT11): xx.x %`
- `ADC NTC: xxxx`

Alerta importante:
- Si ADC esta cerca de 0 o 4095 se notifica saturacion, indicando posible error de cableado.

## Personalizacion recomendada

1. Cambiar `LCD_ADDR` si la pantalla no responde.
2. Ajustar `BETA_COEFF` al valor real del termistor.
3. Ajustar `SCREEN_INTERVAL_MS` si se desea refresco mas o menos rapido.
4. Cambiar `THERMISTOR_ON_TOP` si el divisor se monto invertido.

## Buenas practicas educativas

- Verificar primero valores ADC antes de confiar en temperatura calculada.
- Calibrar con termometro de referencia para mejorar precision.
- Evitar fuentes de calor cercanas al ESP32 para no sesgar lecturas.
