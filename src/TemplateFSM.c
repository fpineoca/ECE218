/*
 * File: TemplateFSM.c
 * Author: J. Edward Carryer
 * Modified: Gabriel H Elkaim
 *
 * Template file to set up a Flat State Machine to work with the Events and Services
 * Frameword (ES_Framework) on the Uno32 for the CMPE-118/L class. Note that this file
 * will need to be modified to fit your exact needs, and most of the names will have
 * to be changed to match your code.
 *
 * This is provided as an example and a good place to start.
 *
 *Generally you will just be modifying the statenames and the run function
 *However make sure you do a find and replace to convert every instance of
 *  "Template" to your current state machine's name
 * History
 * When           Who     What/Why
 * -------------- ---     --------
 * 09/13/13 15:17 ghe      added tattletail functionality and recursive calls
 * 01/15/12 11:12 jec      revisions for Gen2 framework
 * 11/07/11 11:26 jec      made the queue static
 * 10/30/11 17:59 jec      fixed references to CurrentEvent in RunTemplateSM()
 * 10/23/11 18:20 jec      began conversion from SMTemplate.c (02/20/07 rev)
 */


/*******************************************************************************
 * MODULE #INCLUDE                                                             *
 ******************************************************************************/

#include "ES_Configure.h"
#include "ES_Framework.h"

#include "TemplateFSM.h"
#include "timers.h"
#include <BOARD.h>
//Uncomment these for the Roaches
//#include "roach.h"
//#include "RoachFrameworkEvents.h"
#include <stdio.h>
#include "LED.h"
#include "AD.h"
#include "pwm.h"
#include "IO_Ports.h"


/*******************************************************************************
 * MODULE #DEFINES                                                             *
 ******************************************************************************/


/*******************************************************************************
 * PRIVATE FUNCTION PROTOTYPES                                                 *
 ******************************************************************************/
/* Prototypes for private functions for this machine. They should be functions
   relevant to the behavior of this state machine.*/


/*******************************************************************************
 * PRIVATE MODULE VARIABLES                                                            *
 ******************************************************************************/

/* You will need MyPriority and the state variable; you may need others as well.
 * The type of state variable should match that of enum in header file. */

typedef enum {
    init,      
    forward,
    alignment,
    alignmentPause,
    alignmentExtend,
    MTcenter,
    backup,
    turn,
    flip,
    realignBack,
    realignTurn,
    finishTurn,
    obstacleBack,
    obstacleTurn,
    obstacleForward,
    towerSpinup,
    towerFiring,
    towerPause,
    enemySpinup,
    enemyFiring,
    enemyPause,
    
            
    theGigaSwap,
    forward2,
    alignment2,
    alignmentPause2,
    alignmentExtend2,
    MTcenter2,
    backup2,
    turn2,
    flip2,
    realignBack2,
    realignTurn2,
    finishTurn2,
    obstacleBack2,
    obstacleTurn2,
    obstacleForward2,
            
    DANCE,
            
} TemplateFSMState_t;

static const char *StateNames[] = {
	"init",
	"forward",
	"alignment",
	"alignmentPause",
	"alignmentExtend",
	"MTcenter",
	"backup",
	"turn",
	"flip",
	"realignBack",
	"realignTurn",
	"finishTurn",
	"obstacleBack",
	"obstacleTurn",
	"obstacleForward",
	"towerSpinup",
	"towerFiring",
	"towerPause",
	"enemySpinup",
	"enemyFiring",
	"enemyPause",
	"theGigaSwap",
	"forward2",
	"alignment2",
	"alignmentPause2",
	"alignmentExtend2",
	"MTcenter2",
	"backup2",
	"turn2",
	"flip2",
	"realignBack2",
	"realignTurn2",
	"finishTurn2",
	"obstacleBack2",
	"obstacleTurn2",
	"obstacleForward2",
	"DANCE",
};


static TemplateFSMState_t CurrentState = init; // <- change enum name to match ENUM
static uint8_t MyPriority;


/*******************************************************************************
 * PUBLIC FUNCTIONS                                                            *
 ******************************************************************************/

/**
 * @Function InitTemplateFSM(uint8_t Priority)
 * @param Priority - internal variable to track which event queue to use
 * @return TRUE or FALSE
 * @brief This will get called by the framework at the beginning of the code
 *        execution. It will post an ES_INIT event to the appropriate event
 *        queue, which will be handled inside RunTemplateFSM function. Remember
 *        to rename this to something appropriate.
 *        Returns TRUE if successful, FALSE otherwise
 * @author J. Edward Carryer, 2011.10.23 19:25 */
