// A16 as a Modbus slave: publish input/output masks and accept output commands.
// PCF inputs are raw: 0 = active, so the published mask inverts them.
// Bank layout: 140 input mask, 141 output mask, 160..175 writable output
// commands (1 = on). ADC1..ADC4 are exposed by hardware.adc as registers 2..5.

mbWritable(160, 16);

on('time', (hours, minutes) => {
  $u0 = 0;
  $u1 = 1;
  $u2 = 1;
  while ($u1 <= 16) {
    if (!input($u1)) { $u0 = $u0 + $u2; }
    $u1 = $u1 + 1;
    $u2 = $u2 * 2;
  }
  mbWrite(140, DEF_MB_U16, $u0);
  mbWrite(141, DEF_MB_U16, output(-1));
});

on('modbus_read', (address, count, fc) => {
  $u0 = 0;
  $u1 = 1;
  $u2 = 1;
  while ($u1 <= 16) {
    if (!input($u1)) { $u0 = $u0 + $u2; }
    $u1 = $u1 + 1;
    $u2 = $u2 * 2;
  }
  mbWrite(140, DEF_MB_U16, $u0);
  mbWrite(141, DEF_MB_U16, output(-1));
});

on('modbus_write', (address, count, fc) => {
  if (address >= 160 && address < 176) {
    output(address - 159, mbRead(address, DEF_MB_U16) ? 1 : 0);
  }
});
