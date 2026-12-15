/*
 * ============================================================================
 * SA BÀN CHIẾN DỊCH ĐIỆN BIÊN PHỦ (1954) — HỆ THỐNG ĐIỀU KHIỂN 4 NÚT BẤM
 * Phần cứng: ESP32 DevKit V1 + DFPlayer Mini + PAM8403 (2 Loa 4Ω 5W)
 *            + Màn hình 3.5" ILI9488 SPI (TFT_eSPI) + 4 Kênh LED + 4 Nút bấm
 *
 * Tính năng:
 *  - Khởi động: Tự động phát lặp nhạc nền nhẹ du dương (0001.mp3).
 *  - Nút 1 (Tổng thể): Ngắt nhạc nền -> Đọc 0002.mp3 -> Sáng cả 3 đợt LED.
 *  - Nút 2 (Đợt 1):    Ngắt ngay bài trước -> Đọc 0003.mp3 -> Sáng LED Đợt 1 (Đỏ).
 *  - Nút 3 (Đợt 2):    Ngắt ngay bài trước -> Đọc 0004.mp3 -> Sáng LED Đợt 2 (Xanh).
 *  - Nút 4 (Đợt 3):    Ngắt ngay bài trước -> Đọc 0005.mp3 -> Sáng LED Đợt 3 (Vàng) + Nháy bộc phá A1.
 *  - Đọc xong thuyết minh: Tự động bật lại nhạc nền nhẹ du dương!
 *
 * Thư viện cần cài trong Arduino IDE:
 *  1. DFRobotDFPlayerMini (by DFRobot)
 *  2. TFT_eSPI (by Bodmer) -> cấu hình #define ILI9488_DRIVER trong User_Setup.h
 * ============================================================================
 */

#include <Arduino.h>
#include <HardwareSerial.h>
#include <DFRobotDFPlayerMini.h>
#include <TFT_eSPI.h>

// -------------------- KHAI BÁO CHÂN GPIO --------------------
// 4 Nút bấm vật lý (mắc giữa GPIO và GND, dùng điện trở kéo lên nội)
#define BTN_1_TONG_THE  32
#define BTN_2_DOT_1     33
#define BTN_3_DOT_2     25
#define BTN_4_DOT_3     26

// 4 Kênh điều khiển cụm LED (qua MOSFET IRLZ44N / Transistor)
#define PIN_LED_DOT_1   13  // 8 LED Đỏ (Him Lam, Độc Lập, Bản Kéo)
#define PIN_LED_DOT_2   12  // 8 LED Xanh dương (E1, D1, C1, Sân bay)
#define PIN_LED_DOT_3   14  // 8 LED Vàng (A1, A3, Hầm Đờ Cát, Hồng Cúm)
#define PIN_LED_BOC_PHA 27  // 1 LED Cam/Đỏ trong Hố bộc phá 960kg Đồi A1

// DFPlayer Mini (UART2 + chân BUSY kiểm tra đã phát xong chưa)
#define PIN_DF_RX       16  // Nối tới TX của DFPlayer
#define PIN_DF_TX       17  // Nối qua điện trở 1kΩ tới RX của DFPlayer
#define PIN_DF_BUSY     34  // LOW = đang phát, HIGH = đã dừng/phát xong

// -------------------- CẤU HÌNH ÂM THANH --------------------
#define TRACK_NHAC_NEN  1   // /mp3/0001.mp3 — Nhạc nhẹ du dương
#define TRACK_TONG_THE  2   // /mp3/0002.mp3 — Giới thiệu toàn sa bàn
#define TRACK_DOT_1     3   // /mp3/0003.mp3 — Thuyết minh Đợt 1
#define TRACK_DOT_2     4   // /mp3/0004.mp3 — Thuyết minh Đợt 2
#define TRACK_DOT_3     5   // /mp3/0005.mp3 — Thuyết minh Đợt 3

#define VOL_NHAC_NEN    18  // Âm lượng nhạc nền nhẹ (0..30)
#define VOL_THUYET_MINH 26  // Âm lượng giọng đọc thuyết minh rõ (0..30)

// -------------------- BIẾN TRẠNG THÁI --------------------
enum Mode {
  MODE_IDLE_MUSIC = 0,
  MODE_BTN1_ALL   = 1,
  MODE_BTN2_P1    = 2,
  MODE_BTN3_P2    = 3,
  MODE_BTN4_P3    = 4
};

HardwareSerial dfSerial(2);
DFRobotDFPlayerMini dfPlayer;
TFT_eSPI tft = TFT_eSPI();