uint8_t InitTemplateFSM(uint8_t Priority)
{
//    MyPriority = Priority;
//    // put us into the Initial PseudoState
//    CurrentState = InitPState;
//    // post the initial transition event
//    if (ES_PostToService(MyPriority, INIT_EVENT) == TRUE) {
//        return TRUE;
//    } else {
//        return FALSE;
//    }
}

/**
 * @Function PostTemplateFSM(ES_Event ThisEvent)
 * @param ThisEvent - the event (type and param) to be posted to queue
 * @return TRUE or FALSE
 * @brief This function is a wrapper to the queue posting function, and its name
 *        will be used inside ES_Configure to point to which queue events should
 *        be posted to. Remember to rename to something appropriate.
 *        Returns TRUE if successful, FALSE otherwise
 * @author J. Edward Carryer, 2011.10.23 19:25 */
uint8_t PostTemplateFSM(ES_Event ThisEvent)
{
    return ES_PostToService(MyPriority, ThisEvent);
}

/**
 * @Function RunTemplateFSM(ES_Event ThisEvent)
 * @param ThisEvent - the event (type and param) to be responded.
 * @return Event - return event (type and param), in general should be ES_NO_EVENT
 * @brief This function is where you implement the whole of the flat state machine,
 *        as this is called any time a new event is passed to the event queue. This
 *        function will be called recursively to implement the correct order for a
 *        state transition to be: exit current state -> enter next state using the
 *        ES_EXIT and ES_ENTRY events.
 * @note Remember to rename to something appropriate.
 *       Returns ES_NO_EVENT if the event have been "consumed."
 * @author J. Edward Carryer, 2011.10.23 19:25 */
//void RunTemplateFSM (uint8_t lightEvent, uint8_t FL, uint8_t FR, uint8_t BL, uint8_t BR) {
//    int isLight = 0;
//    if(Roach_LightLevel() < 600) isLight = 1;
//    
//    //printf("State: %d Bumpers: %d%d%d%d\n",CurrentState,FL,FR,BL,BR);
//    switch (CurrentState) {
//    case init:
//        if(isLight) {
//            CurrentState = run;
//        } else {
//            CurrentState = hide;
//        }
//        break;
//
//    case hide: // in the first state, replace this with appropriate state
//        Roach_LeftMtrSpeed(0);
//        Roach_RightMtrSpeed(0);
//        if(lightEvent == LIGHT_DETECTED) {
//            CurrentState = run;
//        }
//        break;
//        
//    case run:
//        Roach_RightMtrSpeed(100);
//        Roach_LeftMtrSpeed(100);
//        if(FL == FL_ON || FR == FR_ON){
//            TIMERS_InitTimer(0, 1000);
//            TIMERS_StartTimer(0);
//            CurrentState = turnBackward;
//        }
//        if(lightEvent == DARK_DETECTED) {
//            CurrentState = hide;
//        }
//        break;
//    case turnBackward:
//        
//        Roach_RightMtrSpeed(-100);
//        Roach_LeftMtrSpeed(-50);
//        if(lightEvent == DARK_DETECTED) {
//            CurrentState = hide;
//        }
//        if(TIMERS_IsTimerExpired(0) || BL == BL_ON || BR == BR_ON){
//            TIMERS_InitTimer(0, 1000);
//            TIMERS_StartTimer(0);
//            CurrentState = turnForward;
//        }
//        
//        break;
//            
//    case turnForward:
//        Roach_RightMtrSpeed(50);
//        Roach_LeftMtrSpeed(100);
//        if(lightEvent == DARK_DETECTED) {
//            CurrentState = hide;
//        }
//        if(FL == FL_ON || FR == FR_ON){
//            TIMERS_InitTimer(0, 1000);
//            TIMERS_StartTimer(0);
//            CurrentState = turnBackward;
//        }
//        
//        if(TIMERS_IsTimerExpired(0)) {
//            if(isLight) {
//                CurrentState = run;
//            } else {
//                CurrentState = hide;
//            }
//        }
//        break;
//    default: // all unhandled states fall into here
//        break;
//    } // end switch on Current State
////    if (makeTransition == TRUE) { // making a state transition, send EXIT and ENTRY
////        // recursively call the current state with an exit event
////        RunTemplateFSM(EXIT_EVENT);
////        CurrentState = nextState;
////        RunTemplateFSM(ENTRY_EVENT);
////    }
////    ES_Tail(); // trace call stack end
//    //return CurrentState;
//}
void RM(int dutyCycle) {
    static int in1 = 0;
    static int in2 = 0;
    
//    IO_PortsClearPortBits(PORTZ, PIN5); //clear the motor's corresponding direction bits
//    IO_PortsClearPortBits(PORTZ, PIN6); 
    if(dutyCycle < -1000) dutyCycle = -1000;
    if(dutyCycle > 1000) dutyCycle = 1000; //cap at the 100% cycle from the pwm library
    
    if(dutyCycle > 0) { //if we're going forward
        
        if(in1 == 1) { //turn off backward pin
            IO_PortsClearPortBits(PORTZ, PIN5);
            in1 = 0;
        }
        if(in2 == 0) { //clear the forward pin if we just started
            in2 = 1;
            IO_PortsTogglePortBits(PORTZ,PIN6); //turn on the forward pin
        }
        PWM_SetDutyCycle(PWM_PORTY12, dutyCycle); //run the motor at the given cycle
    } else if(dutyCycle < 0) {
        if(in1 == 0) { //turn on backward pin
            IO_PortsTogglePortBits(PORTZ,PIN5);
            in1 = 1;
        }
        if(in2 == 1) { //turn off forward pin
            in2 = 0;
            IO_PortsClearPortBits(PORTZ, PIN6);
        }
        PWM_SetDutyCycle(PWM_PORTY12, -dutyCycle); //run the motor at the given cycle (positive version)
    } else {
        if(in1 == 1) {
            in1 = 0;
            IO_PortsClearPortBits(PORTZ, PIN5);
        }
        if(in2 == 1) {
            in2 = 0;
            IO_PortsClearPortBits(PORTZ, PIN6);
        }
        PWM_SetDutyCycle(PWM_PORTY12, 0);
    }
    
}

