/*************************************************
   SISTEM PENYIRAMAN OTOMATIS BERBASIS IoT
   ESP32 + MQTT + Telegram + Kodular

   FITUR:
   ✅ Monitoring Kelembaban Tanah
   ✅ Monitoring Level Air
   ✅ Kontrol Pump Manual/Otomatis
   ✅ MQTT Kodular
   ✅ Telegram Notification
   ✅ Hak Akses Telegram

   TANDON = 6 CM
   PUMP = ACTIVE LOW
*************************************************/

#include <WiFi.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>

//////////////////////////////////////////////////
// WIFI
//////////////////////////////////////////////////

const char* ssid = "ASRAMA PASER II";
const char* password = "peapaser";

//////////////////////////////////////////////////
// MQTT
//////////////////////////////////////////////////

const char* mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;

const char* clientID = "kelompok2_HPNdy";

WiFiClient espClient;
PubSubClient client(espClient);

//////////////////////////////////////////////////
// TELEGRAM
//////////////////////////////////////////////////

#define BOT_TOKEN "8656778886:AAF1V08vhmfQVv6rF_Hayn0ffApJYCNyBdY"
#define CHAT_ID "1339788081"

//////////////////////////////////////////////////
// HAK AKSES
//////////////////////////////////////////////////

#define ADMIN_ID "1339788081"
#define MEMBER2_ID "5669539638"

WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);

//////////////////////////////////////////////////
// PIN
//////////////////////////////////////////////////

#define TRIG 19
#define ECHO 18

#define SOIL_DIGITAL 35
#define SOIL_ANALOG 34

#define LED_MERAH 21
#define LED_KUNING 22
#define LED_HIJAU 23

#define PUMP 5

//////////////////////////////////////////////////
// VARIABEL
//////////////////////////////////////////////////

long durasi;
float jarak;

float waterPercent;
float soilPercent;

String statusTanah;
String statusAir;

String statusPump = "OFF";

bool manualMode = false;

unsigned long lastMsg = 0;
unsigned long bot_lasttime = 0;
unsigned long lastTelegram = 0;

//////////////////////////////////////////////////
// WIFI CONNECT
//////////////////////////////////////////////////

void setup_wifi() {

  Serial.println();
  Serial.print("Connecting WiFi");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected");
  Serial.println(WiFi.localIP());
}

//////////////////////////////////////////////////
// TELEGRAM HANDLER
//////////////////////////////////////////////////

