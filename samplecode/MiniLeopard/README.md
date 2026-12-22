# MiniLeopard

[English below](#english)

ミニかわロボのサンプルプログラムです（PlatformIO / ESP32）。

## UGOKU Pad 用ライブラリの入手について

本サンプルは、スマートフォンアプリ「UGOKU Pad」で操縦するために、UGOKU Lab さんが公開しているライブラリを利用しています。

当該ライブラリは **LGPL-3.0** で公開されており、本リポジトリの MIT ライセンスの対象外のため、同梱していません。お手数ですが、以下の配布元から入手してください。

配布元: <https://github.com/UGOKU-Lab/ESP32_Arduino_for_UGOKU_Pad>

次の5ファイルを `src/` に配置するとビルドできます。

- `UGOKU_Pad_Controller.cpp`
- `UGOKU_Pad_Controller.hpp`
- `UGOKU_Pad_define.h`
- `MyServerCallbacks.cpp`
- `MyServerCallbacks.hpp`

ご利用の際は、配布元のライセンス（LGPL-3.0）に従ってください。

## ビルド

```bash
pio run                  # ビルド
pio run --target upload  # 書き込み
```

対象ボードは `platformio.ini` の各環境（`esp32s3` / `esp32c3` / `esp32_rom4m` など）から選択してください。

---

## English

Sample program for Mini Kawarobo robots (PlatformIO / ESP32).

### Getting the UGOKU Pad library

This sample uses a library published by UGOKU Lab so that you can drive the robot from the "UGOKU Pad" smartphone app.

The library is licensed under **LGPL-3.0** and is not covered by this repository's MIT License, so it is not included here. Please download it from its own repository:

<https://github.com/UGOKU-Lab/ESP32_Arduino_for_UGOKU_Pad>

Place these five files in `src/`, and the project will build:

- `UGOKU_Pad_Controller.cpp`
- `UGOKU_Pad_Controller.hpp`
- `UGOKU_Pad_define.h`
- `MyServerCallbacks.cpp`
- `MyServerCallbacks.hpp`

Please follow the library's license (LGPL-3.0) when using it.

### Build

```bash
pio run                  # Build
pio run --target upload  # Upload to the board
```

Choose the environment for your board in `platformio.ini` (`esp32s3`, `esp32c3`, `esp32_rom4m`, etc.).