void LM(int dutyCycle) {
    static int in1 = 0;
    static int in2 = 0;
    
//    IO_PortsClearPortBits(PORTZ, PIN5); //clear the motor's corresponding direction bits
//    IO_PortsClearPortBits(PORTZ, PIN6); 
    if(dutyCycle < -1000) dutyCycle = -1000;
    if(dutyCycle > 1000) dutyCycle = 1000; //cap at the 100% cycle from the pwm library
    
    if(dutyCycle > 0) { //if we're going forward
        
        if(in1 == 1) { //turn off backward pin
            IO_PortsClearPortBits(PORTZ, PIN3);
            in1 = 0;
        }
        if(in2 == 0) { //clear the forward pin if we just started
            in2 = 1;
            IO_PortsTogglePortBits(PORTZ,PIN4); //turn on the forward pin
        }
        PWM_SetDutyCycle(PWM_PORTY10, dutyCycle); //run the motor at the given cycle
    } else if(dutyCycle < 0) {
        if(in1 == 0) { //turn on backward pin
            IO_PortsTogglePortBits(PORTZ,PIN3);
            in1 = 1;
        }
        if(in2 == 1) { //turn off forward pin
            in2 = 0;
            IO_PortsClearPortBits(PORTZ, PIN4);
        }
        PWM_SetDutyCycle(PWM_PORTY10, -dutyCycle); //run the motor at the given cycle (positive version)
    } else {
        if(in1 == 1) {
            in1 = 0;
            IO_PortsClearPortBits(PORTZ, PIN3);
        }
        if(in2 == 1) {
            in2 = 0;
            IO_PortsClearPortBits(PORTZ, PIN4);
        }
        PWM_SetDutyCycle(PWM_PORTY10, 0);
    }
    
}

