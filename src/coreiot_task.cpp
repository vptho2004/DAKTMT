#include "coreiot_task.h"

#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

// ==== CẤU HÌNH CỦA BẠN ====
const char* WIFI_SSID = "ACLAB";
const char* WIFI_PASSWORD = "ACLAB2023";

#define MQTT_HOST "app.coreiot.io"
#define MQTT_PORT 1883
const char* MQTT_CLIENT_ID = "ESP32_WROOM-32";          // Tùy ý
const char* MQTT_USERNAME = "t4Gsc0NDbeK2lMBtqCtn";                      // Để trống với ThingsBoard/CoreIOT
const char* MQTT_PASSWORD = "";  // Access Token từ CoreIOT

#define MQTT_TELEMETRY_TOPIC "v1/devices/me/telemetry"

WiFiClient espClient;
PubSubClient mqttClient(espClient);

void reconnectWiFi();
void reconnectMQTT();

void coreiot_task(void *pvParameters) {
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED) {
        Serial.print(".");
        vTaskDelay(500 / portTICK_PERIOD_MS);
    }
    Serial.println("\nWiFi connected!");

    mqttClient.setServer(MQTT_HOST, MQTT_PORT);

    while (1) {
        if (WiFi.status() != WL_CONNECTED) {
            reconnectWiFi();
        }

        if (!mqttClient.connected()) {
            reconnectMQTT();
        }
        mqttClient.loop();  // Giữ kết nối MQTT

        // Gửi dữ liệu nếu kết nối OK
        if (mqttClient.connected()) {
            StaticJsonDocument<200> doc;
            doc["temperature"] = roundf(glob_temperature * 10) / 10.0;  // 1 chữ số thập phân
            doc["humidity"] = roundf(glob_humidity * 10) / 10.0;

            char payload[200];
            size_t len = serializeJson(doc, payload);

            bool published = mqttClient.publish(MQTT_TELEMETRY_TOPIC, payload, len);
            Serial.printf("Sent to CoreIOT (%s): %s\n", published ? "OK" : "FAIL", payload);
        }

        vTaskDelay(10000 / portTICK_PERIOD_MS);  // Gửi mỗi 10 giây
    }
}

void reconnectWiFi() {
    Serial.println("Reconnecting WiFi...");
    WiFi.disconnect();
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        vTaskDelay(500 / portTICK_PERIOD_MS);
        attempts++;
    }
}

void reconnectMQTT() {
    Serial.println("Reconnecting MQTT...");
    if (mqttClient.connect(MQTT_CLIENT_ID, MQTT_USERNAME, MQTT_PASSWORD)) {
        Serial.println("Connected to CoreIOT MQTT!");
    } else {
        Serial.print("MQTT connect failed, rc=");
        Serial.println(mqttClient.state());
    }
}