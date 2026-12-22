/*


TO DO!!
- ADD STATE LOGIC TO MENU BUTTON
    MENU PRESSED MENU OPENS OK PRESSED SUB MENU OPENS MENNU PRESSED GOES BACK IN MENUS UNTIL EXITS MAIN MENU
  



*/

#include <Arduino.h>
#include <TFT_eSPI.h>
#include <SPI.h>
#include <SD.h>
#include <BluetoothA2DPSource.h>
#include <math.h>
#include "Menu.h"
#include "MenuRenderer.h"

//#define TFT_CS 5    // D5 chip select pin
//#define TFT_RST 4   // D4 reset pin
//#define TFT_DC 2    // D2 data/command pin

// making tft object here so ui can use the object
TFT_eSPI tft = TFT_eSPI();

// bluetooth menu items
MenuItem blueItems[] = {
  {"Connect", 10},
  {"Seek", 11},
  {"Disconnect", 12}
};

// main menu items
MenuItem mainItems[] = {
  {"Settings", 0},
  {"Bluetooth", 1},
  {"About",2}
};

// playlists
MenuItem playlistItems[] = {
  {"mgla folder", 50},
  {"something else folder", 51}
};

// songs from playlist
MenuItem songItems[] = {
  {"Mgla Age of ecxuse I", 100},
  {"Mgla Age of ecxuse II", 101},
  {"Mgla Age of ecxuse III", 102},
  {"Mgla Age of ecxuse V", 103}
};


Menu MainMenu("Main Menu", mainItems, 3);
Menu BlueMenu("Bluetooth", blueItems, 3);

MenuRenderer renderer(tft);

#include "uiElement.h"
#include "SD_shi.h"

enum Btn : uint8_t{BTN_PREV, BTN_PLAY, BTN_NEXT,BTN_MENU,BTN_COUNT};
const uint8_t btnPins[BTN_COUNT] = {25,26,27,32};

volatile uint8_t pendingMask = 0;
volatile uint32_t lastPressMs[BTN_COUNT] = {0};

// noise gen variables
const float sample_rate = 44100.0;
const float frequency = 440.0;
const float deltaAngle = 2.0 * PI * frequency / sample_rate;

// a2dp object shi
BluetoothA2DPSource a2dp_source;

volatile bool btn_pressed = false;
bool btn1_toggle_state = false;

template <uint8_t N>
void IRAM_ATTR onButton() {
  uint32_t now = millis();
  if (now - lastPressMs[N] > 40) {     // debounce
    lastPressMs[N] = now;
    pendingMask |= (1 << N);
  }
}

// based on button press call a draw function from ui.h
void update() {
  if (btn_pressed) {
    btn_pressed = false;
    btn1_toggle_state = !btn1_toggle_state;

    if (btn1_toggle_state) renderer.draw(MainMenu);
    else                   drawScreen_1();
  }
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

  for(uint8_t i = 0; i < BTN_COUNT; i++) pinMode(btnPins[i], INPUT_PULLUP);
  attachInterrupt(btnPins[BTN_PREV], onButton<BTN_PREV>, FALLING);
  attachInterrupt(btnPins[BTN_PLAY], onButton<BTN_PLAY>, FALLING);
  attachInterrupt(btnPins[BTN_NEXT], onButton<BTN_NEXT>, FALLING);
  attachInterrupt(btnPins[BTN_MENU], onButton<BTN_MENU>, FALLING);

  // a2dp shittiä
  a2dp_source.set_data_callback_in_frames(get_data_frames);
  a2dp_source.set_volume(50);

  //a2dp_source.start("JBL TUNE710BT");
  
  tft.begin();
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);
  //renderer.draw(MainMenu);
  drawScreen_init();
  delay(2000);
  drawScreen_1();
}

void handleInput() {
  noInterrupts();
  uint8_t mask = pendingMask;
  pendingMask = 0;
  interrupts();

  if(mask & (1 << BTN_PREV)) {drawScreen_init();};
  if(mask & (1 << BTN_PLAY)) {renderer.draw(BlueMenu);};
  if(mask & (1 << BTN_NEXT)) {drawScreen_1();};
  if(mask & (1 << BTN_MENU)) {
    
    renderer.draw(MainMenu);
  };
}

void loop() {
  handleInput();
  //update();
}
