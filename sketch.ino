const int ledVerde = 4;
const int ledRojo = 5;
char comando;

void setup() {
  // Comunicación UART a 9600 baudios (estándar módulo Bluetooth HC-05/HC-06)
  Serial.begin(9600);
  
  pinMode(ledVerde, OUTPUT);
  pinMode(ledRojo, OUTPUT);
  
  Serial.println("=== INTERFAZ SERIAL BLUETOOTH (9600 bps) ===");
  Serial.println("Envie '1' (Encender Verde), '2' (Apagar Verde), '3' (Encender Rojo), '4' (Apagar Rojo):");
}

void loop() {
  if (Serial.available() > 0) {
    comando = Serial.read();
    
    if (comando == '\n' || comando == '\r') return;

    Serial.print("Trama recibida: ");
    Serial.println(comando);

    switch (comando) {
      case '1':
        digitalWrite(ledVerde, HIGH);
        Serial.println("-> Estado: LED Verde ENCENDIDO");
        break;
      case '2':
        digitalWrite(ledVerde, LOW);
        Serial.println("-> Estado: LED Verde APAGADO");
        break;
      case '3':
        digitalWrite(ledRojo, HIGH);
        Serial.println("-> Estado: LED Rojo ENCENDIDO");
        break;
      case '4':
        digitalWrite(ledRojo, LOW);
        Serial.println("-> Estado: LED Rojo APAGADO");
        break;
      default:
        Serial.println("-> Error: Comando no reconocido (Use 1, 2, 3 o 4)");
        break;
    }
  }
}