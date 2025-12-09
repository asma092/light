#define BLYNK_TEMPLATE_ID "TMPL5IerKiwbK"
#define BLYNK_TEMPLATE_NAME "light"
#define BLYNK_AUTH_TOKEN "-mE5CiJcBm0XFD7DeeJeizqp3xSlfC9h"
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "Your_SSID";
char pass[] = "Your_PASSWORD";
#define BLYNK_AUTH_TOKEN "Your_Blynk_Token"

#define LDR_PIN 34
#define LED_PIN 2

int LIGHT_THRESHOLD = 720;

BlynkTimer timer;

void checkLight() {
  int lightValue = analogRead(LDR_PIN);
  if(lightValue > LIGHT_THRESHOLD) {
    digitalWrite(LED_PIN, LOW);
    Blynk.virtualWrite(V1, 0);
  } else {
    digitalWrite(LED_PIN, HIGH);
    Blynk.virtualWrite(V1, 1);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LDR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(1000L, checkLight);
}

void loop() {
  Blynk.run();
  timer.run();
}