# SPI Master-Slave LED Example

This project demonstrates **two-way communication** between an **Arduino Mega (Master)** and an **Arduino Uno (Slave)** using the **SPI protocol**.  

- When the **Master transmits `0xB0`**, the Slave receives it and turns on **LED at PC0**.  
- When the **Slave responds with `0xB0`**, the Master receives it and turns on **LED at PF0**.  

Currently, the implementation uses **polling** (busy-waiting on the `SPIF` flag).  
Future improvement: switch to **interrupt-driven SPI**.

---

## 🔌 Hardware Connections

| Signal | Arduino Mega (Master) | Arduino Uno (Slave) |
|--------|------------------------|----------------------|
| MOSI   | 51 (PB2)               | 11 (PB3)             |
| MISO   | 50 (PB3)               | 12 (PB4)             |
| SCK    | 52 (PB1)               | 13 (PB5)             |
| SS     | 53 (PB0)               | 10 (PB2)             |
| LED    | PF0 (Master side)      | PC0 (Slave side)     |
| GND    | GND                    | GND                  |

---

## 📜 How It Works

1. **Master** sends `0xB0` via SPI.  
2. **Slave** receives `0xB0` → turns ON LED (PC0).  
3. **Slave** transmits back `0xB0`.  
4. **Master** receives `0xB0` → turns ON LED (PF0).  

---

## ⚙️ Files

- `master/master_spi.c` → Code for Arduino Mega (Master)  
- `slave/slave_spi.c` → Code for Arduino Uno (Slave)  

---

## 🚀 Next Steps

- Replace polling with **SPI interrupts**.  
- Expand to multi-byte transfers.  
- Test with **logic analyzer** for debugging.  
