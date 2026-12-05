#include "UI.h"
#include "Config.h"
#include "Motor.h"


void testpump() {
//state function
enum PumpState {
PUMP_IDLE,
PUMP_STEPPING,
PUMP_DONE
};
static PumpState state = PUMP_IDLE;
static unsigned long lastStepTime = 0;
static int stepsDone = 0;
const unsigned long stepInterval = 500; // ms between steps
const int totalSteps = 50;
unsigned long now = millis();
switch (state) {
case PUMP_IDLE:
digitalWrite(EN_PIN, LOW);   // enable driver
digitalWrite(DIR_PIN, LOW);  // direction
stepsDone = 0;
lastStepTime = now;
state = PUMP_STEPPING;
break;
case PUMP_STEPPING:
if (now - lastStepTime >= stepInterval) {
  lastStepTime = now;
  // Generate one STEP pulse
  digitalWrite(STEP_PIN, LOW);
  digitalWrite(STEP_PIN, HIGH);
  stepsDone++;
  if (stepsDone >= totalSteps) {
    state = PUMP_DONE;
  }
}
break;
case PUMP_DONE:
// pump finished, stay here
break;
}
}


void Release_Water(){
digitalWrite(EN_PIN, LOW);
digitalWrite(DIR_PIN, HIGH);
for (int i = 0; i < 5000; i++){
digitalWrite(STEP_PIN, LOW);
delayMicroseconds(800);
digitalWrite(STEP_PIN, HIGH);
delayMicroseconds(800);
}
}
