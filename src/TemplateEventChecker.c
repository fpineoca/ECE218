/*
 * File:   TemplateEventChecker.c
 * Author: Gabriel Hugh Elkaim
 *
 * Template file to set up typical EventCheckers for the  Events and Services
 * Framework (ES_Framework) on the Uno32 for the CMPE-118/L class. Note that
 * this file will need to be modified to fit your exact needs, and most of the
 * names will have to be changed to match your code.
 *
 * This EventCheckers file will work with both FSM's and HSM's.
 *
 * Remember that EventCheckers should only return TRUE when an event has occured,
 * and that the event is a TRANSITION between two detectable differences. They
 * should also be atomic and run as fast as possible for good results.
 *
 * This file includes a test harness that will run the event detectors listed in the
 * ES_Configure file in the project, and will conditionally compile main if the macro
 * EVENTCHECKER_TEST is defined (either in the project or in the file). This will allow
 * you to check you event detectors in their own project, and then leave them untouched
 * for your project unless you need to alter their post functions.
 *
 * Created on September 27, 2013, 8:37 AM
 */

/*******************************************************************************
 * MODULE #INCLUDE                                                             *
 ******************************************************************************/

#include "ES_Configure.h"
#include "TemplateEventChecker.h"
#include "ES_Events.h"
#include "serial.h"
#include "pwm.h"
#include "AD.h"
#include "timers.h"
#include "IO_Ports.h"
#include <stdio.h>

/*******************************************************************************
 * MODULE #DEFINES                                                             *
 ******************************************************************************/
#define BATTERY_DISCONNECT_THRESHOLD 175
#define PRINT_EVENTS 1

/*******************************************************************************
 * EVENTCHECKER_TEST SPECIFIC CODE                                                             *
 ******************************************************************************/

//#define EVENTCHECKER_TEST
#ifdef EVENTCHECKER_TEST
#include <stdio.h>
#define SaveEvent(x) do {eventName=__func__; storedEvent=x;} while (0)

static const char *eventName;
static ES_Event storedEvent;
#endif

/*******************************************************************************
 * PRIVATE FUNCTION PROTOTYPES                                                 *
 ******************************************************************************/
/* Prototypes for private functions for this EventChecker. They should be functions
   relevant to the behavior of this particular event checker */

/*******************************************************************************
 * PRIVATE MODULE VARIABLES                                                    *
 ******************************************************************************/

/* Any private module level variable that you might need for keeping track of
   events would be placed here. Private variables should be STATIC so that they
   are limited in scope to this module. */

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/
uint8_t printEvents = 1;
uint8_t checkRB(void) {
    static int debounceWait = 0;
    static int prev = 0;
    static int current = 0;
    uint8_t returnEvent = ES_NO_EVENT;
    
    
    current = (IO_PortsReadPort(PORTV) & PIN7); //get the current reading
    
    if(debounceWait == 0 && current && !prev) { //if we're not waiting and the bumper just switched on
        TIMERS_InitTimer(1, 10);
        TIMERS_StartTimer(0); //start the debounce timer
        debounceWait = 1; //switch to waiting mode
    }
    if(debounceWait == 1 && TIMERS_IsTimerExpired(1)) { //when we check a bit later
        if(current) { //if it's still on
            returnEvent = RB_ON; //that's an activation
            if(printEvents) printf("RB event!\n");
        }
        //in any case, go back to waiting
        debounceWait = 0;
    }
    
    prev = current;
    return returnEvent;
}

uint8_t checkLB(void) {
    static int debounceWait = 0;
    static int prev = 0;
    static int current = 0;
    uint8_t returnEvent = ES_NO_EVENT;
    
    
    current = (IO_PortsReadPort(PORTV) & PIN8); //get the current reading
    
    if(debounceWait == 0 && current && !prev) { //if we're not waiting and the bumper just switched on
        TIMERS_InitTimer(2, 10);
        TIMERS_StartTimer(0); //start the debounce timer
        debounceWait = 1; //switch to waiting mode
    }
    if(debounceWait == 1 && TIMERS_IsTimerExpired(2)) { //when we check a bit later
        if(current) { //if it's still on
            returnEvent = LB_ON; //that's an activation
            if(printEvents) printf("LB event!\n");
        }
        //in any case, go back to waiting
        debounceWait = 0;
    }
    
    prev = current;
    return returnEvent;
}

