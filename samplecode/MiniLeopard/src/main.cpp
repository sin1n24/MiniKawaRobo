/* © 2024 sin1 Released under the MIT license https://opensource.org/licenses/mit-license.php

v08:ESP-NOW検証FW互換から移植、10回連続送信とDeepSleep削除、A短押しでBAT問合せ
v09:BTN_FLAG実装、MACアドレス保存実装
v10:MACアドレス登録用ENQとACK実装、A長押しで登録→再起動
v11:デフォルトrecv_mode = false、2度押しで切替→再起動、trueでA短押しでサーボ動作確認
v12:blynk,flex,matrix-led追加、他モードにもdeadband拡張、AtomS3でBLE非コンパイル、
v13:Avator追加、matrix逆向き追加
v14:matrix表示中スキップ対応、board非対応モードスキップ、AtomLite対応、AtomS3でDot表示
v15:AtomS3R追加(Sv専用)、カメラは未達
v16:Julesで軽めのリファクタリング。
v17:コントローラーにL/R追加。ボタン操作を表情のみに変更。MODE_BLYNC削除。
v18:ニュートラル変更、UGOKUでデッドバンド削除＆Avotor追加
v19:UGOKU Pad / PawPad 共通のBLE受信を自前実装（UGOKUライブラリ不要）、BLE名を機体ごとに MiniKawa-XXXX（MAC下4桁）、
    BLE切断で停止＋切断判定を短くするよう要求、AtomS3RのESP-NOW固定を解除（BLEも可）、AtomS3 Lite のLED表示、
    使っていないBlynkを削除、getStick()の配列範囲外読み込み修正、
    AtomS3Rでもモード名を大きなドット文字で表示、最初のモードをUGOKU Pad / PawPad（BLE）に変更、
    アプリのボタン（ch4〜8）で表情を変更（faceCommands で変えられる）、未接続のときは眠る
TODO:LPD32PCBとの統合
*/
char version[8] = "v19";

#include <M5unified.h>
#include <esp_now.h>
#include <WiFi.h>
#include "FS.h"
#include "SPIFFS.h"
#include "fcled.h"

// Forward declarations for setup and loop helpers
void setupFlex();
void setupEspNow();
void loopFlex();
void loopEspNowRobot();
void loopEspNowController();

#include <Adafruit_NeoPixel.h>

// --- Constants ---

// -- Hardware --
constexpr int NEOPIXEL_PIN = 27;
constexpr int NEOPIXEL_COUNT = 25;
constexpr float ADC_MAX_VALUE = 4095.0f;

// -- Pinout --
// M5AtomS3 Controller Pins
constexpr int ATOM_S3_STICK_H_PIN = 8;
constexpr int ATOM_S3_STICK_V_PIN = 7;
constexpr int ATOM_S3_STICK_SW_PIN = 6;
constexpr int ATOM_S3_TRG_SW_PIN = 5;
constexpr int ATOM_S3_OK_SW_PIN = 38;
constexpr int ATOM_S3_NG_SW_PIN = 39;

// M5Atom Controller Pins
constexpr int ATOM_STICK_H_PIN = 25;
constexpr int ATOM_STICK_V_PIN = 33;
constexpr int ATOM_STICK_SW_PIN = 19;
constexpr int ATOM_TRG_SW_PIN = 22;
constexpr int ATOM_OK_SW_PIN = 21;
constexpr int ATOM_NG_SW_PIN = 25; // Note: Same as STICK_H

// LPD32PCB Servo Pins
constexpr int LPD32_SERVO_PIN1 = 19;
constexpr int LPD32_SERVO_PIN2 = 17;
constexpr int LPD32_SERVO_PIN3 = 18;
constexpr int LPD32_SERVO_PIN4 = 13;

// M5Capsule Servo Pins
constexpr int CAPSULE_SERVO_PIN1 = 9;
constexpr int CAPSULE_SERVO_PIN2 = 7;
constexpr int CAPSULE_SERVO_PIN3 = 5;
constexpr int CAPSULE_SERVO_PIN4 = 3;
constexpr int CAPSULE_SERVO_PIN5 = 1;

// M5Atom Servo Pins
constexpr int ATOM_SERVO_PIN1 = 22;
constexpr int ATOM_SERVO_PIN2 = 19;
constexpr int ATOM_SERVO_PIN3 = 23;
constexpr int ATOM_SERVO_PIN4 = 33;

// M5AtomS3 Family Servo Pins
constexpr int ATOMS3_SERVO_PIN1 = 5;
constexpr int ATOMS3_SERVO_PIN2 = 6;
constexpr int ATOMS3_SERVO_PIN3 = 7;
constexpr int ATOMS3_SERVO_PIN4 = 8;

// M5StickC Servo Pins
constexpr int STICKC_SERVO_PIN1 = 0;
constexpr int STICKC_SERVO_PIN2 = 26;

// M5StickCPlus Servo Pins
constexpr int STICKCPLUS_SERVO_PIN1 = 0;
constexpr int STICKCPLUS_SERVO_PIN2 = 25;
constexpr int STICKCPLUS_SERVO_PIN3 = 26;

// -- Logic & Control --
constexpr float JOYSTICK_DEADBAND = 0.1f;
constexpr char JOYSTICK_LOG_SIZE = 10;
constexpr int MAX_SPEED = 60;
constexpr int MAX_ANGLE = 80;
constexpr int ARM_TRIM_SCALE = 120;
constexpr int RECENT_RECV_TIMEOUT_MS = 200;
constexpr int BUTTON_PRESS_DURATION_MS = 200;
constexpr int FLEX_CONTROLLER_CENTER_VAL = 128;
constexpr int ATOMS3LITE_LED_PIN = 35;  // AtomS3 Lite の RGB LED
constexpr int RESTART_DELAY_MS = 100;
constexpr int SERVO_OFFSET = 90;

// Servo angles
constexpr int SERVO_ARM_ANGLE_TRIGGER = -70;
constexpr int SERVO_ARM_TRIM = 30;

// -- Display & UI --
constexpr int DISPLAY_CURSOR_Y_START = 24;
constexpr int FONT_ASCII_START = 27;
constexpr int FONT_ASCII_END = 127;
constexpr int FONT_BYTES_PER_CHAR = 5;
constexpr int MATRIX_SHIFT = 15;
constexpr int MATRIX_STEP = 25;
constexpr int MATRIX_RADIUS = 8;
constexpr uint32_t COLOR_GREEN = 0x008000;
constexpr uint32_t COLOR_MAGENTA = 0x800080;
constexpr uint32_t COLOR_BLUE = 0x0000FF;
constexpr uint32_t COLOR_WHITE = 0xFFFFFF;
constexpr int MATRIX_CHAR_DELAY_MS_NORMAL = 200;
constexpr int MATRIX_CHAR_DELAY_MS_FAST = 120;

