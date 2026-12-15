# Thiết Kế Hệ Thống 4 Nút Bấm Điều Khiển Đèn LED, Nhạc Nền & Thuyết Minh Tự Động
*(Áp dụng cho Sa bàn Chiến dịch Điện Biên Phủ 600 × 1000 mm — Chuyên đề cấp Thành phố)*

---

## 1. Nguyên Lý Hoạt Động (State Machine)

| Trạng thái / Thao tác | Hệ thống Đèn LED trên Sa bàn | Âm thanh (2 Loa âm núi 4Ω 5W) | Màn hình 3.5" ILI9488 |
| :--- | :--- | :--- | :--- |
| **Vừa bật nguồn (Khởi động)** | Sáng nhẹ đồng bộ cả 3 đợt | Tự động phát lặp **nhạc nền du dương** (`0001.mp3`, âm lượng êm `18/30`) | Trang chủ + Mã QR 3D |
| **Nhấn Nút 1 (Tổng thể)** | Sáng **cả 3 đợt** (Đỏ + Xanh + Vàng) | **Ngừng nhạc nền ngay** → Đọc thuyết minh toàn sa bàn (`0002.mp3`, âm lượng `26/30`) | Trang Toàn chiến dịch + QR |
| **Nhấn Nút 2 (Đợt 1)** | Chỉ sáng **8 LED Đỏ** (Him Lam, Độc Lập, Bản Kéo), tắt đợt 2 & 3 | **Ngắt ngay nút trước / nhạc nền** → Đọc thuyết minh Đợt 1 (`0003.mp3`) | Trang Đợt 1 + QR |
| **Nhấn Nút 3 (Đợt 2)** | Chỉ sáng **8 LED Xanh dương** (E1, D1, C1, cắt sân bay), tắt đợt 1 & 3 | **Ngắt ngay nút trước / nhạc nền** → Đọc thuyết minh Đợt 2 (`0004.mp3`) | Trang Đợt 2 + QR |
| **Nhấn Nút 4 (Đợt 3)** | Chỉ sáng **8 LED Vàng** + **nhấp nháy LED Hố bộc phá Đồi A1 (960 kg)** | **Ngắt ngay nút trước / nhạc nền** → Đọc thuyết minh Đợt 3 (`0005.mp3`) | Trang Đợt 3 + QR |
| **Đọc xong thuyết minh** | Giữ nguyên trạng thái LED hoặc chuyển chế độ chờ | Chân `BUSY` báo xong → **Tự động phát lại nhạc nền du dương** (`0001.mp3`) | Giữ nguyên + Mã QR |

---

## 2. Danh Mục Linh Kiện Điện Tử Cần Chuẩn Bị

| STT | Linh kiện | SL | Ghi chú kỹ thuật |
| :-: | :--- | :-: | :--- |
| 1 | **ESP32 DevKit V1 (30 pin)** | 1 | Trung tâm điều khiển màn hình SPI, âm thanh, 4 nút bấm & 4 kênh LED |
| 2 | **Màn hình LCD TFT 3.5" ILI9488 SPI** | 1 | Độ phân giải `480×320`, hiển thị thông tin + Mã QR |
| 3 | **Module âm thanh DFPlayer Mini** | 1 | Đọc file MP3 từ thẻ nhớ MicroSD (kèm 1 điện trở `1kΩ` mắc nối tiếp chân RX) |
| 4 | **Thẻ nhớ MicroSD (4GB – 16GB, FAT32)** | 1 | Chứa thư mục `/mp3/` gồm 5 file `0001.mp3` → `0005.mp3` |
| 5 | **Mạch khuếch đại Stereo PAM8403 (5V)** | 1 | Nhận tín hiệu từ `DAC_L/DAC_R` của DFPlayer kéo **2 loa âm núi 4Ω 5W** vang rõ |
| 6 | **Loa tròn 4Ω 5W (Ø 52 mm, sâu 26 mm)** | 2 | Gắn âm sườn núi Tây Bắc `(112, 82)` và Đông Nam `(535, 915)` |
| 7 | **Nút nhấn nhả Ø 16 mm (có vòng LED)** | 4 | 4 màu phân biệt: Trắng/Vàng (Nút 1), Đỏ (Nút 2), Xanh dương (Nút 3), Vàng cam (Nút 4) |
| 8 | **MOSFET IRLZ44N (hoặc Transistor TIP122 / Module 4 Relay 5V)** | 4 | Đóng cắt dòng lớn cho 4 cụm LED (8 LED Đợt 1, 8 LED Đợt 2, 8 LED Đợt 3, 1 LED Bộc phá A1) |
| 9 | **Bóng LED 5mm siêu sáng + Điện trở 220Ω** | 25 | 8 Đỏ, 8 Xanh dương, 8 Vàng, 1 Cam/Đỏ (Hố bộc phá A1). Mỗi bóng 1 trở `220Ω` mắc song song vào nguồn `5V` |
| 10 | **Nguồn 5V – 3A (hoặc Pin 18650 + Mạch tăng áp 5V 3A)** | 1 | Cấp nguồn đủ dòng để chạy mượt cùng lúc ESP32 + Màn 3.5" + Ampli 2 loa + 25 LED |

---

