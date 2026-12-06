# KC868-A16 — 16 входов, 16 MOSFET-выходов, Ethernet и Modbus

**Коротко:** `vuesp.kc868-a16` — прошивка Vuesp **6.8.0** для платы **KinCony KC868-A16** на ESP32-WROOM-32. 16 оптоизолированных входов и 16 MOSFET-выходов подключены через PCF8574 по I2C, 4 аналоговых входа читаются напрямую. Есть Ethernet LAN8720, RS485 с Modbus RTU, разъёмы 433 МГц и локальный веб-интерфейс.

## Фото платы

| Верхняя сторона | Вид сбоку |
| --- | --- |
| ![Верхняя сторона KC868-A16](github/images/kc868-a16/board-top.webp) | ![KC868-A16 сбоку](github/images/kc868-a16/board-side.webp) |

![Расположение разъёмов KC868-A16](github/images/kc868-a16/board-labels.webp)

*Вид снизу и расположение элементов — в [исходном фото](github/images/kc868-a16/board-bottom.webp).*

## Что это за устройство

KC868-A16 — промышленный контроллер KinCony на ESP32-WROOM-32. Плата рассчитана на 12 В питание и коммутацию внешних нагрузок 12/24 В через MOSFET-выходы; для управления силовыми реле используется внешний блок KC868-E16.

- ESP32-WROOM-32, Wi-Fi 2.4 ГГц, Bluetooth, 4 МБ flash, без PSRAM;
- 16 цифровых оптоизолированных входов («сухой контакт») на оптопарах EL357;
- 16 MOSFET-выходов 12/24 В на NCE60P10K с индикаторными светодиодами;
- 4 аналоговых входа 0–5 В на LM324/BAT54S: GPIO36, 34, 35, 39;
- три terminal-контакта HT1/HT2/HT3: GPIO32, 33, 14 (подтянуты к 3.3 В);
- разъёмы приёмника/передатчика 433 МГц: GPIO2 / GPIO15;
- RS485 на MAX13487EESA и 74LVC1G125 (автонаправление, без DE);
- Ethernet LAN8720A;
- отдельный I2C-разъём (SDA 4, SCL 5);
- USB Type-C на CH340C, кнопки RESET и DOWNLOAD;
- питание 12 В DC; выходы коммутируют 12/24 В в зависимости от подключённого питания.

> На фото — ревизия **REV:1.4**. Расположение разъёмов и адреса PCF8574 могут отличаться в других ревизиях — проверяйте маркировку на плате.

## Характеристики

| Параметр | Значение |
| --- | --- |
| MCU | ESP32-WROOM-32, 240 МГц |
| Flash / SRAM | 4 МБ / 520 КБ, PSRAM нет |
| Входы | 16, оптопары EL357, PCF8574 `0x21`/`0x22` |
| Выходы | 16 MOSFET NCE60P10K, PCF8574 `0x24`/`0x25` |
| ADC | 4 канала 0–5 В: GPIO36, 34, 35, 39 |
| I2C | SDA 4, SCL 5 |
| Ethernet | LAN8720A: MDC 23, MDIO 18, CLK 17, PHY 0 |
| RS485 | MAX13487EESA: TX 13, RX 16 |
| 433 МГц | RX 2, TX 15 |
| HT1–HT3 | GPIO32, 33, 14 |
| USB | Type-C, CH340C |
| Питание | 12 В DC |
| Среда | PlatformIO + Arduino |

## Распиновка

### I2C и PCF8574

| Сигнал | GPIO | Адрес | Назначение |
| --- | --- | --- | --- |
| SDA | 4 | — | I2C data |
| SCL | 5 | — | I2C clock |
| IN1–IN8 | — | `0x22` | входы 1–8 |
| IN9–IN16 | — | `0x21` | входы 9–16 |
| OUT1–OUT8 | — | `0x24` | выходы 1–8 |
| OUT9–OUT16 | — | `0x25` | выходы 9–16 |

Порядок `0x21`/`0x22` и полярность зависят от ревизии. В прошивке `device.input` хранит сырой PCF (0 = активен), `device.output` — логическую маску (1 = включён); наружу PCF8574 работает активным низким уровнем. Внешние I2C-устройства не должны занимать адреса `0x21`, `0x22`, `0x24`, `0x25`.

### Аналоговые входы

| Вход | GPIO |
| --- | --- |
| AI1 | 36 |
| AI2 | 34 |
| AI3 | 35 |
| AI4 | 39 |

