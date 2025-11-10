#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

#define WIFI_NAME "CLARO1_B595CF"
#define PASSWORD  "48692wxyGy"
#define SERVER_URL "http://192.168.1.13:4000/api/sensores"  // IP de tu PC o servidor Node
//#define SENSOR_POWER 13
#define SOIL_PIN A0
void conectarWiFi();
WiFiClient client;
HTTPClient http;

void setup() {
  Serial.begin(115200);
  conectarWiFi();
//  pinMode(SENSOR_POWER, OUTPUT);
}

void loop() {
  int humedad = leerHumedad();
  Serial.printf("Humedad: %d %%\n", humedad);

  if (WiFi.status() == WL_CONNECTED) {
    http.begin(client, SERVER_URL);
    http.addHeader("Content-Type", "application/json");

    String body = "{\"humedad\":" + String(humedad) + "}";
    int code = http.POST(body);

    Serial.printf("POST code: %d\n", code);
    if (code > 0) {
      Serial.println(http.getString());
    }

    http.end();
  }

  delay(5000); // cada 5 s para pruebas
}

int leerHumedad() {
  //digitalWrite(SENSOR_POWER, HIGH);
  delay(10);
  int valor = analogRead(SOIL_PIN);
  //digitalWrite(SENSOR_POWER, LOW);
  return map(valor, 0, 1023, 100, 0); // de valor ADC a porcentaje aprox
}

void conectarWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, PASSWORD);
  
  Serial.println("Conectando a Wi-Fi...");
  
  unsigned long startAttemptTime = millis();
  const unsigned long tiempoMaximo = 15000; // 15 segundos
  
  while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < tiempoMaximo) {
    Serial.print(".");
    delay(500); // muy importante: evita el WDT reset
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ Conectado a Wi-Fi!");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\n⚠️ No se pudo conectar. Continuando sin Wi-Fi...");
  }
}