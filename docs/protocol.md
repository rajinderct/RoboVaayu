# Serial Protocol (ESP32 motor controller)

- Link: USB serial, 115200 baud, newline-terminated (`\n`)
- Commands: `F <speed>`, `B <speed>`, `L <speed>`, `R <speed>`, `S`
- Speed: 0-255 (default 150 if omitted)
- Replies: `OK` on a valid command, `ERR unknown command` otherwise
- Watchdog: motors stop if no valid command arrives within 500 ms
  (the controller prints `WATCHDOG STOP`)
- Sender must repeat the command at least every ~200 ms to keep moving
- Motors are stopped at power-up