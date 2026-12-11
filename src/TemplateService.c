/*
 * File: TemplateService.h
 * Author: J. Edward Carryer
 * Modified: Gabriel H Elkaim
 *
 * Template file to set up a simple service to work with the Events and Services
 * Framework (ES_Framework) on the Uno32 for the CMPE-118/L class. Note that this file
 * will need to be modified to fit your exact needs, and most of the names will have
 * to be changed to match your code.
 *
 * This is provided as an example and a good place to start.
 *
 * Created on 23/Oct/2011
 * Updated on 13/Nov/2013
 */

/*******************************************************************************
 * MODULE #INCLUDE                                                             *
 ******************************************************************************/

#include "BOARD.h"
#include "AD.h"
#include "ES_Configure.h"
#include "ES_Framework.h"
#include "TemplateService.h"
#include "IO_Ports.h"
#include <stdio.h>

/*******************************************************************************
 * MODULE #DEFINES                                                             *
 ******************************************************************************/

#define BATTERY_DISCONNECT_THRESHOLD 175

/*******************************************************************************
 * PRIVATE FUNCTION PROTOTYPES                                                 *
 ******************************************************************************/
/* Prototypes for private functions for this machine. They should be functions
   relevant to the behavior of this state machine */

/*******************************************************************************
 * PRIVATE MODULE VARIABLES                                                    *
 ******************************************************************************/
/* You will need MyPriority and maybe a state variable; you may need others
 * as well. */

static uint8_t MyPriority;

/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

/**
 * @Function InitTemplateService(uint8_t Priority)
 * @param Priority - internal variable to track which event queue to use
 * @return TRUE or FALSE
 * @brief This will get called by the framework at the beginning of the code
 *        execution. It will post an ES_INIT event to the appropriate event
 *        queue, which will be handled inside RunTemplateService function. Remember
 *        to rename this to something appropriate.
 *        Returns TRUE if successful, FALSE otherwise
 * @author J. Edward Carryer, 2011.10.23 19:25 */
uint8_t InitTemplateService(uint8_t Priority)
{
    ES_Event ThisEvent;

    MyPriority = Priority;

    // in here you write your initialization code
    // this includes all hardware and software initialization
    // that needs to occur.

    // post the initial transition event
    ThisEvent.EventType = ES_INIT;
    if (ES_PostToService(MyPriority, ThisEvent) == TRUE) {
        return TRUE;
    } else {
        return FALSE;
    }
}

/**
 * @Function PostTemplateService(ES_Event ThisEvent)
 * @param ThisEvent - the event (type and param) to be posted to queue
 * @return TRUE or FALSE
 * @brief This function is a wrapper to the queue posting function, and its name
 *        will be used inside ES_Configure to point to which queue events should
 *        be posted to. Remember to rename to something appropriate.
 *        Returns TRUE if successful, FALSE otherwise
 * @author J. Edward Carryer, 2011.10.23 19:25 */
uint8_t PostTemplateService(ES_Event ThisEvent)
{
    return ES_PostToService(MyPriority, ThisEvent);
}

/**
 * @Function RunTemplateService(ES_Event ThisEvent)
 * @param ThisEvent - the event (type and param) to be responded.
 * @return Event - return event (type and param), in general should be ES_NO_EVENT
 * @brief This function is where you implement the whole of the service,
 *        as this is called any time a new event is passed to the event queue. 
 * @note Remember to rename to something appropriate.
 *       Returns ES_NO_EVENT if the event have been "consumed." 
 * @author J. Edward Carryer, 2011.10.23 19:25 */
//ES_Event RunTemplateService(ES_Event ThisEvent)
//{
//    ES_Event ReturnEvent;
//    ReturnEvent.EventType = ES_NO_EVENT; // assume no errors
//
//    /********************************************
//     in here you write your service code
//     *******************************************/
//    static ES_EventTyp_t lastEvent = BATTERY_DISCONNECTED;
//    ES_EventTyp_t curEvent;
//    uint16_t batVoltage = AD_ReadADPin(BAT_VOLTAGE); // read the battery voltage
//
//    switch (ThisEvent.EventType) {
//    case ES_INIT:
//        // No hardware initialization or single time setups, those
//        // go in the init function above.
//        //
//        // This section is used to reset service for some reason
//        break;
//
//    case ES_TIMEOUT:
//        if (batVoltage > BATTERY_DISCONNECT_THRESHOLD) { // is battery connected?
//            curEvent = BATTERY_CONNECTED;
//        } else {
//            curEvent = BATTERY_DISCONNECTED;
//        }
//        if (curEvent != lastEvent) { // check for change from last time
//            ReturnEvent.EventType = curEvent;
//            ReturnEvent.EventParam = batVoltage;
//            lastEvent = curEvent; // update history
//#ifndef SIMPLESERVICE_TEST           // keep this as is for test harness
//            //PostGenericService(ReturnEvent);
//#else
//            PostTemplateService(ReturnEvent);
//#endif   
//        }
//        break;
//#ifdef SIMPLESERVICE_TEST     // keep this as is for test harness      
//    default:
//        printf("\r\nEvent: %s\tParam: 0x%X",
//                EventNames[ThisEvent.EventType], ThisEvent.EventParam);
//        break;
//#endif
//    }
//
//    return ReturnEvent;
//}