bool lefty;

// -- Protocol --
uint8_t ESP_NOW_BROADCAST_ADDR[] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };

Adafruit_NeoPixel strip = Adafruit_NeoPixel(NEOPIXEL_COUNT, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);

const uint8_t FONTDATA[500] = {0x0A, 0x0A, 0x00, 0x11, 0x0E,   0x00, 0x0A, 0x00, 0x11, 0x0E,   0x0A, 0x0A, 0x00, 0x11, 0x0E,   0x00, 0x0A, 0x00, 0x11, 0x0E,   0x0, 0x0, 0x0, 0x0, 0x5,  
  0x0, 0x0, 0x0, 0x0, 0x0, 0x8, 0x8, 0x8, 0x0, 0x8, 0xa, 0x4a, 0x40, 0x0, 0x0, 0xa, 0x5f, 0xea, 0x5f, 0xea, 0xe, 0xd9, 0x2e, 0xd3, 0x6e, 0x19, 0x32, 0x44, 0x89, 0x33, 0xc, 0x92, 0x4c, 0x92, 0x4d, 0x8, 0x8, 0x0, 0x0, 0x0, 0x4, 0x88, 0x8, 0x8, 0x4, 0x8, 0x4, 0x84, 0x84, 0x88, 0x0, 0xa, 0x44, 0x8a, 0x40, 0x0, 0x4, 0x8e, 0xc4, 0x80, 0x0, 0x0, 0x0, 0x4, 0x88, 0x0, 0x0, 0xe, 0xc0, 0x0, 0x0, 0x0, 0x0, 0x8, 0x0, 0x1, 0x22, 0x44, 0x88, 0x10, 0xc, 0x92, 0x52, 0x52, 0x4c, 0x4, 0x8c, 0x84, 0x84, 0x8e, 0x1c, 0x82, 0x4c, 0x90, 0x1e, 0x1e, 0xc2, 0x44, 0x92, 0x4c, 0x6, 0xca, 0x52, 0x5f, 0xe2, 0x1f, 0xf0, 0x1e, 0xc1, 0x3e, 0x2, 0x44, 0x8e, 0xd1, 0x2e, 0x1f, 0xe2, 0x44, 0x88, 0x10, 0xe, 0xd1, 0x2e, 0xd1, 0x2e, 0xe, 0xd1, 0x2e, 0xc4, 0x88, 0x0, 0x8, 0x0, 0x8, 0x0, 0x0, 0x4, 0x80, 0x4, 0x88, 0x2, 0x44, 0x88, 0x4, 0x82, 0x0, 0xe, 0xc0, 0xe, 0xc0, 0x8, 0x4, 0x82, 0x44, 0x88, 0xe, 0xd1, 0x26, 0xc0, 0x4, 0xe, 0xd1, 0x35, 0xb3, 0x6c, 0xc, 0x92, 0x5e, 0xd2, 0x52, 0x1c, 0x92, 0x5c, 0x92, 0x5c, 0xe, 0xd0, 0x10, 0x10, 0xe, 0x1c, 0x92, 0x52, 0x52, 0x5c, 0x1e, 0xd0, 0x1c, 0x90, 0x1e, 0x1e, 0xd0, 0x1c, 0x90, 0x10, 0xe, 0xd0, 0x13, 0x71, 0x2e, 0x12, 0x52, 0x5e, 0xd2, 0x52, 0x1c, 0x88, 0x8, 0x8, 0x1c, 0x1f, 0xe2, 0x42, 0x52, 0x4c, 0x12, 0x54, 0x98, 0x14, 0x92, 0x10, 0x10, 0x10, 0x10, 0x1e, 0x11, 0x3b, 0x75, 0xb1, 0x31, 0x11, 0x39, 0x35, 0xb3, 0x71, 0xc, 0x92, 0x52, 0x52, 0x4c, 0x1c, 0x92, 0x5c, 0x90, 0x10, 0xc, 0x92, 0x52, 0x4c, 0x86, 0x1c, 0x92, 0x5c, 0x92, 0x51, 0xe, 0xd0, 0xc, 0x82, 0x5c, 0x1f, 0xe4, 0x84, 0x84, 0x84, 0x12, 0x52, 0x52, 0x52, 0x4c, 0x11, 0x31, 0x31, 0x2a, 0x44, 0x11, 0x31, 0x35, 0xbb, 0x71, 0x12, 0x52, 0x4c, 0x92, 0x52, 0x11, 0x2a, 0x44, 0x84, 0x84, 0x1e, 0xc4, 0x88, 0x10, 0x1e, 0xe, 0xc8, 0x8, 0x8, 0xe, 0x10, 0x8, 0x4, 0x82, 0x41, 0xe, 0xc2, 0x42, 0x42, 0x4e, 0x4, 0x8a, 0x40, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1f, 0x8, 0x4, 0x80, 0x0, 0x0, 0x0, 0xe, 0xd2, 0x52, 0x4f, 0x10, 0x10, 0x1c, 0x92, 0x5c, 0x0, 0xe, 0xd0, 0x10, 0xe, 0x2, 0x42, 0x4e, 0xd2, 0x4e, 0xc, 0x92, 0x5c, 0x90, 0xe, 0x6, 0xc8, 0x1c, 0x88, 0x8, 0xe, 0xd2, 0x4e, 0xc2, 0x4c, 0x10, 0x10, 0x1c, 0x92, 0x52, 0x8, 0x0, 0x8, 0x8, 0x8, 0x2, 0x40, 0x2, 0x42, 0x4c, 0x10, 0x14, 0x98, 0x14, 0x92, 0x8, 0x8, 0x8, 0x8, 0x6, 0x0, 0x1b, 0x75, 0xb1, 0x31, 0x0, 0x1c, 0x92, 0x52, 0x52, 0x0, 0xc, 0x92, 0x52, 0x4c, 0x0, 0x1c, 0x92, 0x5c, 0x90, 0x0, 0xe, 0xd2, 0x4e, 0xc2, 0x0, 0xe, 0xd0, 0x10, 0x10, 0x0, 0x6, 0xc8, 0x4, 0x98, 0x8, 0x8, 0xe, 0xc8, 0x7, 0x0, 0x12, 0x52, 0x52, 0x4f, 0x0, 0x11, 0x31, 0x2a, 0x44, 0x0, 0x11, 0x31, 0x35, 0xbb, 0x0, 0x12, 0x4c, 0x8c, 0x92, 0x0, 0x11, 0x2a, 0x44, 0x98, 0x0, 0x1e, 0xc4, 0x88, 0x1e, 0x6, 0xc4, 0x8c, 0x84, 0x86, 0x8, 0x8, 0x8, 0x8, 0x8, 0x18, 0x8, 0xc, 0x88, 0x18, 0x0, 0x0, 0xc, 0x83, 0x60};

