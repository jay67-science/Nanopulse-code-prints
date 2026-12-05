#include "UI.h"
#include "Config.h"
#include "Motor.h"


//Variables to centralise variable text
const int screenWidth = 480;
const int textSize = 2;
const int charWidth = 6 * textSize;


void myPulseCountMANUAL(uint16_t bgColor) {
mylcd.Set_Text_Back_colour(bgColor);
mylcd.Set_Text_colour(BLACK);
mylcd.Set_Text_Size (3);
mylcd.Print_String ("Pulses:", 140, 180);
//Converts number into text
char buf[10];
sprintf(buf, "%d", pulseCountMANUAL);
//Centralise the number
int textSize = 3;
mylcd.Set_Text_Size (3);
int textWidth = strlen(buf) * charWidth;
int z =(screenWidth + 120 - textWidth) / 2;
//Clear previous number only if the value changes
static int lastPulseCount =-1; //static int is initialised only once, localised to this function
static int lastWidth = 0;
if (pulseCountMANUAL != lastPulseCount){ //!= means 'not equal to'
//Draws CYAN over the previous number (clears previous number)
mylcd.Set_Draw_color(CYAN);
mylcd.Fill_Rectangle (z - 10, 170, z + lastWidth + 8, 200);
//Draw new number
mylcd.Set_Text_colour(BLACK);
mylcd.Print_String(buf, z, 180);
lastPulseCount = pulseCountMANUAL;
lastWidth = textWidth;
}
}


void myPulseCountAUTO(){
mylcd.Set_Text_Back_colour(CYAN);
mylcd.Set_Text_colour(BLACK);
mylcd.Set_Text_Size (3);
mylcd.Print_String ("Injections:", 98, 180);
//Converts number into text
char buf[10];
sprintf(buf, "%d", Injection_Number_AUTO);
//Centralise the number
int textSize = 3;
mylcd.Set_Text_Size (3);
int textWidth = strlen(buf) * charWidth;
int z = 30 + (screenWidth + 120 - textWidth) / 2;
//Clear previous number only if the value changes
static int lastPulseCount =-1; //static int is initialised only once, localised to this function
static int lastWidth = 0;
if (Injection_Number_AUTO != lastPulseCount){ //!= means 'not equal to'
//Draws CYAN over the previous number (clears previous number)
mylcd.Set_Draw_color(CYAN);
mylcd.Fill_Rectangle (z - 10, 170, z + lastWidth + 8, 200);
//Draw new number
mylcd.Set_Text_colour(BLACK);
mylcd.Print_String(buf, z, 180);
lastPulseCount = Injection_Number_AUTO;
lastWidth = textWidth;
}
}


// Text coordinates
int x = 20, y = 150;
// Drawing variables
int radius_big = 30;
int radius_small = 3;
int radius_water = 3;
// Some coordinates for animation
int x0, x1, x2, x3, x4, x5, y0, y1, y2, y3, y4, y5;
int x8, y8, x9, y9, x10, y10, x11, y11, x12, y12, x13, y13, y14, y15;




void drawArcToDroplets(int motorX, int motorY, int dropletX, int dropletY, int thickness, uint16_t color) {
mylcd.Set_Draw_color(color); // Set arc color
int ctrlX = (motorX + dropletX) / 2;
int ctrlY = motorY - 30; // Adjust curve height as needed
for (float t = 0; t <= 1.0; t += 0.01) {
float u = 1 - t;
int px = int(u*u*motorX + 2*u*t*ctrlX + t*t*dropletX);
int py = int(u*u*motorY + 2*u*t*ctrlY + t*t*dropletY);
mylcd.Fill_Circle(px, py, thickness);
}
}


