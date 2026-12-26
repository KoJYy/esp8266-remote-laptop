# ESP8266 Remote Laptop Controller

Prototipe kontrol laptop dari HP lewat ESP8266 yang dicolok ke USB (FTDI).
ESP8266 menjalankan web server kecil; perintah dari HP diteruskan lewat
serial ke daemon Python di laptop untuk shutdown, restart, sleep, lock, dan
cek status.

## Isi repo

| File | Fungsi |
|---|---|
| `remote_laptop.ino` | Sketch utama: web server + halaman tombol kontrol, kirim perintah via Serial |
| `laptop_daemon.py` | Daemon laptop: baca Serial, eksekusi `SHUTDOWN`/`RESTART`/`SLEEP`/`LOCK`/`STATUS`, balas `AT` dengan `OK` |
| `esp1_usb_dongle.ino` | Varian ESP-NOW: ESP #1 (USB ke laptop) mengirim data serial ke gateway |
| `esp2_gateway.ino` | Varian ESP-NOW: ESP #2 gateway WiFi+ESP-NOW (kerangka eksperimen) |
| `esp_single_bridge.ino` | Kerangka bridge Serial ↔ TCP/WiFi satu ESP |

## Cara pakai (`remote_laptop.ino`)

1. Ganti placeholder `ssid` / `password` di sketch dengan WiFi lokal.
2. Flash lewat Arduino IDE (board package ESP8266, pilih D1 mini / NodeMCU).
3. Pasang ESP ke port USB laptop, cek port serial (mis. `/dev/ttyUSB0`).
4. Install dependency dan jalankan daemon:

   ```sh
   pip install pyserial
   python3 laptop_daemon.py /dev/ttyUSB0
   ```

5. Buka Serial Monitor 115200, catat IP yang dicetak (`IP: 192.168.x.x`),
   lalu buka `http://<IP>/` dari HP di jaringan yang sama.

Perintah `SLEEP`, `LOCK`, `SHUTDOWN`, `RESTART` butuh hak akses yang sesuai
di laptop (systemd/logind). `STATUS` menjalankan `sensors`, `uptime`, dan
`free -h` lalu mengirim outputnya ke halaman web.

## Varian ESP-NOW

`esp1_usb_dongle.ino` + `esp2_gateway.ino` adalah eksperimen dua modul:
ESP #1 mengirim data serial ke ESP #2 lewat ESP-NOW. Isi `gatewayMac[]` di
ESP #1 dan `dongleMac[]` di ESP #2 dengan MAC masing-masing (terlihat di
serial monitor). `esp2_gateway.ino` mengirim data mentah ke `8.8.8.8:80`
sebagai proof-of-concept — ini bukan proxy HTTP penuh dan belum dipakai
produksi.

## Catatan keamanan

- Endpoint `/cmd?q=...` di `remote_laptop.ino` **tanpa autentikasi** dan
  memakai HTTP biasa. Siapa pun di LAN yang sama bisa mengirim perintah
  shutdown/restart ke laptop. Pakai hanya di jaringan tepercaya dan jangan
  diekspos ke internet.
- Halaman web tidak punya CSRF token; jangan buka sambil menjelajah situs
  lain di jaringan yang sama.
- Kredensial WiFi hanya placeholder di repo — isi di salinan lokal dan
  jangan di-commit.
- Daemon memakai `subprocess.run` dengan daftar argumen (tanpa shell).
