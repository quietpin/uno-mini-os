# UNO MiniOS

A small command-line interface for the Arduino UNO. Open the Serial Monitor, type a command, and the board responds.

It shows how pins, memory and voltage work without writing any code. Good for beginners, classrooms, or just poking around with a board.

# Setup

1. Open os/os.ino in the Arduino IDE.
2. Select Arduino UNO and your port, then upload.
3. Open the Serial Monitor and set it to 9600 baud and Newline.
4. Type help.

If nothing shows up, check the baud rate and line ending first.

# Commands

Commands are case sensitive. ADD works, add does not.

- help - shows all commands
- info - shows board details
- echo text - prints the text back
- uptime - shows time since the board started
- reboot - restarts the board
- ADD a b - adds two numbers
- SUB a b - subtracts two numbers
- MUL a b - multiplies two numbers
- DIV a b - divides two numbers
- pinHigh n - sets pin n to 5V
- pinLow n - sets pin n to 0V
- pinRead n - reads pin n (1 or 0)
- measureVoltage n - reads analog pin A0 to A5 in volts
- analogVoltage pin value - PWM output on a pin, value from 0 to 255
- ramUsage - shows RAM used and free
- store text - saves text to EEPROM
- viewStorage - shows the saved text
- storageUsage - shows how much EEPROM is used
- clearStorage - erases the EEPROM

# Notes

- pinHigh, pinLow and pinRead work on pins 2 to 13. Pins 0 and 1 are used for USB serial.
- analogVoltage only works on PWM pins: 3, 5, 6, 9, 10 and 11. It prints nothing when it runs.
- measureVoltage 0 reads A0, measureVoltage 1 reads A1, and so on.
- analogVoltage switches the pin on and off quickly. A multimeter shows the average voltage.
- EEPROM keeps its data when power is off. RAM does not.

# Safety

- Never put more than 5V on any pin.
- Use a resistor with LEDs.
- Stick to low voltage parts. Do not connect anything to mains power.

# Troubleshooting

- Nothing in the Serial Monitor: check 9600 baud and Newline.
- Unknown command: check spelling and capital letters.
- Board keeps restarting after reboot: some clone boards have an old bootloader. Upload any other sketch to fix it.
