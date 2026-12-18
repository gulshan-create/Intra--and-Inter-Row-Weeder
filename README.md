# Inter-and-Intra-Row-Weeder
An intra- and inter-row weeder is a mechanical weeding machine used to remove weeds between and within crop rows. An IR sensor detects the crop position and helps control the weeding mechanism to avoid crop damage. It reduces manual labour, saves time, and improves weeding efficiency.
# Inter- and Intra-Row Weeder

Arduino/ESP8266 control program for an inter- and intra-row weeder. The program reads two limit switches and a serial distance sensor, then controls the motor through a relay according to the switch states and measured distance.

## Hardware / pin mapping

| Component | ESP8266 NodeMCU pin |
|---|---|
| Relay module input | D5 |
| Left limit switch | D7 |
| Centre limit switch | D8 |
| Distance sensor TX | D1 (SoftwareSerial RX) |
| Distance sensor RX (if required) | D2 (SoftwareSerial TX) |

The switches are configured with `INPUT_PULLUP`. In this arrangement, an activated switch is expected to read `LOW`.

## Distance sensor frame

The sketch expects a four-byte serial frame:

1. Header: `0xFF`
2. Distance high byte
3. Distance low byte
4. Checksum: `(header + high byte + low byte) & 0xFF`

Distance is calculated as `(high byte << 8) + low byte`, divided by 10, and printed in centimetres. The serial baud rate is set to `9600`; confirm that this matches your sensor.

## Motor control logic

| Centre switch | Left switch | Distance | Relay action |
|---|---|---:|---|
| LOW | HIGH | Below 30 cm | Motor ON |
| HIGH | LOW | Above 30 cm | Motor ON |
| HIGH | LOW | Below 30 cm | Motor OFF |
| LOW | HIGH | Above 30 cm | Motor OFF |

The relay is treated as active-LOW: `LOW` turns the relay/motor ON and `HIGH` turns it OFF. At exactly 30 cm, or for other switch combinations, the sketch leaves the previous relay state unchanged.

## Arduino IDE setup

1. Select an ESP8266 NodeMCU board in the Arduino IDE.
2. Install/select the ESP8266 board package.
3. `SoftwareSerial` is included with the ESP8266 Arduino core in typical installations.
4. Open `inter_intra_row_weeder.ino`, verify the pin mapping and sensor protocol, then compile and upload.

## Important checks before operating

- The photographed program did not show the `SoftwareSerial` pin declaration. This version assigns D1 as RX and D2 as TX; change `sensorRxPin` and `sensorTxPin` if your actual wiring is different.
- Verify the distance sensor model, baud rate, and four-byte frame format. The sketch follows the frame/checksum calculation visible in the supplied pages.
- Confirm the relay module's trigger polarity. If your relay is active-HIGH, reverse the ON/OFF output levels.
- Test the logic with the motor disconnected and raise the implement safely before any field test. Use a suitable motor driver/contactor and electrical protection; do not drive a motor directly from a microcontroller pin.
- D8 is an ESP8266 boot-strap pin. Ensure the centre-switch wiring does not force it to an invalid level during boot.

## Repository contents

- `inter_intra_row_weeder.ino` — controller sketch
