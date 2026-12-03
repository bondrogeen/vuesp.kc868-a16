#ifndef DEVICE_H
#define DEVICE_H

#include <Arduino.h>
#include <Wire.h>

#include "../libs/UnixTime.h"
#include "./gpio/gpio.h"

// KC868-A16
#define GPIO_SDA 4
#define GPIO_SCL 5
#define PCF_INPUT_LOW 0x22
#define PCF_INPUT_HIGH 0x21
#define PCF_OUTPUT_LOW 0x24
#define PCF_OUTPUT_HIGH 0x25

#define GPIO_HT1 32
#define GPIO_HT2 33
#define PCF_INT_PIN 14
#define GPIO_ADC1 36
#define GPIO_ADC2 34
#define GPIO_ADC3 35
#define GPIO_ADC4 39

#define DEVICE_INPUT_COUNT 16
#define DEVICE_OUTPUT_COUNT 16

extern Device device;

void setupDevice();
void setupFirstDevice();
void deviceGPIO(Port* port, uint8_t type);
void loopDevice(uint32_t now);
void onWsEventDevice(void* arg, uint8_t* data, size_t len, uint32_t clientId, uint8_t task);
void onSendDevice();
void setOutput();
void getInput();
void getOutput();

#endif