bool matrix_inv = false;
bool gen2 = false;
bool fwd_inv = true;

void setRecvMode();


#include <Avatar.h>
m5avatar::Avatar avatar;
bool avatarOn = false;

// 画面のある機種か（AtomS3 Lite・ATOM Matrix などは画面なし）
bool hasLcd()
{
  if( M5.getBoard() == m5::board_t::board_M5AtomS3Lite ) return false;
  return M5.Display.width() > 0 && M5.Display.height() > 0;
}

// モード名を大きなドット文字で出す LCD か（128x128 の AtomS3 / AtomS3R）
bool isDotLcd()
{
  return M5.getBoard() == m5::board_t::board_M5AtomS3 || M5.getBoard() == m5::board_t::board_M5AtomS3R;
}

// AtomS3 Lite の RGB LED（画面のかわりにモードの色を出す）
void liteLed(uint32_t color)
{
  if( M5.getBoard() != m5::board_t::board_M5AtomS3Lite ) return;
  neopixelWrite(ATOMS3LITE_LED_PIN, (color >> 16) & 0xff, (color >> 8) & 0xff, color & 0xff);
}

void setupAvatar()
{
  if( !hasLcd() ) return;
  avatarOn = true;
  M5.Display.setRotation(2);
  avatar.setScale(0.4);
  avatar.setPosition(-56, -96);
  avatar.init();
}
// 表情の種類: Happy, Angry, Sad, Doubt, Sleepy, Neutral
using Face = m5avatar::Expression;

// ---- アプリのコマンドで変わる表情（ここを書き換えてカスタムできます）----
// { チャンネル, 値, 表情 }: そのチャンネルにこの値が届いている間、表情が変わる。上の行ほど優先
// UGOKU Pad / PawPad のボタンは、押している間 1、離すと 0 を送る（ch1〜3 は操縦で使用中）
// 1つのチャンネルで値を分けることもできる。例: { 4, 1, Face::Happy }, { 4, 2, Face::Angry },
struct FaceCommand { uint8_t ch; uint8_t value; Face face; };
const FaceCommand faceCommands[] = {
  { 4, 1, Face::Happy },    // うれしい
  { 5, 1, Face::Angry },    // 怒った
  { 6, 1, Face::Sad },      // 悲しい
  { 7, 1, Face::Doubt },    // 困った
  { 8, 1, Face::Sleepy },   // 眠い
};

constexpr int FACE_NONE = -1;                       // 表情のコマンドなし
constexpr int FACE_ARM_STEP = 8;                    // アームがこれだけ動いたら怒る（サーボ角度）
constexpr unsigned long FACE_ARM_HOLD_MS = 800;     // アームで怒った顔を続ける時間
constexpr unsigned long FACE_COMMAND_MIN_MS = 500;  // ボタンを短く押しても、この時間は表情を見せる
constexpr unsigned long FACE_LOST_MS = 1000;        // ESP-NOW が途切れてから眠るまで
volatile int buttonFace = FACE_NONE;                // ESP-NOW コントローラーのボタンで決まる表情

// linked: 操縦側とつながっているか / armPos: アームの角度 / command: コマンドで決まる表情（なければ FACE_NONE）
void updateFace(bool linked, int armPos, int command)
{
  static Face shown = Face::Neutral;
  static int lastCommand = FACE_NONE, armRef = 0;
  static unsigned long commandAt = 0, armAt = 0;
  static bool armMoved = false;
  if( !avatarOn ) return;

  unsigned long now = millis();
  if( command != FACE_NONE ) { lastCommand = command; commandAt = now; }
  else if( now - commandAt >= FACE_COMMAND_MIN_MS ) lastCommand = FACE_NONE;

  // スライドバーは手を離しても位置が残るので、位置ではなく「動いたか」で見る
  if( abs(armPos - armRef) >= FACE_ARM_STEP ) { armRef = armPos; armAt = now; armMoved = true; }
  else if( now - armAt >= FACE_ARM_HOLD_MS ) armMoved = false;
  if( !linked ) { lastCommand = FACE_NONE; armMoved = false; }

  Face want = Face::Neutral;
  if( !linked )                       want = Face::Sleepy;       // 未接続・切断
  else if( lastCommand != FACE_NONE ) want = (Face)lastCommand;  // アプリやコントローラーのボタン
  else if( armMoved )                 want = Face::Angry;        // アームを動かした
  if( want != shown ) { shown = want; avatar.setExpression(shown); }
}


void draw_matrix(const char str, uint32_t color, uint32_t bColor)
{
  if(str < FONT_ASCII_START || str > FONT_ASCII_END){
    Serial.println("Char range Error...");
    return;
  }
  uint8_t R  = color >> 16;
  uint8_t G  = (color >> 8) & 0xff;
  uint8_t B  = color & 0xff;
  uint8_t Rb  = bColor >> 16;
  uint8_t Gb  = (bColor >> 8) & 0xff;
  uint8_t Bb  = bColor & 0xff;    
  int start = ((int)str - FONT_ASCII_START) * FONT_BYTES_PER_CHAR;
  
  for (int row = 0 ; row < 5 ; row++){
    for (int i = 0; i < 5; i++){ 
      if(( FONTDATA[ start + row ] & (1 << abs(i-4))) != 0)
      {
        if(isDotLcd()) M5.Display.fillCircle(MATRIX_SHIFT+(matrix_inv?4-i:i)*MATRIX_STEP, MATRIX_SHIFT+(matrix_inv?4-row:row)*MATRIX_STEP, MATRIX_RADIUS, color);
        else strip.setPixelColor((matrix_inv?4-row:row) * 5 + (matrix_inv?4-i:i), strip.Color(R, G, B));
      }
      else
      {
        if(isDotLcd()) M5.Display.fillCircle(MATRIX_SHIFT+(matrix_inv?4-i:i)*MATRIX_STEP, MATRIX_SHIFT+(matrix_inv?4-row:row)*MATRIX_STEP, MATRIX_RADIUS, bColor); 
        else strip.setPixelColor((matrix_inv?4-row:row) * 5 + (matrix_inv?4-i:i), strip.Color(Rb, Gb, Bb));
      }
    }
  }
    if( M5.getBoard() == m5::board_t::board_M5Atom )  strip.show();
  //参考：https://pointofviewpoint.linclip.com/archives/3173
}