uint8_t checkBeacon(void) {
    static int debounceWait = 0;
    static int prev = 0;
    static int current = 0;
    uint8_t returnEvent = ES_NO_EVENT;
    
    
    current = (IO_PortsReadPort(PORTW) & PIN7); //get the current reading
    
    if(debounceWait == 0 && current && !prev) { //if we're not waiting and the bumper just switched on
        TIMERS_InitTimer(2, 10);
        TIMERS_StartTimer(0); //start the debounce timer
        debounceWait = 1; //switch to waiting mode
    }
    if(debounceWait == 1 && TIMERS_IsTimerExpired(2)) { //when we check a bit later
        if(current) { //if it's still on
            returnEvent = BEACON_FOUND; //that's an activation
            if(printEvents) printf("Beacon event!\n");
        }
        //in any case, go back to waiting
        debounceWait = 0;
    }
    
    prev = current;
    return returnEvent;
}

/**
 * @Function TemplateCheckBattery(void)
 * @param none
 * @return TRUE or FALSE
 * @brief This function is a prototype event checker that checks the battery voltage
 *        against a fixed threshold (#defined in the .c file). Note that you need to
 *        keep track of previous history, and that the actual battery voltage is checked
 *        only once at the beginning of the function. The function will post an event
 *        of either BATTERY_CONNECTED or BATTERY_DISCONNECTED if the power switch is turned
 *        on or off with the USB cord plugged into the Uno32. Returns TRUE if there was an 
 *        event, FALSE otherwise.
 * @note Use this code as a template for your other event checkers, and modify as necessary.
 * @author Gabriel H Elkaim, 2013.09.27 09:18
 * @modified Gabriel H Elkaim/Max Dunne, 2016.09.12 20:08 */
