int baseline = 0;
int celsius = 0;
int fahrenheit = 0;

void setup()
{
  pinMode(A0, INPUT);
  Serial.begin(9600); // Fixed: Standard baud rate for Serial Monitor
    
  pinMode(2, OUTPUT); // Green LED
  pinMode(3, OUTPUT); // Blue LED
  pinMode(4, OUTPUT); // Yellow LED
}

void loop()
{
  baseline = 40;
  
  // Fixed: Correct Tinkercad mapping formula for the TMP36 sensor
  celsius = map(((analogRead(A0) - 20) * 3.04), 0, 1023, -40, 125);
                 
  fahrenheit = ((celsius * 9) / 5 + 32);
  
  // Print readings to the Serial Monitor
  Serial.print(celsius);
  Serial.print(" C, ");
  Serial.print(fahrenheit);             
  Serial.println(" F");
                 
  // LED Logic based on temperature thresholds
  if (celsius < baseline) {
    // Below 40°C: All LEDs off
    digitalWrite(2, LOW);
    digitalWrite(3, LOW);
    digitalWrite(4, LOW);
  } 
  else if (celsius < baseline + 10) {
    // 40°C to 49°C: Green LED turns ON
    digitalWrite(2, HIGH);
    digitalWrite(3, LOW);
    digitalWrite(4, LOW);
  } 
  else if (celsius < baseline + 20) {
    // 50°C to 59°C: Green and Blue LEDs ON
    digitalWrite(2, HIGH);
    digitalWrite(3, HIGH);
    digitalWrite(4, LOW);
  } 
  else {
    // 60°C and above: All LEDs ON (Green, Blue, Yellow)
    digitalWrite(2, HIGH);
    digitalWrite(3, HIGH);
    digitalWrite(4, HIGH);
  }
  
  delay(1000);
}
