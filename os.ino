#include <EEPROM.h>

void setup() 
{
  Serial.begin(9600);
  Serial.println("GIVE COMMAND TO THE ARDUINO UNO.")
}

void loop() 
{
  if(Serial.avaiable() > 0)
  {
    String command = Serial.readString();
    command.trim()

    Serial.print("UNO>\t");
    Serial.println(command);

    
  }
}

void saveStringToEEPROM(int startAddress, String text)
{
  int len = text.length();

  for(int i=0; i<len; i++)
  {
    EEPROM.write(startAddr + i, text[i]);
  }
  EEPROM.write(len, '\0');
}

String readStringFromEEPROM(int startAddr) {
  String result = "";
  char ch = EEPROM.read(startAddr);
  int i = 0;
  
  while (ch != '\0' && (startAddr + i) < EEPROM.length()) {
    result += ch;
    i++;
    ch = EEPROM.read(startAddr + i);
  }
  return result;
}