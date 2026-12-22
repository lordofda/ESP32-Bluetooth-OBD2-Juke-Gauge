// modern_ui.h - clean modern grouped-card dashboard (320x240 landscape)
#pragma once

// ============================================================
// PALETTE - dark charcoal, subtle borders, ice-cyan accent
// ============================================================
#define MODERN_BG       0x0862  // #0A0E12 charcoal
#define MODERN_CARD     0x10C4  // #111820 card surface
#define MODERN_BORDER   0x2187  // #24313D subtle border
#define MODERN_BAR_BG   0x1A26  // track background
#define MODERN_ACCENT   0x35DF  // #30B4F8 ice cyan
#define MODERN_MUTED    0x636F  // muted label grey
#define MODERN_WHITE    0xFFFF  // primary value white
#define MODERN_WARN     0xFD20  // amber pre-warning
#define MODERN_CRIT     0xF800  // red critical warning
#define MODERN_DIVIDER  0x1C28  // subtle card divider

// ============================================================
// CARD GEOMETRY
// ============================================================
#define MOD_STRIP_H     22
#define MOD_TOP_Y       24
#define MOD_TOP_H       110
#define MOD_FUEL_X      4
#define MOD_FUEL_W      152
#define MOD_TEMP_X      164
#define MOD_TEMP_W      152
#define MOD_BOT_Y       140
#define MOD_BOT_H       96
#define MOD_BOT_W       100
#define MOD_BOT_GAP     6

static float    modernLastVal[MODERN_SLOTS]  = {};
static bool     modernHasVal[MODERN_SLOTS]   = {};
static bool     modernLastWarn[MODERN_SLOTS] = {};
static uint8_t  modernLastPhase              = 0;
static bool     modernVoltageShown           = false;
static float    modernLastVoltage            = -1.0f;

// ------------------------------------------------------------
static uint8_t modernPid(uint8_t slot) {
  return layoutDefs[layout].cells[slot].pid;
}

static void modernRoundedCard(int x, int y, int w, int h) {
  tft.fillRoundRect(x, y, w, h, 6, MODERN_BORDER);
  tft.fillRoundRect(x + 1, y + 1, w - 2, h - 2, 5, MODERN_CARD);
}

static void modernIcon(int x, int y, const uint16_t *bitmap, int w, int h) {
  tft.pushImage(x, y, w, h, bitmap, 0x0000);
}

static uint16_t modernValueColor(bool warn, uint8_t phase) {
  if (!warn) return MODERN_WHITE;
  return phase ? MODERN_CRIT : MODERN_WARN;
}

// Draw a slim horizontal bar inside a card
static void modernBar(int x, int y, int w, float ratio, uint16_t fillCol) {
  tft.fillRect(x, y, w, 4, MODERN_BAR_BG);
  int fw = (int)(w * constrain(ratio, 0.0f, 1.0f));
  if (fw > 0) tft.fillRect(x, y, fw, 4, fillCol);
}

// ------------------------------------------------------------
// STATUS STRIP
// ------------------------------------------------------------
static void modernStatusInit() {
  tft.fillRect(0, 0, 320, MOD_STRIP_H, MODERN_BG);
  tft.drawFastHLine(0, MOD_STRIP_H - 1, 320, MODERN_BORDER);
  modernIcon(6, 5, icon_modern_bt, 10, 12);
  tft.setTextColor(MODERN_WHITE, MODERN_BG);
  tft.drawString("JUKE", 20, 3, 2);
  tft.setTextColor(MODERN_MUTED, MODERN_BG);
  tft.drawString("MODERN", 64, 7, 1);
  tft.fillRect(262, 2, 56, 18, MODERN_BG);
  tft.setTextColor(MODERN_MUTED, MODERN_BG);
  tft.drawRightString("--.-V", 316, 4, 2);
  modernVoltageShown = false;
}

void modernUpdateVoltage(float volts) {
  if (graphActive || layoutDefs[layout].grid != GRID_MODERN) return;
  if (modernVoltageShown && fabs(volts - modernLastVoltage) < 0.05f) return;
  tft.fillRect(262, 2, 56, 18, MODERN_BG);
  tft.setTextColor(volts >= 15.0f ? MODERN_WARN : MODERN_MUTED, MODERN_BG);
  tft.drawRightString(String(volts, 1) + "V", 316, 4, 2);
  modernLastVoltage  = volts;
  modernVoltageShown = true;
}

void modernStatusSystem(const String &status) {
  if (graphActive) return;
  tft.fillRect(118, 4, 140, 14, MODERN_BG);
  tft.setTextColor(MODERN_MUTED, MODERN_BG);
  tft.drawString(status.substring(0, 22), 120, 7, 1);
}

