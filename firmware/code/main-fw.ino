#include <AiEsp32RotaryEncoder.h>
#include <Adafruit_GFX.h>    // Core graphics library
#include <TFT_eSPI.h>
#include <Wire.h>

#define ENC_DT 19
#define ENC_CLK 18
#define ENC_SW 5

#define TFT_BLK 2
#define TFT_DC 4
#define TFT_RST 17
#define TFT_MOSI 16
#define TFT_SCLK 23
#define DEBNOUCE_TIME_MILLIS 50
#define COLOR_RED 0xC0E5
#define COLOR_GREY 0xC5F7
#define COLOR_GREY_BG 0x9CD2

#define IRC_SDA 21
#define IRC_SCL 22
#define DS3231_I2C_ADDRESS 0x68

#define MOT_1 26
#define MOT_2 25
#define MOT_3 33
#define MOT_4 32

enum MENU_NUMS {TEMP_MONITOR, PROGRAMS, SCHEDULES, SETTINGS};

typedef struct {
  int time_hh_mm;
  int temp;
  bool on_off;
} Schedule;

Schedule* schedules;
#define SCHEDULES_CNT 8

int termPin = 35; // Analogový pin, ke kterému je termistor připojen

volatile int prevVal = 0;
volatile int encMin = 0;
volatile int encMax = 100;

int seconds = 0;
int hh_mm = 0;

volatile int16_t encoderValue = 0;
volatile int lastCLKState = HIGH;
volatile int lastDTState = HIGH;
volatile int     encoderDelta = 0;
volatile uint8_t lastEncoded  = 0;
static const uint16_t DK_BG = 0x0000;
unsigned long lastButtonTime  = 0;
static bool g_dirty = true;
bool          lastButtonState = HIGH;
//we trust the button press handlers to reset button press to false automatically upon press
//this is so that i dont have to deal with the fact that the button press could be delayed by 1 frame, which would make it not work for very short button presses
bool buttonPress = false;
int delta = 0;

void IRAM_ATTR encoderISR() {
  uint8_t clk     = digitalRead(ENC_CLK);
  uint8_t dt      = digitalRead(ENC_DT);
  uint8_t encoded = (clk << 1) | dt;
  uint8_t sum     = (lastEncoded << 2) | encoded;

  if (sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011) encoderDelta += 1;
  if (sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000) encoderDelta += -1;

  lastEncoded = encoded;
  g_dirty = true;
}

float tempAvg;


TFT_eSPI tft = TFT_eSPI();



enum DkScreenId { DK_SCREEN_MENU, DK_SCREEN_SETTINGS, DK_SCREEN_MONITOR, DK_SCREEN_PROGRAMS, DK_SCREEN_BREWING, DK_SCREEN_SCHEDULES };
static DkScreenId g_screen = DK_SCREEN_MENU;
static uint32_t g_lastDrawMs = 0;

//not implemented due to text alignment being utter shit :(

void drawButton(int x, int y, int width, int height, char* text, bool isFilled = true, int color = COLOR_GREY_BG, int textSize = 1, bool isRounded = true) {
  if (isRounded) {
    if (isFilled) {
      tft.fillRoundRect(x, y, width, height, 6, color);
    } else {
      tft.drawRoundRect(x, y, width, height, 6, color);
    }
  } else {
    if (isFilled) {
      tft.fillRect(x, y, width, height, color);
    } else {
      tft.drawRect(x, y, width, height, color);
    }
  }
  tft.setTextColor(0xFFFF);
  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(textSize);
  //tft.setCursor();
  tft.drawString(text, x + width/2, y + height / 2);
  tft.setTextDatum(TL_DATUM);
}

