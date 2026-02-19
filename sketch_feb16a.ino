#define BLYNK_TEMPLATE_ID "TMPL6JRt_lJEj"
#define BLYNK_TEMPLATE_NAME "Anti Maling"
#define BLYNK_AUTH_TOKEN "w3mcfaHg0SzYpsrpH5rQxYictPCE2gCd"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

#define SENSOR D5
#define BUZZER D6

char ssid[] = "DEVAS";
char pass[] = "skylalune271";

bool modeSiaga = false;
bool alarmSedangBunyi = false;
int kecepatanAlarm = 50; // Atur kecepatan beep di sini

BLYNK_WRITE(V0) {
  int value = param.asInt();
  if (value == 1) {
    modeSiaga = true;
    alarmSedangBunyi = false;
    Serial.println("SISTEM AKTIF: Memndeteksi Gerakan");
  } else {
    modeSiaga = false;
    alarmSedangBunyi = false;
    digitalWrite(BUZZER, LOW); 
    Serial.println("SISTEM MATI");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(SENSOR, INPUT); // IR Obstacle biasanya tidak butuh PULLUP internal
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();

  // Logika deteksi: Sensor IR Obstacle mengirim LOW saat ada benda memantul
  if (modeSiaga && !alarmSedangBunyi) {
    if (digitalRead(SENSOR) == LOW) { 
      alarmSedangBunyi = true; 
      Serial.println("KIRIM EVENT KE BLYNK");
      Blynk.logEvent("penyusup", "Ada penyusup!");
    }
  }

  // Efek Beep-Beep tanpa delay
  if (modeSiaga && alarmSedangBunyi) {
    static unsigned long lastMillis = 0;
    static bool buzzerState = false;

    if (millis() - lastMillis > kecepatanAlarm) {
      lastMillis = millis();
      buzzerState = !buzzerState;
      digitalWrite(BUZZER, buzzerState);
    }
  } else {
    digitalWrite(BUZZER, LOW);
  }
}