const int sensorPin = A0;
const int ledPin = 8;

const float SENSOR_MAX = 876.0;  
const float DRY_LIMIT = 30.0;    

const unsigned long READ_INTERVAL = 1000;   
const unsigned long BLINK_INTERVAL = 250;   
unsigned long lastReadTime = 0;
unsigned long lastBlinkTime = 0;

bool soilIsDry = false;
bool ledOn = false;

void setup()
{
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
  readMoisture();  }

void loop()
{
  unsigned long now = millis();

    if (now - lastReadTime >= READ_INTERVAL)
  {
    lastReadTime += READ_INTERVAL;  // adding the interval stops small delays piling up
    readMoisture();
  }

    if (soilIsDry)
  {
    if (now - lastBlinkTime >= BLINK_INTERVAL)
    {
      lastBlinkTime += BLINK_INTERVAL;
      ledOn = !ledOn;
      digitalWrite(ledPin, ledOn ? HIGH : LOW);
    }
  }
  else
  {
    ledOn = false;
    digitalWrite(ledPin, LOW);
    lastBlinkTime = now;  
  }
}

void readMoisture()
{
  int sensorValue = analogRead(sensorPin);
  float moisture = (sensorValue / SENSOR_MAX) * 100;
  soilIsDry = (moisture < DRY_LIMIT);

  Serial.print("Sensor Reading: ");
  Serial.println(sensorValue);

  Serial.print("Moisture Percentage: ");
  Serial.print(moisture);
  Serial.println("%");

  if (soilIsDry)
  {
    Serial.println("Soil is Dry - LED BLINKING");
  }
  else
  {
    Serial.println("Soil Moisture is Sufficient - LED OFF");
  }

  Serial.println("--------------------");
}
