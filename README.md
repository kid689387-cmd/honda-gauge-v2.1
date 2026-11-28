# อู่ช่างวัตร ฟรีดอม — HONDA GAUGE V3.0 SD Edition

สมาร์ทเกจสำหรับมอเตอร์ไซค์ Honda หัวฉีดที่ใช้สาย K-Line บนบอร์ด ESP32-2432S028 (CYD จอ 2.8")
อ่านค่าเซนเซอร์สด อ่านโค้ดเสีย และลบโค้ด

## ไฟล์ที่ได้จากการคอมไพล์ (หน้า Releases → latest)

| ไฟล์ | ใช้ตอนไหน |
|---|---|
| `honda-gauge-ili9341-full.bin` | แฟลชครั้งแรกผ่าน USB ที่ address `0x0` (บอร์ดที่ทดสอบแล้ว HW-458) |
| `honda-gauge-st7789-full.bin` | ใช้แทนตัวบน ถ้าจอขาวหรือสีเพี้ยน |
| `...-ota.bin` | อัปเดตผ่าน WiFi จากเมนู SET → WIFI UPDATE |

## หน้าจอ (V3.0)

แตะหน้าเกจเพื่อเปิดเมนู มี 8 หน้า

- **เกจ** วงโค้งรอบเครื่อง ความเร็ว อุณหภูมิเครื่อง และ BAT / TPS / MAP / IAT
- **ข้อมูล** ค่าทั้งหมด 14 ค่า (INJ, IGN, O2, STFT/LTFT แสดง -- จนกว่าจะยืนยันกับรถจริง)
- **ตรวจเช็ก** เทียบค่ากับช่วงแนะนำทั่วไปตอนเดินเบา (ไม่ใช่ค่าเฉพาะรุ่น)
- **รหัสเสีย** อ่าน/ล้าง พร้อมคำอธิบายภาษาไทย
- **สถิติ** ค่าสูงสุด ชั่วโมงเครื่อง จำนวนสตาร์ต ตัวนับน้ำมันเครื่อง (บันทึกเฉพาะตอนต่อรถจริง)
- **กราฟ** รอบและอุณหภูมิ 30 วินาทีล่าสุด
- **K-LINE** อ่านตารางข้อมูลดิบจาก ECU
- **ตั้งค่า** ความสว่าง โหมดกลางวัน/กลางคืน รอบสูงสุดของเกจ กลับสี/ทัช โหมดสาธิต TX กลับขั้ว อัปเดต WiFi

## ECU TOOL (V3.0)

เมนู → ปุ่มเขียว **ECU TOOL** (ธีมดำ-เขียวนีออน) เป้าหมายแรก Wave 110i กล่อง K1M

- **LINK / INFO** ปลุก ECU แล้วอ่านรหัสกล่อง (อ่านอย่างเดียว) ต้องปิดโหมดสาธิตก่อน
- **READ / BACKUP / FILES / WIFI / BT** ยังไม่เปิดใช้งาน แต่ละหน้าบอกเหตุผล
- **UI TEST** ทดสอบหน้าจอการทำงาน (กดสลับ สำเร็จ / ล้มเหลว) ไม่ได้ต่อ ECU
- ไม่มีโค้ดเขียน ECU (WRITE / FLASH) ในเฟิร์มแวร์

## เปลี่ยนโลโก้ตอนเปิดเครื่อง

ตั้งค่า → WiFi → อัปเดต / เปลี่ยนโลโก้ ผ่าน WiFi แล้วต่อ WiFi `HondaGauge` (รหัส `12345678`) เปิด `192.168.4.1`
เลือกรูปจากมือถือ เลือก "พอดีจอ" หรือ "เต็มจอ" แล้วกด บันทึกโลโก้ เว็บจะย่อรูปเป็น 320×240 ให้เอง
รูปเก็บในหน่วยความจำของบอร์ด อัปเดตเฟิร์มแวร์แล้วไม่หาย

## ทดสอบหน้าจอบนคอมพิวเตอร์

`tools/sim/run.sh` วาดทุกหน้าลงไฟล์ `tools/sim/out/sheet.png` โดยไม่ต้องใช้บอร์ด

## การต่อสาย (ช่อง Expansion 3.3V / IO27 / IO22 / GND)

| CYD | วงจร K-Line |
|---|---|
| IO27 | TX |
| IO22 | RX |
| 3.3V | VCC ฝั่งลอจิก (เฉพาะ L9637D/โมดูล) |
| GND | GND |

ไฟเลี้ยงบอร์ด: Mini560 5V → ขา VIN + GND บนขั้ว Serial (ห้ามต่อ 12V ตรง)

**TX INVERT** ในหน้า SET: เปิด (ON) ถ้าใช้วงจรทรานซิสเตอร์, ปิด (OFF) ถ้าใช้ L9637D หรือโมดูลสำเร็จ

## หมายเหตุ

- ตาราง 0x11 (ค่าเซนเซอร์) ใช้รูปแบบที่พบในรถ Honda หลายรุ่น บางรุ่นอาจเรียงต่างกัน ดูหน้า RAW แล้วแจ้งเพื่อปรับ
- การอ่านโค้ดเสียยังเป็นรุ่นทดลอง ต้องทดสอบกับรถจริง
- ลบโค้ดแล้วถ้ายังไม่ซ่อมจุดเสีย โค้ดจะกลับมา

## ฟอนต์ไทย

ข้อความภาษาไทยบนจอใช้ฟอนต์ Loma จากโครงการ TLWG (GPL พร้อม font exception) แปลงเป็นไฟล์ `src/thai_font.h`
(18px) ด้วย `tools/make_font.py` ส่วน `src/thai_shape.cpp` จัดตำแหน่งวรรณยุกต์ไม่ให้ซ้อนสระ


## MicroSD and firmware update safety

- The SD tab mounts the CYD microSD card on VSPI (SCK=18, MISO=19, MOSI=23, CS=5).
- Use a FAT32-formatted microSD card and place the matching OTA file in the card root. CSV logging is written to `logNNN.csv` in the card root. The logger is stopped and flushed before an SD remount or OTA operation.
- The SD firmware picker accepts only the panel-specific application image `honda-gauge-<panel>-ota.bin` (for example, `honda-gauge-ili9341-ota.bin`).
- Do not place or select `*-full.bin` for an in-device SD/Wi-Fi update. A full image is a merged bootloader + partition table + app image and is intended for first-time USB flashing at address `0x0`.
- The SD updater checks the OTA filename for the compiled panel, ESP image magic (`0xE9`), and application partition size before calling `Update`. It does not write to a motorcycle ECU.
- A successful GitHub build does not replace testing the physical SD wiring, card format, and board revision.


## MicroSD and firmware update safety

- The SD tab mounts the CYD microSD card on VSPI (SCK=18, MISO=19, MOSI=23, CS=5).
- Use a FAT32-formatted microSD card and place the matching OTA file in the card root. CSV logging is written to `logNNN.csv` in the card root. The logger is stopped and flushed before an SD remount or OTA operation.
- The SD and Wi-Fi update handlers accept only the panel-specific application image `honda-gauge-<panel>-ota.bin` (for example, `honda-gauge-ili9341-ota.bin`).
- Do not use `*-full.bin` for an in-device SD/Wi-Fi update. A full image is a merged bootloader + partition table + app image and is intended for first-time USB flashing at address `0x0`.
- The in-device updater checks the filename, ESP image magic (`0xE9`), and app partition capacity (SD path) before writing. It does not write to a motorcycle ECU.
- A successful GitHub build does not replace testing the physical SD wiring, card format, and board revision.
