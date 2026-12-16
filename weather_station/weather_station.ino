#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <Adafruit_BMP280.h>

// --- Pair A: DHT22 (GPIO 4) ---
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// --- Pair B: BMP280 (I2C SDA=21, SCL=22) ---
Adafruit_BMP280 bmp;

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    delay(10);
  }

  Serial.println("Initializing Weather Station...");

  // TODO (Pair A): Initialize DHT22 here
  dht.begin();
  // TODO (Pair B): Initialize BMP280 here
  if (!bmp.begin(0x76)) {
    if (!bmp.begin(0x77)) {
      Serial.println("Error: Could not find BMP280 sensor!");
      while (1) delay(10);
    }
  }

  bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,
                  Adafruit_BMP280::SAMPLING_X2,
                  Adafruit_BMP280::SAMPLING_X16,
                  Adafruit_BMP280::FILTER_X16,
                  Adafruit_BMP280::STANDBY_MS_500);
}

void loop() {
  float temperature = 0.0;
  float humidity = 0.0;
  float pressure = 0.0;

  // TODO (Pair A): Read temperature & humidity from DHT22
  humidity = dht.readHumidity();
  temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("sensor error");
    delay(2000);
    return;
  }
  // TODO (Pair B): Read pressure (and temp) from BMP280
  float tempBMP = bmp.readTemperature();
  pressure = bmp.readPressure() / 100.0F;

  // Standardized Serial output format
  Serial.print("Temp: ");
  Serial.print(temperature, 1);
  Serial.print(" °C | Humidity: ");
  Serial.print(humidity, 0);
  Serial.print("% | Pressure: ");
  Serial.print(pressure, 0);
  Serial.println(" hPa");

  delay(2000);
}