void drawSettingsScreen() {
  encMax = 1;
  encMin = 0;
  encoderValue = 0;
  tft.fillScreen(DK_BG);

  tft.fillRect(20, 48, 200, 145, COLOR_GREY);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.fillRect(20, 29, 200, 24, 0xFFFF);
  tft.drawLine(20, 52, 220, 52, 0xFFFF);
  tft.setTextColor(0x10C4);
  tft.setTextSize(2);
  tft.setCursor(24, 37);
  tft.print("Settings");
/*
  tft.setTextColor(0xFFFF);
  tft.setTextSize(2);
  tft.setCursor(20, 53);
  tft.print("Language");

  tft.setTextColor(0xFFFF);
  tft.setTextSize(2);
  tft.setCursor(140, 53);
  tft.print("ENG");

  tft.drawLine(213, 58, 217, 65, 0xFFFF);
  tft.drawLine(217, 65, 210, 65, 0xFFFF);
  tft.drawLine(210, 65, 213, 58, 0xFFFF);

  tft.drawLine(147, 58, 151, 65, 0xFFFF);
  tft.drawLine(151, 65, 144, 65, 0xFFFF);
  tft.drawLine(144, 65, 147, 58, 0xFFFF);

  tft.setTextColor(0xFFFF);
  tft.setTextSize(2);
  tft.setCursor(20, 73);
  tft.print("Units");

  tft.drawLine(147, 77, 151, 84, 0xFFFF);
  tft.drawLine(151, 84, 144, 84, 0xFFFF);
  tft.drawLine(144, 84, 147, 77, 0xFFFF);

  tft.drawLine(213, 77, 217, 84, 0xFFFF);
  tft.drawLine(217, 84, 210, 84, 0xFFFF);
  tft.drawLine(210, 84, 213, 77, 0xFFFF);

  tft.setTextColor(0xFFFF);
  tft.setTextSize(2);
  tft.setCursor(140, 71);
  tft.print("C");
*/
  tft.fillRect(20, 93-6, 200, 24, 0xFFFF);

  tft.setTextColor(0x0000);
  tft.setTextSize(2);
  tft.setCursor(21, 93);
  tft.print("Time");

  tft.setTextColor(0x0000);
  tft.setTextSize(2);
  tft.setCursor(140, 93);
  tft.printf("%.2d:%.2d", hh_mm / 100, hh_mm % 100);

  tft.setTextColor(0xFFFF);
  tft.setTextSize(2);
  tft.setCursor(21, 170);
  tft.print("Exit");

}
bool editMode = false;
void smartRedrawSettingsScreen() {
  switch(encoderValue) {
    case 0:
      if (!editMode) {
        tft.fillRect(20, 170-6, 200, 24, COLOR_GREY);
        tft.setTextColor(0xFFFF);
        tft.setCursor(21, 170);
        tft.setTextSize(2);
        tft.print("Exit");
        
        tft.fillRect(20, 93-6, 200, 24, 0xFFFF);
        tft.setTextColor(0x0000);
        tft.setCursor(21, 93);
        tft.print("Time");

        tft.setCursor(140, 93);
        tft.printf("%.2d:%.2d", hh_mm / 100, hh_mm % 100);
        break;
      }
    case 1:
      if (!editMode) {
        tft.fillRect(20, 170-6, 200, 24, 0xFFFF);
        tft.setTextColor(0x0000);
        tft.setCursor(21, 170);
        tft.setTextSize(2);
        tft.print("Exit");
        
        tft.fillRect(20, 93-6, 200, 24, COLOR_GREY);
        tft.setTextColor(0xFFFF);
        tft.setCursor(21, 93);
        tft.print("Time");

        tft.setCursor(140, 93);
        tft.printf("%.2d:%.2d", hh_mm / 100, hh_mm % 100);
        break;
      }
    default:
      tft.fillRect(20, 93-6, 110, 24, COLOR_GREY);
      tft.setTextColor(0xFFFF);
      tft.setCursor(21,93);
      tft.print("Time");

      tft.fillRect(110, 93-6, 110, 24, 0xFFFF);
      tft.setCursor(140, 93);
      tft.setTextColor(0x0000);
      tft.printf("%.2d:%.2d", encoderValue / 60, encoderValue % 60);
      break;
  }

  if (buttonPress) {
    if (encoderValue == 0 || editMode) {
      if (editMode) {
        editMode = false;
        encMax = 1;
        setDS3231time((byte) (encoderValue % 60), (byte)(encoderValue /60));
        encoderValue = 0;
        hh_mm = readDS3231time();
      } else {
        editMode = true;
        encMax = 24*60;
        encoderValue = hh_mm / 100 * 60 + hh_mm % 100;


      }
    } else {
      g_screen = DK_SCREEN_MENU;
    }
    buttonPress = false;
    drawCurrentScreen();
  }
}

