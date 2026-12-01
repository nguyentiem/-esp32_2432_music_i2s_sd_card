#pragma once
#include "sdkconfig.h"
#include <cstddef>
#if __has_include("secrets.h")
#include "secrets.h"
#endif
#ifndef WIFI_SSID
#define WIFI_SSID CONFIG_MUSIC_WIFI_SSID
#endif
#ifndef WIFI_PASSWORD
#define WIFI_PASSWORD CONFIG_MUSIC_WIFI_PASSWORD
#endif
#ifndef STREAM_URL
#define STREAM_URL CONFIG_MUSIC_STREAM_URL
#endif
#ifndef HA_LOCAL_URL
#define HA_LOCAL_URL "http://192.168.0.2:8123"
#endif
#ifndef HA_BASE_URL
#define HA_BASE_URL "https://tiembanhhoacaihome.men"
#endif
#ifndef HA_TOKEN
#define HA_TOKEN "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJpc3MiOiI4ZGFlOWI3NDRmNzI0ZmE3YWQyMThmMDE3MGIyZWFmNiIsImlhdCI6MTc5NjEwNzE3MCwiZXhwIjoyMTExNDY3MTcwfQ.1S9Ejm_RB1eKDF53Tu8NcSFTSakEm0fYctBb134UfEg"
#endif
constexpr size_t SOURCE_BUFFER = 24 * 1024;
constexpr size_t PREBUFFER = 12 * 1024;
constexpr size_t MAX_TRACKS = 128;
constexpr const char *SD_ROOT = "/sdcard";
