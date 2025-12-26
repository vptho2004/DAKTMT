#ifndef __COREIOT_TASK_H__
#define __COREIOT_TASK_H__

#include <Arduino.h>
#include "global.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

void coreiot_task(void *pvParameters);

#endif