void RunCompFSM (uint8_t RB, uint8_t LB, uint8_t BEACON) {
    static int towerShots = 0;
    static int enemyShots = 0;
    
    static int lForward = 860;
    static int rForward = 835;
    
    static int lForward2 = 835;
    static int rForward2 = 860;
    
    static int realignBackSpeed = -800;
    
    static int alignmentTimeout = 3000;
    static int obstacleTimeout = 3000;
    static int realignBackTime = 400;
    
    static int tapeReadingCount = 10;
    
    static int LTon = 0;
    static int LToff = 0;
    static int MTon = 0;
    static int MToff = 0;
    static int RTon = 0;
    static int RToff = 0;
    static int TTon = 0;
    static int TToff = 0;
    
    static int LT = 0;
    static int MT = 0;
    static int RT = 0;
    static int TT = 0;
    
    if((IO_PortsReadPort(PORTV) & PIN3) && LTon < tapeReadingCount) { //new ping we are able to take
        LTon += 1;
        LToff = 0;
    } else if ( (! (IO_PortsReadPort(PORTV) & PIN3) ) && LToff < tapeReadingCount) {
        LToff += 1;
        LTon = 0;
    }
    
    if((IO_PortsReadPort(PORTV) & PIN4) && MTon < tapeReadingCount) { //new ping we are able to take
        MTon += 1;
        MToff = 0;
    } else if ( (! (IO_PortsReadPort(PORTV) & PIN4) ) && MToff < tapeReadingCount) {
        MToff += 1;
        MTon = 0;
    }
    
    if((IO_PortsReadPort(PORTV) & PIN5) && RTon < tapeReadingCount) { //new ping we are able to take
        RTon += 1;
        RToff = 0;
    } else if ( (! (IO_PortsReadPort(PORTV) & PIN5) ) && RToff < tapeReadingCount) {
        RToff += 1;
        RTon = 0;
    }
    
    if(!(IO_PortsReadPort(PORTV) & PIN6) && TTon < tapeReadingCount) { //for the banner, swap pos/neg values
        TTon += 1;
        TToff = 0;
    } else if ( (IO_PortsReadPort(PORTV) & PIN6) && TToff < tapeReadingCount) {
        TToff += 1;
        TTon = 0;
    }
    
    if(LTon == tapeReadingCount) LT = 1;
    if(LToff == tapeReadingCount) LT = 0;
    if(RTon == tapeReadingCount) RT = 1;
    if(RToff == tapeReadingCount) RT = 0;
    if(MTon == tapeReadingCount) MT = 1;
    if(MToff == tapeReadingCount) MT = 0;
    if(TTon == tapeReadingCount) TT = 1;
    if(TToff == tapeReadingCount) TT = 0;
    
    static int printState = 1;
    printf("%d  %d  %d %d\n",LT, MT, RT, TT);
    
    switch (CurrentState) {
    case init:
//        RM(rForward2);
//        LM(lForward2);
//        TIMERS_InitTimer(3, 1); //this might be unneeded
//        TIMERS_StartTimer(3); //just want to make sure the tower timer returns zero!
//        CurrentState = forward2;
        
        RM(rForward);
        LM(lForward);
        TIMERS_InitTimer(3, 1); //this might be unneeded
        TIMERS_StartTimer(3); //just want to make sure the tower timer returns zero!
        CurrentState = forward;
        break;
    case forward: // in the first state, replace this with appropriate state
        if(printState) printf("backup ");
        if(RB == RB_ON || LB == LB_ON) {
            RM(-800);
            LM(-800);
            TIMERS_InitTimer(0, 400);
            TIMERS_StartTimer(0);
            CurrentState = obstacleBack;
        }  else if(TT && TIMERS_IsTimerExpired(3) && towerShots < 2) {
            RM(0);
            LM(0);
            
            TIMERS_InitTimer(0, 3000);
            TIMERS_StartTimer(0);
            //spin up the shooter motors
            
            PWM_SetDutyCycle(PWM_PORTY04, 600);
            PWM_SetDutyCycle(PWM_PORTX11, 1000);
            
            CurrentState = towerSpinup;
        } else if(LT) { //left tape sensor tripped
            LM(realignBackSpeed); //try swapping this to back up and tilt left a bit
            RM(realignBackSpeed);
            TIMERS_InitTimer(0, realignBackTime);
            TIMERS_StartTimer(0);
            CurrentState = realignBack;
        } else if(RT) {//right tape sensor tripped
            LM(900);
            RM(-900);
            TIMERS_InitTimer(0, alignmentTimeout);
            TIMERS_StartTimer(0);
            CurrentState = alignment;
        }
        LED_SetBank(LED_BANK1, 0b1000);
        break;
    case alignment:
        if(printState) printf("alignment ");
        if(!RT) {
            TIMERS_InitTimer(0, 400);
            TIMERS_StartTimer(0);
            CurrentState = alignmentExtend;
        } else if(RT && MT) { //if all front are tripped and we are aligned
            RM(0);
            LM(0);
            TIMERS_InitTimer(0, 500);
            TIMERS_StartTimer(0);
            CurrentState = alignmentPause;
        } else if(TIMERS_IsTimerExpired(0)) {
            RM(rForward);
            LM(lForward);
            CurrentState = forward; //if you don't catch it, just go back to moving forward
        }
        LED_SetBank(LED_BANK1, 0b1100);
        break;
    case alignmentPause:
        if(printState) printf("alignmentPause ");
        LED_SetBank(LED_BANK1, 0b1110);
        if(TIMERS_IsTimerExpired(0)) {
            RM(900);
            LM(900);
            TIMERS_InitTimer(0, 350);
            TIMERS_StartTimer(0);
            CurrentState = backup;
        }
        break;
    case alignmentExtend:
        if(printState) printf("aligmentExtend");
        if (MT) {
            TIMERS_InitTimer(0, 100);
            TIMERS_StartTimer(0);
            CurrentState = MTcenter;
        } else if(TIMERS_IsTimerExpired(0)) {
            RM(rForward);
            LM(lForward);
            CurrentState = forward;
        }
        break;
    case MTcenter:
        if(TIMERS_IsTimerExpired(0)) {
            RM(rForward);
            LM(lForward);
            CurrentState = forward;
        }
        break;
    case backup:
        LED_SetBank(LED_BANK1, 0b1111);
        if(printState) printf("backup ");
        if(TIMERS_IsTimerExpired(0)) {
            RM(-800);
            LM(800);
            TIMERS_InitTimer(0, 800);
            TIMERS_StartTimer(0);
            CurrentState = turn;
        }
        break;
    case turn:
        if(printState) printf("turn ");
        if(TIMERS_IsTimerExpired(0)) {
            RM(rForward);
            LM(lForward);
            CurrentState = forward;
        }
        break;
    case realignBack:
        if(printState) printf("realignBack");
        if(TIMERS_IsTimerExpired(0)) {
            RM(800);
            LM(-800);
            TIMERS_InitTimer(0, 200);
            TIMERS_StartTimer(0);
            CurrentState = realignTurn;
        }
        break;
    case realignTurn:
        if(printState) printf("realignTurn");
        if(TIMERS_IsTimerExpired(0)) {
            RM(rForward);
            LM(lForward);
            CurrentState = forward;
        }
        break;
    case obstacleBack:
        if(printState) printf("obstacleBack");
        if(TIMERS_IsTimerExpired(0)) {
            RM(-800);
            LM(800);
            TIMERS_InitTimer(0, 800);
            TIMERS_StartTimer(0);
            CurrentState = obstacleTurn;
        }
        break;
    case obstacleTurn:
        if(printState) printf("obstacleTurn");
        if(TIMERS_IsTimerExpired(0)) {
            RM(1000);
            LM(800);
            TIMERS_InitTimer(0, obstacleTimeout);
            TIMERS_StartTimer(0);
            CurrentState = obstacleForward;
        }
        break;
    case obstacleForward:
        if(printState) printf("obstacleForward");
        if(LT) { //left tape sensor tripped
            LM(-800); //try swapping this to back up and tilt left a bit
            RM(-800);
            TIMERS_InitTimer(0, 400);
            TIMERS_StartTimer(0);
            CurrentState = realignBack;
        } else if(RT) {//right tape sensor tripped
            LM(900);
            RM(0);
            TIMERS_InitTimer(0, alignmentTimeout);
            TIMERS_StartTimer(0);
            CurrentState = alignment;
        } else if(RB == RB_ON || LB == LB_ON) {
            RM(-800);
            LM(-800);
            TIMERS_InitTimer(0, 400);
            TIMERS_StartTimer(0);
            CurrentState = obstacleBack;
        } else if(TIMERS_IsTimerExpired(0)) {
            RM(rForward);
            LM(lForward);
            CurrentState = forward;
        }
        break;
    case towerSpinup:
        if(printState) printf("towerSpinup");
        if(TIMERS_IsTimerExpired(0)) {
            IO_PortsTogglePortBits(PORTZ,PIN8); //pull back solenoid for a tiny fraction of a second
            TIMERS_InitTimer(0, 70);
            TIMERS_StartTimer(0);
            CurrentState = towerFiring;
        }
        break;
    case towerFiring:
        if(printState) printf("towerFiring");
        if(TIMERS_IsTimerExpired(0)) {
            IO_PortsTogglePortBits(PORTZ,PIN8); //re release the solenoid
            TIMERS_InitTimer(0, 2000); //wait a sec before moving on (for the ball to exit shooter)
            TIMERS_StartTimer(0);
            CurrentState = towerPause;
        }
        break;
    case towerPause:
        if(printState) printf("towerPause");
        if(TIMERS_IsTimerExpired(0)) {
            
            PWM_SetDutyCycle(PWM_PORTY04, 0);
            PWM_SetDutyCycle(PWM_PORTX11, 0); //spin down the shooter
            towerShots += 1;
            if(towerShots < 2) {
                TIMERS_InitTimer(3, 2000); //wait one second before taking another tower shot so we don't spam this one
                TIMERS_StartTimer(3);
                RM(rForward);
                LM(lForward);
                CurrentState = forward;
            } else {
                LM(800);
                RM(-800);
                CurrentState = theGigaSwap;
                TIMERS_InitTimer(0, 1600);
                TIMERS_StartTimer(0);
            }
            
        }
        break;
    
    case theGigaSwap:
        if(printState) printf("theGigaSwap");
        if(TIMERS_IsTimerExpired(0)) {
            RM(rForward2);
            LM(lForward2);
            CurrentState = forward2;
        }
        
        break;
    case forward2:
        if(printState) printf("forward2");
        if(BEACON == BEACON_FOUND) {
            RM(0);
            LM(0);
            TIMERS_InitTimer(0, 3000);
            TIMERS_StartTimer(0);
            PWM_SetDutyCycle(PWM_PORTY04, 600);
            PWM_SetDutyCycle(PWM_PORTX11, 1000);
            CurrentState = enemySpinup;
        } else if(RB == RB_ON || LB == LB_ON) {
            RM(-800);
            LM(-800);
            TIMERS_InitTimer(0, 400);
            TIMERS_StartTimer(0);
            CurrentState = obstacleBack2;
        } if(LT) { //left tape sensor tripped
            LM(-900);
            RM(900);
            TIMERS_InitTimer(0, alignmentTimeout);
            TIMERS_StartTimer(0);
            CurrentState = alignment2;
        } else if(RT) {//right tape sensor tripped
            LM(realignBackSpeed); //try swapping this to back up and tilt left a bit
            RM(realignBackSpeed);
            TIMERS_InitTimer(0, realignBackTime);
            TIMERS_StartTimer(0);
            CurrentState = realignBack2;
        }
        
        break;
    case realignBack2:
        if(printState) printf("realignBack");
        if(TIMERS_IsTimerExpired(0)) {
            RM(-800);
            LM(800);
            TIMERS_InitTimer(0, 200);
            TIMERS_StartTimer(0);
            CurrentState = realignTurn2;
        }
        break;
    case realignTurn2:
        if(TIMERS_IsTimerExpired(0)) {
            RM(rForward2);
            LM(lForward2);
            CurrentState = forward2;
        }
        break;
    case alignment2:
        if(!LT) {
            TIMERS_InitTimer(0, 400);
            TIMERS_StartTimer(0);
            CurrentState = alignmentExtend2;
        } else if(LT && MT) { //if all front are tripped and we are aligned
            RM(0);
            LM(0);
            TIMERS_InitTimer(0, 500);
            TIMERS_StartTimer(0);
            CurrentState = alignmentPause2;
        } else if(TIMERS_IsTimerExpired(0)) {
            RM(rForward2);
            LM(lForward2);
            CurrentState = forward2; //if you don't catch it, just go back to moving forward
        }
        break;
    case alignmentPause2:
        if(TIMERS_IsTimerExpired(0)) {
            RM(900);
            LM(900);
            TIMERS_InitTimer(0, 350);
            TIMERS_StartTimer(0);
            CurrentState = backup2;
        }
        break;
    case backup2:
        if(TIMERS_IsTimerExpired(0)) {
            RM(800);
            LM(-800);
            TIMERS_InitTimer(0, 800);
            TIMERS_StartTimer(0);
            CurrentState = turn2;
        }
        break;
    case turn2:
        if(TIMERS_IsTimerExpired(0)) {
            RM(rForward2);
            LM(lForward2);
            CurrentState = forward2;
        }
        break;
    case alignmentExtend2:
        if (MT) {
            TIMERS_InitTimer(0, 100);
            TIMERS_StartTimer(0);
            CurrentState = MTcenter2;
        } else if(TIMERS_IsTimerExpired(0)) {
            RM(rForward2);
            LM(lForward2);
            CurrentState = forward2;
        }
        break;
    case MTcenter2:
        if(TIMERS_IsTimerExpired(0)) {
            RM(rForward2);
            LM(lForward2);
            CurrentState = forward2;
        }
        break;
    case obstacleBack2:
        
        if(TIMERS_IsTimerExpired(0)) {
            RM(800);
            LM(-800);
            TIMERS_InitTimer(0, 4600);
            TIMERS_StartTimer(0);
            CurrentState = obstacleTurn2;
        }
        break;
    case obstacleTurn2:
        
        if(TIMERS_IsTimerExpired(0)) {
            RM(800);
            LM(1000);
            TIMERS_InitTimer(0, obstacleTimeout);
            TIMERS_StartTimer(0);
            CurrentState = obstacleForward2;
        } else if(BEACON == BEACON_FOUND) {
            RM(0);
            LM(0);
            TIMERS_InitTimer(0, 3000);
            TIMERS_StartTimer(0);
            PWM_SetDutyCycle(PWM_PORTY04, 600);
            PWM_SetDutyCycle(PWM_PORTX11, 1000);
            CurrentState = enemySpinup;
            
        }
        break;
    case obstacleForward2:
        
        if(LT) { //left tape sensor tripped
            RM(900);
            LM(0);
            TIMERS_InitTimer(0, alignmentTimeout);
            TIMERS_StartTimer(0);
            CurrentState = alignment2;
        } else if(RT) {//right tape sensor tripped
            LM(-800); //try swapping this to back up and tilt left a bit
            RM(-800);
            TIMERS_InitTimer(0, 400);
            TIMERS_StartTimer(0);
            CurrentState = realignBack2;
        } else if(RB == RB_ON || LB == LB_ON) {
            RM(-800);
            LM(-800);
            TIMERS_InitTimer(0, 400);
            TIMERS_StartTimer(0);
            CurrentState = obstacleBack2;
        } else if(TIMERS_IsTimerExpired(0)) {
            RM(rForward2);
            LM(lForward2);
            CurrentState = forward2;
        }
        break;
    case enemySpinup:
        if(TIMERS_IsTimerExpired(0)) {
            IO_PortsTogglePortBits(PORTZ,PIN8); //pull back solenoid for a tiny fraction of a second
            TIMERS_InitTimer(0, 70);
            TIMERS_StartTimer(0);
            CurrentState = enemyFiring;
        }
        break;
    case enemyFiring:
        if(TIMERS_IsTimerExpired(0)) {
            IO_PortsTogglePortBits(PORTZ,PIN8); //pull back solenoid for a tiny fraction of a second
            TIMERS_InitTimer(0, 2000);
            TIMERS_StartTimer(0);
            CurrentState = enemyPause;
        }
        break;
    case enemyPause:
        if(TIMERS_IsTimerExpired(0)) {
            enemyShots += 1;
            if(enemyShots > 1) {
                RM(1000);
                LM(-1000);
                PWM_SetDutyCycle(PWM_PORTY04, 0);
                PWM_SetDutyCycle(PWM_PORTX11, 0);
                CurrentState = DANCE;
            } else {
                TIMERS_InitTimer(0, 3000);
                TIMERS_StartTimer(0);
                CurrentState = enemySpinup;
            }
        }
        break;
    case DANCE:
        //the end :)
        break;
    default: // all unhandled states fall into here
        break;
    } // end switch on Current State
//    if (makeTransition == TRUE) { // making a state transition, send EXIT and ENTRY
//        // recursively call the current state with an exit event
//        RunTemplateFSM(EXIT_EVENT);
//        CurrentState = nextState;
//        RunTemplateFSM(ENTRY_EVENT);
//    }
//    ES_Tail(); // trace call stack end
    //return CurrentState;
}


/*******************************************************************************
 * PRIVATE FUNCTIONS                                                           *
 ******************************************************************************/