/*******************************************************************************
 * PRIVATE FUNCTIONs                                                           *
 ******************************************************************************/

//ES_Event AccumulateRotation(ES_Event ThisEvent)
//{
//    ES_Event ReturnEvent;
//    //one difficult thing here is time. Accumulation will mean adding the current speed multiplied by the time
//    //the robot has been at that speed. Therefore, I'll need timers right?
//    
//    //aah, issue with that. The timers library needs preset fuse times when using it's more abstracted functions.
//    //since I want a STOPWATCH and not a true TIMER, I'll use the free running time.
//    //the first call makes that challenging. I need a reference point of the free running timer to start,
//    //so let's put it in initialization:
//    
//    static uint16_t prevTime;
//    static double centerPoint = 511.0; //511 shows up here because it represents the center point on ADC readings.
//    static double accumulatedAngle = 0.0;
//    
//    
//    if(ThisEvent.EventType == ES_INIT) {
//        prevTime = TIMERS_GetTime(); //on initialization, record the reference previous time once
//        ReturnEvent.EventType = ES_NO_EVENT;
//    } else {
//        double curRawSpeed = (double)(AD_ReadADPin(AD_PORTV3)) - centerPoint; //reading from port v3
//        //casting the above to a double so we can do decimal calculations for angles
//        
//        double curAngleSpeed = (curRawSpeed) * ( (double)(90.0) / centerPoint); //this squishes it down into +/- 90 degrees per second
//        
//        //I believe the timers library represents time in milliseconds, so we'll want to divide by 1000 to get seconds for correct units
//        double timeDifference = (double)(TIMERS_GetTime() - prevTime) / (double)(1000.0);
//        
//        if(curAngleSpeed == 0) { //if we're not moving
//            ReturnEvent.EventType = ES_NO_EVENT; //then no need to throw a moving event
//        } else {
//            ReturnEvent.EventType = GYRO_SPINNING;
//        }
//        
//        accumulatedAngle += timeDifference * curAngleSpeed;
//        
//        //we should also accommodate for the robot making a full rotation in either direction. Since the integer we're returning
//        //in the end is unsigned, we'll represent left turns with a positive loop around (-90 = 270, -180 = 180, etc...)
//        if(accumulatedAngle > (double)(360.0)) {
//            accumulatedAngle -= (double)(360.0);
//        }
//        if(accumulatedAngle < (double)(0.0)) {
//            accumulatedAngle += (double)(360.0);
//        }
//        
//        //this is where my unhinged rant above comes into play: this ES framework wants integers, but the problem
//        //seems to explicitly ask for a measurement that should be in decimals for increments less than 1
//        //as stated above, though, a resolution of 360 resulting from this casting
//        //is probably more than enough to navigate the field in a game like this:
//        ReturnEvent.EventParam = (uint16_t)(accumulatedAngle);
//        
//        prevTime = TIMERS_GetTime();
//    }
//    
//    //do engineering, they said, it will be fun they said.
//    
//    
//    return ReturnEvent;
//}

