#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>
#include <BluetoothA2DPSource.h>
#include <math.h>
#include <ui.h>


#define TFT_CS 5    // D5 chip select pin
#define TFT_RST 4   // D4 reset pin
#define TFT_DC 2    // D2 data/command pin

#define BTN_PIN 35

int pressCount = 0;

const float sample_rate = 44100.0;
const float frequency = 440.0;
const float deltaAngle = 2.0 * PI * frequency / sample_rate;

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);
BluetoothA2DPSource a2dp_source;

void draw() {
/*  tft.fillScreen(0x0000);
  // tft.drawRGBBitmap(0,0, cherry_blossom, cherry_blossom_width, cherry_blossom_height);
  tft.setCursor(5,20);
  tft.setTextSize(3);
  tft.println(pressCount);
*/
  drawScreen_1();
}

int32_t get_data_frames(Frame *frame, int32_t frame_count) {
  // generate your sound data 
  // return the effective length in bytes
  static float angle = 0.0;

  for(int i = 0; i < frame_count; i++){
    int16_t sample = 10000.0 * sin(angle);

    frame[i].channel1 = sample;
    frame[i].channel2 = sample;

    angle += deltaAngle;
    if (angle > 2.0 * PI){
      angle -= 2.0 * PI;
    }

  }

  return frame_count;
}

void setup() {
  Serial.begin(115200);

  tft.initR(INITR_BLACKTAB); // initialize a ST7735S chip
  tft.setRotation(0);
  tft.fillScreen(ST77XX_BLACK);
  
  // a2dp shittiä
  a2dp_source.set_data_callback_in_frames(get_data_frames);
  a2dp_source.set_volume(50);

  tft.setTextColor(ST77XX_GREEN);
  tft.setCursor(10,20);
  tft.setTextSize(1);
  tft.println("starting a2dp. seeking device");

  a2dp_source.start("JBL TUNE710BT");

  pinMode(BTN_PIN, INPUT);
  
}

void loop() {
  if (digitalRead(BTN_PIN) == HIGH) {
    pressCount += 1;
    draw();
    delay(100);
  }
  delay(1000);
}
