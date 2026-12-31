/*
TO DO!!
  - Add bluetooth connectivity and remember previous bluetooth devices
  - Add sd card reading 
  - Add settings reading from sd card
  - Add reading of music files from sd card..
  - add pause/play next previous..
  - song search/scrolling to find a song or something like that maybe?
*/

#include <Arduino.h>
#include <esp_bt.h>
#include <TFT_eSPI.h>
#include <SPI.h>
#include <SD.h>
#include <BluetoothA2DPSource.h>
#include <AudioTools.h>
#include "AudioTools/AudioCodecs/CodecMP3Helix.h"
#include "AudioTools/Disk/AudioSourceSD.h"
#include "ui/Menu.h"
#include "ui/MenuRenderer.h"

//#define TFT_CS 5    // D5 chip select pin
//#define TFT_RST 4   // D4 reset pin
//#define TFT_DC 2    // D2 data/command pin
// SD cs pin 14

int sdCS = 14;

// making tft object here so ui can use the object
TFT_eSPI tft = TFT_eSPI();
File miFile;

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

int currentSong = 0;
int songCount = 0;
uint32_t lastAudioMs = 0;

// songs from playlist
const int MAX_SONGS = 50;
MenuItem songItems[MAX_SONGS];
Menu SongMenu("Songs", songItems, 0);


Menu MainMenu("Main Menu", mainItems, 3);
Menu BlueMenu("Bluetooth", blueItems, 3);
Menu PlaylistMenu("Playlist", playlistItems, 2);


MenuRenderer renderer(tft);

#include "SD_shi.h"
#include "ui/uiElement.h"

enum Screen : uint8_t {SCREEN_PLAYER, SCREEN_MENU};
Screen screen = SCREEN_PLAYER;

const uint8_t MAX_DEPTH = 4;
Menu* menuStack[MAX_DEPTH];
uint8_t menu_depth = 0;

Menu* currentMenu() {return menuStack[menu_depth - 1];}

void pushMenu(Menu& m) {
  if(menu_depth >= MAX_DEPTH) return;
  m.reset();
  menuStack[menu_depth++] = &m;
  screen = SCREEN_MENU;
  renderer.draw(m);
}

void closeMenus() {
  menu_depth = 0;
  screen = SCREEN_PLAYER;
  drawScreen_1();
}

void popMenu() {
  if(menu_depth > 1){
    menu_depth--;
    renderer.draw(*currentMenu());
  } else {
    closeMenus();
  }
}

enum Btn : uint8_t{BTN_PREV, BTN_PLAY, BTN_NEXT,BTN_MENU,BTN_COUNT};
const uint8_t btnPins[BTN_COUNT] = {25,26,27,32};

volatile uint8_t pendingMask = 0;
volatile uint32_t lastPressMs[BTN_COUNT] = {0};

// noise gen variables
uint8_t channels = 2;
const float sample_rate = 44100.0;
const float frequency = 440.0;
const float deltaAngle = 2.0 * PI * frequency / sample_rate;

// bufferrs
BufferRTOS<uint8_t> buffer(16*1024, 1, pdMS_TO_TICKS(500), 0);
QueueStream<uint8_t> queue(buffer);

// sound sstuffff
AudioSourceSD audioSdSource("/Media/Playlist_1", ".mp3", sdCS);
MP3DecoderHelix decoder;
AudioPlayer player(audioSdSource, queue, decoder);
BluetoothA2DPSource a2dp_source;

volatile uint32_t underruns = 0;

int32_t get_data(Frame *frames, int32_t count){
  size_t wanted = count * sizeof(Frame);
  size_t got = queue.readBytes((uint8_t *) frames, wanted);
  if(got < wanted) underruns++;
  memset((uint8_t *) frames + got, 0, wanted - got);
  return count;
}

volatile uint32_t isrCount[BTN_COUNT] = {0};

void IRAM_ATTR handlePress(uint8_t n) {
  isrCount[n]++;   // debounce
  lastPressMs[n] = millis();
  pendingMask |= (1 << n);

}

void IRAM_ATTR isrPrev() {handlePress(BTN_PREV);}
void IRAM_ATTR isrPlay() {handlePress(BTN_PLAY);}
void IRAM_ATTR isrNext() {handlePress(BTN_NEXT);}
void IRAM_ATTR isrMenu() {handlePress(BTN_MENU);}

volatile bool btStateChanged = false;

void onBtState(esp_a2d_connection_state_t state, void* obj){
  btStateChanged = true;
}

void btConnect() {
  if(a2dp_source.is_connected()) return;
  a2dp_source.set_auto_reconnect(true);
  a2dp_source.reconnect();
}

