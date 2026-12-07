#include <LiquidCrystal.h>

int BuzzerPin = 10;
int LedRed = 12;
int LedGreen = 11;
int SoilMoistureSensor = A0;
int WaterPump = 13;

// LCD connections
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

void setup()
{
    pinMode(WaterPump, OUTPUT);
    pinMode(LedRed, OUTPUT);
    pinMode(LedGreen, OUTPUT);
    pinMode(BuzzerPin, OUTPUT);

    Serial.begin(9600);

    lcd.begin(16, 2);
    pinMode(BuzzerPin, OUTPUT);

    lcd.clear();
    lcd.setCursor(0, 0);

    String message1 = "Automated Plant";
    String message2 = "Watering System";

    for (int i = 0; i < message1.length(); i++) {
        lcd.print(message1.charAt(i));
        delay(100);
    }

    lcd.setCursor(0, 1);

    for (int i = 0; i < message2.length(); i++) {
        lcd.print(message2.charAt(i));
        delay(100);
    }

    delay(2500);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Moisture =");
    lcd.setCursor(0, 1);
    lcd.print("Water Pump =");
}

void loop()
{
    int Sensor = analogRead(SoilMoistureSensor);
    int mappedValue = map(Sensor, 0, 1023, 0, 100);

    // Show moisture percentage
    lcd.setCursor(11, 0);
    lcd.print(mappedValue);
    lcd.print("%  ");

    lcd.setCursor(13, 1);
    if (mappedValue < 30) {              // soil is dry
        digitalWrite(WaterPump, HIGH);
        digitalWrite(LedRed, HIGH);
        digitalWrite(LedGreen, LOW);
        digitalWrite(BuzzerPin, HIGH);
        lcd.print("ON ");
    } else {                             // soil is moist enough
        digitalWrite(WaterPump, LOW);
        digitalWrite(LedRed, LOW);
        digitalWrite(LedGreen, HIGH);
        digitalWrite(BuzzerPin, LOW);
        lcd.print("OFF");
    }

    Serial.print("Moisture: ");
    Serial.print(mappedValue);
    Serial.println("%");

    delay(500);
}
