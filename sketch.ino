#include <WiFi.h>
#include <HTTPClient.h>
#include "DHT.h"

// Configuración de pines
#define DHTPIN 15
#define DHTTYPE DHT22
#define LED_ENVIO 2

// Credenciales de red virtual de Wokwi (conectividad IP real a Internet)
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// Endpoint destino para prueba de envío por IP (devuelve eco de los datos recibidos)
const char* serverUrl = "http://httpbin.org/post";

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  pinMode(LED_ENVIO, OUTPUT);
  dht.begin();

  Serial.println("\n--- INICIANDO CONEXION WI-FI ---");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n[OK] Conectado a la red Wi-Fi!");
  Serial.print("Direccion IP asignada: ");
  Serial.println(WiFi.localIP());
  Serial.print("Mascara de subred:     ");
  Serial.println(WiFi.subnetMask());
  Serial.print("Puerta de enlace (GW): ");
  Serial.println(WiFi.gatewayIP());
  Serial.print("Direccion MAC:         ");
  Serial.println(WiFi.macAddress());
  Serial.println("---------------------------------\n");
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    float temperatura = dht.readTemperature();
    float humedad = dht.readHumidity();

    if (isnan(temperatura) || isnan(humedad)) {
      Serial.println("Error leyendo el sensor DHT22");
      delay(2000);
      return;
    }

    HTTPClient http;
    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");

    // Construir payload JSON con la IP de origen y lecturas del sensor
    String payload = "{";
    payload += "\"dispositivo\":\"ESP32-IoT-Poli\",";
    payload += "\"ip_origen\":\"" + WiFi.localIP().toString() + "\",";
    payload += "\"temperatura\":" + String(temperatura, 2) + ",";
    payload += "\"humedad\":" + String(humedad, 2);
    payload += "}";

    Serial.println("Enviando paquete via IP a: " + String(serverUrl));
    Serial.println("Payload: " + payload);

    digitalWrite(LED_ENVIO, HIGH);
    int httpResponseCode = http.POST(payload);
    digitalWrite(LED_ENVIO, LOW);

    if (httpResponseCode > 0) {
      Serial.print("Codigo respuesta HTTP: ");
      Serial.println(httpResponseCode);
      String respuesta = http.getString();
      Serial.println("Respuesta del servidor remoto:");
      Serial.println(respuesta);
    } else {
      Serial.print("Error en envio HTTP: ");
      Serial.println(httpResponseCode);
    }

    http.end();
  } else {
    Serial.println("Wi-Fi desconectado. Reintentando...");
  }

  Serial.println("\nEsperando 10 segundos para la siguiente transmision...\n");
  delay(10000);
}