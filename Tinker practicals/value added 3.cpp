const int ldrPin = A0;
const int led1Pin = 11;
const int led2Pin = 10;
const int led3Pin = 9;
const int darkThreshold = 400;
const int lightThreshold = 450;
bool lightsOn = false;

void setup() {
  pinMode(led1Pin, OUTPUT);
  pinMode(led2Pin, OUTPUT);
  pinMode(led3Pin, OUTPUT);
  Serial.begin(9600);
  Serial.println("Smart Street Light System Initialized...");
}

void loop() {
  int ldrValue = analogRead(ldrPin);
  Serial.print("LDR Sensor Value: ");
  Serial.print(ldrValue);
  if (ldrValue < darkThreshold && !lightsOn) {
    setStreetLights(HIGH);
    lightsOn = true;
    Serial.println(" -> Status: DARK (Street Lights ON)");
  } else if (ldrValue > lightThreshold && lightsOn) {
    setStreetLights(LOW);
    lightsOn = false;
    Serial.println(" -> Status: BRIGHT (Street Lights OFF)");
  } else {
    Serial.println(lightsOn ? " -> Status: ON" : " -> Status: OFF");
  }
  delay(300);
}

void setStreetLights(int state) {
  digitalWrite(led1Pin, state);
  digitalWrite(led2Pin, state);
  digitalWrite(led3Pin, state);
