# Bundled ESP32 BLE library

Source: https://github.com/espressif/arduino-esp32/tree/1.0.4/libraries/BLE/src

The `.h` and `.cpp` files in this directory are unmodified files from the
Arduino ESP32 **1.0.4** release. `LICENSE.md` is the license from that release.
Retain the copyright and license notices in the source files.

LotusDevkit bundles this version because the KBIDE Arduino ESP32 platform
ships without the BLE C++ headers and implementation. The board's
`context.json` adds this directory to the compiler include paths. KBIDE
recursively compiles the board's `include` directory, including these sources.

Do not replace this with the latest Arduino ESP32 library without checking
compatibility with KBIDE's bundled ESP-IDF SDK and toolchain.
