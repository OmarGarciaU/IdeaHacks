#include <FastLED.h>

#define LED_PIN     6      // Digital pin connected to the LED ring
#define NUM_LEDS    24     // Number of LEDs in your ring (change to match yours)
#define BRIGHTNESS  50     // Set brightness (0-255)
#define LED_TYPE    WS2812B
#define COLOR_ORDER GRB    // Color order (most WS2812 use GRB)

CRGB leds[NUM_LEDS];

// Function prototypes
void colorWipe(CRGB color, uint8_t wait);
void singleColor(CRGB color);

const int trigPin = 9;
const int echoPin = 10;

bool close = false;

void setup() {

  FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS).setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(BRIGHTNESS);
  
  // Clear the LEDs
  FastLED.clear();
  FastLED.show();

  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
  // Send a 10-microsecond pulse to trigger
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Measure the echo pulse duration
  long duration = pulseIn(echoPin, HIGH);

  // Calculate distance in centimeters
  float distance = duration * 0.034 / 2;

  if(distance < 10.0){
    close = true;
  }else if(distance > 10.0){
    close = false;
  }

  if(!close){
    Serial.println("Green Wipe");
    colorWipe(CRGB::Green, 50);
    delay(50);
  }else{
    Serial.println("Single Blue");
    singleColor(CRGB::Blue);
    delay(50);
  }
  

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  //delay(500);
}

//-----------Methods-----------------
void singleColor(CRGB color) {
  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = color;
  }
  FastLED.show();
}

void colorWipe(CRGB color, uint8_t wait) {
  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = color;
    FastLED.show();
    delay(wait);
  }
  
  // Clear all LEDs
  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = CRGB::Black;
    FastLED.show();
    delay(wait);
  }
}