ADC ESP32 нелинейный; значения 0–4095 соответствуют примерно 0–3.3 В на входе ESP32 (делитель/схема платы формирует 0–5 В диапазон).

### Ethernet LAN8720

| Сигнал | GPIO |
| --- | --- |
| MDC | 23 |
| MDIO | 18 |
| CLK | 17 (`GPIO17_OUT`) |
| PHY address | 0 |
| POWER | не используется (`-1`) |

### RS485 и 433 МГц

| Интерфейс | GPIO |
| --- | --- |
| RS485 TX | 13 |
| RS485 RX | 16 |
| 433 RX | 2 |
| 433 TX | 15 |

RS485 использует MAX13487EESA с автонаправлением, отдельный DE/RE не нужен. Интерфейс не изолирован.

### HT1–HT3 и линия прерывания

| Терминал | GPIO | В прошивке |
| --- | --- | --- |
| HT1 | 32 | порт `INPUT_PULLUP`, событие кнопки |
| HT2 | 33 | порт `INPUT_PULLUP`, событие кнопки |
| HT3 | 14 | `PCF8574 nINT`, `INPUT_PULLUP`, прерывание по спаду |

HT1/HT2 по умолчанию работают как входы с подтяжкой. На странице **GPIO** их можно переключить в режим OneWire и использовать `ds()`/`dsCount()` для датчиков Dallas. HT3/GPIO14 занят линией `nINT` входных PCF8574 и не используется как обычный порт.

### Прерывание PCF8574

Входные PCF8574 (`0x21`, `0x22`) имеют выход `nINT` (контакт 13). На A16 он **не разведён** на ESP32, поэтому для работы по прерыванию нужно:

- соединить `nINT` входных PCF8574;
- подтянуть линию к 3.3 В через 10 кОм (если подтяжки нет);
- завести линию на **GPIO14/HT3**;
- в прошивке GPIO14 настроен как `INPUT_PULLUP`, прерывание по спаду.

Если провод не подключён, входы продолжают работать через резервный polling раз в 1 секунду. При подключённой линии чтение PCF выполняется сразу по событию.

## Как устроен проект

- `vuesp.config.yaml` — единый источник фич, лимитов скриптов, Ethernet и web-страниц; из него генерируются `vuespConfig.h`, `platformio.generated.ini`, `menu.json`, `default.json` и `protocol.ts`;
- `src/const/protocol.h` — протокол, `Settings`, `Device` (маски входов/выходов и ADC), Modbus-структуры;
- `src/config/ConfigStore.*` — настройки портов/устройства/Modbus;
- `src/device/device.cpp` — PCF8574, 16 входов/выходов, ADC, прерывание `nINT` на GPIO14, `input()`/`output()`;
- `src/device/modbusBoard.cpp` — мост между масками устройства и Modbus coils/discrete inputs;
- `src/gpio/gpio.cpp` — HT1–HT2 и ADC как порты Vuesp;
- `config/modbus/map.yaml` — карта Modbus: 16 coils, 16 discretes, ADC 2–5, банк 100–227;
- `scripts/defaults/` — встроенные скрипты `boot`, `input_events`, `slave_a16`;
- `src/modbus/*` — универсальный Modbus RTU master/slave с банком регистров;
- `src/webserver/webserver.cpp` — HTTP/WebSocket, Ethernet;
- `src/init/init.cpp` — Wi-Fi, Ethernet, Settings;
- `vue/` — веб-интерфейс.

## Веб-интерфейс

![Script Studio](github/images/screen/script.webp)

*Script Studio: встроенные сценарии `boot`, `input_events`, `slave_a16` и `modbus_bank`.*

- `/` — главная;
- `/dashboard/` — 16 информационных входов, 16 переключателей выходов, 4 ADC, Ethernet и HT1–HT2;
- `/device/gpio/` — HT1–HT2 и ADC;
- `/device/modbus/` — Modbus RTU master/slave, карта регистров и raw-обмен;
- `/device/settings/` — Wi-Fi, безопасность, **Ethernet**, discovery, диагностика, OTA;
- `/device/storage/` — LittleFS;
- `/script/` — Script Studio: редактор, компилятор, логи и запуск.

### Ethernet

Ethernet настраивается отдельной карточкой на `/device/settings/`:

- включение/выключение;
- **DHCP по умолчанию**;
- статический IP, маска, шлюз, DNS;
- статус link, скорость, текущий IP;
- сохранение с перезагрузкой.