void draw_matrix_str(String str, uint delay_ms, uint32_t color, uint32_t bColor )
{
  for(int i=0;i<str.length();i++)
  {
    draw_matrix(str.charAt(i), color, bColor );
    if( i != str.length()-1 ) delay(delay_ms);
    M5.update();
    if(M5.BtnA.wasClicked()) setRecvMode();
  }
}

// ---- BLE（UGOKU Pad / PawPad 共通。どちらも同じ通信方式なので区別しない）----
// 1パケット19バイト: (チャンネル, 値) × 9組 ＋ XORチェックサム。空き枠・未使用は 0xFF
// アプリは「値が変わったチャンネルだけ」を送るので、無受信の時間では止めない（押しっぱなしが止まるため）。
// 止めるのは切断されたとき。切断判定（supervision timeout）を短くするようスマホに要求する。
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLE2902.h>
#include <esp_mac.h>
static const char *BLE_SERVICE_UUID = "4fafc201-1fb5-459e-8fcc-c5c9c331914b";
static const char *BLE_CHARACTERISTIC_UUID = "beb5483e-36e1-4688-b7f5-ea07361b26a8";
constexpr uint16_t BLE_SUPERVISION_TIMEOUT_10MS = 50;  // 切断判定 500ms を要求（受け入れるかはスマホ次第）

volatile uint8_t bleCh[256];       // チャンネルごとの最新値（0xFF = まだ来ていない）
volatile bool isConnected = false;
char bleName[24] = "";

class PadCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *ch) override {
    std::string raw = ch->getValue();
    if( raw.length() != 19 ) return;
    uint8_t cs = 0;
    for( int i=0; i<18; i++ ) cs ^= (uint8_t)raw[i];
    if( cs != (uint8_t)raw[18] ) return;
    for( int i=0; i<9; i++ ){
      uint8_t c = raw[2*i], v = raw[2*i+1];
      if( c != 0xFF && v != 0xFF ) bleCh[c] = v;
    }
  }
};

void onDeviceConnect();
void onDeviceDisconnect();

class PadServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *server, esp_ble_gatts_cb_param_t *param) override {
    // 接続間隔 7.5〜20ms・遅延0・切断判定 500ms を要求する
    server->updateConnParams(param->connect.remote_bda, 6, 16, 0, BLE_SUPERVISION_TIMEOUT_10MS);
    onDeviceConnect();
  }
  void onDisconnect(BLEServer *) override {
    onDeviceDisconnect();
    BLEDevice::startAdvertising();  // すぐ次の接続を待つ
  }
};

void startBle()
{
  for( int i=0; i<256; i++ ) bleCh[i] = 0xFF;
  uint8_t mac[6];
  esp_read_mac(mac, ESP_MAC_BT);
  snprintf(bleName, sizeof(bleName), "MiniKawa-%02X%02X", mac[4], mac[5]);

  BLEDevice::init(bleName);
  BLEServer *server = BLEDevice::createServer();
  server->setCallbacks(new PadServerCallbacks());
  BLEService *service = server->createService(BLE_SERVICE_UUID);
  BLECharacteristic *ch = service->createCharacteristic(BLE_CHARACTERISTIC_UUID,
      BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE |
      BLECharacteristic::PROPERTY_WRITE_NR | BLECharacteristic::PROPERTY_NOTIFY);
  ch->addDescriptor(new BLE2902());
  ch->setCallbacks(new PadCallbacks());
  service->start();
  BLEAdvertising *adv = BLEDevice::getAdvertising();
  adv->addServiceUUID(BLE_SERVICE_UUID);
  adv->setScanResponse(true);
  BLEDevice::startAdvertising();
  Serial.printf("[BLE] %s\n", bleName);
}

ulong old_rev_time;
File  macFile, iniFile;
const char *macFileName = "/mac.txt", *iniFileName = "/param.ini";

enum{MODE_LCONTROL, MODE_RCONTROL, MODE_ESPNOW, MODE_FLEX, MODE_LIM};
byte comm_mode;
esp_now_peer_info_t slave;

byte STICK_H, STICK_V, STICK_SW, TRG_SW, OK_SW, NG_SW;

float deadband = JOYSTICK_DEADBAND;
const char cnt_max = JOYSTICK_LOG_SIZE;
int max_speed = MAX_SPEED;
int max_angle = MAX_ANGLE;

float joy_h, joy_v, joy_w, joy_t;
float joy_h_sum, joy_v_sum, joy_w_sum, joy_t_sum;
char cnt=0;
float joy_h_log[cnt_max], joy_v_log[cnt_max], joy_t_log[cnt_max], joy_w_log[cnt_max];

int left, right, mp3, light, arm, trim, bat = 0;

float deadbanded( float dbd, float band )
{
  if( dbd < band && dbd > -band ) dbd = 0;
  else if( dbd > 0 ) dbd -= band;
  else dbd += band;

  return dbd;
}

// Reads joystick values, applies a moving average filter, and calculates motor/servo outputs.
void getStick()
{
  // Normalize joystick values from 0-4095 to -1.0 to 1.0
  joy_h_log[cnt] = 1.0f - 2.0f*analogRead(STICK_H)/ADC_MAX_VALUE, joy_v_log[cnt] =  1.0f - 2.0f*analogRead(STICK_V)/ADC_MAX_VALUE;
  if(gen2) {
    joy_t_log[cnt] = 1.0f - 2.0f*analogRead(TRG_SW)/ADC_MAX_VALUE;
    joy_w_log[cnt] = 1.0f - 2.0f*analogRead(STICK_SW)/ADC_MAX_VALUE;
  }

  // Use a circular buffer for the moving average
  if( ++cnt >= cnt_max ) cnt = 0;

  // Sum the values in the log for averaging
  for( int i=0; i<cnt_max; i++ ){ joy_h_sum += joy_h_log[i]; joy_v_sum += joy_v_log[i]; joy_w_sum += joy_w_log[i]; joy_t_sum += joy_t_log[i]; }

  // Calculate the average and apply a deadband to prevent drift
  joy_h = (lefty?-1:1) * deadbanded( joy_h_sum / cnt_max, deadband );
  joy_v = (lefty?-1:1) * deadbanded( joy_v_sum / cnt_max, deadband );
  joy_w = (lefty?-1:1) * deadbanded( joy_w_sum / cnt_max, deadband/10 );
  joy_t = (lefty?-1:1) * deadbanded( joy_t_sum / cnt_max, deadband/10 );
  joy_h_sum = joy_v_sum = joy_w_sum = joy_t_sum = 0;
  
  // Calculate motor speeds for differential drive (tank-like) steering
  left = - max_speed * (joy_v - joy_h);
  right = max_speed * (joy_v + joy_h);
  // Scale other joystick values for arm and trim control
  if(gen2) {
    arm = ARM_TRIM_SCALE * joy_t;
    trim = ARM_TRIM_SCALE * joy_w;
  }
}

