# Diagrama de Distribucion Fisica

Este documento describe una distribucion fisica clara sobre protoboard para:
- DHT11 (humedad)
- Termistor NTC (temperatura)
- LCD 16x2 I2C (visualizacion)

## 1) Vista de bloques (esquema funcional)

Foto real de referencia del montaje:

![Montaje real del proyecto](../termometro.jpg)

```mermaid
flowchart LR
    ESP32[ESP32-WROVER]
    DHT[DHT11]
    NTC[Termistor NTC]
    R10K[Resistencia 10k]
    LCD[LCD 16x2 I2C]

    ESP32 -- GPIO4 --> DHT
    DHT -- Humedad --> ESP32

    ESP32 -- GPIO32 ADC --> Nodo((Nodo ADC))
    NTC -- desde 3V3 --> Nodo
    Nodo --> R10K
    R10K --> GND[(GND)]

    ESP32 -- SDA GPIO21 --> LCD
    ESP32 -- SCL GPIO22 --> LCD
```

## 2) Conexion electrica exacta

### ESP32 y rails de protoboard

- 3V3 del ESP32 al rail positivo de protoboard
- GND del ESP32 al rail negativo de protoboard

### DHT11 (humedad)

- VCC -> 3V3
- GND -> GND
- DATA -> GPIO4
- Resistencia 10k entre DATA y 3V3 (si tu DHT11 no trae pull-up integrado)

### Termistor NTC (temperatura)

Montaje por defecto del firmware:

- 3V3 -> pata 1 del termistor
- Pata 2 del termistor -> nodo de medida
- Nodo de medida -> GPIO32
- Nodo de medida -> resistencia 10k -> GND

Notas:
- El termistor no tiene polaridad
- El valor de 10k debe ser 10,000 ohm, no 10 ohm

### LCD 16x2 con I2C

- VCC -> 5V (o 3V3 si tu modulo lo permite)
- GND -> GND
- SDA -> GPIO21
- SCL -> GPIO22

## 3) Distribucion fisica recomendada en la protoboard

1. Reserva una mitad para alimentacion y sensores.
2. Coloca el DHT11 en la zona izquierda para cable corto a GPIO4.
3. Coloca el termistor y la resistencia 10k juntos en la zona central para formar el divisor.
4. Lleva el nodo intermedio del divisor con cable corto a GPIO32.
5. Coloca el LCD I2C arriba o lateral para minimizar cruce de cables SDA/SCL.

## 4) Checklist de validacion antes de encender

- Todos los GND estan en comun.
- El nodo ADC del NTC es el punto medio del divisor.
- El divisor del termistor usa 3V3 y no 5V.
- GPIO32 no esta compartido con otro sensor.
- El DHT11 tiene DATA a GPIO4 y pull-up correcto.

## 5) Sintomas de cableado incorrecto

- ADC NTC cerca de 0 o 4095 fijo: divisor mal conectado o sin nodo intermedio al GPIO32.
- Temperatura no cambia al tocar NTC: cable suelto, valor de resistencia incorrecto o pin equivocado.
- LCD sin texto: direccion I2C incorrecta (probar 0x27/0x3F).