Mode currentMode = MODE_IDLE_MUSIC;
unsigned long modeStartMs = 0;
unsigned long lastBlinkMs = 0;
bool a1BlinkState = false;

// Biến chống dội 4 nút bấm (Debounce)
const uint8_t btnPins[4] = { BTN_1_TONG_THE, BTN_2_DOT_1, BTN_3_DOT_2, BTN_4_DOT_3 };
bool lastBtnState[4] = { HIGH, HIGH, HIGH, HIGH };
unsigned long lastDebounceMs[4] = { 0, 0, 0, 0 };
const unsigned long DEBOUNCE_DELAY = 50;

// -------------------- ĐIỀU KHIỂN ĐÈN LED --------------------
void setLeds(bool d1, bool d2, bool d3, bool a1) {
  digitalWrite(PIN_LED_DOT_1,   d1 ? HIGH : LOW);
  digitalWrite(PIN_LED_DOT_2,   d2 ? HIGH : LOW);
  digitalWrite(PIN_LED_DOT_3,   d3 ? HIGH : LOW);
  digitalWrite(PIN_LED_BOC_PHA, a1 ? HIGH : LOW);
}

// -------------------- HIỂN THỊ MÀN HÌNH 3.5" (480x320) --------------------
void drawQrPlaceholder(int x, int y, int size) {
  // Khung trắng nền cho mã QR (khi có ảnh BMP/bitmap QR thật thì gọi pushImage tại đây)
  tft.fillRoundRect(x, y, size, size, 8, TFT_WHITE);
  tft.drawRoundRect(x, y, size, size, 8, TFT_DARKGREY);
  tft.setTextColor(TFT_BLACK, TFT_WHITE);
  tft.drawCentreString("MA QR WEB 3D", x + size / 2, y + size / 2 - 8, 2);
  tft.drawCentreString("(Quet bang DT)", x + size / 2, y + size / 2 + 12, 1);
}

