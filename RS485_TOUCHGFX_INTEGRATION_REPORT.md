# RS485 TouchGFX Integration Report

## 1. Summary

The four-amplifier RS485 protocol has been integrated into the STM32L476 TouchGFX application. The implementation sends the eight supplied binary queries in their required order, receives with the blocking HAL receive-to-idle API, parses packets by their embedded address, retains the most recent values, and publishes changes through TouchGFX Model/Presenter/View.

The `.touchgfx` file and generated screen base geometry were not modified. All four existing rows, columns, status circles, fonts, positions, sizes, headers, legend, and button remain unchanged.

## 2. Working ILI9488 Logic Reused

The STM32CubeIDE local-history version of the former ILI9488/SSD1963GFX communication code was reviewed as the behavioral reference. The following behavior was retained and adapted to STM32L4 HAL:

- `RS485_SafeTransmit`: PA2/MAX485 EN high, blocking binary UART transmit, then EN low on both success and failure.
- `RS485_ReceiveToIdleBlocking`: clears ORE, FE, and NE before `HAL_UARTEx_ReceiveToIdle`.
- `processData`, `Smart_Process_Data`, and `Process_Standard_Packet`: binary frame detection, optional ASCII-hex compatibility, address-based row selection, and command dispatch.
- One blocking query/receive transaction at a time, followed by the next query; no UART interrupt state machine was added.
- The UART is USART1 at 9600 baud, 8 data bits, no parity, and 1 stop bit.

The old direct ILI9488 drawing code and the old timed VSWR/temperature switching were not copied.

## 3. RS485 Query Frames

The compiled query table contains these exact binary byte arrays, in this order:

1. GPS status: `7E 08 06 DB FF 00 2E B3 7F`
2. GPS VSWR: `7E 08 06 11 FF 00 18 52 7F`
3. WIFI.H status: `7E 08 0B DB FF 00 A8 8A 7F`
4. WIFI.H VSWR: `7E 08 0B 11 FF 00 9E 6B 7F`
5. WIFI.L status: `7E 08 0A DB FF 00 1C FC 7F`
6. WIFI.L VSWR: `7E 08 0A 11 FF 00 2A 1D 7F`
7. D900 status: `7E 08 07 DB FF 00 9A C5 7F`
8. D900 VSWR: `7E 08 07 11 FF 00 AC 24 7F`

The supplied CRC/check bytes were not regenerated or changed. An ELF byte scan confirmed all eight sequences are present in the final executable.

## 4. Device Address Mapping

Packets are mapped using `(packet[1] << 8) | packet[2]`, never by the current query index.

| Row | Name | Address | Packet address | Power command | VSWR command |
|-----|------|---------|----------------|---------------|--------------|
| 1 | GPS | 0x06 | 0x0806 | 0xDB | 0x11 |
| 2 | WIFI.H | 0x0B | 0x080B | 0xDB | 0x11 |
| 3 | WIFI.L | 0x0A | 0x080A | 0xDB | 0x11 |
| 4 | D900 | 0x07 | 0x0807 | 0xDB | 0x11 |

## 5. Parameter Offset Mapping

- Power low byte: `packet[6]`
- Power high byte: `packet[7]`
- Temperature: `packet[17]`
- VSWR: `packet[19]`
- Frequency: no protocol field; always passed to the UI as `0.0`

Short packets are rejected before any indexed field is read. Unsupported addresses and commands are ignored.

## 6. Power Scaling

For command `0xDB`, raw power is `((packet[7] << 8) | packet[6])`. It is divided by 10 and displayed with one decimal place. Raw `478` therefore displays as `47.8`.

## 7. VSWR Scaling

For command `0x11`, the old ILI9488 implementation stored raw `packet[19]` and explicitly documented division by 10 in the C++ display layer. The integrated implementation performs that division in the RS485 data layer and displays the result with two decimal places. For example, raw `13` displays as `1.30`.

## 8. Temperature Mapping

For command `0xDB`, `packet[17]` is stored as the row temperature and displayed with one decimal place in the dedicated temperature column. Temperature and VSWR remain visible simultaneously.

## 9. Online/Offline Logic

A supported, sufficiently long `0xDB` or `0x11` packet updates the matching row's last-received tick and changes it to Online. If more than 10,000 ms passes without another valid packet for that address, only its status changes to Offline. Its name and last valid parameter values are retained. Startup status is Offline for all four rows.

## 10. TouchGFX Model/Presenter/View Integration

- The C RS485 layer owns the latest four `RS485_AmplifierData` records.
- `Model::tick()` consumes changed snapshots and supplies frequency `0.0`.
- `screenPresenter` forwards the values without touching widgets.
- `screenView` updates only the existing wildcard text buffers and existing circle painters.
- AMP text remains `GPS`, `WIFI.H`, `WIFI.L`, and `D900`.
- Status text is only `Online` or `Offline`; green and red use the existing circles.
- No UART callback or interrupt manipulates a TouchGFX widget.

## 11. Files Modified

Primary integration files:

