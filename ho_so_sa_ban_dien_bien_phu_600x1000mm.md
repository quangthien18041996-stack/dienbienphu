# Hồ Sơ Dữ Liệu & Thiết Kế Sa Bàn Chiến Dịch Điện Biên Phủ (600 mm × 1000 mm)

Tài liệu này tổng hợp dữ liệu lịch sử, địa hình thực địa và hệ quy chiếu tỷ lệ kỹ thuật nhằm mô phỏng và chế tạo sa bàn 3D Chiến dịch Điện Biên Phủ (13/3/1954 – 7/5/1954) trên kích thước chuẩn **600 mm × 1000 mm**.

---

## 1. Tổng Quan Lịch Sử & Địa Hình Thực Địa

- **Vị trí:** Thung lũng (lòng chảo) Mường Thanh, tỉnh Điện Biên — cánh đồng lớn nhất vùng Tây Bắc, bao bọc bởi các dãy núi cao trùng điệp.
- **Kích thước lòng chảo thực tế:** Dài khoảng **15–20 km** theo trục Bắc – Nam, rộng trung bình **6–8 km** theo trục Đông – Tây.
- **Độ cao:** Mặt lòng chảo ở cao độ **400–500 m** so với mực nước biển; các quả đồi phòng thủ phía Đông cao hơn mặt lòng chảo **35–55 m**; các dãy núi bao quanh cao hơn mặt lòng chảo **250–550 m**.
- **Thủy văn & Giao thông:**
  - **Sông Nậm Rốm** chảy dọc trục Bắc – Nam xuyên qua giữa lòng chảo, chia Phân khu Trung tâm thành tả ngạn (phía Đông – dãy đồi A1, C1, C2, D1, E1) và hữu ngạn (phía Tây – sân bay Mường Thanh, Hầm Đờ Cát, cụm Huguette/Claudine).
  - **Quốc lộ 41** (nay là QL 279) nối từ Tuần Giáo qua Him Lam vào Mường Thanh; tuyến đường Bắc – Nam nối Lai Châu – Độc Lập – Mường Thanh – Hồng Cúm – Thượng Lào.
- **Cấu trúc Tập đoàn cứ điểm của Pháp:** Gồm **3 phân khu**, **8–10 trung tâm đề kháng** với **49 cứ điểm** liên hoàn, 2 sân bay (Mường Thanh & Hồng Cúm), tổng binh lực cao điểm ~16.200 quân do Tướng De Castries (Đờ Cát) chỉ huy.

---

## 2. Thông Số Kỹ Thuật Sa Bàn (600 mm × 1000 mm)

| Thông số | Giá trị | Ghi chú kỹ thuật |
| :--- | :--- | :--- |
| **Kích thước khung đế** | **600 mm (Tây–Đông) × 1000 mm (Bắc–Nam)** | Trục `X`: `0 → 600 mm` (Tây → Đông), Trục `Y`: `0 → 1000 mm` (Bắc → Nam) |
| **Phạm vi thực địa mô phỏng** | **9,0 km × 15,0 km** | Bao trọn toàn bộ 3 phân khu + vành đai núi đặt trận địa pháo của quân ta |
| **Tỷ lệ mặt bằng (ngang)** | **1 : 15.000** | `1 mm` trên sa bàn = `15 m` thực địa (`100 mm` = `1,5 km`) |
| **Tỷ lệ độ cao (đứng)** | **1 : 6.000** (Phóng đại đứng `2,5×`) | `1 mm` chiều cao = `6 m` chênh cao thực tế (có thể chỉnh `1,0× – 3,5×` trên mô hình 3D) |
| **Cốt nền lòng chảo (Z nền)** | **15 mm** (tính từ mặt đáy khung đế) | Đáy sông Nậm Rốm khoét xuống `Z ≈ 11 mm` |
| **Chiều cao tổng thể sa bàn** | **~105 – 115 mm** | Đồi A1 nổi cao `+8,3 mm` (`Z ≈ 23,3 mm`); đỉnh núi vành đai cao `~95–110 mm` |
| **Lưới tọa độ thi công** | **100 mm × 100 mm** (6 × 10 ô) | Mỗi ô tương ứng `1,5 km × 1,5 km` thực địa |

