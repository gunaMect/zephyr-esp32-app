# Zephyr Applications

This folder contains applications maintained outside the upstream Zephyr source tree.

## Repository layout

```text
zephyrproject/
├── zephyr/                     # Upstream Zephyr source
├── modules/                    # West-managed modules
├── apps/
│   ├── boards/                 # Vendor board definitions
│   ├── blinky/                 # Blinky application
│   └── synchronization/        # Thread synchronization application
└── build/                      # Old shared build directory, if present
```

Generated build directories belong inside their application folders. Do not share one build directory between applications.

## ESP32 board

Board identifier:

```text
doit_esp32_devkit_v1/esp32/procpu
```

Board support is maintained outside upstream Zephyr at:

```text
apps/boards/others/doit_esp32_devkit_v1/
```

Each application registers this board root in `CMakeLists.txt` before calling `find_package(Zephyr)`:

```cmake
list(APPEND BOARD_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
```

The board support and application overlay are separate:

- Board DTS, pinctrl, Kconfig, and board metadata: `apps/boards/others/doit_esp32_devkit_v1/`
- Blinky-specific devicetree changes: `apps/blinky/boards/doit_esp32_devkit_v1_procpu.overlay`

## Prerequisites

From the workspace root, activate the Python environment:

```powershell
cd C:\Users\xun1cob\zephyrproject
.venv\Scripts\Activate.ps1
```

Verify West:

```powershell
west --version
west topdir
```

`west topdir` should return:

```text
C:\Users\xun1cob\zephyrproject
```

## Build blinky

Create or rebuild the external application in a dedicated directory:

```powershell
west build -b doit_esp32_devkit_v1/esp32/procpu apps/blinky --build-dir apps/blinky/build --pristine
```

The resulting ELF is:

```text
apps/blinky/build/zephyr/zephyr.elf
```

The ESP32 image is also generated below:

```text
apps/blinky/build/zephyr/
```

Use a plain build for source-only changes:

```powershell
west build --build-dir apps/blinky/build
```

Use `--pristine` after changing:

- The board
- `board.yml`
- Kconfig
- Devicetree
- Devicetree overlays
- `CMakeLists.txt`
- `prj.conf`

## Build synchronization

Use its own dedicated build directory:

```powershell
west build -b doit_esp32_devkit_v1/esp32/procpu apps/synchronization --build-dir apps/synchronization/build --pristine
```

For later source-only changes:

```powershell
west build --build-dir apps/synchronization/build
```

Do not build synchronization in `apps/blinky/build`, and do not build blinky in `apps/synchronization/build`.

## Application overlays

Zephyr automatically uses an overlay from `apps/<application>/boards/` when its filename matches the board and CPU qualifier.

For blinky, the expected filename is:

```text
doit_esp32_devkit_v1_procpu.overlay
```

The board-specific overlay in this workspace is:

```text
apps/blinky/boards/doit_esp32_devkit_v1_procpu.overlay
```

The onboard blue LED is not used for this test configuration. It is tied to GPIO2 and should be treated separately from UART and application testing.

The application overlay defines an external test LED on GPIO4 and uses UART2 for the console:

```dts
/ {
	aliases {
		led0 = &test_led;
	};

	chosen {
		zephyr,console = &uart2;
		zephyr,shell-uart = &uart2;
	};

	leds {
		test_led: test_led {
			gpios = <&gpio0 4 GPIO_ACTIVE_HIGH>;
			label = "External Test LED";
		};
	};
};

&uart2 {
	status = "okay";
	current-speed = <115200>;
};

&uart0 {
	status = "disabled";
};
```

## GPIO and UART ownership

For this board definition:

- UART0 TX: GPIO1
- UART0 RX: GPIO3
- UART2 TX: GPIO17
- UART2 RX: GPIO16
- Board blue LED: GPIO2
- External test LED: GPIO4

UART0 is disabled because the board console is moved to UART2. GPIO1 and GPIO3 are not available as console pins in this configuration. The board blue LED and GPIO2 should not be used for this LED test unless the application is intentionally designed around that pin.

Do not use UART0 and the UART2 console at the same time. The ESP32's built-in USB-UART connection is associated with UART0, so UART2 output requires an external USB-to-UART or USB-to-TTL serial converter connected to GPIO17 and GPIO16.

## Flash blinky

Close any serial terminal that holds the ESP32 COM port before flashing.

```powershell
west flash --build-dir apps/blinky/build
```

Put the ESP32 into bootloader/download mode if the flash runner reports a connection failure.

Flash synchronization:

```powershell
west flash --build-dir apps/synchronization/build
```

## Serial console

The blinky overlay uses UART2 at 115200 baud. It requires an external USB-to-UART or USB-to-TTL serial converter because UART0 is disabled.

Connect the converter as follows:

- ESP32 GPIO17 TX -> converter RX
- ESP32 GPIO16 RX <- converter TX
- ESP32 GND -> converter GND
- Use 3.3 V logic levels; do not apply 5 V directly to the ESP32 pins

If the converter has its own power rail, only connect 3.3 V or 5 V to the ESP32 when the board documentation allows it. Ground must be common.

Find the converter's COM port:

```powershell
Get-CimInstance Win32_SerialPort |
  Select-Object DeviceID, Name, Description
```

Connect with your terminal using:

- Baud: 115200
- Data bits: 8
- Stop bits: 1
- Parity: None
- Flow control: None

For Linux or WSL:

```bash
sudo minicom -D /dev/ttyUSB0 -b 115200
```

For PuTTY, select Serial, enter the ESP32 COM port, and set the speed to 115200.

Exit minicom:

```text
Ctrl+A, X
```

## Common problems

### Board not found

Confirm the board files exist:

```powershell
Test-Path apps/boards/others/doit_esp32_devkit_v1/board.yml
Test-Path apps/boards/others/doit_esp32_devkit_v1/doit_esp32_devkit_v1_procpu.dts
```

Confirm the application CMake file contains `BOARD_ROOT` before `find_package(Zephyr)`:

```cmake
list(APPEND BOARD_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")
```

Then perform a pristine build.

### Build directory belongs to another application

Use the affected application's dedicated build directory:

```powershell
west build -b doit_esp32_devkit_v1/esp32/procpu apps/synchronization `
  --build-dir apps/synchronization/build `
  --pristine
```

### No console output

Check all of the following:

- The ESP32 USB/UART COM port is open.
- The selected speed is 115200.
- The same UART is selected in the devicetree chosen node.
- No other terminal has the COM port open.
- TX and RX are crossed for an external UART adapter.
- GND is shared with an external UART adapter.

### CMake or devicetree changes do not appear

Rebuild pristinely:

```powershell
west build --build-dir apps/blinky/build --pristine
```

### Ccache warning

A warning about Ccache version incompatibility is non-fatal. Zephyr can continue building with the available Ccache or without Ccache.

## Maintenance rules

- Keep upstream Zephyr unchanged for normal development.
- Keep vendor board files under `apps/boards/`.
- Keep application-specific overlay changes under `apps/<application>/boards/`.
- Use one build directory per application.
- Add application build directories to `.gitignore`.
- Use `--pristine` after board, overlay, DTS, or Kconfig changes.
- Test applications again after updating or upgrading Zephyr and module revisions.