void drawHomeScreen() {
  //assign encoder value boundaries
  encMin = 0;
  encMax = 3;

  //cls
  tft.fillScreen(DK_BG);

  //render buttons in default state
  drawButton(13, 168, 97, 56, "Schedules", false);
  drawButton(128, 168, 96, 56, "Settings", false);
  drawButton(12, 101, 98, 56, "Temp Monitor");
  drawButton(128, 101, 96, 56, "Programs", false);

  //clock
  tft.setTextColor(0xFFFF);
  tft.setTextSize(7);
  tft.setCursor(15, 31);
  tft.printf("%.2d:%.2d", hh_mm / 100, hh_mm % 100);

}
int last_hh_mm = hh_mm;
const int text_width_size_7 = 42;
void smartRedrawHomeScreen() {
  //if to prevent unnecessary redraws
  if (prevVal != encoderValue) {
    //redraw previous selection before current to avoid potential collission issues
    switch(prevVal) {
      case TEMP_MONITOR:
        tft.fillRoundRect(13, 101, 96, 56, 6, DK_BG);
        drawButton(12, 101, 98, 56, "Temp Monitor", false);
      break;
      case PROGRAMS:
        tft.fillRoundRect(128, 101, 96, 56, 6, DK_BG);
        drawButton(128, 101, 96, 56, "Programs", false);
      break;
      case SCHEDULES:
        tft.fillRoundRect(13, 168, 96, 56, 6, DK_BG);
        tft.setTextFont(1);
        drawButton(13, 168, 96, 56, "Schedules", false);
      break;
      case SETTINGS:
        tft.fillRoundRect(128, 168, 96, 56, 6, DK_BG);
        drawButton(128, 168, 96, 56, "Settings", false);
      break;
    }

    switch(encoderValue) {
      case TEMP_MONITOR:
        drawButton(13, 101, 96, 56, "Temp Monitor");
      break;
      case PROGRAMS:
        drawButton(128, 101, 96, 56, "Programs");
      break;
      case SCHEDULES:
        drawButton(13, 168, 96, 56, "Schedules");
      break;
      case SETTINGS:
        drawButton(128, 168, 96, 56, "Settings");
      break;
    }

  }

  if (buttonPress == 1) {
    buttonPress = 0;
    g_dirty = true;
    switch(encoderValue) {
      case TEMP_MONITOR: g_screen = DK_SCREEN_MONITOR; break; 
      case PROGRAMS: g_screen = DK_SCREEN_PROGRAMS; break;
      case SETTINGS: g_screen = DK_SCREEN_SETTINGS; break;
      case SCHEDULES: g_screen = DK_SCREEN_SCHEDULES; break; //screen not implemented yet....
    }
  }

  if (hh_mm / 100 != last_hh_mm / 100 && hh_mm % 100 != last_hh_mm % 100) {
    tft.fillRect(15, 31, 210, 64, DK_BG);
    tft.setCursor(15, 31);
    tft.setTextSize(7);
    tft.setTextColor(0xFFFF);
    tft.printf("%.2d %.2d", hh_mm / 100, hh_mm % 100);
  } else if (hh_mm % 100 != last_hh_mm % 100) {
    tft.fillRect(15+3*text_width_size_7, 31, 120, 64, DK_BG);
    tft.setCursor(15+3*text_width_size_7, 31);
    tft.setTextSize(7);
    tft.setTextColor(0xFFFF);
    tft.printf("%.2d", hh_mm % 100);
  } else if (hh_mm / 100 != last_hh_mm / 100) {
    tft.fillRect(15, 31, 120, 64, DK_BG);
    tft.setCursor(15, 31);
    tft.setTextSize(7);
    tft.setTextColor(0xFFFF);
    tft.printf("%.2d", hh_mm / 100);
  }
  
  if (seconds % 2 == 0) {
    tft.setTextSize(7);
    tft.setCursor(15+2*text_width_size_7, 31);
    tft.print(":");
  } else {
    tft.fillRect(15+2*text_width_size_7, 31, 42, 64, DK_BG);
  }

}

void drawMonitorScreen() {
  tft.fillScreen(DK_BG);

  tft.fillRect(20, 48, 200, 145, COLOR_GREY);
  tft.drawRoundRect(48, 166, 144, 16, 3, 0xFFFF);
  tft.fillRoundRect(50, 168, (int)(140 * tempAvg / 100), 12, 3, 0xFFFF);

  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.fillRect(20, 29, 200, 24, 0xFFFF);
  tft.drawLine(20, 52, 220, 52, 0xFFFF);
  tft.setTextColor(0x10C4);
  tft.setTextSize(2);
  tft.setCursor(24, 37);
  tft.print("Temperature");

  tft.setTextColor(0xFFFF);
  tft.setTextSize(2);
  tft.setCursor(80, 135);
  tft.print("Celsius");

  tft.setTextColor(0xFFFF);
  tft.setTextSize(7);
  tft.setCursor(81, 80);
  tft.printf("%.0f", tempAvg);
  encoderDelta = 0;
}

void smartRedrawMonitorScreen() {
  if (buttonPress || encoderDelta != 0) {
    g_screen = DK_SCREEN_MENU;
    g_dirty = true;
    buttonPress = false;
    drawCurrentScreen();
    return;
  }
  tft.fillRect(81,80,120,49, COLOR_GREY);
  tft.setTextColor(0xFFFF);
  tft.setTextSize(7);
  tft.setCursor(81, 80);
  tft.printf("%.0f", tempAvg);

  tft.fillRoundRect(50, 168, 140 * tempAvg / 100, 12, 3, COLOR_GREY);
  tft.fillRoundRect(50, 168, (int)(140 * tempAvg / 100), 12, 3, 0xFFFF);
}
const int first_text_x = 17;
const int x_delta = 57;
const int y_delta = 68;
const int first_text_y = 88;
const int first_rect_x = 10;
const int first_rect_y = 69;
const int first_single_digit_text_x = 1.5*first_text_x;

int programs[8] = {95, 75, 50, 0, 0, 0, 0, 0};
void drawProgramsScreen() {
  encMin = 0;
  encMax = 9;
  tft.fillScreen(DK_BG);
  
  tft.setTextFont(1);
  tft.setTextColor(0xFFFF);
  tft.setTextSize(2);
  tft.setCursor(1, 23);
  tft.print("Select Program");


  for (int i = 0; i < 8; i++) {
    tft.setTextColor(0xFFFF);
    tft.setTextSize(3);

    if (i == 0) {
      tft.fillRect(first_rect_x, first_rect_y, 47, 58, COLOR_GREY);
    }

    int x_delta_total = i % 4 * x_delta;
    int y_delta_total =  i / 4 * y_delta;
    tft.setCursor((programs[i] / 10 <= 0 ? first_single_digit_text_x : first_text_x) + x_delta_total, first_text_y + y_delta_total);

    tft.drawRect(first_rect_x + x_delta_total, first_rect_y + y_delta_total, 47, 58, COLOR_GREY);

    if (programs[i] <= 0) {
      tft.setTextColor(COLOR_GREY);
      tft.print("+");
    } else {
      tft.print(programs[i]);
    }
  }

  drawButton(10, 205, 104, 22, "Delete Mode", false, COLOR_RED);
  drawButton(124, 205, 104, 22, "Back", false);
}

