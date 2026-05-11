#include <Stepper.h>
#include <SoftwareSerial.h>

// Configura o Bluetooth nos pinos 10 (RX) e 11 (TX)
SoftwareSerial Bluetooth(10, 11); 

// Configuração dos Motores
const int PASSOS_POR_VOLTA = 2048;
Stepper motorGuincho(PASSOS_POR_VOLTA, 2, 4, 3, 5); // Pinos 2,3,4,5
Stepper motorGatilho(PASSOS_POR_VOLTA, 6, 8, 7, 9); // Pinos 6,7,8,9

void desligarMotores() {
  for(int i=2; i<=9; i++) digitalWrite(i, LOW);
}

void setup() {
  Serial.begin(9600);
  Bluetooth.begin(9600); // Velocidade padrão do HC-05/06
  
  motorGuincho.setSpeed(12);
  motorGatilho.setSpeed(15);
  desligarMotores();

  Serial.println("Catapulta Arduino Pronta!");
}

void loop() {
  if (Bluetooth.available()) {
    char comando = Bluetooth.read();
    Serial.print("Comando: ");
    Serial.println(comando);

    if (comando == 'A' || comando == 'a') {
      motorGuincho.step(PASSOS_POR_VOLTA * 5);
      desligarMotores();
    } 
    else if (comando == 'D' || comando == 'd') {
      motorGatilho.step(PASSOS_POR_VOLTA / 4);
      delay(500);
      motorGatilho.step(-PASSOS_POR_VOLTA / 4);
      desligarMotores();
    }
  }
}