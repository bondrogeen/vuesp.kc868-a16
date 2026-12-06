#include "../const/features.h"

#if VUESP_MODBUS

#include <Arduino.h>

#include "../modbus/board.h"
#include "./device.h"

// KC868-A16: 16 opto inputs and 16 MOSFET outputs behind PCF8574. The input
// mask is raw PCF (0 = active), so logical Modbus coils/discretes are inverted.
bool modbusBoardReadInput(uint16_t index) { return !bitRead(device.input, index); }

bool modbusBoardReadOutput(uint16_t index) { return bitRead(device.output, index); }

bool modbusBoardWriteOutput(uint16_t index, bool on) {
  if (index >= DEVICE_OUTPUT_COUNT) return false;
  if (on) bitSet(device.output, (uint8_t)index);
  else bitClear(device.output, (uint8_t)index);
  setOutput();
  onSendDevice();
  return true;
}

bool modbusBoardReadInputRaw(uint16_t index) { return bitRead(device.input, index); }

bool modbusBoardReadOutputRaw(uint16_t index) { return bitRead(device.output, index); }

bool modbusBoardWriteAnalog(uint8_t gpio, uint16_t value) {
  (void)gpio;
  (void)value;
  return false;
}

#endif
