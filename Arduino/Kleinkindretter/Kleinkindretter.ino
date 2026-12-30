#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

const int SENSOR_LINKS = 16;
const int SENSOR_RECHTS = 17;
const int LED_PIN = 2;

enum Zustand {
  AUS,
  WARNUNG,
  ALARM
};

Zustand aktuellerZustand = AUS;

unsigned long letzteSendung = 0;
unsigned long letzteBlinkZeit = 0;

bool ledStatus = false;


void setup() {

  pinMode(SENSOR_LINKS, INPUT_PULLUP);
  pinMode(SENSOR_RECHTS, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);

  Serial.begin(115200);

  SerialBT.begin("JuFoAlarm");

  Serial.println("Bluetooth gestartet");
}



void loop() {

  // Bluetooth Befehle vom Handy empfangen
  if (SerialBT.available()) {

    String nachricht = SerialBT.readStringUntil('\n');
    nachricht.trim();

    Serial.print("Empfangen: ");
    Serial.println(nachricht);

    if (nachricht == "ALARM_STOPP") {

      aktuellerZustand = AUS;
      digitalWrite(LED_PIN, LOW);

      Serial.println("Alarm zurückgesetzt");
    }
  }


  // Sensoren auslesen
  bool linksAktiv = digitalRead(SENSOR_LINKS) == LOW;
  bool rechtsAktiv = digitalRead(SENSOR_RECHTS) == LOW;






  // Alarm kann Warnung erhöhen
  if (linksAktiv && rechtsAktiv) {

    if (aktuellerZustand != ALARM) {
      Serial.println("ALARM ausgelöst");
    }

    aktuellerZustand = ALARM;

  } 
  
  else if ((linksAktiv || rechtsAktiv) && aktuellerZustand == AUS) {

    aktuellerZustand = WARNUNG;
    Serial.println("WARNUNG ausgelöst");

  }



  // Jede Sekunde senden
  if (aktuellerZustand != AUS &&
      millis() - letzteSendung >= 1000) {


    if (aktuellerZustand == WARNUNG) {

      SerialBT.println("WARNUNG");
      Serial.println("WARNUNG gesendet");

    }


    if (aktuellerZustand == ALARM) {

      SerialBT.println("ALARM");
      Serial.println("ALARM gesendet");

    }


    letzteSendung = millis();
  }



  // LED Verhalten

  if (aktuellerZustand == WARNUNG) {

    digitalWrite(LED_PIN, HIGH);

  }



  if (aktuellerZustand == ALARM) {

    if (millis() - letzteBlinkZeit >= 500) {

      ledStatus = !ledStatus;

      digitalWrite(LED_PIN, ledStatus);

      letzteBlinkZeit = millis();
    }

  }



  if (aktuellerZustand == AUS) {

    digitalWrite(LED_PIN, LOW);

  }
 
}