// ------------------------------------------------------------
// STATIC PAGE - no flicker, values filled incrementally
// ------------------------------------------------------------
void modernInitScreen() {
  for (uint8_t i = 0; i < MODERN_SLOTS; i++) {
    modernHasVal[i]   = false;
    modernLastWarn[i] = false;
  }
  modernLastPhase = 0;

  tft.fillScreen(MODERN_BG);
  modernStatusInit();

  // FUEL card: instant consumption + average consumption
  modernRoundedCard(MOD_FUEL_X, MOD_TOP_Y, MOD_FUEL_W, MOD_TOP_H);
  modernIcon(MOD_FUEL_X + 10, MOD_TOP_Y + 8, icon_modern_fuel, 16, 16);
  tft.setTextColor(MODERN_ACCENT, MODERN_CARD);
  tft.drawString("FUEL", MOD_FUEL_X + 32, MOD_TOP_Y + 8, 2);

  tft.setTextColor(MODERN_WHITE, MODERN_CARD);
  tft.drawString("--.-", MOD_FUEL_X + 12, MOD_TOP_Y + 32, 4);
  tft.setTextColor(MODERN_MUTED, MODERN_CARD);
  tft.drawString("L/100km", MOD_FUEL_X + 12, MOD_TOP_Y + 68, 1);
  tft.drawFastHLine(MOD_FUEL_X + 10, MOD_TOP_Y + 82, MOD_FUEL_W - 20, MODERN_DIVIDER);
  tft.drawString("AVG", MOD_FUEL_X + 12, MOD_TOP_Y + 88, 1);
  tft.drawRightString("--.-", MOD_FUEL_X + MOD_FUEL_W - 12, MOD_TOP_Y + 86, 2);

  // TEMPS card: coolant, intake, catalyst (013C)
  modernRoundedCard(MOD_TEMP_X, MOD_TOP_Y, MOD_TEMP_W, MOD_TOP_H);
  modernIcon(MOD_TEMP_X + 10, MOD_TOP_Y + 8, icon_modern_thermo, 16, 16);
  tft.setTextColor(MODERN_ACCENT, MODERN_CARD);
  tft.drawString("TEMPS", MOD_TEMP_X + 32, MOD_TOP_Y + 8, 2);

  const char *tempLabels[3] = { "COOLANT", "INTAKE", "CAT" };
  for (uint8_t i = 0; i < 3; i++) {
    int rowY = MOD_TOP_Y + 32 + i * 25;
    tft.setTextColor(MODERN_MUTED, MODERN_CARD);
    tft.drawString(tempLabels[i], MOD_TEMP_X + 10, rowY, 1);
    modernBar(MOD_TEMP_X + 10, rowY + 15, MOD_TEMP_W - 20, 0.0f, MODERN_ACCENT);
  }

  // Bottom fixed stats: RPM / SPEED / LOAD
  const uint16_t *botIcons[3] = {
    icon_modern_rpm, icon_modern_speed, icon_modern_load
  };
  const char *botLabels[3] = { "RPM", "SPEED", "LOAD" };
  const char *botUnits[3]  = { "rpm", "km/h", "%" };
  for (uint8_t i = 0; i < 3; i++) {
    int x = 4 + i * (MOD_BOT_W + MOD_BOT_GAP);
    modernRoundedCard(x, MOD_BOT_Y, MOD_BOT_W, MOD_BOT_H);
    modernIcon(x + 8, MOD_BOT_Y + 8, botIcons[i], 16, 16);
    tft.setTextColor(MODERN_MUTED, MODERN_CARD);
    tft.drawString(botLabels[i], x + 28, MOD_BOT_Y + 11, 1);
    tft.setTextColor(MODERN_WHITE, MODERN_CARD);
    tft.drawCentreString("---", x + MOD_BOT_W / 2, MOD_BOT_Y + 36, 4);
    tft.setTextColor(MODERN_MUTED, MODERN_CARD);
    tft.drawCentreString(botUnits[i], x + MOD_BOT_W / 2, MOD_BOT_Y + 72, 1);
    modernBar(x + 8, MOD_BOT_Y + 88, MOD_BOT_W - 16, 0.0f, MODERN_ACCENT);
  }
}

