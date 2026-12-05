#ifndef UI_H
#define UI_H
#include <Arduino.h>
#include <LCDWIKI_GUI.h>
#include <LCDWIKI_SPI.h>
#include <math.h>


void drawArcToDroplets(int motorX, int motorY, int dropletX, int dropletY, int thickness, uint16_t color);
void drawloadingscreen_1();
void drawloadingscreen_2();
void drawloadingscreen_3();
void drawloadingscreen_4();
void drawloadingscreen_5();
void loadingsequence();
void drawManualScreen();
void drawConfirmScreenManual();
void drawAutoScreen();
void myPulseCountMANUAL(uint16_t bgColor);
void myPulseCountAUTO();
void drawConfirmScreenAuto25();
void drawConfirmScreenAuto50();
void drawConfirmScreenAuto100();
#endif