void handleNewMessages(int numNewMessages) {

  for (int i = 0; i < numNewMessages; i++) {

    String text = bot.messages[i].text;
    String chat_id = bot.messages[i].chat_id;
    String from_name = bot.messages[i].from_name;
    String from_id = bot.messages[i].from_id;

    //////////////////////////////////////////////////
    // CEK AKSES
    //////////////////////////////////////////////////

    bool isAdmin =
      (from_id == ADMIN_ID);

    bool isMember2 =
      (from_id == MEMBER2_ID);

    //////////////////////////////////////////////////
    // USER TIDAK TERDAFTAR
    //////////////////////////////////////////////////

    if (!isAdmin && !isMember2) {

      bot.sendMessage(
        chat_id,
        "❌ Anda tidak memiliki akses sistem",
        ""
      );

      continue;
    }

    //////////////////////////////////////////////////
    // START
    //////////////////////////////////////////////////

    if (text == "/start") {

      String welcome = "🌱 SISTEM PENYIRAMAN IoT 🌱\n\n";

      welcome += "Halo " + from_name + "\n\n";

      //////////////////////////////////////////////////
      // ADMIN
      //////////////////////////////////////////////////

      if (isAdmin) {

        welcome += "👑 AKSES ADMIN\n\n";

        welcome += "📋 COMMAND\n";
        welcome += "/status\n";
        welcome += "/manual\n";
        welcome += "/otomatis\n";
        welcome += "/pump_on\n";
        welcome += "/pump_off\n";
      }

      //////////////////////////////////////////////////
      // MEMBER
      //////////////////////////////////////////////////

      else if (isMember2) {

        welcome += "👤 AKSES MEMBER\n\n";

        welcome += "📋 COMMAND\n";
        welcome += "/status\n";
      }

      bot.sendMessage(chat_id, welcome, "");
    }

    //////////////////////////////////////////////////
    // STATUS
    //////////////////////////////////////////////////

    if (text == "/status") {

      String msg = "📊 STATUS SISTEM\n\n";

      msg += "💧 Tanah : ";
      msg += statusTanah;
      msg += " (" + String(soilPercent) + "%)\n";

      msg += "🚰 Air : ";
      msg += statusAir;
      msg += " (" + String(waterPercent) + "%)\n";

      msg += "⚙️ Pump : ";
      msg += statusPump + "\n";

      msg += "🧠 Mode : ";

      if (manualMode)
        msg += "MANUAL";
      else
        msg += "OTOMATIS";

      bot.sendMessage(chat_id, msg, "");
    }

    //////////////////////////////////////////////////
    // KHUSUS ADMIN
    //////////////////////////////////////////////////

    if (isAdmin) {

      ////////////////////////////////////////////////
      // MODE MANUAL
      ////////////////////////////////////////////////

      if (text == "/manual") {

        manualMode = true;

        digitalWrite(PUMP, HIGH);

        statusPump = "OFF";

        bot.sendMessage(
          chat_id,
          "🎮 MODE MANUAL AKTIF",
          ""
        );
      }

      ////////////////////////////////////////////////
      // MODE OTOMATIS
      ////////////////////////////////////////////////

      if (text == "/otomatis") {

        manualMode = false;

        bot.sendMessage(
          chat_id,
          "🤖 MODE OTOMATIS AKTIF",
          ""
        );
      }

      ////////////////////////////////////////////////
      // PUMP ON
      ////////////////////////////////////////////////

      if (text == "/pump_on") {

        if (manualMode) {

          digitalWrite(PUMP, LOW);

          statusPump = "ON";

          bot.sendMessage(
            chat_id,
            "✅ PUMP ON",
            ""
          );

        } else {

          bot.sendMessage(
            chat_id,
            "⚠️ AKTIFKAN MODE MANUAL",
            ""
          );
        }
      }

      ////////////////////////////////////////////////
      // PUMP OFF
      ////////////////////////////////////////////////

      if (text == "/pump_off") {

        if (manualMode) {

          digitalWrite(PUMP, HIGH);

          statusPump = "OFF";

          bot.sendMessage(
            chat_id,
            "🛑 PUMP OFF",
            ""
          );

        } else {

          bot.sendMessage(
            chat_id,
            "⚠️ AKTIFKAN MODE MANUAL",
            ""
          );
        }
      }
    }
  }
}

//////////////////////////////////////////////////
// MQTT CALLBACK
//////////////////////////////////////////////////

void callback(char* topic,
              byte* payload,
              unsigned int length) {

  String message;

  for (int i = 0; i < length; i++) {

    message += (char)payload[i];
  }

  Serial.print("Message : ");
  Serial.println(message);

  //////////////////////////////////////////////////
  // MODE CONTROL
  //////////////////////////////////////////////////

  if (String(topic) == "kelompok2/iot/mode_control") {

    if (message == "manual") {

      manualMode = true;

      digitalWrite(PUMP, HIGH);

      statusPump = "OFF";

      Serial.println("MODE MANUAL");
    }

    else if (message == "otomatis") {

      manualMode = false;

      Serial.println("MODE OTOMATIS");
    }
  }

  //////////////////////////////////////////////////
  // PUMP CONTROL
  //////////////////////////////////////////////////

  if (String(topic) == "kelompok2/iot/pump") {

    if (manualMode) {

      if (message == "1") {

        digitalWrite(PUMP, LOW);

        statusPump = "ON";

        Serial.println("PUMP ON");
      }

      else if (message == "0") {

        digitalWrite(PUMP, HIGH);

        statusPump = "OFF";

        Serial.println("PUMP OFF");
      }
    }
  }
}

//////////////////////////////////////////////////
// MQTT CONNECT
//////////////////////////////////////////////////