Значения по умолчанию задаются в `vuesp.config.yaml` (`network.ethernet`), затем хранятся в `Settings` вместе с Wi-Fi. После смены `SETTINGS_VERSION` настройки создаются заново.

## Modbus RTU

- master/slave на RS485 (TX13/RX16), DE не нужен (MAX13487EESA);
- slave address по умолчанию `1`, 9600 8N1;
- 16 coils (выходы) и 16 discrete inputs (входы) из `config/modbus/map.yaml`;
- system-регистры:

| Регистр | Назначение |
| --- | --- |
| `0` | маска входов |
| `1` | маска выходов |
| `2–5` | ADC1–ADC4 |
| `8–10` | версия прошивки |
| `11–12` | uptime |
| `13` | адрес |
| `14` | baud index |
| `15` | роль |
| `16` | последняя ошибка |
| `17` | requests |
| `18` | errors |
| `19–20` | RTC (Unix time) |
| `100–227` | универсальный банк |

- универсальный банк `100–227`: значения пишет скрипт через `mbWrite`, запись включается `mbWritable`;
- `modbus_read` / `modbus_write` / `modbus_error` — события ScriptRunner;
- master работает по профилю устройств/точек из веб-интерфейса;
- raw-обмен и тестовые кадры — на странице `/device/modbus/`.

## ScriptRunner

### Как это работает

- исходник компилируется в браузере в контейнер **VBC1**;
- прошивка проверяет байткод и исполняет его;
- скрипты хранятся единым пакетом `/www/scripts.bc`;
- скрипт с именем `boot` запускается автоматически при старте;
- `wait()` не блокирует `loop()`;
- ошибка останавливает только свой скрипт и видна в студии;
- до 15 сохранённых скриптов, 6 слотов RAM-кэша.

### Синтаксис

```js
// комментарии // и /* */ поддерживаются
$u0 = 10;
$s0 = 'hello';
if ($u0 > 5) {
  log('big', $u0);
} else {
  log('small', $u0);
}
while ($u0 < 15) {
  $u0 = $u0 + 1;
  wait(100ms);
}
```

- команды разделяются `;`, переносы строк допустимы;
- строки — в одинарных или двойных кавычках;
- арифметика `+ - * / %`, битовые `& | ^ ~ << >>`, сравнения `== != < <= > >=`, логические `&& || !`, тернарный `? :`;
- `call('name', ...)` запускает другой скрипт, аргументы доступны через `$c0…$c3`;
- `return` завершает обработчик.

### Переменные

| Слот | Назначение | Доступно |
| --- | --- | --- |
| `$uN` | беззнаковое целое | 0–9 |
| `$iN` | целое со знаком | 0–9 |
| `$fN` | float | 0–4 |
| `$sN` | строка (до 31 символа) | 0–1 |
| `$aN` | массив (до 64 байт) | 0–4 |
| `$pN` | GPIO (номер пина) | 0–39 |
| `$eN` | параметры события | 0–3, только чтение |
| `$cN` | параметры `call()` | 0–3, только чтение |

`$u/$i/$f/$s/$a` локальны для скрипта. `$pN` — общий доступ к GPIO. Переменные данных вида `$info.firmware` доступны из `/vm/capabilities`.

### События

| Событие | Аргументы | Когда |
| --- | --- | --- |
| `btn` | `gpio, value` | изменение GPIO-порта с кнопкой |
| `btn_c` | `gpio, value, count` | клик по GPIO-кнопке |
| `btn_l` | `gpio, value` | длинное нажатие GPIO-кнопки |
| `btn_r` | `gpio, value` | удержание GPIO-кнопки |
| `port` | `index, value` | вход PCF8574 изменился; `value` сырой (0 = активен) |
| `port_c` | `index, value, count` | клик по входу PCF8574, `index` 0–15 |
| `port_l` | `index, value` | длинное нажатие входа PCF8574 |
| `port_r` | `index, value` | удержание входа PCF8574 |
| `time` | `hours, minutes` | раз в секунду, время аптайма |
| `udp` | `peer, type, size` | пришёл UDP-пакет |
| `modbus_read` | `address, count, fc` | master прочитал банк или точку |
| `modbus_write` | `address, count, fc` | master записал банк |
| `modbus_error` | `address, error` | ошибка master-опроса |

```js
on('port', (index, value) => {
  log('state', index, value); // 0 = active
});

on('port_c', (index, value, count) => {
  log('click', index, value, count);
});
```

