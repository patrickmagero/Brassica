#include <DHTesp.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

DHTesp dht;
Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  Serial.begin(115200);
  dht.setup(4, DHTesp::DHT22); // Testing DHT22 on GPIO 4
  pinMode(12, OUTPUT);         // Power for Leaf Sensor (Pulsed Excitation)
  pinMode(13, OUTPUT);         // Buzzer
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println("OLED failed!");
    for(;;);
  }
  display.clearDisplay();
  display.setTextColor(WHITE);
}

void loop() {
  digitalWrite(12, HIGH);      // Turn on Leaf Sensor power
  delay(10);                   // Wait for stability
  int leafValue = analogRead(34); 
  digitalWrite(12, LOW);       // Turn off power (Electrolysis Mitigation)

  TempAndHumidity data = dht.getTempAndHumidity();

  display.clearDisplay();
  display.setCursor(0,0);
  display.print("Temp: "); display.print(data.temperature); display.println("C");
  display.print("Leaf Raw: "); display.println(leafValue);
  
  // Quick Alarm Test
  if(leafValue < 1000) { // Simulating "Wet" condition
    display.println("STATE: WET");
    digitalWrite(13, HIGH); 
  } else {
    display.println("STATE: DRY");
    digitalWrite(13, LOW);
  }
  
  display.display();
  delay(2000);
}