void drawloadingscreen_1() {
// Clear screen
mylcd.Set_Text_Back_colour(CYAN);//Text background
mylcd.Fill_Screen(CYAN);
mylcd.Set_Text_colour(DARKBLUE);
mylcd.Set_Text_Size(5);
mylcd.Print_String("Spatial", x, y);
mylcd.Print_String("Biosystems", x, y + 50);
// Motor coordinates
int x0 = 0, y0 = 45;
int x1 = 150, y1 = 45;
int radius_big = 20;
int radius_small = 3;
// Droplet setup
int dropX = 346;
int dropRadius = radius_small;
int dropsY[3] = {152, 152 + 45, 152 + 90};
int dropSpeed = 2;
// Arc to droplets
drawArcToDroplets(x1, y1, dropX, dropsY[0], 2, BLACK);
// Draw static elements: motor, arms, arc
int thickness = 5;
mylcd.Set_Draw_color(BLACK);
mylcd.Fill_Rectangle(x0, y0 - thickness/2, x1, y0 + thickness/2);
mylcd.Set_Draw_color(DARKGREY);
mylcd.Draw_Circle(x1, y1, radius_big);
mylcd.Fill_Circle(x1, y1, radius_big);
mylcd.Set_Draw_color(LIGHTGREY);
mylcd.Draw_Circle(x1, y1, radius_big - 5);
mylcd.Fill_Circle(x1, y1, radius_big - 5);
// Small arms
for (float a = 0; a < 6.28; a += 2.09) {
int x = x1 + 10 * cos(a);
int y = y1 + 10 * sin(a);
mylcd.Set_Draw_color(DARKGREY);
mylcd.Draw_Circle(x, y, radius_small);
mylcd.Fill_Circle(x, y, radius_small);
}
// Animate droplets only
for (int frame = 0; frame < 150; frame++) {
for (int i = 0; i < 2; i++) {
// Erase previous droplet
mylcd.Set_Draw_color(CYAN);
mylcd.Fill_Circle(dropX, dropsY[i], dropRadius);
// Move droplet down
dropsY[i] += dropSpeed;
if (dropsY[i] > (152 + (i+1) * 45)) dropsY[i] = 152 + i * 45;
// Draw droplet
mylcd.Set_Draw_color(VIVIDBLUE);
mylcd.Fill_Circle(dropX, dropsY[i], dropRadius);
}
delay(30); // Controls animation speed
}
}


void drawloadingscreen_2() {
mylcd.Fill_Screen(CYAN);
mylcd.Set_Text_colour(DARKBLUE);
mylcd.Set_Text_Size(5);
mylcd.Print_String("NanoPULSE", x, y);
mylcd.Print_String("Software v3", x, y + 50);
}


void drawloadingscreen_3() {
mylcd.Fill_Screen(CYAN);
mylcd.Set_Text_colour(DARKBLUE);
mylcd.Set_Text_Size(3);
mylcd.Print_String("Developed by", 132, 70);
mylcd.Print_String("JAYAVARDHAN HARIHAR PRASAD", 6, 130);
mylcd.Print_String("&", 231, 170);
mylcd.Print_String("CHAN SUM NGAI JEFF", 78, 210);
}


void drawloadingscreen_4() {
// Draw static elements for screen 4
mylcd.Fill_Screen(CYAN);          // background
mylcd.Set_Text_colour(DARKBLUE);  // text color
mylcd.Set_Text_Size(3);
mylcd.Print_String("Testing pumps", 125, 90);
mylcd.Print_String("&", 230, 140);
mylcd.Print_String("Loading water", 125, 190);
// Define bar positions
// Left bar
int barLeftX1 = 50;
int barLeftY1 = 80;
int barLeftX2 = 80;
int barLeftY2 = 230;
// Right bar
int barRightX1 = 400;
int barRightY1 = 80;
int barRightX2 = 430;
int barRightY2 = 230;
// Draw bar outlines
mylcd.Draw_Rectangle(barLeftX1, barLeftY1, barLeftX2, barLeftY2);
mylcd.Draw_Rectangle(barRightX1, barRightY1, barRightX2, barRightY2);
}


void drawloadingscreen_5() {
mylcd.Fill_Screen(CYAN);
mylcd.Set_Text_colour(DARKBLUE);
mylcd.Set_Text_Back_colour(CYAN);
mylcd.Set_Text_Size(4);
mylcd.Print_String("Select Mode", 100, 40);
mylcd.Set_Text_Size(2);
// Manual button
mylcd.Set_Text_Back_colour(WHITE);
mylcd.Set_Draw_color(WHITE);
mylcd.Fill_Rectangle(30, 90, 450, 150);
mylcd.Set_Text_colour(DARKBLUE);
mylcd.Set_Text_Size(3);
mylcd.Print_String("MANUAL MODE BTN 1", 87, 110);
// Auto button
mylcd.Set_Draw_color(WHITE);
mylcd.Fill_Rectangle(30, 170, 450, 230);
mylcd.Set_Text_colour(DARKBLUE);
mylcd.Set_Text_Size(3);
mylcd.Print_String("AUTO MODE BTN 2", 105, 190);
//Release Pressure
mylcd.Set_Draw_color(WHITE);
mylcd.Fill_Rectangle(30, 250, 450, 310);
mylcd.Set_Text_colour(DARKBLUE);
mylcd.Set_Text_Size(3);
mylcd.Print_String("RELEASE WATER BTN 4", 69, 270);
}


