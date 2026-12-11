#include <BOARD.h>
#include <xc.h>
#include <stdio.h>
#include "roach.h"
#include "AD.h"
#include "pwm.h"
#include "ES_Configure.h"
#include "ES_Framework.h"
#include "TemplateEventChecker.h"
#include "TemplateFSM.h"
#include "TemplateHSM.h"
#include "timers.h"

#define DELAY(x)    for (int wait = 0; wait <= x; wait++) {asm("nop");}

void main(void)
{   
    ES_Return_t ErrorType;
    
    //initializations
    BOARD_Init();
    Roach_Init();
    TIMERS_Init();

    printf("Starting ES Framework Template\r\n");
    printf("using the 2nd Generation Events & Services Framework\r\n");
    
    

    while(1) {
        //Check all events here
        uint8_t lightEvent = CheckLight();
        uint8_t FLevent = CheckFLbumper();
        uint8_t FRevent = CheckFRbumper();
        uint8_t BLevent = CheckBLbumper();
        uint8_t BRevent = CheckBRbumper();
        
        RunTemplateHSM(lightEvent, FLevent, FRevent, BLevent, BRevent);
        
        
                
        //run motors forwards and backwards
//        if(Roach_ReadFrontRightBumper() || Roach_ReadFrontRightBumper() || Roach_ReadFrontRightBumper() || Roach_ReadFrontRightBumper()) {
//            printf("FR: %d,",Roach_ReadFrontRightBumper());
//            printf("FL: %d,",Roach_ReadFrontLeftBumper());
//            printf("BR: %d,",Roach_ReadRearRightBumper());
//            printf("BL: %d\n,",Roach_ReadRearLeftBumper());
//            
//            for(int i=0;i<=100;i++) {
//            Roach_LeftMtrSpeed(i);
//            Roach_RightMtrSpeed(i);
//            DELAY(10000);
//            }
//
//            for(int i=100;i>=-100;i--) {
//                Roach_LeftMtrSpeed(i);
//                Roach_RightMtrSpeed(i);
//                DELAY(10000);
//            }
//
//            for(int i=-100;i<=0;i++) {
//                Roach_LeftMtrSpeed(i);
//                Roach_RightMtrSpeed(i);
//                DELAY(10000);
//            }
//
//
//            int light = Roach_LightLevel();
//            int bat = Roach_BatteryVoltage();
//            printf("Testing light level reading: %d\n",light);
//            printf("Reading battery level: %d\n",bat);
//
//            for(int i = 0;i<=12;i++) {
//                Roach_BarGraph(i);
//                DELAY(10000)
//            }
//        }
        
        
        //testing the timers library
        //this example prints "RESETTING" every two seconds
        
//        if(TIMERS_IsTimerExpired(0)) {
//            printf("RESETTING\n");
//            TIMERS_InitTimer(0,2000);
//        }
        
        //call the state machine here. Services are used in the state machine
        
    }
    
    
    // now initialize the Events and Services Framework and start it running
    ErrorType = ES_Initialize();
    if (ErrorType == Success) {
        ErrorType = ES_Run();
    }
    
    
    
    //if we got to here, there was an error
    switch (ErrorType) {
    case FailedPointer:
        printf("Failed on NULL pointer");
        break;
    case FailedInit:
        printf("Failed Initialization");
        break;
    default:
        printf("Other Failure: %d", ErrorType);
        break;
    }
    for (;;)
        ;

};

/*------------------------------- Footnotes -------------------------------*/
/*------------------------------ End of file ------------------------------*/
