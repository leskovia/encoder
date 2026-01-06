Encoder HID for SparkFun Pro Micro

Wiring
- Encoder pin A -> Arduino pin 4
- Encoder pin B -> Arduino pin 5
- Encoder switch (button) common -> GND
- Encoder switch (button) other -> Arduino pin 3

Notes
- Inputs use internal pull-ups; the button is active LOW.
- If rotation direction is inverted, swap A/B wires or invert handling in code.
- The sketch uses the Keyboard HID library, so the board must support USB HID (e.g., Pro Micro, Leonardo, Micro).

Build & flash
```bash
pio run -e sparkfun_promicro16 -t upload
```

Files
- `src/main.cpp`: encoder + button HID implementation (sends Up/Down and Enter)
- `platformio.ini`: build environment `sparkfun_promicro16`

Troubleshooting
- If keystrokes repeat unexpectedly, increase `DEBOUNCE_MS` in `src/main.cpp`.
- If the board doesn't enumerate as HID, verify bootloader/board selection in `platformio.ini`.

License
- Unlicensed; feel free to adapt for personal projects.