//uint8_t TemplateCheckBattery(void) {
//    static ES_EventTyp_t lastEvent = BATTERY_DISCONNECTED;
//    ES_EventTyp_t curEvent;
//    ES_Event thisEvent;
//    uint8_t returnVal = FALSE;
//    uint16_t batVoltage = AD_ReadADPin(BAT_VOLTAGE); // read the battery voltage
//
//    if (batVoltage > BATTERY_DISCONNECT_THRESHOLD) { // is battery connected?
//        curEvent = BATTERY_CONNECTED;
//    } else {
//        curEvent = BATTERY_DISCONNECTED;
//    }
//    if (curEvent != lastEvent) { // check for change from last time
//        thisEvent.EventType = curEvent;
//        thisEvent.EventParam = batVoltage;
//        returnVal = TRUE;
//        lastEvent = curEvent; // update history
//#ifndef EVENTCHECKER_TEST           // keep this as is for test harness
////        PostGenericService(thisEvent);
//#else
//        SaveEvent(thisEvent);
//#endif   
//    }
//    return (returnVal);
//}
//
//
//uint8_t CheckLight(void) {
//    static int light;
//    static int prev = DARK_DETECTED;
//    const static int center = 550;
//    static int threshold = center;
//    
//    light = Roach_LightLevel();
//    if(light < threshold && prev == DARK_DETECTED) {
//        if(PRINT_EVENTS) printf("LIGHT\n");
//        prev = LIGHT_DETECTED;
//        threshold = center + 50; //for hysteresis
//        return LIGHT_DETECTED;
//    }
//    if(light > threshold && prev == LIGHT_DETECTED) {
//        if(PRINT_EVENTS) printf("DARK\n");
//        prev = DARK_DETECTED;
//        threshold = center - 50; //for hysteresis
//        return DARK_DETECTED;
//    }
//    return ES_NO_EVENT;
//}
//
//uint8_t CheckFLbumper(void) {
//    static int prev = 0;              //this is the last state that's been ACTUALLY CONFIRMED as a switch, not just a stream of the bumper!
//    static int candidate = 0;         //okay, true. "candidate" is a better name for this variable
//    static unsigned int changeTime = 0;
//
//    int new = (int)Roach_ReadFrontLeftBumper(); //casting the char datatype to an integer works here
//
//    
//    if (new != candidate) { //if the input changed from the candidate
//        candidate = new; //change the candidate
//        changeTime = TIMERS_GetTime(); //yes, I know it's a bit jank to use the raw time!
//        //we're kind of short on time here and it works nicely for debouncing, but in the FSM and HSM we'll initialize seperate timer channels.
//    }
//
//    if (candidate != prev) { //if the candidate is not the previously read state
//        if ((unsigned int)(TIMERS_GetTime() - changeTime) >= 20) { //check if it's been 20 ms
//
//            prev = candidate;
//
//            if (prev == 1) {
//                if (PRINT_EVENTS) printf("FL bumper tripped\n");
//                return FL_ON;
//            } else {
//                if (PRINT_EVENTS) printf("FL bumper released\n");
//                return FL_OFF;
//            }
//        }
//    }
//
//    return ES_NO_EVENT;
//}
//
//uint8_t CheckFRbumper(void) {
//    static int prev = 0;              //this is the last state that's been ACTUALLY CONFIRMED as a switch, not just a stream of the bumper!
//    static int candidate = 0;         //okay, true. "candidate" is a better name for this variable
//    static unsigned int changeTime = 0;
//
//    int new = (int)Roach_ReadFrontRightBumper(); //casting the char datatype to an integer works here
//
//    
//    if (new != candidate) { //if the input changed from the candidate
//        candidate = new; //change the candidate
//        changeTime = TIMERS_GetTime(); //yes, I know it's a bit jank to use the raw time!
//        //we're kind of short on time here and it works nicely for debouncing, but in the FSM and HSM we'll initialize seperate timer channels.
//    }
//
//    if (candidate != prev) { //if the candidate is not the previously read state
//        if ((unsigned int)(TIMERS_GetTime() - changeTime) >= 20) { //check if it's been 20 ms
//
//            prev = candidate;
//
//            if (prev == 1) {
//                if (PRINT_EVENTS) printf("FR bumper tripped\n");
//                return FR_ON;
//            } else {
//                if (PRINT_EVENTS) printf("FR bumper released\n");
//                return FR_OFF;
//            }
//        }
//    }
//
//    return ES_NO_EVENT;
//}
//
//uint8_t CheckBLbumper(void) {
//    static int prev = 0;              //this is the last state that's been ACTUALLY CONFIRMED as a switch, not just a stream of the bumper!
//    static int candidate = 0;         //okay, true. "candidate" is a better name for this variable
//    static unsigned int changeTime = 0;
//
//    int new = (int)Roach_ReadRearLeftBumper(); //casting the char datatype to an integer works here
//
//    
//    if (new != candidate) { //if the input changed from the candidate
//        candidate = new; //change the candidate
//        changeTime = TIMERS_GetTime(); //yes, I know it's a bit jank to use the raw time!
//        //we're kind of short on time here and it works nicely for debouncing, but in the FSM and HSM we'll initialize seperate timer channels.
//    }
//
//    if (candidate != prev) { //if the candidate is not the previously read state
//        if ((unsigned int)(TIMERS_GetTime() - changeTime) >= 20) { //check if it's been 20 ms
//
//            prev = candidate;
//
//            if (prev == 1) {
//                if (PRINT_EVENTS) printf("BL bumper tripped\n");
//                return BL_ON;
//            } else {
//                if (PRINT_EVENTS) printf("BL bumper released\n");
//                return BL_OFF;
//            }
//        }
//    }
//
//    return ES_NO_EVENT;
//}
//
//uint8_t CheckBRbumper(void) {
//    static int prev = 0;              //this is the last state that's been ACTUALLY CONFIRMED as a switch, not just a stream of the bumper!
//    static int candidate = 0;         //okay, true. "candidate" is a better name for this variable
//    static unsigned int changeTime = 0;
//
//    int new = (int)Roach_ReadRearRightBumper(); //casting the char datatype to an integer works here
//
//    
//    if (new != candidate) { //if the input changed from the candidate
//        candidate = new; //change the candidate
//        changeTime = TIMERS_GetTime(); //yes, I know it's a bit jank to use the raw time!
//        //we're kind of short on time here and it works nicely for debouncing, but in the FSM and HSM we'll initialize seperate timer channels.
//    }
//
//    if (candidate != prev) { //if the candidate is not the previously read state
//        if ((unsigned int)(TIMERS_GetTime() - changeTime) >= 20) { //check if it's been 20 ms
//
//            prev = candidate;
//
//            if (prev == 1) {
//                if (PRINT_EVENTS) printf("BR bumper tripped\n");
//                return BR_ON;
//            } else {
//                if (PRINT_EVENTS) printf("BR bumper released\n");
//                return BR_OFF;
//            }
//        }
//    }
//
//    return ES_NO_EVENT;
//}