void updateScreen(Mode m) {
  tft.fillScreen(0x0842); // Nền xanh đen sâu (#0b1120)

  // Thanh tiêu đề đỏ chữ vàng bên trái (300 x 46 px)
  tft.fillRect(0, 0, 300, 46, TFT_MAROON);
  tft.drawFastHLine(0, 46, 300, TFT_GOLD);
  tft.setTextColor(TFT_YELLOW, TFT_MAROON);
  tft.drawString("CHIEN DICH DIEN BIEN PHU", 12, 8, 2);
  tft.setTextColor(TFT_WHITE, TFT_MAROON);
  tft.drawString("13/3 - 7/5/1954 | Ty le 1:15.000", 12, 28, 1);

  // Cột phải: Mã QR Web mô phỏng 3D (180 x 320 px)
  tft.drawFastVLine(300, 0, 320, TFT_DARKGREY);
  tft.setTextColor(TFT_CYAN, 0x0842);
  tft.drawCentreString("MO PHONG 3D ONLINE", 390, 14, 2);
  drawQrPlaceholder(318, 44, 144);
  tft.setTextColor(TFT_WHITE, 0x0842);
  tft.drawCentreString("Quet QR xem 3D", 390, 204, 2);
  tft.setTextColor(TFT_GREENYELLOW, 0x0842);
  tft.drawCentreString("Chuyen de cap TP", 390, 232, 2);
  tft.setTextColor(TFT_SILVER, 0x0842);
  tft.drawCentreString("Sa ban 600x1000mm", 390, 260, 1);

  // Nội dung cột trái thay đổi theo nút đang kích hoạt
  tft.setTextColor(TFT_GOLD, 0x0842);
  if (m == MODE_IDLE_MUSIC) {
    tft.drawString("CHE DO CHO - NHAC NEN", 12, 62, 2);
    tft.setTextColor(TFT_WHITE, 0x0842);
    tft.drawString("Moi bam 4 nut ben duoi:", 12, 95, 2);
    tft.drawString("- Nut 1: Gioi thieu toan sa ban", 12, 122, 2);
    tft.drawString("- Nut 2: Dot 1 (13/3 - 17/3)", 12, 146, 2);
    tft.drawString("- Nut 3: Dot 2 (30/3 - 26/4)", 12, 170, 2);
    tft.drawString("- Nut 4: Dot 3 (01/5 - 07/5)", 12, 194, 2);
  } else if (m == MODE_BTN1_ALL) {
    tft.drawString("NUT 1: TOAN SA BAN (56 NGAY)", 12, 62, 2);
    tft.setTextColor(TFT_WHITE, 0x0842);
    tft.drawString("3 Phan khu - 49 Cu diem dich", 12, 95, 2);
    tft.drawString("2 San bay: Muong Thanh, Hong Cum", 12, 120, 2);
    tft.drawString("9 Cum Phao 105mm (Dai doan 351)", 12, 145, 2);
    tft.setTextColor(TFT_GREENYELLOW, 0x0842);
    tft.drawString("LED: Sang dong bo ca 3 dot", 12, 185, 2);
  } else if (m == MODE_BTN2_P1) {
    tft.setTextColor(TFT_RED, 0x0842);
    tft.drawString("NUT 2: DOT 1 (13/3 - 17/3/1954)", 12, 62, 2);
    tft.setTextColor(TFT_WHITE, 0x0842);
    tft.drawString("- 13/3: Tieu diet Doi Him Lam", 12, 98, 2);
    tft.drawString("- 15/3: Tieu diet Doi Doc Lap", 12, 124, 2);
    tft.drawString("- 17/3: Buc hang Ban Keo", 12, 150, 2);
    tft.setTextColor(TFT_RED, 0x0842);
    tft.drawString("LED: Dang sang cum 8 LED DO", 12, 190, 2);
  } else if (m == MODE_BTN3_P2) {
    tft.setTextColor(TFT_SKYBLUE, 0x0842);
    tft.drawString("NUT 3: DOT 2 (30/3 - 26/4/1954)", 12, 62, 2);
    tft.setTextColor(TFT_WHITE, 0x0842);
    tft.drawString("- Chiem day doi Dong: E1, D1, C1", 12, 98, 2);
    tft.drawString("- Dao ~200 km hao vay lan", 12, 124, 2);
    tft.drawString("- Cat doi San bay Muong Thanh", 12, 150, 2);
    tft.setTextColor(TFT_SKYBLUE, 0x0842);
    tft.drawString("LED: Dang sang cum 8 LED XANH", 12, 190, 2);
  } else if (m == MODE_BTN4_P3) {
    tft.setTextColor(TFT_YELLOW, 0x0842);
    tft.drawString("NUT 4: DOT 3 (01/5 - 07/5/1954)", 12, 62, 2);
    tft.setTextColor(TFT_WHITE, 0x0842);
    tft.drawString("- 6/5: No boc pha 960kg Doi A1", 12, 98, 2);
    tft.drawString("- 7/5: Vuot Cau Muong Thanh", 12, 124, 2);
    tft.drawString("- 17h30: Bat song De Castries", 12, 150, 2);
    tft.setTextColor(TFT_ORANGE, 0x0842);
    tft.drawString("LED: 8 LED VANG + Nhay Ho A1", 12, 190, 2);
  }

  // Thanh hiển thị 4 trạng thái nút ở cạnh dưới (300 x 54 px)
  const char* labels[4] = { "1.TONG", "2.DOT 1", "3.DOT 2", "4.DOT 3" };
  uint16_t colors[4] = { TFT_GOLD, TFT_RED, TFT_SKYBLUE, TFT_ORANGE };
  for (int i = 0; i < 4; i++) {
    int bx = 8 + i * 72;
    bool active = (currentMode == (Mode)(i + 1));
    tft.fillRoundRect(bx, 260, 66, 48, 6, active ? colors[i] : 0x18E3);
    tft.drawRoundRect(bx, 260, 66, 48, 6, colors[i]);
    tft.setTextColor(active ? TFT_BLACK : colors[i], active ? colors[i] : 0x18E3);
    tft.drawCentreString(labels[i], bx + 33, 276, 2);
  }
}

// -------------------- CHUYỂN CHẾ ĐỘ NGAY LẬP TỨC --------------------
void startBackgroundMusic() {
  currentMode = MODE_IDLE_MUSIC;
  modeStartMs = millis();
  setLeds(true, true, true, false); // Sáng chào dịu cả 3 đợt
  dfPlayer.volume(VOL_NHAC_NEN);
  dfPlayer.loop(TRACK_NHAC_NEN);    // Phát lặp liên tục nhạc nền du dương
  updateScreen(currentMode);
  Serial.println("[HE THONG] Dang phat nhac nen du duong (0001.mp3)...");
}

