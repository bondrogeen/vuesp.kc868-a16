# vuesp.kc868-a16

KinCony **KC868-A16**: 16 оптоизолированных входов, 16 MOSFET-выходов, 4 ADC, Ethernet, RS485 и локальный веб-интерфейс Vuesp.

Проект собран на базе [Vuesp](https://github.com/bondrogeen/vuesp) 6.8.0: прошивка **6.8.0**, web UI **6.8.0** на Vue 3 и `vuesp-components`.

![Верхняя сторона KC868-A16](github/images/kc868-a16/board-top.webp)

![KC868-A16 сбоку](github/images/kc868-a16/board-side.webp)

## Возможности

- 16 оптоизолированных входов и 16 MOSFET-выходов через PCF8574 по I2C;
- 4 аналоговых входа 0–5 В: GPIO36, 34, 35, 39;
- Ethernet LAN8720: DHCP или статический IP, настройка в отдельной карточке Settings;
- RS485 (MAX13487EESA) и Modbus RTU master/slave: 16 coils, 16 discretes, ADC 2–5, банк 100–227;
- 2 терминала HT1–HT2 (GPIO32/33); GPIO14 занят линией `nINT` PCF8574;
- 433 МГц: пины RX2/TX15 зарезервированы, поддержка будет добавлена позже;
- dashboard: 16 информационных карточек входов, 16 переключателей выходов, 4 ADC, Ethernet и HT1–HT2;
- ScriptRunner: `input()`, `output()`, `mbRead`/`mbWrite`/`mbWritable`, `udp()` и готовые сценарии в `scripts/defaults`;
- ConfigStore, диагностика загрузки/loop, OTA, файловая система.

## Скрипты

Встроенный набор (`scripts/defaults`):

- `boot.js` — запускает `input_events` и `slave_a16`;
- `input_events.js` — событие `port` логирует состояние входа, кнопочные события переключают выходы;
- `slave_a16.js` — публикует маски входов/выходов в Modbus-банк и принимает команды выходов;
- `modbus_bank.js` — пример модуля Modbus: счётчик в регистре 100 и запись в 116–131.

```js
// Клик по входу N переключает выход N.
on('port_c', (index) => {
  $u0 = output(index + 1);
  output(index + 1, $u0 ? 0 : 1);
});
```

```js
// Все выходы на секунду.
output(-1, 1);
wait(1s);
output(-1, 0);
```

Полное описание событий, функций, ограничений и примеров — в [DOCS.md](./DOCS.md#scriptrunner) и [github/docs/scriptrunner/ru.md](./github/docs/scriptrunner/ru.md).

## Документация

- [DOCS.md](./DOCS.md) — плата, распиновка, Ethernet, Modbus, ScriptRunner, сборка и ограничения;
- [ScriptRunner: синтаксис и байткод](./github/docs/scriptrunner/ru.md);
- [Формат VBC1](./github/docs/scriptrunner/bytecode-v1.md).

## Плата и окружение

- PlatformIO env: **esp32**
- Прошивка: `platformio.ini` + `platformio.generated.ini`
- Web UI: `vue/`
- Файловая система: LittleFS, веб-сборка попадает в `data/www`
- Настройки устройства и портов: `ConfigStore` (`/tmp/config.bin`)
- Настройки Wi-Fi/Ethernet: значения по умолчанию из `vuesp.config.yaml`, далее EEPROM (`Settings`)

## Сборка

```bash
cd vue
npm ci
npm run build
```

`npm run build` перегенерирует конфиг, соберёт web, прошивку и файловую систему. Для ручной сборки:

```bash
~/.platformio/penv/bin/pio run -e esp32
~/.platformio/penv/bin/pio run -e esp32 -t buildfs
```

Прошивка и файловая система:

```bash
~/.platformio/penv/bin/pio run -e esp32 -t upload
~/.platformio/penv/bin/pio run -e esp32 -t uploadfs
```

## Ethernet

По умолчанию Ethernet включён и использует **DHCP**. Статический режим и адреса задаются на странице **Settings → Ethernet**. После сохранения устройство перезагружается.

Аппаратная часть зафиксирована: LAN8720, MDC 23, MDIO 18, CLK 17, PHY address 0, POWER не используется.

## Ограничения

- Прошивка 6.8.0 — новая конфигурация; старые настройки не мигрируются.
- 433 МГц пока только пины/документация.
- ADC ESP32 нелинейный; для точных измерений нужна калибровка.
- Выходы — MOSFET 12/24 В, не механические реле; для силовых нагрузок используется внешний блок KC868-E16.
- RS485 не изолирован.
- `nINT` PCF8574 не разведён на плате — нужна перемычка на GPIO14.

## Источники

- [KinCony KC868-A16 — аппаратное описание](https://www.kincony.com/esp32-board-16-channel-relay-hardware.html)
- [ESPHome KC868-A16 — pinout](https://devices.esphome.io/devices/kincony-kc868-a16)
- [Документация Vuesp](https://docs.vuesp.ru)

## Репозиторий

<https://github.com/bondrogeen/vuesp.kc868-a16>
