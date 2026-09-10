# BLE Notify

1. รีโหลดบอร์ด LotusDevkit ใน KBIDE แล้วเปิดหมวด **Module** จะพบคำสั่ง BLE ต่อจาก Read Knob
2. วาง `BLE begin name` ใน setup ตั้งชื่อเป็น `LotusDevkit`
3. วาง `BLE notify` ใน loop ต่อข้อความหรือตัวเลขที่ต้องการส่ง และหน่วงเวลา เช่น 1000 ms
4. ใช้แอป BLE client เชื่อมต่อ `LotusDevkit` แล้วเปิด Notify ที่ characteristic ด้านล่าง

- Service UUID: `4fafc201-1fb5-459e-8fcc-c5c9c331914b`
- Characteristic UUID: `beb5483e-36e1-4688-b7f5-ea07361b26a8`
- `BLE connected` ใช้ตรวจสอบการเชื่อมต่อ แต่ไม่ได้หมายความว่า client เปิด Notify แล้ว

ใช้ไลบรารี BLE ของ Arduino ESP32: `BLEDevice.h`, `BLEServer.h`, `BLEUtils.h`, `BLE2902.h`
บอร์ดนี้รวมซอร์สไลบรารีจาก Arduino ESP32 1.0.4 ไว้ใน `include/ble` และตั้ง include path ใน `context.json` แล้ว
แนวทางสร้าง service และ descriptor อ้างอิง [ตัวอย่าง Espressif](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/ble.html)

ข้อมูลตัวเลขจะถูกแปลงเป็นข้อความ ไม่มีการเติม newline ให้อัตโนมัติ
ข้อความยาวจะถูกแบ่งครั้งละ 20 ไบต์ โดยเว้น 10 ms หลังส่งแต่ละแพ็กเก็ต
ฝั่งรับต้องรวมไบต์ก่อนแปลงเป็น UTF-8 โดยเฉพาะข้อความภาษาไทย และกำหนดตัวคั่นข้อความเองหากจำเป็น
ข้อความว่างจะไม่ส่งแพ็กเก็ต ข้อมูลที่ส่งก่อนเริ่มต้น/ก่อนเชื่อมต่อ/ก่อนเปิด Notify จะถูกข้าม ไม่มีคิวเก็บย้อนหลัง
เมื่อหลุดการเชื่อมต่อ บอร์ดจะเปิด advertising ใหม่ และ client ต้องเปิด Notify อีกครั้ง
เรียก begin เพียงครั้งเดียวใน setup; การเรียกซ้ำจะใช้ชื่อเดิม
ถ้าใช้ while รอ `BLE connected` ให้ใส่ delay เช่น 100 ms ในลูปรอด้วย

ตัวอย่าง Arduino (ใช้ header ในโฟลเดอร์ include ของบอร์ด):

```cpp
#include "LotusBLENotify.h"

void setup() {
  LotusBLENotify::begin("LotusDevkit");
}

void loop() {
  LotusBLENotify::notify(String(millis()));
  delay(1000);
}
```