//ES_Event checkTrackwire(ES_Event ThisEvent) {
//    ES_Event ReturnEvent;
//    
//    ReturnEvent.EventType = ES_NO_EVENT; //same as previous functions, I start by assuming no events
//    
//    static const int arraySize = 10; //making this modular in case the user wants more precision
//    static int arr[arraySize];
//    static int sum = 0;
//    static int currentState = 0;
//    static int hysteresisBound = 920;
//    
//    sum -= arr[0]; //take off the leftmost measurment for averaging
//    
//    for(int i = 0;i<arraySize - 1;i++) { //shift the array to the left
//        arr[i] = arr[i+1];
//    }
//    arr[arraySize - 1] = AD_ReadADPin(AD_PORTV6); //using port v6 for the input
//    
//    //I think the below is a method of taking the average that saves computation time.
//    //if I parsed the entire array to sum each time, I would be repeating a lot of the same
//    //measurments, which is a pretty big waste
//    //Instead, we can add the front and take off the end:
//    
//    sum += arr[arraySize - 1]; //add the most recent measurment
//    
//    int avg = sum / 10; //dividing by ten at the end to do 1 division operation
//    //as opposed to dividing both of the front and back measurments by ten
//    
//    switch(currentState) { //basic state machine
//        case 0:
//            if(avg > hysteresisBound) {
//                currentState = 1;
//                ReturnEvent.EventType = CLOSEST_TO_TRACKWIRE; //only throw the event on transition!
//                ReturnEvent.EventParam = avg;
//                hysteresisBound = 900;
//            }
//            break;
//        case 1:
//            if(avg < hysteresisBound) {
//                currentState = 0;
//                hysteresisBound = 920;
//            }
//            break;
//    }
//    
//    return ReturnEvent;
//    
//}

//ES_Event pingSensor(ES_Event ThisEvent) {
//    ES_Event ReturnEvent;
//    //huh. it would be helpful to make the above static, no?
//    //that way, the previous event type will carry over
//    ReturnEvent.EventType = ES_NO_EVENT; //start by assuming we have no ping
//    
//    static uint16_t prevTime;
//    static uint8_t currentState = 0; //I know that this should probably be in an enum for good practice
//    //Counterpoint, though: I am SO tired
//    
//    //same as the gyro, our timer needs a starting reference point on initialization:
//    if(ThisEvent.EventType == ES_INIT) {
//        currentState = 0;
//        prevTime = TIMERS_GetTime();
//        IO_PortsWritePort(PORTV, PIN5); //I also want to write the trigger pin high at start,
//        //since we're starting in the TRIGGERING state
//    } else {
//        
//        switch(currentState) {
//            case 0: //triggering
//                if(TIMERS_GetTime() - prevTime >= 1) { //alright, let's kick it up a notch. This pulse is now only 1 millisecond
//                    //the above is the theoretical minimum for out millisecond timing, still well above 10 microseconds
//                    IO_PortsTogglePortBits(PORTV, PIN5); //turn off the trigger pulse
//                    prevTime = TIMERS_GetTime();
//                    currentState = 1; //move to the waiting state
//                }
//                break;
//            case 1: //waiting
//                if( (IO_PortsReadPort(PORTV) & PIN4) == PIN4) { //once we see the echo turn on
//                    prevTime = TIMERS_GetTime(); //record the current time
//                    currentState = 2;
//                }
//                if(TIMERS_GetTime() - prevTime >= 60) { //if we've waited SIXTY MILLISECONDS with no echo, let's reset and try again.
//                    IO_PortsWritePort(PORTV, PIN5); //turn the trigger back on
//                    prevTime = TIMERS_GetTime(); //reset the timer
//                    currentState = 0; //head back to the top and try again
//                    //hopefully this time our input will behave >:(
//                }
//                break;
//            case 2: //echo
//                if( (IO_PortsReadPort(PORTV) & PIN4) == 0b000000000000 ) {//once we see the echo finish
//                    uint16_t echoTime = TIMERS_GetTime() - prevTime;
//                    //here, I can rip my code from the hardware test for inch calculations:
//                    uint32_t inchesDistance = (1000 * echoTime) / 148; //starting with a uint32_t to avoid overflow
//                    uint16_t lowResDistance; //in this case, I'm using a 16 bit integer
//                    //because the ES framework event parameters expect this variable type
//                    
//                    if(inchesDistance > 156) {
//                        printf("Current reading is outside of data sheet specified range!\n");
//                        lowResDistance = 0;
//                    } else {
//                        lowResDistance = (uint16_t)(inchesDistance); //at this point, we can be confident
//                        //that we've avoided an overflow on the original reading
//                    }
//                    ReturnEvent.EventType = SONAR_PING;
//                    ReturnEvent.EventParam = lowResDistance;
//                    prevTime = TIMERS_GetTime();
//                    currentState = 3; //move to the resetting state to give the sensor some downtime
//                    
//                }
//                break;
//            case 3: //resetting
//                if(TIMERS_GetTime() - prevTime >= 60) {
//                    prevTime = TIMERS_GetTime(); //reset the trigger timer
//                    IO_PortsTogglePortBits(PORTV, PIN5); //set the trigger back to high for another sample
//                    currentState = 0; //move back to the trigger state
//                }
//                break;
//        }
//        
//        
//        
//    }
//    return ReturnEvent;
//}