void reconnect() {

  while (!client.connected()) {

    Serial.print("Connecting MQTT...");

    if (client.connect(clientID)) {

      Serial.println("Connected");

      client.subscribe(
        "kelompok2/iot/pump"
      );

      client.subscribe(
        "kelompok2/iot/mode_control"
      );

    } else {

      Serial.println("Failed");

      delay(5000);
    }
  }
}

//////////////////////////////////////////////////
// SENSOR
//////////////////////////////////////////////////

void bacaSensor() {

  //////////////////////////////////////////////////
  // ULTRASONIK
  //////////////////////////////////////////////////

  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  durasi = pulseIn(ECHO, HIGH, 30000);

  if (durasi > 0) {

    jarak = durasi * 0.034 / 2;

  } else {

    jarak = 6;
  }

  //////////////////////////////////////////////////
  // TANDON 6 CM
  //////////////////////////////////////////////////

  waterPercent =
    map(jarak, 6, 1, 0, 100);

  waterPercent =
    constrain(
      waterPercent,
      0,
      100
    );

  //////////////////////////////////////////////////
  // STATUS AIR
  //////////////////////////////////////////////////

  if (jarak >= 5) {

    statusAir = "RENDAH";

  }

  else if (jarak >= 3 &&
           jarak < 5) {

    statusAir = "SEDANG";

  }

  else {

    statusAir = "TINGGI";
  }

  //////////////////////////////////////////////////
  // SOIL SENSOR
  //////////////////////////////////////////////////

  int soilDigital =
    digitalRead(SOIL_DIGITAL);

  int soilRaw =
    analogRead(SOIL_ANALOG);

  soilPercent =
    map(soilRaw, 3500, 1500, 0, 100);

  soilPercent =
    constrain(
      soilPercent,
      0,
      100
    );

  //////////////////////////////////////////////////
  // STATUS TANAH
  //////////////////////////////////////////////////

  if (soilDigital == HIGH) {

    statusTanah = "KERING";

  } else {

    statusTanah = "BASAH";
  }
}

//////////////////////////////////////////////////
// LED
//////////////////////////////////////////////////

void kontrolLED() {

  digitalWrite(LED_MERAH, LOW);
  digitalWrite(LED_KUNING, LOW);
  digitalWrite(LED_HIJAU, LOW);

  if (jarak >= 5) {

    digitalWrite(
      LED_MERAH,
      HIGH
    );
  }

  else if (jarak >= 3 &&
           jarak < 5) {

    digitalWrite(
      LED_KUNING,
      HIGH
    );
  }

  else {

    digitalWrite(
      LED_HIJAU,
      HIGH
    );
  }
}

//////////////////////////////////////////////////
// AUTO PUMP
//////////////////////////////////////////////////

void kontrolPumpOtomatis() {

  if (manualMode) return;

  //////////////////////////////////////////////////
  // AIR HABIS
  //////////////////////////////////////////////////

  if (jarak >= 5) {

    digitalWrite(PUMP, HIGH);

    statusPump = "OFF";

    return;
  }

  //////////////////////////////////////////////////
  // TANAH KERING
  //////////////////////////////////////////////////

  if (statusTanah == "KERING") {

    digitalWrite(PUMP, LOW);

    statusPump = "ON";
  }

  //////////////////////////////////////////////////
  // TANAH BASAH
  //////////////////////////////////////////////////

  else {

    digitalWrite(PUMP, HIGH);

    statusPump = "OFF";
  }
}

//////////////////////////////////////////////////
// MQTT PUBLISH
//////////////////////////////////////////////////

void publishData() {

  client.publish(
    "kelompok2/iot/jarak",
    String(jarak).c_str()
  );

  client.publish(
    "kelompok2/iot/water_percent",
    String(waterPercent).c_str()
  );

  client.publish(
    "kelompok2/iot/soil_percent",
    String(soilPercent).c_str()
  );

  client.publish(
    "kelompok2/iot/tanah",
    statusTanah.c_str()
  );

  client.publish(
    "kelompok2/iot/status_air",
    statusAir.c_str()
  );

  client.publish(
    "kelompok2/iot/pump_status",
    statusPump.c_str()
  );

  client.publish(
    "kelompok2/iot/mode",
    manualMode ? "MANUAL" : "OTOMATIS"
  );
}