void dispStick()
{
  M5.Display.startWrite();
  M5.Display.setCursor(0, DISPLAY_CURSOR_Y_START);

  if( !M5.BtnA.isPressed() ) M5.Display.println("LCD_SW :  "); else M5.Display.println("LCD_SW : X");
  if( digitalRead(OK_SW) ) M5.Display.println(" OK_SW :  "); else M5.Display.println(" OK_SW : X");
  if( digitalRead(NG_SW) ) M5.Display.println(" NG_SW :  "); else M5.Display.println(" NG_SW : X");
  if( gen2 )
  {
    M5.Display.printf("\nJOY_W %4d   \nJOY_T %4d   \n", (int)(joy_w*1000), (int)(joy_t*1000) );
  }else{
    if( digitalRead(STICK_SW) ) M5.Display.println("JOY_SW :  "); else M5.Display.println("JOY_SW : X");
    if( digitalRead(TRG_SW) ) M5.Display.println("TRG_SW :  "); else M5.Display.println("TRG_SW : X");
  }
  M5.Display.printf("\nJOY_H %3d%%\nJOY_V %3d%%   Bat:%d", left, right, bat );

  M5.Display.endWrite();
}

void initController()
{
  if( M5.getBoard() == m5::board_t::board_M5AtomS3 )
  {
    STICK_H = ATOM_S3_STICK_H_PIN, STICK_V = ATOM_S3_STICK_V_PIN, STICK_SW = ATOM_S3_STICK_SW_PIN, TRG_SW = ATOM_S3_TRG_SW_PIN, OK_SW = ATOM_S3_OK_SW_PIN, NG_SW = ATOM_S3_NG_SW_PIN;
    pinMode(STICK_V, ANALOG);
    pinMode(STICK_H, ANALOG);
    pinMode(OK_SW, INPUT_PULLUP);
    pinMode(NG_SW, INPUT_PULLUP);
    pinMode(STICK_SW, gen2?ANALOG:INPUT_PULLUP);
    pinMode(TRG_SW, gen2?ANALOG:INPUT_PULLUP);
  }
  else if( M5.getBoard() == m5::board_t::board_M5Atom )
  {
    STICK_H = ATOM_STICK_H_PIN, STICK_V = ATOM_STICK_V_PIN, STICK_SW = ATOM_STICK_SW_PIN, TRG_SW = ATOM_TRG_SW_PIN, OK_SW = ATOM_OK_SW_PIN, NG_SW = ATOM_NG_SW_PIN;
    pinMode(STICK_V, ANALOG);
    pinMode(STICK_H, ANALOG);
    pinMode(OK_SW, INPUT_PULLUP);
    //pinMode(NG_SW, INPUT_PULLUP);
    pinMode(STICK_SW, gen2?ANALOG:INPUT_PULLUP);
    pinMode(TRG_SW, gen2?ANALOG:INPUT_PULLUP);
  }
}


enum { FLAG_BTN_A, FLAG_SW_OK, FLAG_SW_NG, FLAG_STICK, FLAG_TRGR, FLAG_SW_MAX };
enum { DATA_LEFT, DATA_RIGHT, DATA_BTN };
// const unsigned int BTN_A_FLAG = (1 << 0); // 0000 0000 0000 0001
// const unsigned int SW_OK_FLAG = (1 << 1); // 0000 0000 0000 0010
// const unsigned int SW_NG_FLAG = (1 << 2); // 0000 0000 0000 0100
// const unsigned int STICK_FLAG = (1 << 3); // 0000 0000 0000 1000
// const unsigned int TRGR_FLAG  = (1 << 4); // 0000 0000 0001 0000

void sendData()
{
  uint8_t data[5] = {(uint8_t)(left+SERVO_OFFSET), (uint8_t)(right+SERVO_OFFSET), 0, (uint8_t)(arm+SERVO_OFFSET), (uint8_t)(trim+SERVO_OFFSET)};
  data[DATA_BTN] = M5.BtnA.isPressed() + (!digitalRead(OK_SW) << FLAG_SW_OK) + (!digitalRead(NG_SW) << FLAG_SW_NG) + (!digitalRead(STICK_SW) << FLAG_STICK) + (!digitalRead(TRG_SW) << FLAG_TRGR);
  Serial.printf("data[%d]  [%d][%d][%d]\n", data[DATA_BTN], data[DATA_BTN]&FLAG_BTN_A, data[DATA_BTN]&(1<<FLAG_SW_OK) , data[DATA_BTN]&(1<<FLAG_SW_NG) );
  esp_now_send(slave.peer_addr, data, sizeof(data));
}

void sendBat()
{
  uint8_t data[3] = {'B', 'A', 'T'};
  esp_now_send(slave.peer_addr, data, sizeof(data));
}
void sendACK()
{
  uint8_t data[3] = {'A', 'C', 'K'};
  esp_now_send(slave.peer_addr, data, sizeof(data));
}

void sendENQ()
{
  uint8_t data[3] = {'E', 'N', 'Q'};
  esp_now_send(slave.peer_addr, data, sizeof(data));
}

void setRecvMode()
{
  iniFile = SPIFFS.open(iniFileName, FILE_WRITE);
  if( ++comm_mode >= MODE_LIM ) comm_mode = 0;
  iniFile.write(comm_mode);
  iniFile.close();
  SPIFFS.remove(macFileName);
  
  if( M5.getBoard() == m5::board_t::board_M5Atom || M5.getBoard() == m5::board_t::board_M5AtomS3 )
  for (int i=0; i < 5; i++)
  {
    for (int row = 0 ; row < 5 ; row++)   
    if( M5.getBoard() == m5::board_t::board_M5Atom ) strip.setPixelColor((row) * 5 + i, 0);
    else M5.Display.fillCircle(MATRIX_SHIFT+(matrix_inv?4-i:i)*MATRIX_STEP, MATRIX_SHIFT+(matrix_inv?4-row:row)*MATRIX_STEP, MATRIX_RADIUS, 0);
    
    if( M5.getBoard() == m5::board_t::board_M5Atom )   strip.show();
    delay(RESTART_DELAY_MS);
  }  
  esp_restart();
}

int servo_left, servo_right, servo_arm, trim_arm;
bool old_sw_ok, mode_arm = false;


enum { LEDC_CH_1=0, LEDC_CH_2, LEDC_CH_3, LEDC_CH_4, LEDC_CH_5};

byte SERVO_PIN1, SERVO_PIN2, SERVO_PIN3, SERVO_PIN4, SERVO_PIN5;
bool servo1_enable, servo2_enable, servo3_enable, servo4_enable, servo5_enable;