// ------------------------------------------------------------
// PARTIAL LIVE UPDATE FOR ONE SLOT
// ------------------------------------------------------------
void modernUpdateSlot(uint8_t slot, float data) {
  if (slot >= MODERN_SLOTS || graphActive) return;

  uint8_t pid   = modernPid(slot);
  int     mn    = pidConfig[pid][4].toInt();
  int     mx    = pidConfig[pid][5].toInt();
  int     warn  = warningValue[pid].toInt();
  bool    digit = pidConfig[pid][7].toInt();
  bool    isWarn = (warn > 0) && (data >= warn);
  uint8_t phase  = (millis() / 400) & 1;

  if (modernHasVal[slot] && modernLastVal[slot] == data &&
      modernLastWarn[slot] == isWarn &&
      (!isWarn || phase == modernLastPhase)) {
    return;
  }

  modernHasVal[slot]   = true;
  modernLastVal[slot]  = data;
  modernLastWarn[slot] = isWarn;
  modernLastPhase      = phase;
  old_data[slot]       = data;  // seed graph buffer on tap

  uint16_t valCol = modernValueColor(isWarn, phase);
  uint16_t barCol = isWarn ? valCol : MODERN_ACCENT;
  float    ratio  = (mx > mn) ? (data - mn) / float(mx - mn) : 0.0f;
  String   txt    = String(data, digit ? 1 : 0);
  // Drop trailing ".0" for integer display
  if (!digit) txt = String((long)data);

  switch (slot) {
    case MOD_SLOT_FUEL: {
      tft.fillRect(MOD_FUEL_X + 10, MOD_TOP_Y + 30, MOD_FUEL_W - 20, 36, MODERN_CARD);
      tft.setTextColor(valCol, MODERN_CARD);
      tft.drawString(txt, MOD_FUEL_X + 12, MOD_TOP_Y + 32, 4);
      break;
    }
    case MOD_SLOT_AVG: {
      tft.fillRect(MOD_FUEL_X + 70, MOD_TOP_Y + 85, MOD_FUEL_W - 82, 18, MODERN_CARD);
      tft.setTextColor(valCol, MODERN_CARD);
      tft.drawRightString(txt, MOD_FUEL_X + MOD_FUEL_W - 12, MOD_TOP_Y + 86, 2);
      break;
    }
    case MOD_SLOT_COOLANT:
    case MOD_SLOT_INTAKE:
    case MOD_SLOT_CAT: {
      uint8_t i    = slot - MOD_SLOT_COOLANT;
      int     rowY = MOD_TOP_Y + 32 + i * 25;
      tft.fillRect(MOD_TEMP_X + 90, rowY - 4, MOD_TEMP_W - 100, 18, MODERN_CARD);
      tft.setTextColor(valCol, MODERN_CARD);
      tft.drawRightString(txt + "`C", MOD_TEMP_X + MOD_TEMP_W - 10, rowY - 4, 2);
      modernBar(MOD_TEMP_X + 10, rowY + 15, MOD_TEMP_W - 20, ratio, barCol);
      break;
    }
    default: {
      uint8_t i = slot - MOD_SLOT_RPM;
      int     x = 4 + i * (MOD_BOT_W + MOD_BOT_GAP);
      tft.fillRect(x + 4, MOD_BOT_Y + 34, MOD_BOT_W - 8, 36, MODERN_CARD);
      tft.setTextColor(valCol, MODERN_CARD);
      tft.drawCentreString(txt, x + MOD_BOT_W / 2, MOD_BOT_Y + 36, 4);
      modernBar(x + 8, MOD_BOT_Y + 88, MOD_BOT_W - 16, ratio, barCol);
      break;
    }
  }
}

// ------------------------------------------------------------
// TOUCH HIT TEST -> return slot index or -1
// ------------------------------------------------------------
int8_t modernHitTest(uint16_t x, uint16_t y) {
  if (y < MOD_TOP_Y || y >= MOD_BOT_Y + MOD_BOT_H) return -1;

  if (y >= MOD_BOT_Y) {
    int col = (x - 4) / (MOD_BOT_W + MOD_BOT_GAP);
    if (col < 0) col = 0;
    if (col > 2) col = 2;
    return MOD_SLOT_RPM + col;
  }

  if (x >= MOD_FUEL_X && x < MOD_FUEL_X + MOD_FUEL_W) {
    return (y < MOD_TOP_Y + 82) ? MOD_SLOT_FUEL : MOD_SLOT_AVG;
  }
  if (x >= MOD_TEMP_X && x < MOD_TEMP_X + MOD_TEMP_W) {
    int row = (y - (MOD_TOP_Y + 28)) / 25;
    if (row < 0) row = 0;
    if (row > 2) row = 2;
    return MOD_SLOT_COOLANT + row;
  }
  return -1;
}
