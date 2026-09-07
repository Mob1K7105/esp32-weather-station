#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <SPI.h>
#include <DHT.h>
#include <thread>
#include <chrono>

#define DHT22_PIN  21 // ESP32 pin GPIO21 connected to DHT22 sensor
#define LED1 15

#define TFT_CS   27
#define TFT_DC   16
#define TFT_RST  17

DHT dht22(DHT22_PIN, DHT22);

float tempC = 0;
float tempCbfr = 0;
bool isfirstreading = true;
bool istoowide = false;
const int maxPoints = 14;
float data[maxPoints];
int counter = 0;
int starx = 30;
bool firstrun = true;
bool humidreading = false;

int graphLeft = 30;
int graphTop = 40;
int graphWidth = 270;
int graphHeight = 170;
const int horBar = 4;
const int verBar = 4;

int lowerBound = 250;
int higherBound = 265;

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

void line(float oldx, float oldy, float newx, float newy, uint16_t linecolor) {
  tft.drawLine(oldx, oldy, newx, newy, linecolor);
}

float sensorRead(bool humidreading) {
  if (!humidreading) {
    float temperature = dht22.readTemperature();
    return temperature;
  }
  else if (humidreading) {
    float humidity = dht22.readHumidity();
    return humidity;
  }
}

void setScale() {
  float value = sensorRead(humidreading);
  
  if (!humidreading) {
    lowerBound = (value - (value * 0.05)) * 10;
    higherBound = (value + (value * 0.05)) * 10;
  }
  else if (humidreading) {
    lowerBound = (value - (value * 0.2)) * 10;
    higherBound = (value + (value * 0.4)) * 10;
  }
}

void graphLine() {
  int horc = 1; 
  int horLineSpace = graphHeight / (horBar + 1);
  for (int i = 0; i < horBar; i++) {
    horc = 1 + i;
    line(graphLeft, graphTop + (horLineSpace * horc), graphLeft + graphWidth, graphTop + (horLineSpace * horc), ILI9341_WHITE);

    float tempGraph = (higherBound / 10.0)
                - ((higherBound - lowerBound) / 10.0)
                * horc / (horBar + 1);

    tft.setTextColor(ILI9341_WHITE);
    tft.setTextSize(1);
    tft.setCursor(3, graphTop + horLineSpace * horc - 4);
    tft.println(tempGraph, 1); // Show one decimal place
  }

  int verInterval = 3;
  int verc = 1;

  for (int i = 0; i < verBar; i++) {
    verc = 1 + i;
    int lineX = round((graphWidth / (maxPoints - 1)) * 
       (verInterval * verc)); 
    
    line(lineX, graphTop, lineX, graphTop + graphHeight, ILI9341_WHITE);

    tft.setTextColor(ILI9341_WHITE);
    tft.setTextSize(1);
    tft.setCursor(lineX - 3, 220);
    tft.println(verInterval * verc, 1); // Show one decimal place
  } 
}

void setup() {
  pinMode(LED1, OUTPUT);
  Serial.begin(115200);
  dht22.begin(); // initialize the DHT22 sensor

  SPI.begin(18,19,23,27);

  setScale();

  tft.begin();
  tft.setRotation(1);
  tft.fillScreen(ILI9341_BLACK);

  if (!humidreading) {
      tft.setTextColor(ILI9341_WHITE);
    tft.setTextSize(3);
    tft.setCursor(15, 10);
    tft.println("Temperature (c)");
  }
  else if (humidreading) {
    tft.setTextColor(ILI9341_WHITE);
    tft.setTextSize(3);
    tft.setCursor(15, 10);
    tft.println("Humidity (%)");
  }

  tft.drawRect(graphLeft, graphTop, graphWidth, graphHeight, ILI9341_WHITE);
}

void loop() {
  bool isoutofrange = false;

  tempC = sensorRead(humidreading);

  int oldY = map(tempCbfr * 10, lowerBound, higherBound, 210, 40);
  int newY = map(tempC * 10, lowerBound, higherBound, 210, 40);
  int x = starx + 20;

  istoowide = (x >= 300);
  
  if (istoowide == true) {
    istoowide = false;

    for (int i = 0; i < counter - 1; i++) {
      data[i] = data[i + 1];
    }

    data[counter - 1] = newY;


    tft.fillRect(
    graphLeft + 1,
    graphTop + 1,
    graphWidth - 2,
    graphHeight - 2,
    ILI9341_BLACK);
    

    graphLine();

    if (oldY < graphTop ||
    oldY > graphTop + graphHeight ||
    newY < graphTop ||
    newY > graphTop + graphHeight ||
    x > graphLeft + graphWidth) {
    isoutofrange = true;
  }

  starx = graphLeft;

    for (int i  = 0; i < counter - 1; i++)
     {
      x = starx + 20;
      line(starx, data[i], x, data[i + 1], ILI9341_RED);
      starx += 20;
    }

      tempCbfr = tempC;
      digitalWrite(LED1, LOW);
      delay(1000);
      return;
  }
  else if (!istoowide) {
    digitalWrite(LED1, HIGH);

  tempC = sensorRead(humidreading);
  

  if (isfirstreading) {
    tempCbfr = tempC;

    graphLine();

    data[0] = map(tempC * 10, lowerBound, higherBound, 210, 40);
    counter = 1;

    isfirstreading = false;
    return;
  }

if (counter < maxPoints) {
  data[counter] = newY;
}

  if (!isoutofrange) {
    line(starx, oldY, x, newY, ILI9341_RED);
  }

  starx += 20;
  tempCbfr = tempC;
  if (firstrun && counter < maxPoints) {
  counter++;
  }

  digitalWrite(LED1, LOW);
  delay(1000);

  }

}