#define LEDC_TIMER_BIT 10   //LEDCのPWMタイマーの精度設定
#define LEDC_SERVO_FREQ 50   //サーボ信号の１サイクル　50Hz:20ms futaba71Hz:14ms

#define SERVO_MIN_WIDTH_MS 26//41//26
#define SERVO_MAX_WIDTH_MS 125//113//123

void onDeviceConnect() {
  Serial.println("Device connected!");
  isConnected = true;
}

void onDeviceDisconnect() {
  Serial.println("Device disconnected!");
  isConnected = false;
  // 切断したら止める（電波切れ・アプリ終了）。次の接続で古い値を使わないよう受信値も消す
  for( int i=0; i<256; i++ ) bleCh[i] = 0xFF;
  servo_left = servo_right = servo_arm = 0;
}

void initServo()
{
  if( M5.getBoard() == m5::board_t::board_unknown ) //LPD32PCB = board_M5Atom? chech PowerIC?
  {
    servo1_enable = true, servo2_enable = true, servo3_enable = true, servo4_enable = true, servo5_enable = false;
    SERVO_PIN1 = LPD32_SERVO_PIN1, SERVO_PIN2 = LPD32_SERVO_PIN2, SERVO_PIN3 = LPD32_SERVO_PIN3, SERVO_PIN4 = LPD32_SERVO_PIN4;
  }
  else if( M5.getBoard() == m5::board_t::board_M5Capsule ) 
  {
    servo1_enable = true, servo2_enable = true, servo3_enable = true, servo4_enable = true, servo5_enable = true;
    SERVO_PIN1 = CAPSULE_SERVO_PIN1, SERVO_PIN2 = CAPSULE_SERVO_PIN2, SERVO_PIN3 = CAPSULE_SERVO_PIN3, SERVO_PIN4 = CAPSULE_SERVO_PIN4, SERVO_PIN5 = CAPSULE_SERVO_PIN5;
  }
  else if( M5.getBoard() == m5::board_t::board_M5Atom ) 
  {
    servo1_enable = true, servo2_enable = true, servo3_enable = true, servo4_enable = true, servo5_enable = false;
    SERVO_PIN1 = ATOM_SERVO_PIN1, SERVO_PIN2 = ATOM_SERVO_PIN2, SERVO_PIN3 = ATOM_SERVO_PIN3, SERVO_PIN4 = ATOM_SERVO_PIN4;
  }
  else if( M5.getBoard() == m5::board_t::board_M5AtomS3 || M5.getBoard() == m5::board_t::board_M5AtomS3Lite || M5.getBoard() == m5::board_t::board_M5AtomS3R ) 
  {
    servo1_enable = true, servo2_enable = true, servo3_enable = true, servo4_enable = true, servo5_enable = false;
    SERVO_PIN1 = ATOMS3_SERVO_PIN1, SERVO_PIN2 = ATOMS3_SERVO_PIN2, SERVO_PIN3 = ATOMS3_SERVO_PIN3, SERVO_PIN4 = ATOMS3_SERVO_PIN4;
  }
  else if( M5.getBoard() == m5::board_t::board_M5StickC  ) 
  {
    servo1_enable = false/*true*/, servo2_enable = false/*true*/, servo3_enable = false, servo4_enable = false, servo5_enable = false;
    SERVO_PIN1 = STICKC_SERVO_PIN1, SERVO_PIN2 = STICKC_SERVO_PIN2; //36 is input only
  }
  else if( M5.getBoard() == m5::board_t::board_M5StickCPlus || M5.getBoard() == m5::board_t::board_M5StickCPlus2 ) 
  {
    servo1_enable = true, servo2_enable = true, servo3_enable = true, servo4_enable = false, servo5_enable = false;
    SERVO_PIN1 = STICKCPLUS_SERVO_PIN1, SERVO_PIN2 = STICKCPLUS_SERVO_PIN2, SERVO_PIN3 = STICKCPLUS_SERVO_PIN3;
  }
  
  if( servo1_enable ){ pinMode(SERVO_PIN1, OUTPUT); ledcSetup(LEDC_CH_1, LEDC_SERVO_FREQ, LEDC_TIMER_BIT); ledcAttachPin(SERVO_PIN1, LEDC_CH_1); }
  if( servo2_enable ){ pinMode(SERVO_PIN2, OUTPUT); ledcSetup(LEDC_CH_2, LEDC_SERVO_FREQ, LEDC_TIMER_BIT); ledcAttachPin(SERVO_PIN2, LEDC_CH_2); }  
  if( servo3_enable ){ pinMode(SERVO_PIN3, OUTPUT); ledcSetup(LEDC_CH_3, LEDC_SERVO_FREQ, LEDC_TIMER_BIT); ledcAttachPin(SERVO_PIN3, LEDC_CH_3); }
  if( servo4_enable ){ pinMode(SERVO_PIN4, OUTPUT); ledcSetup(LEDC_CH_4, LEDC_SERVO_FREQ, LEDC_TIMER_BIT); ledcAttachPin(SERVO_PIN4, LEDC_CH_4); } 
  if( servo5_enable ){ pinMode(SERVO_PIN5, OUTPUT); ledcSetup(LEDC_CH_5, LEDC_SERVO_FREQ, LEDC_TIMER_BIT); ledcAttachPin(SERVO_PIN5, LEDC_CH_5); } 
}
void setServo(int degree1=0, int degree2=0, int degree3=0, int degree4=0, int degree5=0)
{
  if( servo1_enable ) ledcWrite( LEDC_CH_1, map(degree1, -90, 90, SERVO_MIN_WIDTH_MS, SERVO_MAX_WIDTH_MS ) );  
  if( servo2_enable ) ledcWrite( LEDC_CH_2, map(degree2, -90, 90, SERVO_MIN_WIDTH_MS, SERVO_MAX_WIDTH_MS ) );  
  if( servo3_enable ) ledcWrite( LEDC_CH_3, map(degree3, -90, 90, SERVO_MIN_WIDTH_MS, SERVO_MAX_WIDTH_MS ) );  
  if( servo4_enable ) ledcWrite( LEDC_CH_4, map(degree4, -90, 90, SERVO_MIN_WIDTH_MS, SERVO_MAX_WIDTH_MS ) );
  if( servo5_enable ) ledcWrite( LEDC_CH_5, map(degree5, -90, 90, SERVO_MIN_WIDTH_MS, SERVO_MAX_WIDTH_MS ) );
}

char my_addr[18];
byte my_MAC[6];

uint8_t peer_addr[6] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };

// Callback function that will be executed when data is received via ESP-NOW.
void OnDataRecv(const uint8_t *mac_addr, const uint8_t *data, int data_len) 
{
  if( data_len < 3 ) return; // Ignore small packets
  
  // --- Protocol Handshake ---
  // Controller sends ENQ, Robot replies with ACK and its MAC address.
  if( data[0]=='E' && data[1]=='N' && data[2]=='Q') // For Robot: Received discovery request
  {
    sendACK();
  }
  else if( data[0]=='A' && data[1]=='C' && data[2]=='K') // For Controller: Received ACK, save MAC and restart
  {
    M5.Display.print(" -> ACK\n");

    macFile = SPIFFS.open(macFileName, FILE_WRITE);
    for( int i=0; i<6; i++ ) macFile.write(mac_addr[i]);
    macFile.close();
    
    esp_restart();
  }
  // --- Battery Level Exchange ---
  else if( data[0]=='B' && data[1]=='A' && data[2]=='T') // For Robot: Received battery level request
  {
    M5.Display.print(" -> BAT\n");
    uint8_t data[3] = {'B', 'T', (uint8_t)M5.Power.getBatteryLevel()};
    esp_now_send(slave.peer_addr, data, sizeof(data));
  }
  else if( data[0]=='B' && data[1]=='T') // For Controller: Received battery level
  {
    bat = data[2];
  }
  // --- Main Control Data ---
  else // For Robot: Received control data
  {
     servo_left = data[0]-SERVO_OFFSET;
     servo_right = data[1]-SERVO_OFFSET;

    // Unpack button flags from the 3rd byte
    bool sw[FLAG_SW_MAX];
    for(int i=0; i<FLAG_SW_MAX; i++) sw[i] = data[2] & (1<<i);

    if( gen2 )
    {
      servo_arm = data[3]-SERVO_OFFSET;
      trim_arm = data[4]-SERVO_OFFSET;
    }
    else
    {
      if( sw[FLAG_TRGR] ){ servo_arm = SERVO_ARM_ANGLE_TRIGGER; buttonFace = (int)Face::Angry; } 
      else
      {
        if( sw[FLAG_SW_OK] ) buttonFace = (int)Face::Sad; // && !old_sw_ok ) mode_arm = !mode_arm;
        else if( sw[FLAG_SW_NG] ) buttonFace = (int)Face::Doubt; //trim_arm = SERVO_ARM_TRIM; }
        else{
          buttonFace = FACE_NONE; trim_arm = 0;
          //if( mode_arm ) trim_arm = SERVO_ARM_TRIM; else trim_arm = 0;
        }
        servo_arm = -40;
      }
    old_sw_ok = sw[FLAG_SW_OK];

    }
  }
  old_rev_time = millis(); // Update the time of the last received packet
}

void setupFlex() {
    liteLed(COLOR_MAGENTA);
    initServo();
    setServo();   // 接続するまで中立
    startBle();
    if( M5.getBoard() == m5::board_t::board_M5Atom || isDotLcd() )
      if( isDotLcd() || M5.Imu.isEnabled() ) draw_matrix_str("UGOKU U", MATRIX_CHAR_DELAY_MS_NORMAL, COLOR_MAGENTA, 0 );
      else{ strip.setPixelColor(0,COLOR_MAGENTA );  strip.show(); }
    if( hasLcd() )
    {
      // 機体名を出してから顔にする（UGOKU Pad / PawPad の接続一覧で選ぶ名前）
      M5.Display.setRotation(2);
      if( isDotLcd() ){ delay(MATRIX_CHAR_DELAY_MS_NORMAL); M5.Display.fillScreen(0); M5.Display.setCursor(0, 0); }
      M5.Display.printf("UGOKU Pad / PawPad\n%s\n%s", bleName, version);
      delay(1500);
    }
    setupAvatar();
}