bool deleteMode = false;
//volatile int prevSel = 0;
int brewingTarget = 100;
int editing = -1;
void smartRedrawProgramsScreen() {


  if (editMode) {
    programs[editing] = encoderValue;
  }

  if (!g_dirty) return;

  Serial.println(encoderValue);

  noInterrupts();
  //if (encoderValue >= 10) encoderValue = 9;
  //if (encoderValue < 0) encoderValue = 0;
  int tempVal = encoderValue;
  interrupts();
  if (prevVal != tempVal) {
    for (int i = 0; i < 8; i++) {
      if ((i >= tempVal - 2 || i <= tempVal + 2) || (editMode && i == editing)) {
        tft.setTextColor(0xFFFF);
        tft.setTextSize(3);

        int x_delta_total = i % 4 * x_delta;
        int y_delta_total =  i / 4 * y_delta;

        if (i == tempVal || (editMode && i == editing)) {
          tft.fillRect(first_rect_x + x_delta_total, first_rect_y + y_delta_total, 47, 58, deleteMode ? COLOR_RED : COLOR_GREY);
        } else {
          tft.fillRect(first_rect_x + x_delta_total, first_rect_y + y_delta_total, 47, 58, DK_BG);
          tft.drawRect(first_rect_x + x_delta_total, first_rect_y + y_delta_total, 47, 58, COLOR_GREY);
        }

        tft.setCursor((programs[i] / 10 <= 0 ? first_single_digit_text_x : first_text_x) + x_delta_total, first_text_y + y_delta_total);

        if (programs[i] <= 0) {
          tft.setTextColor(COLOR_GREY);
          tft.print("+");
        } else {
          tft.print(programs[i]);
        }
      }
    }
  

    if (tempVal == 8 || prevVal == 8) {
      if (prevVal == 8) tft.fillRoundRect(10, 205, 104, 22, 6, DK_BG);
      drawButton(10, 205, 104, 22, "Delete Mode", tempVal == 8, COLOR_RED);
    }

    if (tempVal == 9 || prevVal == 9) {
      if (prevVal == 9) tft.fillRoundRect(124, 205, 104, 22, 6, DK_BG);
      drawButton(124, 205, 104, 22, "Back", tempVal == 9);
    }
  }
  if (buttonPress) {
    if (tempVal == 9) {
      g_screen = DK_SCREEN_MENU;
      bool deleteMode = false;
      buttonPress = false;
      g_dirty = true;
      drawCurrentScreen();
      return;
    } else if (tempVal == 8) {
      deleteMode = !deleteMode;
      //encoderValue = 0;
    } else {
      if (deleteMode) {
        programs[tempVal] = 0; 
      } else if (editMode) {
        editMode = false;
        encMin = 0;
        encMax = 9;
        encoderValue = editing;
        editing = -1;
      } else if (programs[tempVal] >= 40) {
        g_screen = DK_SCREEN_BREWING;
        brewingTarget = programs[tempVal];
      } else {
        editMode = true;
        editing = tempVal;
        encMin = 40;
        encMax = 95;
        encoderValue = 65;
        g_dirty = true;

        tft.setCursor(first_text_x + (editing % 4 * x_delta), first_text_y + (editing / 4 * y_delta));
        tft.setTextColor(0xFFFF);
        tft.setTextSize(3);

        tft.print(65);
      }
    }
    buttonPress = false;
    g_dirty = true;
  }
  //prevSel = tempVal;
}

void drawSchedulesScreen() {
  encMin = 0;
  encMax = 9;
  tft.fillScreen(DK_BG);
  
  tft.setTextFont(1);
  tft.setTextColor(0xFFFF);
  tft.setTextSize(2);
  tft.setCursor(1, 23);
  tft.print("Set Schedules");


  for (int i = 0; i < SCHEDULES_CNT; i++) {
    tft.setTextColor(0xFFFF);

    if (i == 0) {
      tft.fillRect(first_rect_x, first_rect_y, 47, 58, COLOR_GREY);
    }

    int x_delta_total = i % 4 * x_delta;
    int y_delta_total =  i / 4 * y_delta;
    tft.setCursor((schedules[i].temp / 10 <= 0 ? first_single_digit_text_x : first_text_x+6) + x_delta_total, first_text_y + y_delta_total-6);

    tft.drawRect(first_rect_x + x_delta_total, first_rect_y + y_delta_total, 47, 58, COLOR_GREY);

    if (schedules[i].time_hh_mm <= 0) {
      tft.setTextSize(3);
      tft.setTextColor(COLOR_GREY);
      tft.print("+");
    } else {
      tft.setTextSize(2);
      tft.print(schedules[i].temp);

      tft.setCursor(first_text_x + x_delta_total+2, first_text_y + y_delta_total + 12);
      tft.setTextSize(1);
      tft.printf("%d:%.2d", schedules[i].time_hh_mm / 100, schedules[i].time_hh_mm % 100);

      tft.setCursor(first_text_x + x_delta_total + (schedules[i].on_off ? 10 : 8), first_text_y + y_delta_total + 22);
      tft.setTextColor(schedules[i].on_off ? TFT_GREEN : TFT_RED);
      tft.print(schedules[i].on_off ? "ON" : "OFF");
    }
  }

  drawButton(10, 205, 104, 22, "Delete Mode", false, COLOR_RED);
  drawButton(124, 205, 104, 22, "Back", false);
}

