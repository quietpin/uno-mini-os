// MiniOS for Arduino UNO by Arhan(quietpin)
// A tiny command system for learning about pins, memory and voltage.
// Serial Monitor settings: baud 9600, line ending "Newline".

#include <EEPROM.h>     // EEPROM = memory that is NOT erased when power goes off
#include <avr/wdt.h>    // watchdog timer, used by the reboot command

// Lets us look at how much RAM is being used
extern int __heap_start, *__brkval;

String command = "";    // the text the user types is kept here

void setup()
{
  Serial.begin(9600);   // start talking to the computer at 9600 speed

  // Pins 2 to 13 start as outputs (0 and 1 are used by USB, so we leave them)
  for(int i=2; i<=13; i++)
    pinMode(i, OUTPUT);

  Serial.println("Ready! Enter the command.");
  Serial.print("UNO> ");
}

void loop()
{
  // Do something only when the user has sent a line of text
  if(Serial.available())
  {
    command = Serial.readStringUntil('\n');   // read until Enter is pressed
    command.trim();                           // remove spaces at both ends
    Serial.println(command);                  // show back what was typed

    // ---------- MEMORY: EEPROM (keeps data after power off) ----------

    // store <text> : saves text in EEPROM, one letter per byte
    if(command.indexOf("store") == 0)
    {
      String data = command.substring(5);     // everything after "store"
      data.trim();

      // update() writes only if the byte changed, which saves EEPROM life
      for(int i = 0; i < data.length(); i++)
        EEPROM.update(i, data[i]);
      EEPROM.update(data.length(), '\0');     // '\0' marks the end of the text

      Serial.print("Stored : ");
      Serial.println(data);
    }

    // viewStorage : reads the saved text back, until the end mark
    else if(command.indexOf("viewStorage") == 0)
    {
      int i = 0;
      char c;

      while((c = EEPROM.read(i)) != '\0' && i < 1024)
      {
        Serial.print(c);
        i++;
      }

      Serial.println();
    }

    // clearStorage : an empty EEPROM byte is 0xFF, so we fill everything with it
    else if(command.indexOf("clearStorage") == 0)
    {
      for(int i=0; i<EEPROM.length(); i++)
        EEPROM.update(i, 0xFF);

      Serial.println("Cleared");
    }

    // storageUsage : counts the bytes that are not empty
    else if(command.indexOf("storageUsage") == 0)
    {
      int count = 0;

      for(int i=0; i<EEPROM.length(); i++)
        if(EEPROM.read(i) != 0xFF)
          count++;

      Serial.print("EEPROM storage used out of 1024 bytes = ");
      Serial.println(count);

      float percent = (count/1024.0) * 100;   // 1024.0 keeps the decimals

      Serial.print("Storage% used = ");
      Serial.print(percent);
      Serial.println("%");
    }

    // ---------- MEMORY: RAM (working memory, erased on power off) ----------

    // ramUsage : free RAM is the gap between the heap and the stack
    else if(command.startsWith("ramUsage"))
    {
      int v;   // a variable on the stack, its address tells us where the stack is
      int freeRam = (int)&v - (__brkval == 0 ? (int)&__heap_start : (int)__brkval);
      int used = 2048 - freeRam;

      Serial.print("RAM used out of 2048 bytes = ");
      Serial.println(used);

      Serial.print("RAM free = ");
      Serial.println(freeRam);

      Serial.print("RAM% used = ");
      Serial.print((used / 2048.0) * 100);
      Serial.println("%");
    }

    // ---------- PINS: digital (only ON or OFF) ----------

    // pinHigh <n> : sends 5V out of the pin (ON)
    else if(command.startsWith("pinHigh"))
    {
      int pin = command.substring(7).toInt();   // the number after "pinHigh"

      if(pin < 2 || pin > 13)
        Serial.println("Use pins 2 to 13");
      else
      {
        pinMode(pin, OUTPUT);       // make sure the pin is in output mode
        digitalWrite(pin, HIGH);

        Serial.print("Pin made high = ");
        Serial.println(pin);
      }
    }

    // pinLow <n> : makes the pin 0V (OFF)
    else if(command.startsWith("pinLow"))
    {
      int pin = command.substring(6).toInt();

      if(pin < 2 || pin > 13)
        Serial.println("Use pins 2 to 13");
      else
      {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, LOW);

        Serial.print("Pin made low = ");
        Serial.println(pin);
      }
    }

    // pinRead <n> : checks if a voltage is present on the pin (1) or not (0)
    else if(command.startsWith("pinRead"))
    {
      int pin = command.substring(7).toInt();

      if(pin < 2 || pin > 13)
        Serial.println("Use pins 2 to 13");
      else
      {
        pinMode(pin, INPUT);        // switch the pin to listening mode

        Serial.print("Pin ");
        Serial.print(pin);
        Serial.print(" = ");
        Serial.println(digitalRead(pin));
      }
    }

    // ---------- MATH ----------
    // All four work the same way: split "ADD 2 3" into the two numbers.

    else if(command.startsWith("ADD"))
    {
      String args = command.substring(3);    // " 2 3" -> after trim: "2 3"
      args.trim();

      int space = args.indexOf(' ');         // position of the space, -1 if none

      if(space == -1)
        Serial.println("Try : ADD 2 3");
      else
      {
        int a = args.substring(0, space).toInt();    // text before the space
        int b = args.substring(space + 1).toInt();   // text after the space

        Serial.print("Sum = ");
        Serial.println(a + b);
      }
    }

    else if(command.startsWith("SUB"))
    {
      String args = command.substring(3);
      args.trim();

      int space = args.indexOf(' ');

      if(space == -1)
        Serial.println("Try : SUB 5 3");
      else
      {
        int a = args.substring(0, space).toInt();
        int b = args.substring(space + 1).toInt();

        Serial.print("Difference = ");
        Serial.println(a - b);
      }
    }

    else if(command.startsWith("MUL"))
    {
      String args = command.substring(3);
      args.trim();

      int space = args.indexOf(' ');

      if(space == -1)
        Serial.println("Try : MUL 4 3");
      else
      {
        int a = args.substring(0, space).toInt();
        int b = args.substring(space + 1).toInt();

        Serial.print("Multiplication = ");
        Serial.println(a * b);
      }
    }

    else if(command.startsWith("DIV"))
    {
      String args = command.substring(3);
      args.trim();

      int space = args.indexOf(' ');

      if(space == -1)
        Serial.println("Try : DIV 7 2");
      else
      {
        int a = args.substring(0, space).toInt();
        int b = args.substring(space + 1).toInt();

        if(b == 0)
          Serial.println("Cannot divide by zero");
        else
        {
          Serial.print("Division = ");
          Serial.println((float)a / b);   // (float) keeps the decimal part
        }
      }
    }

    // ---------- PINS: analog (voltage in steps) ----------

    // analogVoltage <pin> <0-255> : fake analog output using PWM.
    // The pin switches ON and OFF very fast, and the average works like a voltage.
    // Only pins 3, 5, 6, 9, 10, 11 (marked with ~) can do this.
    else if(command.startsWith("analogVoltage"))
    {
      String args = command.substring(13);
      args.trim();

      int space = args.indexOf(' ');

      if(space == -1)
        Serial.println("Try : analogVoltage 9 128");
      else
      {
        int pin = args.substring(0, space).toInt();
        int number = args.substring(space + 1).toInt();

        analogWrite(pin, number);   // 0 = always OFF, 255 = always ON
      }
    }

    // measureVoltage <0-5> : reads A0 to A5. 0 means 0V and 1023 means 5V.
    else if(command.startsWith("measureVoltage"))
    {
      int pin = command.substring(14).toInt();

      if(pin < 0 || pin > 5)
        Serial.println("Pin must be 0 to 5");

      else
      {
        int reading = analogRead(A0 + pin);       // A0 + 2 means A2
        float voltage = reading * 5.0 / 1023.0;   // turn 0-1023 into 0-5 volts

        Serial.print("Voltage = ");
        Serial.println(voltage);
      }
    }

    // ---------- SYSTEM ----------

    // uptime : millis() counts milliseconds since the board started
    else if(command == "uptime")
    {
      unsigned long sec = millis() / 1000;

      Serial.print(sec / 60);     // full minutes
      Serial.print(" min ");
      Serial.print(sec % 60);     // % gives the leftover seconds
      Serial.println(" sec");
    }

    // echo <text> : prints back whatever comes after "echo"
    else if(command.startsWith("echo"))
    {
      String text = command.substring(4);
      text.trim();
      Serial.println(text);
    }

    // info : facts about the board
    else if(command == "info")
    {
      Serial.println("MiniOS v0.1");
      Serial.println("Board: Arduino UNO");
      Serial.println("CPU: ATmega328P @ 16 MHz");
      Serial.println("RAM: 2048 bytes, EEPROM: 1024 bytes");
    }

    // reboot : the watchdog resets the whole chip if we don't feed it in time.
    // We start it with 15 ms and then wait, so it resets the board.
    else if(command == "reboot")
    {
      Serial.println("Rebooting...");
      Serial.flush();             // wait until the text is fully sent

      wdt_enable(WDTO_15MS);
      while(true);                // do nothing, wait for the reset
    }

    // help : list of all commands
    else if(command == "help")
    {
      Serial.println("store <text>");
      Serial.println("viewStorage, clearStorage, storageUsage");
      Serial.println("ramUsage");
      Serial.println("pinHigh <n>, pinLow <n>, pinRead <n>");
      Serial.println("ADD/SUB/MUL/DIV <a> <b>");
      Serial.println("measureVoltage <0-5>");
      Serial.println("analogVoltage <pin> <0-255>");
      Serial.println("echo <text>");
      Serial.println("uptime, info, reboot");
    }

    // Nothing above matched, so the command is unknown
    else
    {
      Serial.print("Unknown command: ");
      Serial.println(command);
      Serial.println("Type help for the list.");
    }

    Serial.print("UNO> ");   // ready for the next command
  }
}
