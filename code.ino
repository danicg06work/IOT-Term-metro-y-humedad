#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <math.h>

// Proyecto educativo ESP32:
// - Temperatura: termistor NTC en divisor de tension
// - Humedad: sensor DHT11
// - Visualizacion: LCD 16x2 por I2C

// ----------------------
// Configuracion hardware
// ----------------------
#define SDA_PIN 21
#define SCL_PIN 22

#define DHT_PIN 4
#define DHT_TYPE DHT11

// Termistor NTC en divisor de tension
#define THERMISTOR_PIN 32
#define ADC_MAX 4095.0f
#define R_FIXED_OHMS 10000.0f
#define R0_OHMS 10000.0f
#define T0_KELVIN 298.15f   // 25 C
#define BETA_COEFF 3950.0f  // Ajusta si tu NTC tiene otro valor
#define THERMISTOR_ON_TOP 1 // 1: 3V3->NTC->ADC->R->GND, 0: 3V3->R->ADC->NTC->GND

// Direccion I2C tipica del LCD: 0x27 o 0x3F
#define LCD_ADDR 0x27
#define LCD_COLS 16
#define LCD_ROWS 2

// Tiempos de muestreo (ms)
const unsigned long THERM_READ_INTERVAL_MS = 250;
const unsigned long DHT_READ_INTERVAL_MS = 2000;
const unsigned long SCREEN_INTERVAL_MS = 500;

DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(LCD_ADDR, LCD_COLS, LCD_ROWS);

unsigned long lastThermRead = 0;
unsigned long lastDhtRead = 0;
unsigned long lastScreenUpdate = 0;

float lastTempC = NAN;
float lastHumidity = NAN;
int lastAdcRaw = 0;

void setup() {
	Serial.begin(115200);
	delay(200);

	Wire.begin(SDA_PIN, SCL_PIN);
	analogReadResolution(12);
	analogSetPinAttenuation(THERMISTOR_PIN, ADC_11db);

	lcd.init();
	lcd.backlight();
	lcd.clear();
	lcd.setCursor(0, 0);
	lcd.print("Iniciando...");

	dht.begin();

	Serial.println("Sistema iniciado");
	Serial.println("Si el LCD no muestra texto, prueba LCD_ADDR 0x3F");
	Serial.println("NTC en GPIO32 con atenuacion ADC_11db");
}

float readThermistorC(int* adcOut) {
	long adcSum = 0;
	for (int i = 0; i < 8; i++) {
		adcSum += analogRead(THERMISTOR_PIN);
	}
	int adc = (int)(adcSum / 8);
	if (adcOut != NULL) {
		*adcOut = adc;
	}

	if (adc <= 0 || adc >= 4095) {
		return NAN;
	}

	float rThermistor = 0.0f;
	if (THERMISTOR_ON_TOP) {
		// Montaje: 3V3 -> NTC -> ADC -> R fija -> GND
		rThermistor = R_FIXED_OHMS * ((ADC_MAX / (float)adc) - 1.0f);
	} else {
		// Montaje: 3V3 -> R fija -> ADC -> NTC -> GND
		rThermistor = R_FIXED_OHMS / ((ADC_MAX / (float)adc) - 1.0f);
	}

	if (rThermistor <= 0.0f) {
		return NAN;
	}

	float invT = (1.0f / T0_KELVIN) + (1.0f / BETA_COEFF) * log(rThermistor / R0_OHMS);
	float tempK = 1.0f / invT;
	return tempK - 273.15f;
}

void loop() {
	unsigned long now = millis();

	if (now - lastThermRead >= THERM_READ_INTERVAL_MS) {
		lastThermRead = now;
		lastTempC = readThermistorC(&lastAdcRaw);
	}

	if (now - lastDhtRead >= DHT_READ_INTERVAL_MS) {
		lastDhtRead = now;
		float h = dht.readHumidity();
		if (!isnan(h)) {
			lastHumidity = h;
		} else {
			Serial.println("Error: no se pudo leer humedad del DHT11");
		}
	}

	if (now - lastScreenUpdate < SCREEN_INTERVAL_MS) {
		return;
	}
	lastScreenUpdate = now;

	if (isnan(lastHumidity) || isnan(lastTempC)) {
		lcd.setCursor(0, 0);
		lcd.print("Error lectura   ");
		lcd.setCursor(0, 1);
		lcd.print("Revisa sensores ");

		if (isnan(lastTempC)) {
			Serial.println("Error: no se pudo leer temperatura del termistor");
		}
		return;
	}

	char line1[17];
	char line2[17];
	snprintf(line1, sizeof(line1), "Temp:%5.1f C   ", lastTempC);
	snprintf(line2, sizeof(line2), "Hum:%5.1f%% %4d", lastHumidity, lastAdcRaw);

	lcd.setCursor(0, 0);
	lcd.print(line1);
	lcd.setCursor(0, 1);
	lcd.print(line2);

	Serial.print("Temp(NTC): ");
	Serial.print(lastTempC, 2);
	Serial.print(" C | Humedad(DHT11): ");
	Serial.print(lastHumidity, 1);
	Serial.print(" % | ADC NTC: ");
	Serial.println(lastAdcRaw);

	if (lastAdcRaw < 20 || lastAdcRaw > 4075) {
		Serial.println("Aviso: ADC casi saturado. Revisa divisor del termistor a 3V3 y GND.");
	}
}
