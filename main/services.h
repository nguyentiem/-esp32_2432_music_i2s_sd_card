#pragma once
#include <cstdint>
#include <vector>

enum class StandbyMode : uint8_t { ClockWeather = 0, PcStats = 1, AgyQuota = 2 };
enum class Language : uint8_t { Vietnamese = 0, English = 1 };

struct LunarDate {
  int day;
  int month;
  int year;
  bool leap;
};

struct WeatherInfo {
  int tempC = 28;
  int code = 2;
  bool valid = false;
  char descVi[32] = "Co may";
  char descEn[32] = "Partly Cloudy";
};

// Convert Gregorian date to Vietnamese Lunar date (UTC+7).
LunarDate solarToLunar(int dd, int mm, int yy);

// Initialize SNTP for UTC+7 (Vietnam).
void servicesInitSntp();

// Start background weather polling task (Open-Meteo HTTP).
void servicesStartWeatherTask();

// Get latest weather snapshot (thread-safe).
WeatherInfo servicesGetWeather();

struct AgyQuotaInfo {
  int gemini5h = -1;
  int geminiWeekly = -1;
  int claude5h = -1;
  int claudeWeekly = -1;
  bool valid = false;
  bool error = false;
  uint32_t lastUpdateSec = 0;
  uint8_t histGemini5h[60] = {};
  uint8_t histGeminiWeekly[60] = {};
  uint8_t histClaude5h[60] = {};
  uint8_t histClaudeWeekly[60] = {};
  uint8_t histCount = 0;
};

struct HubStatsInfo {
  float cpuPct = -1.0f;
  float ramPct = -1.0f;
  float ramUsedMb = -1.0f;
  float tempC = -1.0f;
  bool valid = false;
  bool error = false;
  uint32_t lastUpdateSec = 0;
  uint8_t histCpu[60] = {};
  uint8_t histRam[60] = {};
  uint8_t histTemp[60] = {};
  uint8_t histCount = 0;
};

// Start background Home Assistant polling task (Hub stats + Antigravity Quota).
void servicesStartHaQuotaTask();

// Get latest Antigravity Quota snapshot (thread-safe).
AgyQuotaInfo servicesGetAgyQuota();

// Get latest Hub system stats snapshot (thread-safe).
HubStatsInfo servicesGetHubStats();

// NVS persistence for user settings.
void servicesLoadSettings(StandbyMode &mode, Language &lang);
void servicesSaveSettings(StandbyMode mode, Language lang);
void servicesLoadWallpaper(char *pathBuf, size_t bufSize);
void servicesSaveWallpaper(const char *path);

struct WifiApInfo {
  char ssid[33];
  int8_t rssi;
  bool open;
};

void servicesStartWifiScan();
bool servicesIsWifiScanActive();
uint32_t servicesGetWifiScanSeq();
std::vector<WifiApInfo> servicesGetWifiScanResults(bool &scanning);
void servicesConnectWifi(const char *ssid, const char *password);