void loadingsequence(){
enum State {
SCREEN1,
SCREEN2,
SCREEN3,
SCREEN4,
SCREEN5
};
static State state = SCREEN1;
static unsigned long stateStart = 0;
static unsigned long lastUpdate = 0;
//Left and right bar fill variables
static int leftFill = 0;
static int rightFill = 0;
//Get max fill based on box height
const int barHeight = 230 - 80; //barBottom - barTop
const int maxFill = barHeight;
const unsigned long interval = 30; //in ms, controls animation speed
unsigned long now = millis(); //using millis function instead of delay does not block the CPU
switch (state){
case SCREEN1:
drawloadingscreen_1();
if (now - stateStart >= 1000){ // loadingscreen 1 is drawn for 1 second
stateStart = now;
state = SCREEN2;
}
break;
case SCREEN2:
drawloadingscreen_2(); // draw ONCE
if (now - stateStart >= 3000) {
stateStart = now;
state = SCREEN3;
drawloadingscreen_3();
}
break;
case SCREEN3:
if (now - stateStart >= 5000) {
state = SCREEN4;
drawloadingscreen_4();
}
break;
case SCREEN4:
mylcd.Set_Draw_color(DARKBLUE); //color for filling
testpump(); // keeps running
//Time-based update (non-blocking, unlike delay function)
if (millis() - lastUpdate >= interval){
if (leftFill < maxFill){
leftFill++;
mylcd.Fill_Rectangle(50, 230 - leftFill, 80, 230);
}
if (rightFill < maxFill){
rightFill++;
mylcd.Fill_Rectangle (400, 230 - rightFill, 430, 230);
}
lastUpdate = millis();
}
if (leftFill >= maxFill && rightFill >= maxFill){
drawloadingscreen_5();
state = SCREEN5;
}
break;
case SCREEN5:
break;
}
}


Mode currentMode;
unsigned long lastAuto;


void drawManualScreen() {
mylcd.Fill_Screen(CYAN);
mylcd.Set_Text_Back_colour(CYAN);
mylcd.Set_Text_colour(DARKBLUE);
mylcd.Set_Text_Size(4);
mylcd.Print_String("Manual Mode", 100, 40);
mylcd.Set_Text_Size(2);
mylcd.Print_String("Adjust knob on right to change pulses", 18, 110);
mylcd.Print_String("Press BTN 2 to confirm pulses", 66, 250);
mylcd.Print_String("Press BTN 3 to go home", 108, 280);
}


void drawConfirmScreenManual(){
mylcd.Fill_Screen(CYAN);
mylcd.Set_Text_colour(BLACK);
mylcd.Set_Text_Back_colour(CYAN);
mylcd.Set_Text_Size(2);
mylcd.Print_String("Press trigger to pulse", 108, 90);
mylcd.Print_String("pulses chosen", 176, 180);
mylcd.Print_String ("Press BTN 3 to go Home", 108, 260);
mylcd.Print_String("Press BTN 4 to go Manual", 96, 280);
}


void drawAutoScreen(){
mylcd.Fill_Screen(CYAN);
//Drawing text on the screen
mylcd.Set_Text_Back_colour(CYAN);
mylcd.Set_Text_colour(DARKBLUE);
mylcd.Set_Text_Size(4);
mylcd.Print_String("Automatic Mode", 70, 40);
mylcd.Set_Text_colour(BLACK);
mylcd.Set_Text_Size(2);
mylcd.Print_String("Click button to choose pulses", 60, 100);
//More text
mylcd.Set_Text_Back_colour(CYAN);
mylcd.Print_String("BTN 1: 25 pulses", 144, 140);
mylcd.Print_String("BTN 2: 50 pulses", 144, 185);
mylcd.Print_String("BTN 3: 100 pulses", 138, 230);
mylcd.Print_String("BTN 4: HOME", 174, 275);
}


void drawConfirmScreenAuto25(){
mylcd.Fill_Screen(CYAN);
mylcd.Set_Text_colour(BLACK);
mylcd.Set_Text_Back_colour(CYAN);
mylcd.Set_Text_Size(2);
mylcd.Print_String("25 pulses chosen", 144, 80);
mylcd.Print_String("Adjust knob to choose total injections", 12, 130);
mylcd.Print_String("Press BTN 3 to proceed", 108, 260);
mylcd.Print_String("Press BTN 4 to go Auto", 108, 280);
}


void drawConfirmScreenAuto50(){
mylcd.Fill_Screen(CYAN);
mylcd.Set_Text_colour(BLACK);
mylcd.Set_Text_Back_colour(CYAN);
mylcd.Set_Text_Size(2);
mylcd.Print_String("50 pulses chosen", 144, 80);
mylcd.Print_String("Adjust knob to choose total injections", 12, 130);
mylcd.Print_String("Press BTN 3 to proceed", 108, 260);
mylcd.Print_String("Press BTN 4 to go Auto", 108, 280);
}


void drawConfirmScreenAuto100(){
mylcd.Fill_Screen(CYAN);
mylcd.Set_Text_colour(BLACK);
mylcd.Set_Text_Back_colour(CYAN);
mylcd.Set_Text_Size(2);
mylcd.Print_String("100 pulses chosen", 138, 80);
mylcd.Print_String("Adjust knob to choose total injections", 12, 130);
mylcd.Print_String("Press BTN 3 to proceed", 108, 260);
mylcd.Print_String("Press BTN 4 to go Auto", 108, 280);
}