`port` работает всегда; `port_c/port_l/port_r` — только в режиме «Кнопка». Режим входа переключается на странице GPIO → «Входы» и применяется сразу.

Старый вид `on('port_c') { ... $e0 ... }` тоже работает: `$e0…$e3` — нижний уровень аргументов.

### Функции

| Функция | Описание |
| --- | --- |
| `input(n)` | вход 1–16, сырой PCF: `0` = активен |
| `output(n [, value])` | выход 1–16; без значения — чтение, с значением — запись; `n=-1` — все выходы |
| `mbRead(address, type [, count])` | чтение банка или system-регистра Modbus |
| `mbWrite(address, type, value [, count])` | запись банка или master-точки |
| `mbWritable(start, count [, enabled])` | разрешить запись банка |
| `mbQuality(address)` | качество master-точки |
| `fade(gpio, value, time)` | плавное изменение PWM/DAC |
| `udp(peer, value)` | отправить значение устройству в Vuesp Discovery |
| `udpData(type)` | прочитать данные UDP-пакета |
| `ds(id)` / `dsCount()` | Dallas-датчики на OneWire-порту |
| `log(...)` | до 8 аргументов в лог Script Studio |
| `wait(10ms / 1s)` | пауза только текущего скрипта |
| `get/set/len`, `ord/chr` | массивы и строки |

`fade()` имеет смысл только для PWM/DAC-портов. Выходы A16 — дискретные MOSFET, для них используйте `output()`.

### Константы

| Константа | Значение |
| --- | --- |
| `DEF_MB_U16` | unsigned 16-bit |
| `DEF_MB_S16` | signed 16-bit |
| `DEF_MB_U32` | unsigned 32-bit |
| `DEF_MB_S32` | signed 32-bit |
| `DEF_MB_F32` | float32 |
| `DEF_MB_BOOL` | boolean 0/1 |
| `DEF_MB_STR` | string, count регистров |
| `DEF_MB_RAW` | raw bytes |
| `DEF_UDP_TEXT/INT/UINT/FLOAT/BYTES` | типы UDP-данных |

### Ограничения

- до 15 сохранённых скриптов, 6 в RAM-кэше;
- до 512 байт байткода на скрипт;
- стек 64 значения, scratch 256 байт;
- строка до 31 символа, массив до 64 байт;
- 32 инструкции или 300 µs на скрипт за проход, общий бюджет 3 ms;
- имена скриптов: lowercase, 1–15 символов, первый символ — буква или `_`;
- `call()` — до 4 аргументов, глубина 4, рекурсия запрещена.

### Скрипты проекта

#### `boot.js`

```js
// Auto-start: input handlers and the Modbus slave scenario.
log('boot');
call('input_events');
call('slave_a16');
```

#### `input_events.js`

```js
// IN1..IN16 events. Click toggles the matching output, long press toggles all.
// Inputs are raw PCF: 0 = active. Button gestures require "Button" mode.

on('port', (pin, value) => {
  log('state', pin, value);
});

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
```

#### `slave_a16.js`

```js
// A16 as a Modbus slave: publish input/output masks and accept output commands.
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
```

Этот скрипт:
- раз в секунду обновляет `140` (маска входов) и `141` (маска выходов);
- отдаёт master-у маски при чтении банка;
- принимает команды выходов в регистры `160–175`: `1` включает соответствующий выход.

#### `modbus_bank.js` (пример модуля Modbus)

```js
// Modbus bank demo.
// 100..115 are read-only for Modbus; 116..131 can be written by a master.
mbWritable(116, 16);

$u0 = 0;

// Update register 100 once per second and log it.
on('time', () => {
  $u0 = $u0 + 1;
  mbWrite(100, DEF_MB_U16, $u0);
  log('modbus bank', 100, $u0);
});

// Fired after a master reads the bank or a polled point changes.
on('modbus_read', (address, count, fc) => {
  log('modbus read', address, count, fc);
});

// Fired after a master writes a writable bank register.
on('modbus_write', (address, count, fc) => {
  log('modbus write', address, count, fc);
});
```

### Рецепты

**Прочитать вход и записать в лог:**

```js
if (!input(1)) {
  log('IN1 active');
}
```

**Переключить выход по клику на вход:**

```js
on('port_c', (index) => {
  $u0 = output(index + 1);
  output(index + 1, $u0 ? 0 : 1);
});
```

**Включить все выходы на секунду:**