- `.cproject`
- `touch_screen_with_max485_once_v1.ioc`
- `Core/Inc/main.h`
- `Core/Inc/stm32l4xx_hal_conf.h`
- `Core/Inc/usart.h`
- `Core/Src/gpio.c`
- `Core/Src/main.c`
- `Core/Src/usart.c`
- `Core/RS485/rs485.h`
- `Core/RS485/rs485.c`
- `TouchGFX/gui/include/gui/model/ModelListener.hpp`
- `TouchGFX/gui/include/gui/screen_screen/screenPresenter.hpp`
- `TouchGFX/gui/include/gui/screen_screen/screenView.hpp`
- `TouchGFX/gui/src/model/Model.cpp`
- `TouchGFX/gui/src/screen_screen/screenPresenter.cpp`
- `TouchGFX/gui/src/screen_screen/screenView.cpp`
- `TouchGFX/simulator/gcc/Makefile`
- `tests/test_rs485_touchgfx_contract.py`

STM32CubeIDE also regenerated the tracked Debug build metadata and artifacts during the clean build.

## 12. Build Result

- Tool: STM32CubeIDE 2.1.0 managed clean Debug build, followed by a direct rebuild using the same generated makefile and bundled GNU Arm toolchain.
- Result: success, 0 compiler errors, 0 linker errors, and 0 warnings.
- Image size reported by `arm-none-eabi-size`: text 365,582 bytes; data 628 bytes; BSS 28,560 bytes; total 394,770 bytes.

## 13. Final ELF Path

`C:\Users\R.K\STM32CubeIDE\workspace_2.1.0\touch_screen_with_max485_once_v1\Debug\touch_screen_with_max485_once_v1.elf`

## 14. Tests Performed

`python -m unittest discover -s tests -v` ran six passing test groups:

- Exact order and bytes of all eight query frames.
- `0xDB` and `0x11` updates for GPS, WIFI.H, WIFI.L, and D900.
- Power, temperature, VSWR, Online, and fixed frequency mapping.
- Wrong-address and short-packet rejection.
- Online at exactly 10 seconds, Offline after 10 seconds, recovery to Online, and last-value retention.
- Presence of binary/ASCII compatibility functions and preservation of the four names/status strings.
- Git comparison confirming no changes to `.touchgfx` or generated screen base layout files.
- Final ELF scan confirming all eight binary query sequences were compiled into the image.

## 15. Hardware Tests Not Performed

No STM32 board, MAX485 transceiver, amplifier, oscilloscope, logic analyzer, or RS485 terminal was available in this environment. Physical transmission, response timing, bus polarity/termination, and live TouchGFX rendering therefore remain hardware tests.

## 16. Remaining Uncertainties

- The recovered working parser did not validate a response CRC/checksum, so this integration preserves that behavior. A packet is accepted when it has start byte `0x7E`, a supported packet address, a supported command, and enough bytes for that command's documented offsets.
- The receive timeout remains 200 ms from the working blocking implementation. One query is processed per main-loop pass to limit any single UI pause to one receive timeout, but a silent RS485 bus can still delay TouchGFX processing by up to that timeout for each attempted query.
- VSWR `/10` scaling follows the explicit comment in the recovered ILI9488 source. This should be confirmed with one known live VSWR response during hardware validation.

## 17. Exact Working ILI9488 Transaction Sequence

The RS485 module now follows the supplied working `processData()` mechanism directly:

1. Clear ORE, FE, and NE.
2. Call `RS485_SafeTransmit(Par_messages[current_msg], Tx_Size)`.
3. Set EN high, call blocking `HAL_UART_Transmit(..., 100)`, and immediately set EN low.
4. Delay 2 ms.
5. Call blocking receive-to-idle with a 200 ms timeout.
6. Process received bytes only when HAL returns `HAL_OK` and the byte count is nonzero.
7. Clear the receive buffer.
8. Delay 50 ms.
9. Advance `current_msg` modulo eight.

The working header's receive size, `Rx_Size = 31 * 2` (62 bytes), is also preserved. The supplied WIFI.L `0xDB` response is 30 binary bytes and the supplied `0x11` response is 53 binary bytes, so both fit when RealTerm sends actual binary bytes. The ASCII-hex compatibility path remains as in the working code, but binary transmission is the production/test path for the full 53-byte frame.

Verified supplied-frame results:

- Address `0x080A` maps to WIFI.L row 3.
- `0xDB`: raw power `0x01D8` = 472, displayed as `47.2`; temperature `packet[17] = 0x1E`, displayed as `30.0`.
- `0x11`: `packet[19] = 0x0C`, displayed as VSWR `1.20`.

## 18. Layout Confirmation

`git diff --exit-code` returned success for:

- `TouchGFX/touch_screen_with_max485_once_v1.touchgfx`
- `TouchGFX/generated/gui_generated/src/screen_screen/screenViewBase.cpp`
- `TouchGFX/generated/gui_generated/include/gui_generated/screen_screen/screenViewBase.hpp`

No screenshot was generated because the target-only screen was not launched on hardware. The unchanged Designer project and generated base files are the layout verification evidence available in this environment.
