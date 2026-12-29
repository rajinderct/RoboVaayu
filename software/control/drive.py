import sys
import time

import serial  # pyserial

BAUD = 115200
SEND_INTERVAL_S = 0.2   # must be well under the 500 ms watchdog


def build_command(direction: str, speed: int = 150) -> str:
    direction = direction.upper()
    if direction not in "FBLRS":
        raise ValueError(f"unknown direction: {direction}")
    if direction == "S":
        return "S\n"
    if not 0 <= speed <= 255:
        raise ValueError("speed must be 0-255")
    return f"{direction} {speed}\n"


def drive(port: str, direction: str, speed: int, seconds: float) -> None:
    with serial.Serial(port, BAUD, timeout=0.1) as ser:
        time.sleep(2)  # ESP32 usually resets when the port opens; let it boot
        end = time.time() + seconds
        try:
            while time.time() < end:
                ser.write(build_command(direction, speed).encode())
                time.sleep(SEND_INTERVAL_S)
        finally:
            ser.write(build_command("S").encode())  # always stop on exit


if __name__ == "__main__":
    # usage: python drive.py /dev/cu.usbserial-XXXX F 150 3
    port, direction, speed, seconds = sys.argv[1], sys.argv[2], int(sys.argv[3]), float(sys.argv[4])
    drive(port, direction, speed, seconds)