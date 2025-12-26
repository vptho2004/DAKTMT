#ifndef __RFID_TASK__
#define __RFID_TASK__
#include "global.h"
#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>
#include <ESP32Servo.h>

#define RST_PIN   2
#define SS_PIN    5
#define SERVO_PIN 13
void rfid_task(void *pvParameters);

#endif