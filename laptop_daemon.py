#!/usr/bin/env python3
"""
Laptop Remote Daemon — jalan di laptop, dengerin serial dari ESP
Otomatis execute command: SHUTDOWN, RESTART, SLEEP, LOCK, STATUS
"""

import serial, sys, os, json, time, subprocess

PORT = sys.argv[1] if len(sys.argv) > 1 else "/dev/ttyUSB0"
BAUD = 115200

def get_status():
    info = {}
    try:
        out = subprocess.run(["sensors"], capture_output=True, text=True, timeout=5)
        info["sensors"] = out.stdout.strip()
    except:
        info["sensors"] = "N/A"
    try:
        out = subprocess.run(["uptime"], capture_output=True, text=True, timeout=5)
        info["uptime"] = out.stdout.strip()
    except:
        info["uptime"] = "N/A"
    try:
        out = subprocess.run(["free", "-h"], capture_output=True, text=True, timeout=5)
        info["memory"] = out.stdout.strip()
    except:
        info["memory"] = "N/A"

    lines = []
    for k, v in info.items():
        lines.append(f"=== {k.upper()} ===")
        lines.append(v)
    return "\n".join(lines)

commands = {
    "SHUTDOWN": "systemctl poweroff -i",
    "RESTART": "systemctl reboot -i",
    "SLEEP": "systemctl suspend -i",
    "LOCK": "loginctl lock-session",
}

if __name__ == "__main__":
    print(f"[*] Laptop Remote Daemon — {PORT} @ {BAUD}")
    while True:
        try:
            s = serial.Serial(PORT, BAUD, timeout=1)
            print(f"[+] Connected")
            break
        except serial.SerialException:
            print(f"[-] Waiting for {PORT}...")
            time.sleep(2)

    while True:
        try:
            line = s.readline().decode().strip()
            if not line: continue
            print(f"[<] {line}")

            if line == "STATUS":
                status = get_status()
                s.write(status.encode())
                print(f"[>] Status sent ({len(status)}B)")
            elif line in commands:
                print(f"[!] {commands[line]}")
                subprocess.run(commands[line].split(), timeout=10)
            elif line == "AT":
                s.write(b"OK\r\n")
        except serial.SerialException:
            print("[-] Reconnecting...")
            time.sleep(2)
            while True:
                try:
                    s = serial.Serial(PORT, BAUD, timeout=1)
                    print(f"[+] Reconnected")
                    break
                except: time.sleep(2)
        except KeyboardInterrupt:
            print("\n[*] Stopped.")
            s.close()
            sys.exit(0)
        except Exception as e:
            print(f"[!] {e}")
