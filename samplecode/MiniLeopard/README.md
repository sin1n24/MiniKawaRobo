# MiniLeopard

[English below](#english)

ミニかわロボのサンプルプログラムです（PlatformIO / ESP32）。
M5AtomS3R を載せる **MiniLPD** も、このプログラムで動きます。

現在のバージョン: **v19**（変更履歴は `src/main.cpp` の先頭にあります）

## できること

| モード | 操縦方法 |
| :--- | :--- |
| ESP-NOW | 自作コントローラー（M5AtomS3）で操縦 |
| BLE | スマートフォンアプリ「[UGOKU Pad](https://ugoku-lab.github.io/ugokupad.html)」または「PawPad」で操縦 |
| L / R コントローラー | M5AtomS3 をコントローラーとして使う（M5AtomS3 のみ） |

本体のボタンを**2回続けて押す**とモードが切り替わり、再起動します。選んだモードは電源を切っても残ります。
MiniLPD（M5AtomS3R）は、押すたびに ESP-NOW と BLE が入れ替わります。初めて書き込んだときは BLE（UGOKU Pad / PawPad）で始まります。

M5AtomS3 / AtomS3R では、起動時にモード名（`UGOKU` / `ESP-NOW` など）が1文字ずつ大きく表示されます。

## 書き込み方

[PlatformIO](https://platformio.org/) を使います。追加ライブラリは自動で入ります。

```bash
pio run -e esp32s3                  # ビルド
pio run -e esp32s3 --target upload  # 書き込み
```

`-e` の後ろは、お使いのボードに合わせて選んでください。

| 環境名 | 対象 |
| :--- | :--- |
| `esp32s3` | **MiniLPD（M5AtomS3R）**、M5AtomS3、AtomS3 Lite、M5Capsule（ESP-NOW のみ）など |
| `esp32c3` | StampC3、StampC3U |
| `esp32_rom4m` | M5Atom、M5StickC などの ESP32（4MB） |
| `esp32_rom16m` | Core2 などの ESP32（16MB・PSRAM あり） |
| `esp32dev` | ESP32 の自作基板 |

M5AtomS3 / AtomS3R で書き込みが始まらないときは、側面のリセットボタンを、緑の LED が点くまで約2秒長押ししてから試してください。

## スマートフォンで操縦する

1. 電源を入れます。`UGOKU` と順番に表示されたら BLE モードです（`ESP-NOW` と出たら、顔が出てから本体のボタンを2回続けて押します）。続いて画面に `MiniKawa-XXXX` と出ます（`XXXX` は機体ごとに違います）。
2. アプリの接続一覧から、同じ名前の機体を選びます。
3. UGOKU Pad では、部品のチャンネルを次のように設定します。

| チャンネル | 動き | 部品の例 |
| :---: | :--- | :--- |
| 1 | 旋回 | ジョイスティックの X |
| 2 | 前後 | ジョイスティックの Y |
| 3 | アーム | スライドバー |

値はまんなか（128）で停止です。接続が切れるとタイヤは停止し、アームは中央に戻ります。

## 表情

画面のある機種では、アプリのボタンで顔が変わります。ボタンを置いて、次のチャンネルを設定してください（オンの値は 1、オフの値は 0）。

| チャンネル | 押している間の表情 |
| :---: | :--- |
| 4 | うれしい |
| 5 | 怒った |
| 6 | 悲しい |
| 7 | 困った |
| 8 | 眠い |

ほかに、接続していないときは眠り、アームを動かすと少しの間だけ怒ります。
ESP-NOW では、コントローラーのトリガーで怒った顔、OK で悲しい顔、NG で困った顔になります。

### 表情をカスタムする

`src/main.cpp` の `faceCommands` を書き換えると、チャンネル・値・表情の組み合わせを変えられます。

```cpp
const FaceCommand faceCommands[] = {
  { 4, 1, Face::Happy },    // ch4 に 1 が届いている間、うれしい顔
  { 5, 1, Face::Angry },
  // …
};
```

使える表情は `Happy` / `Angry` / `Sad` / `Doubt` / `Sleepy` / `Neutral` です。

## サーボのピン（M5AtomS3 / AtomS3R / AtomS3 Lite）

| ピン | 役割 |
| :---: | :--- |
| G5・G6 | 左右のタイヤ（連続回転サーボ） |
| G7 | アーム |
| G8 | アーム（G7 と逆向きに動く） |

ほかの機種のピンは `src/main.cpp` の「Pinout」にあります。

## ライセンス

MIT ライセンスです。v18 まで必要だった UGOKU Pad 用ライブラリは、v19 では不要です（BLE の受信を自前で実装しました）。

---

## English

Sample program for Mini Kawarobo robots (PlatformIO / ESP32).
It also runs on **MiniLPD**, the board that carries an M5AtomS3R.

Current version: **v19** (the change history is at the top of `src/main.cpp`, in Japanese)

### Features

| Mode | How to drive |
| :--- | :--- |
| ESP-NOW | With a home-built controller (M5AtomS3) |
| BLE | With the "[UGOKU Pad](https://ugoku-lab.github.io/ugokupad.html)" or "PawPad" smartphone app |
| L / R controller | Use an M5AtomS3 as the controller (M5AtomS3 only) |

**Double-click** the button on the device to switch modes; it then restarts. The selected mode is kept after power-off.
On MiniLPD (M5AtomS3R), each double-click toggles between ESP-NOW and BLE. A newly flashed board starts in BLE mode (UGOKU Pad / PawPad).

On M5AtomS3 / AtomS3R, the mode name (`UGOKU`, `ESP-NOW`, etc.) is shown in large letters, one at a time, at startup.

### Build and upload

Use [PlatformIO](https://platformio.org/). The required libraries are installed automatically.

```bash
pio run -e esp32s3                  # Build
pio run -e esp32s3 --target upload  # Upload to the board
```

Choose the environment after `-e` for your board.

| Environment | Boards |
| :--- | :--- |
| `esp32s3` | **MiniLPD (M5AtomS3R)**, M5AtomS3, AtomS3 Lite, M5Capsule (ESP-NOW only), etc. |
| `esp32c3` | StampC3, StampC3U |
| `esp32_rom4m` | ESP32 with 4 MB flash, such as M5Atom and M5StickC |
| `esp32_rom16m` | ESP32 with 16 MB flash and PSRAM, such as Core2 |
| `esp32dev` | Custom ESP32 boards |

If uploading to an M5AtomS3 / AtomS3R does not start, hold the reset button on the side for about 2 seconds until the green LED lights up, then try again.

### Driving with a smartphone

1. Turn on the robot. If `UGOKU` appears letter by letter, it is in BLE mode. (If you see `ESP-NOW`, wait for the face and double-click the button.) The name `MiniKawa-XXXX` is then shown; `XXXX` differs for each robot.
2. Select that name in the app's connection list.
3. In UGOKU Pad, set the channels as follows.

| Channel | Action | Example widget |
| :---: | :--- | :--- |
| 1 | Turn | Joystick X |
| 2 | Forward / backward | Joystick Y |
| 3 | Arm | Slider |

The center value (128) means stop. If the connection is lost, the wheels stop and the arm returns to the center.

### Facial expressions

On devices with a screen, buttons in the app change the face. Add buttons and set these channels (on = 1, off = 0).

| Channel | Expression while pressed |
| :---: | :--- |
| 4 | Happy |
| 5 | Angry |
| 6 | Sad |
| 7 | Doubt |
| 8 | Sleepy |

The robot also sleeps while it is not connected, and gets angry for a moment when the arm moves.
In ESP-NOW mode, the controller's trigger shows Angry, OK shows Sad, and NG shows Doubt.

To customize this, edit `faceCommands` in `src/main.cpp`. Each row is `{ channel, value, expression }`, for example `{ 4, 1, Face::Happy }`. Available expressions are `Happy`, `Angry`, `Sad`, `Doubt`, `Sleepy` and `Neutral`.

### Servo pins (M5AtomS3 / AtomS3R / AtomS3 Lite)

| Pin | Role |
| :---: | :--- |
| G5, G6 | Left and right wheels (continuous rotation servos) |
| G7 | Arm |
| G8 | Arm (moves opposite to G7) |

For other boards, see "Pinout" in `src/main.cpp`.

### License

MIT License. The UGOKU Pad library that was required up to v18 is no longer needed in v19, because BLE reception is now implemented in this sample.
