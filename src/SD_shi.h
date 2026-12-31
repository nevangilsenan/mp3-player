#pragma once
#include <ArduinoJson.h>

JsonDocument settingsDoc;
JsonDocument playlistsDoc;
JsonDocument playlistDoc;

bool loadSettings(const char* path) {
    File f = SD.open(path, FILE_READ);
    if(!f) return false;

    DeserializationError e = deserializeJson(settingsDoc, f);
    f.close();

    if(e) {
        Serial.printf("JSON error: %s\n", e.c_str());
        return false;
    }
    return true;
}

bool saveSettings(const char* path) {
    File f = SD.open(path, FILE_WRITE);
    if (!f) return false;
    serializeJsonPretty(settingsDoc, f);
    f.close();
    return true;
}

bool loadPlaylists(const char* path, JsonDocument& document) {
    File f = SD.open(path, FILE_READ);
    if(!f) return false;

    DeserializationError e = deserializeJson(document, f);
    f.close();
    if(e) {
        Serial.printf("JSON error: %s\n", e.c_str());
        return false;
    }
    return true;
}