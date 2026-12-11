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

#include "TemplateHSM.h"
#include "TemplateSubHSM.h"
#include "timers.h"
#include "roach.h"
#include <BOARD.h>
//Uncomment these for the Roaches
//#include "roach.h"
//#include "RoachFrameworkEvents.h"
#include <stdio.h>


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
    run,
    hide,
    turnBackward,
    turnForward,
    forward,
    backward,
    navigate,
    dance
} TemplateHSMState_t;

static const char *StateNames[] = {
	"init",
	"run",
	"hide",
	"turnBackward",
	"turnForward",
	"forward",
	"backward",
	"navigate",
};


static TemplateHSMState_t CurrentState = init; // <- change enum name to match ENUM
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
uint8_t InitTemplateHSM(uint8_t Priority)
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
uint8_t PostTemplateHSM(ES_Event ThisEvent)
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
//void RunTemplateHSM (uint8_t lightEvent, uint8_t FL, uint8_t FR, uint8_t BL, uint8_t BR) {
//    int isLight = 0;
//    if(Roach_LightLevel() < 500) isLight = 1;
//    
//    //printf("State: %d Bumpers: %d%d%d%d\n",CurrentState,FL,FR,BL,BR);
//    switch (CurrentState) {
//    case init:
//        if(isLight) {
//            TIMERS_InitTimer(0, 5000);
//            TIMERS_StartTimer(0);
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
//            TIMERS_InitTimer(0, 5000);
//            TIMERS_StartTimer(0);
//            CurrentState = run;
//            break;
//        }
//        if(BR == BR_ON || BL == BL_ON) {
//            TIMERS_InitTimer(0,600);
//            TIMERS_StartTimer(0);
//            CurrentState = forward;
//            break;
//        }
//        
//        if(FR == FR_ON || FL == FL_ON) {
//            TIMERS_InitTimer(0,600);
//            TIMERS_StartTimer(0);
//            CurrentState = backward;
//            break;
//        }
//        
//        break;
//        
//    case run:
//        Roach_RightMtrSpeed(100);
//        Roach_LeftMtrSpeed(100);
//        if(FL == FL_ON || FR == FR_ON){
//            TIMERS_InitTimer(0, 1000);
//            TIMERS_StartTimer(0);
//            CurrentState = navigate;
//            break;
//        }
//        if(lightEvent == DARK_DETECTED) {
//            CurrentState = hide;
//            break;
//        }
//        if(TIMERS_IsTimerExpired(0)) {
//            TIMERS_InitTimer(0, 5000);
//            TIMERS_StartTimer(0);
//            CurrentState = dance;
//            break;
//        }
//        break;
//    case navigate:
//        CurrentState = RunTemplateSubHSM(lightEvent, FL, FR, BL, BR, isLight);
//        break;
//    case forward:
//        Roach_RightMtrSpeed(100);
//        Roach_LeftMtrSpeed(100);
//        if(TIMERS_IsTimerExpired(0) && isLight == 0) {
//            CurrentState = hide;
//            break;
//        }
//        if(FR == FR_ON || FL == FL_ON) {
//            TIMERS_InitTimer(0, 600);
//            TIMERS_StartTimer(0);
//            CurrentState = backward;
//            break;
//        }
//        if(lightEvent == LIGHT_DETECTED) {
//            TIMERS_InitTimer(0, 5000);
//            TIMERS_StartTimer(0);
//            CurrentState = run;
//            break;
//        }
//        
//        break;
//        
//        
//    case backward:
//        Roach_RightMtrSpeed(-100);
//        Roach_LeftMtrSpeed(-100);
//        
//        if(TIMERS_IsTimerExpired(0) && isLight == 0) {
//            CurrentState = hide;
//            break;
//        }
//        if(BL == BL_ON || BR == BR_ON) {
//            TIMERS_InitTimer(0, 600);
//            TIMERS_StartTimer(0);
//            CurrentState = forward;
//            break;
//        }
//        if(lightEvent == LIGHT_DETECTED) {
//            TIMERS_InitTimer(0, 5000);
//            TIMERS_StartTimer(0);
//            CurrentState = run;
//            break;
//        }
//        break;
//    case dance:
//        Roach_RightMtrSpeed(100);
//        Roach_LeftMtrSpeed(-100);
//        if(lightEvent == DARK_DETECTED) {
//            CurrentState = hide;
//        }
//        if(TIMERS_IsTimerExpired(0)) {
//            TIMERS_InitTimer(0, 5000);
//            TIMERS_StartTimer(0);
//            CurrentState = run;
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


/*******************************************************************************
 * PRIVATE FUNCTIONS                                                           *
 ******************************************************************************/
