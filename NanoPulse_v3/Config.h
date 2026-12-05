#ifndef CONFIG_H
#define CONFIG_H


#include <Arduino.h>
#include <LCDWIKI_GUI.h>
#include <LCDWIKI_SPI.h>


// Display setup
#define MODEL ST7796S
#define CS   53
#define CD   48
#define RST  49
#define LED  5


// Stepper Pins
#define STEP_PIN 7
#define DIR_PIN 8
#define EN_PIN 6


//Valve
#define valve_PIN 4


// Buttons & Inputs
#define BTN4 12
#define BTN3 11
#define BTN2 10
#define BTN1 9
#define TRIGGER_PIN A0
#define POT_PIN A1


// Colors
#define BLACK 0x0000
#define WHITE 0xFFFF
#define CYAN  0x07FF
#define DARKBLUE 0x180D
#define LIGHTGREY 0xD9D9
#define DARKGREY 0x7BEF
#define GREEN 0x07E0
#define LIGHTBLUE 0xAEDC
#define LIGHTAZURE 0xBDF7
#define VIVIDBLUE 0x001F


extern LCDWIKI_SPI mylcd;


// Global variables
extern int pulseCountMANUAL;
extern int pulseCountAUTO;
extern int Injection_Number_AUTO;
extern int pulseCountMANUAL_Fixed;
extern int textWidth_MANUAL;
extern int textWidth_AUTO;
extern int Z;
extern int Injection_Number_AUTO;  
enum Mode { HOME, MANUAL, AUTO };
extern Mode currentMode;
#endif