---

## 3. Bảng Tọa Độ Các Cứ Điểm & Hạng Mục Trọng Yếu Trên Sa Bàn

*(Gốc tọa độ `O(0, 0)` ở góc **Tây Bắc** của mặt sa bàn; `X` tăng về phía Đông, `Y` tăng về phía Nam; `ΔZ` là độ cao nổi so với mặt lòng chảo ở tỷ lệ phóng đại `2,5×`)*

### A. Phân Khu Bắc (Vành đai tiền tiêu phía Bắc)
| Địa danh / Cứ điểm | Tên tiếng Pháp | X (mm) | Y (mm) | ΔZ (mm) | Vai trò & Mốc lịch sử |
| :--- | :--- | :---: | :---: | :---: | :--- |
| **Cụm cứ điểm Him Lam** | Béatrice | 435 | 315 | +7,5 | 3 quả đồi án ngữ QL41 phía Đông Bắc. Trận mở màn **Đợt 1 (13/3/1954)**, quân ta tiêu diệt trong đêm. |
| **Đồi Độc Lập** | Gabrielle | 275 | 195 | +8,5 | Đồi bầu dục dài độc lập phía Bắc, khống chế đường đi Lai Châu. Bị tiêu diệt rạng sáng **15/3/1954 (Đợt 1)**. |
| **Bản Kéo** | Anne-Marie | 185 | 295 | +5,0 | Cứ điểm cửa ngõ Tây Bắc. Bị quân ta bao vây bức hàng ngày **17/3/1954 (Đợt 1)**. |

### B. Phân Khu Trung Tâm (Lòng chảo Mường Thanh)
| Địa danh / Cứ điểm | Tên tiếng Pháp | X (mm) | Y (mm) | ΔZ (mm) | Vai trò & Mốc lịch sử |
| :--- | :--- | :---: | :---: | :---: | :--- |
| **Sân bay Mường Thanh** | — | 265→295 | 360→455 | 0,0 | Đường băng dài ~1,4 km (`~95 mm`), yết hầu tiếp tế đường không. Bị quân ta đào hào cắt đôi trong **Đợt 2**. |
| **Hầm Đờ Cát (SCH Pháp)** | Epervier | 290 | 480 | +1,0 | Sở chỉ huy Tập đoàn cứ điểm bên hữu ngạn Nậm Rốm. Quân ta bắt sống tướng De Castries lúc **17h30 ngày 7/5/1954 (Đợt 3)**. |
| **Cầu Mường Thanh** | Cầu Bailey | 322 | 478 | +0,5 | Cầu sắt bắc qua sông Nậm Rốm nối khu trung tâm với dãy đồi phía Đông. |
| **Cụm Huguette (206, 311A/B)** | Huguette | 220 | 415 | +1,5 | 8 cứ điểm phòng thủ dọc phía Tây sân bay Mường Thanh. Bị vây lấn & tiêu diệt trong **Đợt 2**. |
| **Cụm Claudine (310)** | Claudine | 240 | 515 | +1,5 | 5 cứ điểm bảo vệ phía Tây Nam Mường Thanh. Bị bẻ gãy trong **Đợt 3**. |
| **Đồi E1** | Dominique 1 | 360 | 410 | +7,0 | Cao điểm cực Bắc của dãy đồi phía Đông. Quân ta đánh chiếm đêm **30/3/1954 (Đợt 2)**. |
| **Đồi D1** | Dominique 2 | 382 | 442 | +8,0 | Cao điểm khống chế lòng chảo, nay là nơi đặt Tượng đài Chiến thắng. Chiếm đêm **30/3/1954 (Đợt 2)**. |
| **Đồi C1** | Éliane 1 | 388 | 478 | +7,5 | Giằng co ác liệt 20 ngày đêm giữa ta và địch. Hoàn toàn làm chủ đêm **1/5/1954 (Đợt 3)**. |
| **Đồi C2** | Éliane 4 | 372 | 502 | +6,0 | Đồi trung gian phía Tây Nam C1, bảo vệ cầu Mường Thanh. Chiếm rạng sáng **7/5/1954 (Đợt 3)**. |
| **Đồi A1** | Éliane 2 | 395 | 522 | +9,0 | **"Chìa khóa" của Điện Biên Phủ** (cao ~50 m). Khối bộc phá 960 kg nổ lúc **20h30 ngày 6/5/1954**, dứt điểm rạng sáng **7/5/1954**. |