```js
output(-1, 1);
wait(1s);
output(-1, 0);
```

**Прочитать ADC1 через system-регистр Modbus:**

```js
$u0 = mbRead(2, DEF_MB_U16); // 0..4095
log('AI1', $u0);
```

**Опубликовать значение в банк для master-а:**

```js
mbWrite(150, DEF_MB_U16, (!input(1)) + (!input(2)) * 2);
```

**Прочитать значение, записанное master-ом:**

```js
on('modbus_write', (address, count, fc) => {
  if (address == 160) {
    log('master wrote', mbRead(160, DEF_MB_U16));
  }
});
```

**Отправить UDP-пакет другому устройству Vuesp:**

```js
udp(123456, 'hello');
```

**Прочитать Dallas-датчик (после переключения HT1/HT2 в OneWire):**

```js
$f0 = ds(0);
log('temp', $f0);
```

**Вызвать другой скрипт:**

```js
call('slave_a16', 1, 2);
// внутри: $c0 == 1, $c1 == 2
```

### Отладка

- логи — панель **Logs** в `/script/`;
- статус скрипта — точка на вкладке;
- список событий/функций для запущенного устройства — `/vm/capabilities`;
- подсказки редактора — `vue/json/suggestions.json`;
- ошибки компиляции показываются с позицией и кодом.

## Первичная настройка по USB

Если устройство ещё не в сети, его можно настроить через USB-serial (115200):

| Команда | Действие |
| --- | --- |
| `VUESP:PING` | проверить связь (`@VUESP:PONG`) |
| `VUESP:INFO` | `@VUESP:INFO:<имя>,<плата>,<id>,<ip STA>,<ip AP>` |
| `VUESP:SCAN` | список Wi-Fi сетей |
| `VUESP:SET<TAB>ssid<TAB>pass` | подключить Wi-Fi STA и перезагрузить |
| `VUESP:ETH` | link/скорость/текущий IP Ethernet |
| `VUESP:ETHSET<TAB>ip<TAB>gateway<TAB>mask` | задать статический Ethernet и перезагрузить |
| `VUESP:ETHDHCP` | вернуть Ethernet на DHCP |

После `VUESP:ETHSET` или `VUESP:ETHDHCP` устройство перезагружается.

## Сборка и прошивка

```bash
cd vue
npm ci
npm run build
```

`npm run build` перегенерирует конфиг, соберёт web, прошивку и файловую систему.

Ручная сборка и заливка:

```bash
~/.platformio/penv/bin/pio run -e esp32
~/.platformio/penv/bin/pio run -e esp32 -t buildfs
~/.platformio/penv/bin/pio run -e esp32 -t upload
~/.platformio/penv/bin/pio run -e esp32 -t uploadfs
```

OTA: прошивка через `/device/settings/` → **Update**, веб-файлы — через `littlefs.bin` или файловый менеджер.

## Ограничения

- Нет PSRAM; прошивка занимает около 80% слота 1.25 МБ.
- 433 МГц пока не обрабатывается в UI/скриптах — только пины.
- ADC ESP32 нелинейный и шумит; для точных измерений нужна калибровка.
- PCF8574 и внешние I2C-модули должны иметь разные адреса.
- MOSFET-выходы рассчитаны на определённый ток; паспорт платы важнее общего правила.
- RS485 не изолирован.
- Старые настройки A16 4.x/5.x не мигрируются: версия Settings новая.
- `nINT` PCF8574 не разведён на плате — нужна перемычка на GPIO14.

## Источники

- [KinCony KC868-A16 — аппаратное описание](https://www.kincony.com/esp32-board-16-channel-relay-hardware.html)
- [KinCony KC868-A16 — схема](https://www.kincony.com/download/KC868-A16-schematic.pdf)
- [KinCony KC868-A16 — продуктовая страница](https://www.kincony.com/arduino-esp32-16-channel-relay-module-2.html)
- [ESPHome KC868-A16 — pinout и конфигурация](https://devices.esphome.io/devices/kincony-kc868-a16)
- [PCF8574 datasheet](https://www.ti.com/lit/ds/symlink/pcf8574.pdf)
- [ESP32 Ethernet LAN8720](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/network/esp_eth.html)
- [Документация Vuesp](https://docs.vuesp.ru)
- [ScriptRunner: синтаксис и байткод](github/docs/scriptrunner/ru.md)
- [ScriptRunner: формат VBC1](github/docs/scriptrunner/bytecode-v1.md)