volatile int schedulesEditIteration = 0;
void smartRedrawSchedulesScreen() {
  if (!g_dirty) return;
  if (editMode && schedulesEditIteration == 1) {
    schedules[editing].temp = encoderValue;
  } else if (editMode && schedulesEditIteration == 2) {
    schedules[editing].time_hh_mm = encoderValue / 6 * 100 + encoderValue % 6 * 10;
  }

  Serial.println(encoderValue);

  noInterrupts();
  //if (encoderValue >= 10) encoderValue = 9;
  //if (encoderValue < 0) encoderValue = 0;
  int tempVal = encoderValue;
  interrupts();
  if (prevVal != tempVal) {
    for (int i = 0; i < 8; i++) {
      if ((i >= tempVal - 2 && i <= tempVal + 2) || (editMode && i == editing)) {
        tft.setTextColor(0xFFFF);
        tft.setTextSize(3);

        int x_delta_total = i % 4 * x_delta;
        int y_delta_total =  i / 4 * y_delta;

        if (i == tempVal && !editMode || (editMode && i == editing)) {
          tft.fillRect(first_rect_x + x_delta_total, first_rect_y + y_delta_total, 47, 58, deleteMode ? COLOR_RED : COLOR_GREY);
        } else {
          tft.fillRect(first_rect_x + x_delta_total, first_rect_y + y_delta_total, 47, 58, DK_BG);
          tft.drawRect(first_rect_x + x_delta_total, first_rect_y + y_delta_total, 47, 58, COLOR_GREY);
        }

        tft.setCursor((schedules[i].temp / 10 <= 0 ? first_single_digit_text_x : first_text_x+6) + x_delta_total, first_text_y + y_delta_total-6);

        if (schedules[i].temp <= 0) {
          Serial.print(editing);
          tft.setTextSize(3);
          tft.setTextColor(COLOR_GREY);
          tft.print("+");
        } else {
          tft.setTextSize(2);
          tft.print(schedules[i].temp);

          tft.setCursor(first_text_x + x_delta_total+2, first_text_y + y_delta_total + 12);
          tft.setTextSize(1);
          if (editMode && schedulesEditIteration == 1) {
            tft.print("--:--");
          } else {
            tft.printf("%.2d:%.2d", schedules[i].time_hh_mm / 100, schedules[i].time_hh_mm % 100);
          }
          tft.setCursor(first_text_x + x_delta_total + (schedules[i].on_off ? 10 : 8), first_text_y + y_delta_total + 22);
          tft.setTextColor(schedules[i].on_off ? TFT_GREEN : TFT_RED);
          tft.print(schedules[i].on_off ? "ON" : "OFF");
        }
      }
    }
  

    if (tempVal == 8 || prevVal == 8) {
      if (prevVal == 8) tft.fillRoundRect(10, 205, 104, 22, 6, DK_BG);
      drawButton(10, 205, 104, 22, "Delete Mode", tempVal == 8, COLOR_RED);
    }

    if (tempVal == 9 || prevVal == 9) {
      if (prevVal == 9) tft.fillRoundRect(124, 205, 104, 22, 6, DK_BG);
      drawButton(124, 205, 104, 22, "Back", tempVal == 9);
    }
  }
  if (buttonPress) {
    if (tempVal == 9) {
      g_screen = DK_SCREEN_MENU;
      bool deleteMode = false;
      buttonPress = false;
      g_dirty = true;
      drawCurrentScreen();
      return;
    } else if (tempVal == 8) {
      deleteMode = !deleteMode;
      //encoderValue = 0;
    } else {
      int total_x_delta = (tempVal % 4 * x_delta);
      int total_y_delta = (tempVal / 4 * y_delta);
      // delete
      if (deleteMode) {
        schedules[tempVal] = {}; 
      }
      // on/off 
      else if (schedules[tempVal].temp >= 40 && !editMode) {
        schedules[tempVal].on_off = !(schedules[tempVal].on_off);
        //g_dirty = true; // !!!!!!!!!!!
        tft.fillRect(first_text_x + total_x_delta, first_text_y + total_y_delta + 22, 24, 8, COLOR_GREY);
        tft.setCursor(first_text_x + total_x_delta + (schedules[tempVal].on_off ? 10 : 8), first_text_y + total_y_delta + 22);
        tft.setTextColor(schedules[tempVal].on_off ? TFT_GREEN : TFT_RED);
        tft.setTextSize(1);
        tft.print(schedules[tempVal].on_off ? "ON" : "OFF");
      } 
      // add
      else {
        if (schedulesEditIteration == 0) {
          encMax = 95;
          encMin = 40;
          editing = encoderValue;
          encoderValue = 65;
          editMode = true;
          schedules[editing].on_off = false;
          /*
          tft.setCursor(first_text_x + total_x_delta + 6, first_text_y + total_y_delta - 6);
          tft.setTextSize(2);
          tft.print(encoderValue);
          schedules[editing].temp = encoderValue;

          tft.setCursor(first_text_x + total_x_delta+2, first_text_y + total_y_delta + 12);
          tft.setTextSize(1);
          tft.print("--:--");
          */
        }
        else if (schedulesEditIteration == 1) {
          encMax = 24*6;
          encMin = 0;

          encoderValue = 12*6;
          /*
          tft.fillRect(first_text_x + total_x_delta+2, first_text_y + total_y_delta + 12, 24, 8, COLOR_GREY);
          tft.setCursor(first_text_x + total_x_delta+2, first_text_y + total_y_delta + 12);
          tft.setTextSize(1);
          tft.printf("%.2d:%.2d", encoderValue / 6, encoderValue % 6 * 10);
          */
        }
        else if (schedulesEditIteration == 2) {
          encMin = 0;
          encMax = 9;

          encoderValue = editing;
          editMode = false;
        }

        schedulesEditIteration++;
        schedulesEditIteration %= 3;
      }
      buttonPress = false;
      g_dirty = true;
      smartRedrawSchedulesScreen();
    }
    buttonPress = false;
    g_dirty = true;
  }

}