void btDisconnect() {
  if(!a2dp_source.is_connected()) return;
  a2dp_source.disconnect();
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




void loadSongMenu() {
  songCount = 0;
  for (JsonObject song : playlistDoc["songs"].as<JsonArray>()) {
    if(songCount >= MAX_SONGS) break;
    const char* path = song["source"] | "";
    const char* title = song["SongName"] | "";
    if(!*title){
      const char* slash = strchr(path, '/');
      title = slash ? slash + 1 : path;
    }
    songItems[songCount] = {title, 100 + songCount};
    songCount++;
  }
  SongMenu.setItems(songItems, songCount);
}

void playSong(int i) {
  if(songCount == 0) return;
  currentSong = (i + songCount) % songCount;
  const char* path = playlistDoc["songs"][currentSong]["source"] | "";
  bool ok = player.setPath(path);
  lastAudioMs = millis();
  if(screen == SCREEN_PLAYER) {
    drawCurrentSong();
  }
  
}


void setup() {
  esp_bredr_tx_power_set(ESP_PWR_LVL_N3, ESP_PWR_LVL_N0);
  Serial.begin(115200);  

  // DISPLAY STUFF
  tft.begin();
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);

  // DRAW INIT SCREEN WHILE DEVICE IS GETTING ITS STUFF TOGETHER LIKE A RECOVERING NARC
  drawScreen_init();

  // INTERRUPTS FOR BUTTONS
  for(uint8_t i = 0; i < BTN_COUNT; i++) pinMode(btnPins[i], INPUT_PULLUP);
  attachInterrupt(btnPins[BTN_PREV], isrPrev, FALLING);
  attachInterrupt(btnPins[BTN_PLAY], isrPlay, FALLING);
  attachInterrupt(btnPins[BTN_NEXT], isrNext, FALLING);
  attachInterrupt(btnPins[BTN_MENU], isrMenu, FALLING);

  if(!SD.begin(sdCS)){
    while(1);
  }
  loadSettings("/Settings/settings.json");
  loadPlaylists("/Media/Playlists.json", playlistsDoc);
  loadPlaylists(playlistsDoc["playlists"][0]["source"], playlistDoc);

  loadSongMenu();

  queue.begin();
  player.begin();
  player.setAutoNext(false);

  // a2dp shittiä
  a2dp_source.set_on_connection_state_changed(onBtState);
  a2dp_source.set_auto_reconnect(true);
  a2dp_source.set_data_callback_in_frames(get_data);
  a2dp_source.set_volume(50);
  a2dp_source.start("JBL TUNE710BT");
  
  delay(2000);
  drawScreen_1();
  drawCurrentSong();
}


void onSelect(int id) {
  switch (id)
  {
    // what happens inside main menu
  case 0:  
    break;
  case 1:
    pushMenu(BlueMenu);
    break;
  case 2:
    closeMenus();
    drawAboutScreen();
    break;
  
  case 3:
    pushMenu(SongMenu);
    break;
  // what happens inside bluetooth sub menu
  case 10:
    btConnect();
    break;
  case 11:
    break;
  case 12:
    btDisconnect();
    break;
  
  //playlist menu
  case 50:
    break;
  case 51:
    break;

  default:
    if(id >= 100){
      playSong(id - 100);
      closeMenus();
    }
  }
}

bool armed[BTN_COUNT] = {true, true, true, true};
uint32_t highSince[BTN_COUNT] = {0};

void onPress(uint8_t b) {
  if (screen == SCREEN_MENU) {
    Menu& m = *currentMenu();
    switch (b) {
      case BTN_PREV: m.moveUp();   renderer.drawBody(m); break;
      case BTN_NEXT: m.moveDown(); renderer.drawBody(m); break;
      case BTN_PLAY: onSelect(m.getSelectedID());        break;
      case BTN_MENU: popMenu();                          break;
    }
  } else {
    switch (b) {
      case BTN_MENU: pushMenu(MainMenu); break;
      case BTN_PLAY: /* TODO pause / resume */ break;
      case BTN_PREV: playSong(currentSong - 1); break;
      case BTN_NEXT: playSong(currentSong + 1); break;
    }
  }
}

void handleInput() {
  uint32_t now = millis();

  for(uint8_t i = 0; i < BTN_COUNT; i++) {
    bool low = (digitalRead(btnPins[i]) == LOW);

     // after a press: wait until the pin has been HIGH for 60 ms
    if (!armed[i]) {
      if (low) {
        highSince[i] = 0;
      } else if (highSince[i] == 0) {
        highSince[i] = now;
      } else if (now - highSince[i] >= 60) {
        armed[i] = true;
      }
      continue;
    }
  
    if (!(pendingMask & (1 << i))) continue;

    noInterrupts();
    uint32_t lastEdge = lastPressMs[i];
    interrupts();
    if(now - lastEdge < 20) continue;

    noInterrupts();
    pendingMask &= ~(1 << i);
    interrupts();
    
    if (low) {
      armed[i] = false;
      highSince[i] = 0;
      onPress(i);
    }
  }
}

void loop() {
  if(a2dp_source.is_connected()) { 
    if(player.copy() > 0) {
      lastAudioMs = millis();
    } else if (millis() - lastAudioMs > 1000) {
      playSong(currentSong + 1);
    }
  } else {
    lastAudioMs = millis();
  }

  handleInput(); // handles logic based on inputs

  if(btStateChanged) {
    btStateChanged = false;
    if(screen == SCREEN_PLAYER) drawScreen_1();
  }

  static uint32_t lastReport = 0;
  if(millis() - lastReport > 1000) {
    lastReport = millis();
    Serial.printf("underruns=%u | heap=%u\n" , (unsigned)underruns, (unsigned)ESP.getFreeHeap());
    underruns = 0;
  }
}