void triggerButtonMode(Mode newMode, uint8_t trackNum) {
  currentMode = newMode;
  modeStartMs = millis();

  // 1. Ngắt ngay lập tức nhạc nền hoặc bài thuyết minh của nút trước đó
  dfPlayer.stop();
  delay(40); // Nhịp nghỉ rất ngắn để DFPlayer nhận lệnh mới sạch sẽ

  // 2. Bật đúng cụm đèn LED tương ứng
  if (newMode == MODE_BTN1_ALL) setLeds(true,  true,  true,  true);
  if (newMode == MODE_BTN2_P1)  setLeds(true,  false, false, false);
  if (newMode == MODE_BTN3_P2)  setLeds(false, true,  false, false);
  if (newMode == MODE_BTN4_P3)  setLeds(false, false, true,  true);

  // 3. Phát ngay file thuyết minh tương ứng (1 lần, không lặp)
  dfPlayer.volume(VOL_THUYET_MINH);
  dfPlayer.playMp3Folder(trackNum);

  // 4. Cập nhật màn hình 3.5" ngay lập tức
  updateScreen(currentMode);
  Serial.printf("[NUT BAM] Kich hoat Mode %d -> Phat file /mp3/000%d.mp3\n", (int)newMode, trackNum);
}

// -------------------- SETUP --------------------
void setup() {
  Serial.begin(115200);

  // Khởi tạo 4 nút bấm
  for (int i = 0; i < 4; i++) pinMode(btnPins[i], INPUT_PULLUP);

  // Khởi tạo 4 kênh LED
  pinMode(PIN_LED_DOT_1, OUTPUT);
  pinMode(PIN_LED_DOT_2, OUTPUT);
  pinMode(PIN_LED_DOT_3, OUTPUT);
  pinMode(PIN_LED_BOC_PHA, OUTPUT);
  setLeds(false, false, false, false);

  // Chân BUSY của DFPlayer
  pinMode(PIN_DF_BUSY, INPUT);

  // Khởi tạo màn hình 3.5" ILI9488 nằm ngang (480x320)
  tft.init();
  tft.setRotation(1); // Nằm ngang 480x320
  tft.fillScreen(TFT_BLACK);

  // Khởi tạo DFPlayer Mini
  dfSerial.begin(9600, SERIAL_8N1, PIN_DF_RX, PIN_DF_TX);
  delay(600);
  if (!dfPlayer.begin(dfSerial)) {
    Serial.println("[LOI] Khong tim thay DFPlayer Mini! Kiem tra day TX/RX & the nho SD.");
  } else {
    dfPlayer.EQ(DFPLAYER_EQ_NORMAL);
    dfPlayer.outputDevice(DFPLAYER_DEVICE_SD);
  }

  // Khởi động xong -> Tự động phát nhạc nền nhẹ du dương!
  startBackgroundMusic();
}

// -------------------- LOOP (NON-BLOCKING) --------------------
void loop() {
  unsigned long now = millis();

  // 1. Quét 4 nút bấm vật lý (ngắt ngay nút trước khi bấm nút mới!)
  for (int i = 0; i < 4; i++) {
    bool reading = digitalRead(btnPins[i]);
    if (reading != lastBtnState[i]) {
      lastDebounceMs[i] = now;
    }
    if ((now - lastDebounceMs[i]) > DEBOUNCE_DELAY) {
      static bool stableState[4] = { HIGH, HIGH, HIGH, HIGH };
      if (reading != stableState[i]) {
        stableState[i] = reading;
        if (stableState[i] == LOW) { // Nút vừa được nhấn!
          if (i == 0) triggerButtonMode(MODE_BTN1_ALL, TRACK_TONG_THE);
          if (i == 1) triggerButtonMode(MODE_BTN2_P1,  TRACK_DOT_1);
          if (i == 2) triggerButtonMode(MODE_BTN3_P2,  TRACK_DOT_2);
          if (i == 3) triggerButtonMode(MODE_BTN4_P3,  TRACK_DOT_3);
        }
      }
    }
    lastBtnState[i] = reading;
  }

  // 2. Hiệu ứng nhấp nháy LED Hố bộc phá Đồi A1 (960 kg) khi đang ở Đợt 3
  if (currentMode == MODE_BTN4_P3 && (now - lastBlinkMs >= 260)) {
    lastBlinkMs = now;
    a1BlinkState = !a1BlinkState;
    digitalWrite(PIN_LED_BOC_PHA, a1BlinkState ? HIGH : LOW);
  }

  // 3. Tự động quay về phát nhạc nền du dương sau khi thuyết minh đọc xong!
  // (Chờ tối thiểu 2 giây sau khi bấm nút để chân BUSY ổn định xuống LOW)
  if (currentMode != MODE_IDLE_MUSIC && (now - modeStartMs > 2000)) {
    if (digitalRead(PIN_DF_BUSY) == HIGH) {
      // Thuyết minh đã đọc xong -> phát lại nhạc nền du dương
      startBackgroundMusic();
    }
  }
}