void drawBrewingScreen() {

  tft.fillScreen(DK_BG);

  tft.fillRect(20, 48, 200, 145+38, COLOR_GREY_BG);
  tft.setFreeFont(NULL);
  tft.setTextFont(1);
  tft.fillRect(20, 29, 200, 24, 0xFFFF);
  tft.drawLine(20, 52, 220, 52, 0xFFFF);
  tft.setTextColor(0x10C4);
  tft.setTextSize(2);
  tft.setCursor(24, 37);
  tft.print("Brewing...");

  tft.setTextColor(0xFFFF);
  tft.setTextSize(6);
  tft.setTextDatum(MC_DATUM);
  tft.setCursor(TFT_WIDTH / 3 , TFT_HEIGHT / 3);
  tft.print((int)tempAvg);

  tft.setTextColor(0xFFFF);

  tft.setTextSize(2);
  tft.setCursor(30, 173);
  tft.print("PRESS TO CANCEL");

  //progress bar
  tft.drawRoundRect(48, 166+32, 144, 16, 3, 0xFFFF);
  tft.fillRoundRect(50, 168+32, (int)(140 * tempAvg / brewingTarget), 12, 3, 0xFFFF);
  startBrewing();
}

void smartRedrawBrewingScreen() {
  tft.fillRect(80, 80, 68, 64, COLOR_GREY_BG);
  tft.setTextColor(0xFFFF);
  tft.setTextSize(6);
  tft.setTextDatum(MC_DATUM);
  tft.setCursor(TFT_WIDTH / 3 , TFT_HEIGHT / 3);
  tft.print((int)tempAvg);
  tft.fillRoundRect(50, 168+32, 140, 12, 3, COLOR_GREY_BG);
  tft.drawRoundRect(48, 166+32, 144, 16, 3, 0xFFFF);
  tft.fillRoundRect(50, 168+32, (int)(140 * tempAvg / brewingTarget), 12, 3, 0xFFFF);

  if (tempAvg >= brewingTarget || buttonPress) {
    buttonPress = 0;
    g_screen = DK_SCREEN_MENU;
    g_dirty = true;
    stopBrewing();
  }
}

void startBrewing() {
  rotateMotorByDeg(-30);
}

void stopBrewing() {
  rotateMotorByDeg(30);
}

//we have to be a little smart with rendering to minimise screen flicker
int prev_screen = -1;
void drawCurrentScreen() {
  if (prev_screen != g_screen) {
    encoderValue = 0;
    switch (g_screen) {
      case DK_SCREEN_MENU: drawHomeScreen(); break;
      case DK_SCREEN_SETTINGS: drawSettingsScreen(); break;
      case DK_SCREEN_MONITOR: drawMonitorScreen(); break;
      case DK_SCREEN_PROGRAMS: drawProgramsScreen(); break;
      case DK_SCREEN_BREWING: drawBrewingScreen(); break;
      case DK_SCREEN_SCHEDULES: drawSchedulesScreen(); break;
    }
    prev_screen = g_screen;
  } else {
    switch (g_screen) {
      case DK_SCREEN_MENU: smartRedrawHomeScreen(); break;
      case DK_SCREEN_SETTINGS: smartRedrawSettingsScreen(); break;
      case DK_SCREEN_MONITOR: smartRedrawMonitorScreen(); break;
      case DK_SCREEN_PROGRAMS: smartRedrawProgramsScreen(); break;
      case DK_SCREEN_BREWING: smartRedrawBrewingScreen(); break;
      case DK_SCREEN_SCHEDULES: smartRedrawSchedulesScreen(); break;
    }
  }
}