void setupEspNow() {
    WiFi.mode(WIFI_STA);
    WiFi.macAddress(my_MAC);
    snprintf(my_addr, sizeof(my_addr), "%02X:%02X:%02X:%02X:%02X:%02X",
            my_MAC[0], my_MAC[1], my_MAC[2], my_MAC[3], my_MAC[4], my_MAC[5]);
    WiFi.disconnect();

    if (esp_now_init() != ESP_OK) { M5.Display.print("ESPNow Init Failed\n"); ESP.restart(); }

    if( comm_mode == MODE_ESPNOW )
    {
      liteLed(COLOR_BLUE);
      if( M5.getBoard() == m5::board_t::board_M5Atom || isDotLcd() )  
        if( isDotLcd() || M5.Imu.isEnabled() ) draw_matrix_str("ESP-NOW E", MATRIX_CHAR_DELAY_MS_NORMAL, COLOR_BLUE, 0 );
        else{ strip.setPixelColor(0,COLOR_BLUE );  strip.show(); }
      else M5.Display.printf("ESP-NOW mode %s\n %s\n", version, my_addr);
      Serial.printf("[%lu] ESP-NOW mode\n", millis() );
      initServo();
      setupAvatar();
    }
    else if( comm_mode == MODE_LCONTROL || comm_mode == MODE_RCONTROL )
    {
      liteLed(COLOR_WHITE);
      if( M5.getBoard() == m5::board_t::board_M5Atom || isDotLcd() ) 
      {
        if( isDotLcd() || M5.Imu.isEnabled() ) 
        {
          if( comm_mode == MODE_LCONTROL ) draw_matrix_str("L Controler ", MATRIX_CHAR_DELAY_MS_FAST, COLOR_WHITE, 0 );
          else                             draw_matrix_str("R Controler ", MATRIX_CHAR_DELAY_MS_FAST, COLOR_WHITE, 0 );
        }
        else{ strip.setPixelColor(0,COLOR_WHITE );  strip.show(); }        
      }
      else
      {
        if( comm_mode == MODE_LCONTROL ) M5.Display.printf("Left Controller mode %s\n %s\n", version, my_addr);
        else                             M5.Display.printf("Right Controller mode %s\n %s\n", version, my_addr);        
      }
      if( comm_mode == MODE_LCONTROL ) Serial.printf("[%lu] Left Controller mode\n", millis() );
      else                             Serial.printf("[%lu] Right Controller mode\n", millis() );       

      macFile = SPIFFS.open(macFileName, FILE_READ);
      if( SPIFFS.exists(macFileName) )
      {
        for( int i=0; i<6; i++ ) peer_addr[i] = macFile.read();
        Serial.printf("[%lu] macFile %x\n", millis(), peer_addr[5] );
      }
      else Serial.printf("[%lu] macFile failed! \n", millis());
      macFile.close();

      Serial.printf("M5.getBoard() = %d\n",M5.getBoard() );
      initController();
    }
    
    memset(&slave, 0, sizeof(slave));
    memcpy(slave.peer_addr, peer_addr, sizeof(peer_addr));
    
    esp_err_t addStatus = esp_now_add_peer(&slave);
    
    snprintf(my_addr, sizeof(my_addr), "%02X:%02X:%02X:%02X:%02X:%02X",
            peer_addr[0], peer_addr[1], peer_addr[2], peer_addr[3], peer_addr[4], peer_addr[5]);
    if( comm_mode == MODE_LCONTROL || comm_mode == MODE_RCONTROL ) M5.Display.printf("for %s", my_addr);

    esp_now_register_recv_cb(OnDataRecv);
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);
  Serial.begin(115200);
  SPIFFS.begin(true);

  iniFile = SPIFFS.open(iniFileName, FILE_READ);
  if( SPIFFS.exists(iniFileName) )
  {
    comm_mode = iniFile.read();
    Serial.printf("[%lu] iniFile %x\n", millis(), comm_mode );
  }
  else
  {
    comm_mode = MODE_FLEX;  // まだモードを選んでいないときは UGOKU Pad / PawPad
    Serial.printf("[%lu] iniFile failed! \n", millis());
  }
  iniFile.close();

  if( comm_mode == MODE_LCONTROL ) lefty = true;
  else if( comm_mode == MODE_RCONTROL ) lefty = false;

  if( comm_mode >= MODE_LIM ) comm_mode = MODE_FLEX; // v18以前の Blynk 設定などが残っていた場合
  if( M5.getBoard() == m5::board_t::board_M5Capsule ) comm_mode = MODE_ESPNOW; //区別しにくいので専用化
  // v19: AtomS3R の ESP-NOW 固定を解除（BLE = UGOKU Pad / PawPad でも動かせる）
  //       コントローラー基板のピン設定(initController)は AtomS3 だけなので、ほかの機種はロボット専用（ESP-NOW ⇔ BLE を交互に切替）
  else if( (M5.getBoard() == m5::board_t::board_M5Atom || M5.getBoard() == m5::board_t::board_M5StickC ||
            M5.getBoard() == m5::board_t::board_M5StickCPlus || M5.getBoard() == m5::board_t::board_M5StickCPlus2 ||
            M5.getBoard() == m5::board_t::board_M5AtomS3R || M5.getBoard() == m5::board_t::board_M5AtomS3Lite)
            && (comm_mode == MODE_LCONTROL || comm_mode == MODE_RCONTROL) ) comm_mode = MODE_ESPNOW; //コントローラーモードスキップ＝ATOMS3のみ

  if( M5.getBoard() == m5::board_t::board_M5StickC )
  {
    M5.Display.setRotation(1);
    M5.Display.setTextSize(1);
    M5.Display.setCursor(5, 5);
  }
  else if( M5.getBoard() == m5::board_t::board_M5StickCPlus || M5.getBoard() == m5::board_t::board_M5StickCPlus2 )
  {
    M5.Display.setRotation(1);
    M5.Display.setTextSize(2);
    M5.Display.setCursor(5, 5);
  }
  else if( M5.getBoard() == m5::board_t::board_M5AtomS3 || M5.getBoard() == m5::board_t::board_M5AtomS3R )
  {
    if( comm_mode == MODE_LCONTROL || comm_mode == MODE_RCONTROL ) M5.Display.setRotation(lefty?2:0); // Controller
    else M5.Display.setRotation(2); // Robot（顔の表示と同じ向き）
  }
  else if( M5.getBoard() == m5::board_t::board_M5Atom )  strip.begin();
  else  M5.Display.setRotation(2);

  switch(comm_mode) {
    case MODE_FLEX:
      setupFlex();
      break;
    case MODE_ESPNOW:
    case MODE_LCONTROL:
    case MODE_RCONTROL:
      setupEspNow();
      break;
  }

  old_rev_time = millis();
}

bool click_inv;

void loopFlex() {
  // ch1=旋回 ch2=前後 ch3=アーム（まんなか128）。未受信のチャンネルと切断中は 0 = 止まる
  auto centered = [](uint8_t v) { return v == 0xFF ? 0 : FLEX_CONTROLLER_CENTER_VAL - (int)v; };
  if (isConnected) {
    servo_left  = centered(bleCh[1]);
    servo_right = centered(bleCh[2]);
    servo_arm   = constrain(centered(bleCh[3]), -90, 90);  // サーボの可動範囲を超える信号を出さない
  } else {
    servo_left = servo_right = servo_arm = 0;
  }
  //servo_left = deadbanded( servo_left, 2 );
  //servo_right = deadbanded( servo_right, 2 );
  setServo( (servo_right+servo_left)/2, -(-servo_left+servo_right)/2, servo_arm, -servo_arm );

  int command = FACE_NONE;
  for( const FaceCommand &f : faceCommands ) if( bleCh[f.ch] == f.value ) { command = (int)f.face; break; }
  updateFace( isConnected, servo_arm, command );
  //setServo( servo_left, -servo_right, servo_arm, -servo_arm );  
  // digitalWrite(SERVO_PIN4, servo_arm == SERVO_ARM_ANGLE_TRIGGER );
  // digitalWrite(SERVO_PIN3, servo_arm == SERVO_ARM_ANGLE_TRIGGER );

}

void loopEspNowRobot() {
    bool recent_recv = millis()-old_rev_time < RECENT_RECV_TIMEOUT_MS;

    if( M5.BtnA.pressedFor(BUTTON_PRESS_DURATION_MS) && click_inv ) setServo(max_angle, max_angle, max_angle, -max_angle, -max_angle);
    else if( M5.BtnA.pressedFor(BUTTON_PRESS_DURATION_MS) && !click_inv ) setServo(-max_angle, -max_angle, -max_angle, max_angle, max_angle);
    // The following line contains complex logic for servo control which might need tuning.
    else if( recent_recv ) setServo( servo_right, servo_left, trim_arm/2-180-servo_arm*3, -(trim_arm/2-180-servo_arm*3) );
    else setServo();
    updateFace( millis()-old_rev_time < FACE_LOST_MS, 0, buttonFace );  // アームの顔はボタンで決まる

    if( M5.BtnA.wasPressed() ) click_inv = !click_inv;
}

void loopEspNowController() {
    if( M5.BtnA.wasClicked() ) sendBat();
    else if(M5.BtnA.wasHold()) sendENQ();
    getStick();
    sendData();
    dispStick();
}


void loop()
{
  M5.update();
  if(M5.BtnA.wasDoubleClicked()) setRecvMode();

  switch(comm_mode) {
    case MODE_FLEX:
      loopFlex();
      break;
    case MODE_ESPNOW:
      loopEspNowRobot();
      break;
    case MODE_LCONTROL:
    case MODE_RCONTROL:
      loopEspNowController();
      break;
  }

  delay(10);
}