## 3. Bảng Sơ Đồ Nối Chân Chuẩn (ESP32 DevKit V1 — 30 Pin)

### A. 4 Nút Bấm Vật Lý *(Dùng `INPUT_PULLUP` nội — 1 chân nối GPIO, 1 chân nối GND)*
| Nút bấm | Chân ESP32 | Chức năng |
| :--- | :---: | :--- |
| **Nút 1** *(Giới thiệu toàn sa bàn)* | `GPIO 32` | Sáng cả 3 đợt LED + Phát `0002.mp3` |
| **Nút 2** *(Đợt 1 — LED Đỏ)* | `GPIO 33` | Sáng cụm LED Đợt 1 + Phát `0003.mp3` |
| **Nút 3** *(Đợt 2 — LED Xanh)* | `GPIO 25` | Sáng cụm LED Đợt 2 + Phát `0004.mp3` |
| **Nút 4** *(Đợt 3 — LED Vàng + A1)* | `GPIO 26` | Sáng cụm LED Đợt 3 + Nháy bộc phá A1 + Phát `0005.mp3` |

### B. 4 Kênh Điều Khiển Cụm LED Trên Sa Bàn *(Qua MOSFET IRLZ44N hoặc Relay)*
| Kênh LED | Chân ESP32 | Phụ tải điều khiển |
| :--- | :---: | :--- |
| **Kênh LED Đợt 1 (Đỏ)** | `GPIO 13` | 8 bóng LED Đỏ (Him Lam, Độc Lập, Bản Kéo) |
| **Kênh LED Đợt 2 (Xanh)** | `GPIO 12` | 8 bóng LED Xanh dương (E1, D1, C1, Sân bay) |
| **Kênh LED Đợt 3 (Vàng)** | `GPIO 14` | 8 bóng LED Vàng (A1, A3, Hầm Đờ Cát, Hồng Cúm) |
| **Kênh LED Bộc phá Đồi A1** | `GPIO 27` | 1 bóng LED Cam/Đỏ nhấp nháy trong lòng hố bộc phá A1 |

### C. Module Âm Thanh DFPlayer Mini + Ampli PAM8403 + 2 Loa 4Ω 5W
| Chân DFPlayer Mini | Nối tới | Ghi chú |
| :--- | :--- | :--- |
| `VCC` | Nguồn `+5V` | Nên đặt tụ lọc `100µF` gần chân nguồn để tránh sôi loa |
| `GND` | `GND` chung | Nối chung mass với ESP32 và PAM8403 |
| `RX` | `GPIO 17` *(TX2 ESP32)* | **Mắc nối tiếp 1 điện trở `1 kΩ`** để chống nhiễu ù loa! |
| `TX` | `GPIO 16` *(RX2 ESP32)* | Nối trực tiếp |
| `BUSY` | `GPIO 34` | Mức `LOW` = đang phát âm thanh; mức `HIGH` = đã phát xong (tự bật lại nhạc nền!) |
| `DAC_L` / `DAC_R` / `GND` | Ngõ vào `L / R / GND` của **PAM8403** | Ngõ ra `L+/L-` nối Loa núi Trái; `R+/R-` nối Loa núi Phải |

### D. Màn Hình LCD TFT 3.5" ILI9488 (SPI)
| Chân Màn Hình 3.5" | Chân ESP32 |
| :--- | :---: |
| `VCC` / `LED` | `5V` (hoặc `3.3V` cho chân `LED`) |
| `GND` | `GND` |
| `SCK` | `GPIO 18` |
| `SDI (MOSI)` | `GPIO 23` |
| `CS` | `GPIO 15` |
| `DC (RS)` | `GPIO 2` |
| `RESET` | `GPIO 4` |

---

## 4. Cấu Trúc Thẻ Nhớ MicroSD (Định Dạng FAT32)

Tạo đúng 1 thư mục tên `mp3` ở thư mục gốc của thẻ nhớ và chép 5 file âm thanh theo đúng tên số sau:

```text
SD_CARD/
└── mp3/
    ├── 0001.mp3   (Nhạc nền không lời nhẹ nhàng, du dương — tự phát lặp khi khởi động & khi rảnh)
    ├── 0002.mp3   (Thuyết minh Nút 1: Giới thiệu tổng quan sa bàn Chiến dịch Điện Biên Phủ 1954)
    ├── 0003.mp3   (Thuyết minh Nút 2: Diễn biến Đợt 1 — 13/3 đến 17/3/1954)
    ├── 0004.mp3   (Thuyết minh Nút 3: Diễn biến Đợt 2 — 30/3 đến 26/4/1954)
    └── 0005.mp3   (Thuyết minh Nút 4: Diễn biến Đợt 3 — Bộc phá Đồi A1 & Toàn thắng 7/5/1954)
```

> [!TIP]
> **Mẹo bố trí 4 nút bấm đẹp trên sa bàn:** Gắn 4 nút nhấn Ø 16 mm thành **1 hàng ngang ngay bên phải cụm màn hình 3.5"** trên mặt tiền khung gỗ (hoặc 2 nút bên trái, 2 nút bên phải màn hình 3.5"), có nhãn in mica nhỏ bên dưới: `1. TỔNG THỂ` | `2. ĐỢT 1` | `3. ĐỢT 2` | `4. ĐỢT 3`.