// in reality this only reads data from Serial for remote screen change
// TODO: Read touch/buttons and set `g_screen` (and element values).
void handleUiActions() {
  // COMPLETE default behavior: screen switching via Serial.
  // Type a screen number (0..N-1) in Serial Monitor and press Enter.
  static int num = -1;
  while (Serial.available()) {
    const int c = Serial.read();
    if (c >= '0' && c <= '9') {
      if (num < 0) num = 0;
      num = (num * 10) + (c - '0');
    } else if (c == '\n' || c == '\r') {
      const int maxScreen = 4;
      if (num >= 0 && num <= maxScreen) {
        if (num < 0) num = 0;
        if (num > maxScreen) num = maxScreen;
        const DkScreenId next = (DkScreenId)num;
        if (next != g_screen) { g_screen = next; g_dirty = true; }
      } else {
        rotateMotorByDeg(num);
      }
      num = -1;
    }
  }

  // Optional: auto-cycle every 5 seconds (uncomment to enable)
  // static uint32_t last = 0;
  // if (millis() - last > 5000) { last = millis(); g_screen = (DkScreenId)((g_screen + 1) % 5); g_dirty = true; }
}


void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(ENC_CLK, INPUT_PULLUP);
  pinMode(ENC_DT,  INPUT_PULLUP);
  pinMode(termPin, INPUT);
  pinMode(ENC_SW,  INPUT_PULLUP);

  lastEncoded  = (digitalRead(ENC_CLK) << 1) | digitalRead(ENC_DT);
  encoderDelta = 0;

  attachInterrupt(digitalPinToInterrupt(ENC_CLK), encoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_DT),  encoderISR, CHANGE);

  tft.init();
  tft.setRotation(0);
  tft.setTextDatum(TL_DATUM);
  tft.setTextFont(1);
  drawCurrentScreen();
  g_dirty = false;
  g_lastDrawMs = millis();

	Serial.println("START");

  pinMode(MOT_1, OUTPUT);
  pinMode(MOT_2, OUTPUT);
  pinMode(MOT_3, OUTPUT);
  pinMode(MOT_4, OUTPUT);

  schedules = (Schedule*) malloc(sizeof(Schedule) * SCHEDULES_CNT);
  schedules[0] = {1000, 70, true};
  schedules[1] = {1453, 85, false};
  schedules[2] = {1900, 75, true};
  for (int i = 3; i < SCHEDULES_CNT; i++) {
    schedules[i] = {0, 0, 0};
  }
  
  Wire.begin(IRC_SDA, IRC_SCL);

  analogSetAttenuation(ADC_11db);


  //setDS3231time(12, 0);
}
//volatile int currVal = 0;
const int motDelay = 3000;
void rotateMotorByDeg(int deg) {
  if (deg == 0) return;

  //noInterrupts();
  if (deg > 0) {
    for (int q = 0; q < deg*64/45; q++) { 
      step1();
      delayMicroseconds(motDelay);
      step2();
      delayMicroseconds(motDelay);
      step3();
      delayMicroseconds(motDelay);
      step4();
      delayMicroseconds(motDelay);
      step5();
      delayMicroseconds(motDelay);
      step6();
      delayMicroseconds(motDelay);
      step7();
      delayMicroseconds(motDelay);
      step8();
      delayMicroseconds(motDelay);
    }
  } else {
    for (int q = 0; q < (-deg)*64/45; q++) { 
      step8();
      delayMicroseconds(motDelay);
      step7();
      delayMicroseconds(motDelay);
      step6();
      delayMicroseconds(motDelay);
      step5();
      delayMicroseconds(motDelay);
      step4();
      delayMicroseconds(motDelay);
      step3();
      delayMicroseconds(motDelay);
      step2();
      delayMicroseconds(motDelay);
      step1();
      delayMicroseconds(motDelay);
    }
  }
  //interrupts();
}
setup_t instance;
setup_t& supset = instance;
float temps[20];
void loop() {
  //Serial.printf("clock: %d, data: %d\n", digitalRead(ENC_CLK), digitalRead(ENC_DT));
  //tft.getSetup(supset);
  //Serial.println(instance.pin_tft_mosi);
	noInterrupts();
  
  if (encoderDelta > 3 || encoderDelta < -3) {
    delta = encoderDelta > 0 ? 1 : -1;
    encoderValue += delta;
    encoderDelta = 0;
  }
  if (encoderValue > encMax) encoderValue = encMax;
  else if (encoderValue < encMin) encoderValue = encMin;
	interrupts();
  unsigned long now = millis();
  bool currentButtonState = digitalRead(ENC_SW);

  if (currentButtonState == LOW && lastButtonState == HIGH && now - lastButtonTime > DEBNOUCE_TIME_MILLIS) {
    lastButtonTime = now;
    buttonPress = true;
    g_dirty = true;
  }

  handleUiActions();
  if (g_dirty || (millis() - g_lastDrawMs) > 500) {
    hh_mm = readDS3231time();
    if ((millis() - g_lastDrawMs) > 500) {
      float tempSum = 0;
      for (int i = 0; i < 20; i++) {
        temps[i] = Read_NTC10k();
        tempSum += temps[i];
      }

      tempAvg = tempSum / 20;

      Serial.println(tempAvg);
    }
    drawCurrentScreen();
    g_dirty = false;
    g_lastDrawMs = millis();
  }
  delay(5);

  for (int i = 0; i < SCHEDULES_CNT; i++) {
    if (schedules[i].on_off && schedules[i].time_hh_mm == hh_mm && hh_mm != last_hh_mm && g_screen != DK_SCREEN_BREWING) {
      brewingTarget = schedules[i].temp;
      g_screen = DK_SCREEN_BREWING;
      g_dirty = true;
    }
  }

  //buttonPress = false;
  lastButtonState = currentButtonState;
  prevVal = encoderValue;
  last_hh_mm = hh_mm;
}

