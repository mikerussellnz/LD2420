#include <LD2420.h>

LD2420 ld2420(Serial);
LD2420::DATA ld_data;

void setup()
{
  Serial.begin(115200);
}

void loop() 
{
  if (ld2420.readState(ld_data))
  {
    Serial.print("LD2420 Triggered: ");
    Serial.print(ld_data.triggered);
    if (ld_data.triggered) 
    {
       Serial.print("YES Range: ");
       Serial.print(ld_data.range);
    }
    else 
    {
       Serial.println("NO");
    }
  }
}

