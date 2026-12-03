// IN1..IN16 events. Click toggles the matching output, long press toggles all.
// Inputs are active high in the device mask (1 = active).

on('port_c', (pin) => {
  $u0 = output(pin + 1);
  output(pin + 1, $u0 ? 0 : 1);
  log('click', pin + 1, output(pin + 1));
});

on('port_l', () => {
  if (output(-1) == 65535) {
    output(-1, 0);
  } else {
    output(-1, 1);
  }
  log('long', output(-1));
});

on('port_r', (pin) => {
  log('repeat', pin + 1);
});