### C. Phân Khu Nam (Hồng Cúm)
| Địa danh / Cứ điểm | Tên tiếng Pháp | X (mm) | Y (mm) | ΔZ (mm) | Vai trò & Mốc lịch sử |
| :--- | :--- | :---: | :---: | :---: | :--- |
| **Cụm cứ điểm Hồng Cúm** | Isabelle | 300 | 825 | +2,0 | Cách Mường Thanh ~5,2 km (`~345 mm`). Gồm 2.000 quân + pháo binh chi viện, bị chia cắt và đầu hàng tối **7/5/1954**. |
| **Sân bay Hồng Cúm** | — | 325 | 865 | 0,0 | Đường băng dã chiến phía Nam dài ~1 km (`~65 mm`). |

### D. Lực Lượng & Trận Địa Của Quân Ta (QĐND Việt Nam)
| Hạng mục | Vị trí trên sa bàn (X, Y mm) | Ghi chú |
| :--- | :---: | :--- |
| **Trận địa Pháo 105mm (Bắc – Đông Bắc)** | `(485, 165)` và `(140, 145)` | Hầm pháo khoét sâu vào sườn núi, chế áp Phân khu Bắc và sân bay Mường Thanh. |
| **Trận địa Pháo 105mm (Đông)** | `(525, 430)` | Yểm trợ trực tiếp tiến công dãy đồi phía Đông (E1, D1, C1, A1). |
| **Trận địa Pháo 105mm (Tây)** | `(85, 460)` | Bắn thẳng vào Mường Thanh, Huguette, Claudine và khu pháo binh địch. |
| **Hướng Sở chỉ huy Mường Phăng** | Góc Đông Bắc `(565, 120)` | Cách lòng chảo ~25 km về phía Đông Bắc (đánh dấu mũi tên chỉ hướng trên sa bàn). |

---

## 4. Tóm Tắt 3 Đợt Tiến Công (56 Ngày Đêm)

1. **Đợt 1 (13/3 – 17/3/1954):** Tiến công mở màn, tiêu diệt hoàn toàn **Him Lam (13/3)**, **Đồi Độc Lập (15/3)** và bức hàng **Bản Kéo (17/3)** — đập tan toàn bộ Phân khu Bắc, mở toang cánh cửa vào lòng chảo.
2. **Đợt 2 (30/3 – 26/4/1954):** Đợt dài ngày và ác liệt nhất. Quân ta đồng loạt đánh chiếm các cao điểm phía Đông (**E1, D1, C1**), giằng co quyết liệt tại **Đồi A1**; đồng thời đào hơn **200 km giao thông hào** vây lấn, siết chặt vòng vây và cắt đôi **Sân bay Mường Thanh**, triệt đường tiếp tế của địch.
3. **Đợt 3 (1/5 – 7/5/1954):** Tổng công kích. Đánh chiếm hoàn toàn **C1 (1/5)**, kích nổ khối bộc phá 960 kg tại **Đồi A1 (đêm 6/5)**, dứt điểm A1 & C2 rạng sáng **7/5**; chiều **7/5/1954** quân ta vượt Cầu Mường Thanh đánh chiếm **Hầm Đờ Cát (17h30)** và thu phục **Hồng Cúm** trong đêm, kết thúc toàn thắng chiến dịch.

