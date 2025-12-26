#ifndef __SMARTPLUG_CONTROL_H__
#define __SMARTPLUG_CONTROL_H__

#include <Arduino.h>
#include <PubSubClient.h>

extern PubSubClient mqttClient;

// Đổi tên này thành đúng Device Name trên CoreIOT của bạn

void smartplug_turn_on();
void smartplug_turn_off();

#endif