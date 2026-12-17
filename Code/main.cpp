
#include <Arduino.h>
#include <Wire.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// PIN
#define DHT_PIN 16
#define RELAY 25
#define LED 26
#define BUZZER 27
#define SDA_PIN 21
#define SCL_PIN 22

#define DHTTYPE DHT11
#define RELAY_ACTIVE_LOW true

#define SUHU_ON 28
#define SUHU_OFF 27
#define ALARM_ON 30
#define ALARM_OFF 28

DHT dht(DHT_PIN, DHTTYPE);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);

// DATA
enum Mode { AUTO, MANUAL_ON, MANUAL_OFF };
enum Perintah { CMD_AUTO, CMD_ON, CMD_OFF, CMD_MUTE };

struct Sensor {
  float suhu, lembap;
  bool valid;
};

struct Status {
  float suhu, lembap;
  bool valid, kipas, alarm, mute;
  Mode mode;
};

Status status = {NAN, NAN, false, false, false, false, AUTO};

QueueHandle_t qSensor, qPerintah;
SemaphoreHandle_t mutexStatus;

// RELAY
void setRelay(bool on) {
  digitalWrite(RELAY, RELAY_ACTIVE_LOW ? !on : on);
}

Status ambilStatus() {
  Status s;
  xSemaphoreTake(mutexStatus, portMAX_DELAY);
  s = status;
  xSemaphoreGive(mutexStatus);
  return s;
}

// TASK SENSOR
void TaskSensor(void *pv) {
  for (;;) {
    Sensor d;
    d.suhu = dht.readTemperature();
    d.lembap = dht.readHumidity();
    d.valid = !isnan(d.suhu) && !isnan(d.lembap);

    xQueueOverwrite(qSensor, &d);
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}

// TASK KONTROL
void TaskKontrol(void *pv) {
  Mode mode = AUTO;
  bool kipas = false, alarm = false, mute = false;
  float suhu = NAN, lembap = NAN;
  bool valid = false;
  uint32_t lastData = millis();

  for (;;) {
    Perintah cmd;
    while (xQueueReceive(qPerintah, &cmd, 0)) {
      if (cmd == CMD_AUTO) mode = AUTO;
      if (cmd == CMD_ON) mode = MANUAL_ON;
      if (cmd == CMD_OFF) mode = MANUAL_OFF;
      if (cmd == CMD_MUTE) mute = !mute;
    }

    Sensor d;
    if (xQueueReceive(qSensor, &d, pdMS_TO_TICKS(100))) {
      lastData = millis();
      valid = d.valid;
      if (valid) {
        suhu = d.suhu;
        lembap = d.lembap;
      }
    }

    if (millis() - lastData > 5000) valid = false;

    // KONTROL KIPAS
    if (mode == MANUAL_ON) kipas = true;
    else if (mode == MANUAL_OFF) kipas = false;
    else {
      if (!valid) kipas = true;
      else if (suhu >= SUHU_ON) kipas = true;
      else if (suhu <= SUHU_OFF) kipas = false;
    }

    setRelay(kipas);

    // KONTROL ALARM
    if (!valid || suhu >= ALARM_ON) alarm = true;
    else if (suhu <= ALARM_OFF) alarm = false;

    // SIMPAN STATUS
    xSemaphoreTake(mutexStatus, portMAX_DELAY);
    status = {suhu, lembap, valid, kipas, alarm, mute, mode};
    xSemaphoreGive(mutexStatus);

    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

// TASK ALARM
void TaskAlarm(void *pv) {
  bool blink = false;

  for (;;) {
    Status s = ambilStatus();

    blink = s.alarm ? !blink : false;
    digitalWrite(LED, blink);
    digitalWrite(BUZZER, blink && !s.mute);

    vTaskDelay(pdMS_TO_TICKS(250));
  }
}

// TASK OLED
void TaskDisplay(void *pv) {
  for (;;) {
    Status s = ambilStatus();

    oled.clearDisplay();
    oled.setTextColor(WHITE);
    oled.setTextSize(1);
    oled.setCursor(0, 0);

    oled.println("SMART FAN");
    oled.print("Mode: ");
    oled.println(s.mode == AUTO ? "AUTO" :
                 s.mode == MANUAL_ON ? "MANUAL ON" : "MANUAL OFF");

    if (s.valid) {
      oled.setTextSize(2);
      oled.setCursor(0, 20);
      oled.printf("T: %.1f C", s.suhu);
      oled.setCursor(0, 42);
      oled.printf("H: %.0f %%", s.lembap);
    } else {
      oled.setCursor(0, 25);
      oled.println("SENSOR ERROR!");
    }

    oled.setTextSize(1);
    oled.setCursor(0, 56);
    oled.print("Kipas: ");
    oled.print(s.kipas ? "ON" : "OFF");
    oled.print(s.alarm ? "  ALARM!" : "  NORMAL");

    oled.display();
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

// TASK SERIAL
void TaskSerial(void *pv) {
  for (;;) {
    if (Serial.available()) {
      String cmd = Serial.readStringUntil('\n');
      cmd.trim();
      cmd.toLowerCase();

      if (cmd == "auto") {
        Perintah p = CMD_AUTO;
        xQueueSend(qPerintah, &p, 0);
      }
      else if (cmd == "on") {
        Perintah p = CMD_ON;
        xQueueSend(qPerintah, &p, 0);
      }
      else if (cmd == "off") {
        Perintah p = CMD_OFF;
        xQueueSend(qPerintah, &p, 0);
      }
      else if (cmd == "mute") {
        Perintah p = CMD_MUTE;
        xQueueSend(qPerintah, &p, 0);
      }
      else if (cmd.length()) {
        Serial.println("Gunakan: auto/on/off/mute");
      }
    }

    vTaskDelay(pdMS_TO_TICKS(50));
  }
}

// SETUP
void setup() {
  Serial.begin(115200);

  pinMode(RELAY, OUTPUT);
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  setRelay(false);
  digitalWrite(LED, LOW);
  digitalWrite(BUZZER, LOW);

  Wire.begin(SDA_PIN, SCL_PIN);
  dht.begin();

  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED tidak terdeteksi!");
    while (true) vTaskDelay(pdMS_TO_TICKS(1000));
  }

  oled.clearDisplay();
  oled.setTextColor(WHITE);
  oled.setCursor(0, 0);
  oled.println("SMART FAN");
  oled.println("Memulai sistem...");
  oled.display();

  qSensor = xQueueCreate(1, sizeof(Sensor));
  qPerintah = xQueueCreate(8, sizeof(Perintah));
  mutexStatus = xSemaphoreCreateMutex();

  if (!qSensor || !qPerintah || !mutexStatus) {
    Serial.println("Gagal membuat Queue/Mutex!");
    while (true) vTaskDelay(pdMS_TO_TICKS(1000));
  }

  xTaskCreatePinnedToCore(TaskKontrol, "Kontrol", 4096, NULL, 3, NULL, 1);
  xTaskCreatePinnedToCore(TaskSensor, "Sensor", 3072, NULL, 2, NULL, 1);
  xTaskCreatePinnedToCore(TaskAlarm, "Alarm", 2048, NULL, 2, NULL, 1);
  xTaskCreatePinnedToCore(TaskDisplay, "Display", 4096, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(TaskSerial, "Serial", 4096, NULL, 1, NULL, 1);

  Serial.println("SMART FAN FREERTOS AKTIF");
  Serial.println("Perintah: auto | on | off | mute");
}

void loop() {
  vTaskDelay(portMAX_DELAY);
}