---

## 5. Bảng Kê Chi Tiết Mô Hình STEM & Vật Liệu Chế Tạo (Theo Phong Cách Sa Bàn Trưng Bày)

Để sa bàn **600 × 1000 mm** vừa sinh động như ảnh mẫu vừa đúng bố cục địa hình – lịch sử, danh mục chi tiết và vị trí bố trí hợp lý như sau:

| Hạng mục mô hình | Số lượng gợi ý | Vật liệu thi công gợi ý | Vị trí bố trí hợp lý (X, Y mm) |
| :--- | :---: | :--- | :--- |
| **Biển tiêu đề dựng phía Bắc** | 1 bảng (~290×60 mm) | Giấy in màu dán bìa cứng / Formex + 2 que gỗ dựng | Cạnh Bắc `(300, 12)` — dòng chữ *"Chiến dịch Điện Biên Phủ (1954) — 56 ngày đêm làm nên một huyền thoại"* |
| **Hầm Đờ Cát (Vòm tôn cuốn bán trụ)** | 1 hầm chính + 2 hầm phụ | Giấy bìa sóng (carton gợn sóng) uốn cong sơn nâu gỉ | Chính: Hầm Đờ Cát `(290, 480)` kèm cột cờ đỏ sao vàng; Phụ: Đồi C1 `(388, 478)` & Hồng Cúm `(300, 825)` |
| **Chòi công sự mái gỗ nâu** | 1 chòi | Que kem / gỗ balsa sơn nâu | Đỉnh Đồi A1 `(395, 522)` kèm cờ đỏ sao vàng |
| **Lán hầm ngụy trang lưới xanh** | 2 lán | Khung que gỗ phủ lưới nhựa/lưới mắt cáo màu xanh lá | Cụm Claudine `(245, 515)` & Hồng Cúm `(342, 835)` |
| **Sân bay đường băng đen vạch trắng** | 2 đường băng | Bìa đen / giấy nhám mịn vẽ vạch trắng đứt đoạn | Mường Thanh `(268,362)→(292,452)` dài ~95 mm; Hồng Cúm `(318,835)→(332,895)` dài ~65 mm |
| **Mô hình Máy bay (C-47 / Bearcat)** | 2 chiếc | Giấy gấp / nhựa mô hình sơn xanh đậm | Đậu trên Sân bay Mường Thanh `(280, 405)` và Sân bay Hồng Cúm `(325, 865)` |
| **Xe tăng M24 Chaffee** | 3 chiếc | Mô hình xe tăng nhựa nhỏ sơn xanh ghi xám | Mường Thanh `(265, 458)`, chân Đồi A1 `(368, 530)`, Hồng Cúm `(282, 810)` |
| **Khẩu pháo 105mm (bánh xe đen)** | 6 khẩu | Mô hình pháo nhựa / tự chế bằng ống hút & nút chai | 4 trận địa pháo ta trên sườn núi `(485,165)`, `(140,145)`, `(525,430)`, `(85,460)`; 2 pháo địch ở Mường Thanh `(255,485)` & Hồng Cúm `(315,815)` |
| **Tượng chiến sĩ bộ đội & lính** | ~45–50 tượng | Tượng lính nhựa mini (cao 15–20 mm) sơn xanh rêu | Rải trên dãy núi đá yểm trợ pháo, trong giao thông hào, xung phong lên Him Lam, Độc Lập, Đồi A1 và vượt Cầu Mường Thanh |
| **Giao thông hào nổi uốn lượn** | ~1,8 m tổng dài | Dải bìa carton gợn sóng cắt cao 4–5 mm uốn cong sơn nâu | Bao vây quanh Mường Thanh, cắt ngang Sân bay Mường Thanh, áp sát Đồi A1, C1, Him Lam, Độc Lập và Hồng Cúm |
| **Cầu Mường Thanh (Cầu Bailey)** | 1 cầu (~26×9 mm) | Que tăm / lưới kẽm sơn ghi xám | Bắc qua sông Nậm Rốm tại `(322, 478)` |
| **Sông Nậm Rốm & Bờ đá cuội** | Suốt chiều dài 1000 mm | Keo nến / sơn xanh dương bóng + sỏi trắng nhỏ rải 2 bờ | Chảy dọc từ `(352, 0)` qua `(322, 478)` xuống `(268, 1000)` |
| **Núi đá bao quanh, nền cát & rêu xanh** | Phủ toàn sa bàn | Xốp EPS/giấy bồi sơn xám đá; cát mịn phủ lòng chảo; mút rêu xanh xé vụn | Vành đai núi 3 phía + rêu bụi rải trên sườn đá và thung lũng |
| **Biển cắm cọc tên địa danh** | 15–19 biển nhỏ | Giấy trắng in tên dán lên tăm tre cắm thẳng đứng | Cắm tại từng cứ điểm theo bảng tọa độ Mục 3 |

