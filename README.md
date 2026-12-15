# Sa Bàn 3D Chiến Dịch Điện Biên Phủ (1954) — 600 × 1000 mm

Dự án mô phỏng 3D đa góc nhìn & bộ hồ sơ thiết kế sa bàn vật lý **Chuyên đề Lịch sử – STEM cấp Thành phố** theo tỷ lệ chuẩn **1:15.000** (`1 mm = 15 m`).

- **Xem trực tiếp trên Web (GitHub Pages):** https://quangthien18041996-stack.github.io/dienbienphu/

## Thành phần chính trong kho lưu trữ
- `index.html` / `sa_ban_dien_bien_phu_3d.html` — Web mô phỏng sa bàn 3D hoàn chỉnh:
  - Địa hình lòng chảo Mường Thanh, sông Nậm Rốm, 4 suối nhánh, đường giao thông & hộp gỗ 62 mm.
  - 24 mũi tên tiến công gắn LED 3 màu (Đỏ: Đợt 1, Xanh: Đợt 2, Vàng: Đợt 3).
  - Đường băng Mường Thanh & Hồng Cúm kèm máy bay C-47, 9 ụ pháo Đại đoàn 351 (nòng hướng vào lòng chảo + hiệu ứng bắn parabol 3D), 2 ụ pháo Pháp, hầm Đờ Cát & hầm tôn cuốn bạc, cầu Mường Thanh, hố bộc phá A1.
  - Hệ thống 4 nút bấm điều khiển LED + nhạc hiệu không lời *Chiến thắng Điện Biên* + thuyết minh tiếng Việt + mô phỏng 2 loa âm núi Ø52 mm & màn hình TFT 3.5".
- `intro_gioi_thieu.mp3` — Nhạc nền mở đầu phát riêng ở màn hình chào giới thiệu.
- `0001_chien_thang_dien_bien_nhac_hieu_khong_loi.mp3` — Nhạc nền không lời phát trong giao diện tương tác và thẻ nhớ SD (`mp3/0001.mp3`).
- `esp32_saban_dien_bien_phu.ino` & `he_thong_dieu_khien_nut_bam_am_thanh_led.md` — Code vi điều khiển ESP32, sơ đồ đấu nối màn hình ILI9488 3.5", DFPlayer Mini, mạch khuếch đại PAM8403, 2 loa 4Ω 5W và 4 nút bấm vật lý.
- `ho_so_sa_ban_dien_bien_phu_600x1000mm.md` — Hồ sơ tọa độ `(X, Y, Z mm)`, tư liệu lịch sử, bảng vật tư STEM (BOM) và hướng dẫn đi dây LED 3 đợt.
- Các bản xem trước mô hình in 3D rời (CAD 3D HTML):
  - `mo_phong_duong_bang_may_bay_3d.html`
  - `mo_phong_u_phao_3d.html`
  - `mo_phong_ho_boc_pha_a1_3d.html`
  - `mo_phong_cau_muong_thanh_3d.html`
  - `mo_phong_ham_ton_cuon_3d.html`
  - `vo_hop_man_hinh_35inch_va_ui.html`
