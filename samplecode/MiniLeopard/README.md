# MiniLeopard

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