---

## 6. Hệ Ký Hiệu Quân Sự & Mạch Đèn LED 3 Đợt (Chuẩn Sa Bàn Bảo Tàng)

Nếu thi công theo phong cách **Sa bàn Quân sự LED** (như ảnh mẫu bảo tàng), hệ ký hiệu chuẩn gồm:

| Ký hiệu quân sự | Quy cách & Số lượng | Cách thi công gợi ý cho bản 600 × 1000 mm |
| :--- | :---: | :--- |
| **Mũi tên tiến công ruột đỏ viền trắng đuôi én + Đèn LED 5mm** | **24 mũi tên** (8 Đợt 1, 8 Đợt 2, 8 Đợt 3) | Cắt decal/mica đỏ dán lên nền trắng viền 2 mm; khoan lỗ Ø5 mm ở đầu mũi tên luồn bóng **LED Đỏ** (Đợt 1), **LED Xanh dương** (Đợt 2), **LED Vàng cam** (Đợt 3) đấu qua công tắc 3 kênh 5V/12V |
| **Biển ký hiệu Sân bay (Nền trắng viền đen, hình máy bay ✈ đen)** | **2 biển** | Sân bay Mường Thanh (~`36 × 78 mm`) tại `(252, 365)`; Sân bay Hồng Cúm (~`28 × 56 mm`) tại `(325, 808)` |
| **Hầm lô cốt tôn cuốn màu bạc** | **13 cụm hầm** | Cuộn giấy bạc/nhôm gợn sóng thành vòm bán trụ dài 12–18 mm, tập trung ở Mường Thanh `(278, 478)`, vành đai Huguette/Claudine và Hồng Cúm `(295, 868)` |
| **Vòng dây thép gai xoắn ốc** | **2 vòng khép kín** | Quấn dây đồng/thép mảnh Ø0,5 mm quanh ống bút bi tạo lò xo, uốn vòng bao quanh Hầm Đờ Cát (đường kính ~55 mm) và Hồng Cúm (~42 mm) |
| **Thẻ tên địa danh chuẩn bảo tàng** | **18 thẻ phẳng** | In chữ đen đậm nền trắng viền mảnh dán sát chân từng đồi/bản: `ĐỒI HIM LAM`, `ĐỒI ĐỘC LẬP`, `BẢN KÉO`, `BẢN TÀ PÓ`, `E1`, `D1`, `D2`, `D3`, `A2`, `C1`, `A3`, `A1`, `MƯỜNG THANH`, `BẢN BAN`, `BẢN MÈ`, `BẢN BÓNG LÀI`, `BẢN TEN`, `BẢN HỒNG CÚM` |
| **Màu địa hình tương phản cao** | Toàn sa bàn | Lòng chảo sơn màu **đất đỏ cam Tây Bắc**, sườn núi & chỏm đồi phủ **xanh rêu rừng**, sông Nậm Rốm + 4 nhánh suối sơn **xanh lam**, đường giao thông kẻ **nét đen đậm** |