/* 
 * The Test Harness for the event checkers is conditionally compiled using
 * the EVENTCHECKER_TEST macro (defined either in the file or at the project level).
 * No other main() can exist within the project.
 * 
 * It requires a valid ES_Configure.h file in the project with the correct events in 
 * the enum, and the correct list of event checkers in the EVENT_CHECK_LIST.
 * 
 * The test harness will run each of your event detectors identically to the way the
 * ES_Framework will call them, and if an event is detected it will print out the function
 * name, event, and event parameter. Use this to test your event checking code and
 * ensure that it is fully functional.
 * 
 * If you are locking up the output, most likely you are generating too many events.
 * Remember that events are detectable changes, not a state in itself.
 * 
 * Once you have fully tested your event checking code, you can leave it in its own
 * project and point to it from your other projects. If the EVENTCHECKER_TEST marco is
 * defined in the project, no changes are necessary for your event checkers to work
 * with your other projects.
 */
#ifdef EVENTCHECKER_TEST
#include <stdio.h>
static uint8_t(*EventList[])(void) = {EVENT_CHECK_LIST};

void PrintEvent(void);

void main(void) {
    BOARD_Init();
    /* user initialization code goes here */
    Roach_Init();
    
    //run motors forwards and backwards
    for(int i=0;i<=100;i++) {
        Roach_LeftMtrSpeed(i);
        Roach_RightMtrSpeed(i);
        for(int j=0;j<2;j++) {
            ;
        }
    }
    
    for(int i=100;i>=-100;i--) {
        Roach_LeftMtrSpeed(i);
        Roach_RightMtrSpeed(i);
        for(int j=0;j<2;j++) {
            ;
        }
    }
    
    for(int i=-100;i<=0;i++) {
        Roach_LeftMtrSpeed(i);
        Roach_RightMtrSpeed(i);
        for(int j=0;j<50;j++) {
            ;
        }
    }
    

    int light = Roach_LightLevel();
    int bat = Roach_BatteryVoltage();
    printf("Testing light level reading: %d\n",light);
    printf("Reading battery level: %d\n",bat);
    
    uint16_t pat = 0b10000000;
    while(pat != 0b00000001) {
        Roach_LEDSSet(pat);
        pat >> 1;
        
        for(int j=0;j<100;j++) {
            ;
        }
        printf("%b\n",pat)
    }
    // Do not alter anything below this line
    int i;

    printf("\r\nEvent checking test harness for %s", __FILE__);

    while (1) {
        if (IsTransmitEmpty()) {
            for (i = 0; i< sizeof (EventList) >> 2; i++) {
                if (EventList[i]() == TRUE) {
                    PrintEvent();
                    break;
                }

            }
        }
    }
}

void PrintEvent(void) {
    printf("\r\nFunc: %s\tEvent: %s\tParam: 0x%X", eventName,
            EventNames[storedEvent.EventType], storedEvent.EventParam);
}
#endif