// Convert normal decimal numbers to binary coded decimal
byte decToBcd(byte val) {
  return( (val/10*16) + (val%10) );
}
// Convert binary coded decimal to normal decimal numbers
byte bcdToDec(byte val) {
  return( (val/16*10) + (val%16) );
}

void setDS3231time(byte minute, byte hour) {
  Serial.printf("Setting -> H: %d (BCD: 0x%02X), M: %d (BCD: 0x%02X)\n",
                hour, decToBcd(hour), minute, decToBcd(minute));

  // sets time and date data to DS3231
  Wire.beginTransmission(DS3231_I2C_ADDRESS);
  Wire.write(0); // set next input to start at the seconds register
  Wire.write(0); // set seconds
  Wire.write(decToBcd(minute)); // set minutes
  Wire.write(decToBcd(hour)); // set hours
  //Wire.write(1); // set day of week (1=Sunday, 7=Saturday)
  //Wire.write(1); // set date (1 to 31)
  //Wire.write(1); // set month
  //Wire.write(1); // set year (0 to 99)
  Wire.endTransmission();
}
int readDS3231time() {
  Wire.beginTransmission(DS3231_I2C_ADDRESS);
  Wire.write(0); // set DS3231 register pointer to 00h
  Wire.endTransmission();
  Wire.requestFrom(DS3231_I2C_ADDRESS, 7);
  // request seven bytes of data from DS3231 starting from register 00h
  seconds = bcdToDec(Wire.read() & 0x7f);
  int minute = bcdToDec(Wire.read());
  int hour = bcdToDec(Wire.read() & 0x3f);
  int dayOfWeek = bcdToDec(Wire.read());
  int dayOfMonth = bcdToDec(Wire.read());
  int month = bcdToDec(Wire.read());
  int year = bcdToDec(Wire.read());
  return hour*100 + minute;
}

int termNom = 10000;
int refTep = 25;
int beta = 3977;
int rezistor = 10000;
float Read_NTC10k()
{
  uint32_t sum = 0;
  for (int i = 0; i < 20; i++) {
    sum += analogReadMilliVolts(termPin);
    //delayMicroseconds(100);
  }
  float pinMv = sum / 20.0;

  float ntcOhms = 10000.0 * (3300.0 - pinMv) / pinMv;
  float kelvin = 1.0 / (1.0 / 298.15 + log(ntcOhms / 10000.0) / 3950.0);
  float celsius = kelvin - 273.15;

  return celsius;
}

void step1() {
  digitalWrite(MOT_1, HIGH);
  digitalWrite(MOT_2, LOW);
  digitalWrite(MOT_3, LOW);
  digitalWrite(MOT_4, LOW);
}

void step2() {
  digitalWrite(MOT_1, HIGH);
  digitalWrite(MOT_2, HIGH);
  digitalWrite(MOT_3, LOW);
  digitalWrite(MOT_4, LOW);
}

void step3() {
  digitalWrite(MOT_1, LOW);
  digitalWrite(MOT_2, HIGH);
  digitalWrite(MOT_3, LOW);
  digitalWrite(MOT_4, LOW);
}

void step4() {
  digitalWrite(MOT_1, LOW);
  digitalWrite(MOT_2, HIGH);
  digitalWrite(MOT_3, HIGH);
  digitalWrite(MOT_4, LOW);
}

void step5() {
  digitalWrite(MOT_1, LOW);
  digitalWrite(MOT_2, LOW);
  digitalWrite(MOT_3, HIGH);
  digitalWrite(MOT_4, LOW);
}

void step6() {
  digitalWrite(MOT_1, LOW);
  digitalWrite(MOT_2, LOW);
  digitalWrite(MOT_3, HIGH);
  digitalWrite(MOT_4, HIGH);
}

void step7() {
  digitalWrite(MOT_1, LOW);
  digitalWrite(MOT_2, LOW);
  digitalWrite(MOT_3, LOW);
  digitalWrite(MOT_4, HIGH);
}

void step8() {
  digitalWrite(MOT_1, HIGH);
  digitalWrite(MOT_2, LOW);
  digitalWrite(MOT_3, LOW);
  digitalWrite(MOT_4, HIGH);
}