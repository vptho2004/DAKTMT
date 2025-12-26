#include "smartplug_control.h"
#include <PubSubClient.h>
#include <ArduinoJson.h>

extern PubSubClient mqttClient;

// Topic chính xác từ config Tasmota của bạn
#define SMARTPLUG_TOPIC "tasmota_D2BA18"

void smartplug_turn_on() {
    if (!mqttClient.connected()) {
        Serial.println("[SmartPlug] MQTT chưa kết nối, không thể gửi lệnh BẬT!");
        return;
    }

    StaticJsonDocument<50> doc;  // Không cần lớn vì payload đơn giản
    doc["command"] = "ON";       // Hoặc chỉ dùng payload string "ON" nếu muốn đơn giản hơn

    char payload[50];
    size_t len = serializeJson(doc, payload);

    String topic = "cmnd/" + String(SMARTPLUG_TOPIC) + "/Power";

    bool published = mqttClient.publish(topic.c_str(), payload, len);
    Serial.printf("[SmartPlug] Sent to SmartPlug (%s): %s\n", published ? "OK" : "FAIL", payload);
}

void smartplug_turn_off() {
    if (!mqttClient.connected()) {
        Serial.println("[SmartPlug] MQTT chưa kết nối, không thể gửi lệnh TẮT!");
        return;
    }

    StaticJsonDocument<50> doc;
    doc["command"] = "OFF";

    char payload[50];
    size_t len = serializeJson(doc, payload);

    String topic = "cmnd/" + String(SMARTPLUG_TOPIC) + "/Power";

    bool published = mqttClient.publish(topic.c_str(), payload, len);
    Serial.printf("[SmartPlug] Sent to SmartPlug (%s): %s\n", published ? "OK" : "FAIL", payload);
}