//////////////////////////////////////////////////
// SERIAL
//////////////////////////////////////////////////

void tampilSerial() {

  Serial.println("======================");

  Serial.print("Jarak : ");
  Serial.print(jarak);
  Serial.println(" cm");

  Serial.print("Water : ");
  Serial.print(waterPercent);
  Serial.println("%");

  Serial.print("Status Air : ");
  Serial.println(statusAir);

  Serial.print("Soil : ");
  Serial.print(soilPercent);
  Serial.println("%");

  Serial.print("Status Tanah : ");
  Serial.println(statusTanah);

  Serial.print("Pump : ");
  Serial.println(statusPump);

  Serial.print("Mode : ");

  if (manualMode)
    Serial.println("MANUAL");
  else
    Serial.println("OTOMATIS");

  Serial.println("======================");
}

//////////////////////////////////////////////////
// SETUP
//////////////////////////////////////////////////

void setup() {

  Serial.begin(115200);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(SOIL_DIGITAL, INPUT);

  pinMode(LED_MERAH, OUTPUT);
  pinMode(LED_KUNING, OUTPUT);
  pinMode(LED_HIJAU, OUTPUT);

  pinMode(PUMP, OUTPUT);

  //////////////////////////////////////////////////
  // PUMP OFF
  //////////////////////////////////////////////////

  digitalWrite(PUMP, HIGH);

  //////////////////////////////////////////////////
  // WIFI
  //////////////////////////////////////////////////

  setup_wifi();

  //////////////////////////////////////////////////
  // MQTT
  //////////////////////////////////////////////////

  client.setServer(
    mqtt_server,
    mqtt_port
  );

  client.setCallback(callback);

  //////////////////////////////////////////////////
  // TELEGRAM SSL
  //////////////////////////////////////////////////

  secured_client.setInsecure();

  //////////////////////////////////////////////////
  // TELEGRAM START
  //////////////////////////////////////////////////

  bot.sendMessage(
    CHAT_ID,
    "🌱 Sistem Penyiraman Aktif",
    ""
  );

  Serial.println("SYSTEM READY");
}

//////////////////////////////////////////////////
// LOOP
//////////////////////////////////////////////////

void loop() {

  //////////////////////////////////////////////////
  // MQTT
  //////////////////////////////////////////////////

  if (!client.connected()) {

    reconnect();
  }

  client.loop();

  //////////////////////////////////////////////////
  // TELEGRAM
  //////////////////////////////////////////////////

  if (millis() - bot_lasttime > 1000) {

    int numNewMessages =
      bot.getUpdates(
        bot.last_message_received + 1
      );

    while (numNewMessages) {

      handleNewMessages(
        numNewMessages
      );

      numNewMessages =
        bot.getUpdates(
          bot.last_message_received + 1
        );
    }

    bot_lasttime = millis();
  }

  //////////////////////////////////////////////////
  // TIMER
  //////////////////////////////////////////////////

  unsigned long now = millis();

  if (now - lastMsg > 2000) {

    lastMsg = now;

    bacaSensor();

    kontrolLED();

    kontrolPumpOtomatis();

    publishData();

    tampilSerial();
  }

  //////////////////////////////////////////////////
  // AUTO TELEGRAM
  //////////////////////////////////////////////////

  if (millis() - lastTelegram > 30000) {

    lastTelegram = millis();

    String notif = "📡 UPDATE SISTEM\n\n";

    notif += "💧 Tanah : ";
    notif += statusTanah;
    notif += " (" + String(soilPercent) + "%)\n";

    notif += "🚰 Air : ";
    notif += statusAir;
    notif += " (" + String(waterPercent) + "%)\n";

    notif += "⚙️ Pump : ";
    notif += statusPump + "\n";

    notif += "🧠 Mode : ";

    if (manualMode)
      notif += "MANUAL";
    else
      notif += "OTOMATIS";

    bot.sendMessage(
      CHAT_ID,
      notif,
      ""
    );
  }
}