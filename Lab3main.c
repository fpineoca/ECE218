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
#include "timers.h"
#include "LED.h"
#include "RC_Servo.h"
#include "IO_Ports.h"
#include "Stepper.h"

void delay(int time) {
    for(int i=0;i<time;i++) {
        asm("nop");
    }
}
//uint8_t pingSensorTest(void) {
//    IO_PortsWritePort(PORTV, PIN5); //using pin 5 on port v to send the trigger pulse
//    unsigned int start = TIMERS_GetTime();
//    
//    //5 milliseconds is above the minimum trigger pulse limit
//    //this is a lot higher than 10 microseconds, but we only get millisecond timers,
//    //and it should still give a good stream of data many times per second on human timescales
//    while(TIMERS_GetTime() - start <= 5) { 
//        //do nothing
//    }
//    IO_PortsTogglePortBits(PORTV, PIN5); //turn off the initial pulse
//    
//    //now wait for the response echo, connected to pin 4 on port v
//    //the read function is a bit less abstracted, we need to check if this
//    //one particular bit is off. I'm doing it like this, with bitwise logic:
//    while( (IO_PortsReadPort(PORTV) & PIN4) == 0b000000000000) {
//        //do nothing, keep waiting for the echo to go high
//    }
//    //once the echo goes high, record the time and wait for it to go low
//    start = TIMERS_GetTime();
//    while( (IO_PortsReadPort(PORTV) & PIN4) == PIN4) {
//        //do nothing, wait for it to go low again
//    }
//    uint16_t echoTime = TIMERS_GetTime() - start;
//    
//    //now, we just need to convert this into actual distance.
//    //see my second unhinged rant above this code for an explanation of
//    //why this loses precision^^ uint8_t might not be the best choice to represent
//    //distance on the order of inches, but the problem states I have to return this variable type
//    
//    //I need far more bits to represent a magnitude this high while avoiding overflow,
//    //uint8_t can only store up to 255!
//    uint32_t inchesDistance = (1000 * echoTime) / 148; //starting with a uint32_t to avoid overflow
//    uint8_t lowResDistance;
//    //the datasheet specifies that the maximum range is 13 feet (156 inches)
//    //anything past that, I'll print an out of range warning and return zero:
//    
//    //the problem doesn't specify what to return if the reading is out of range, but this seems like
//    //a logical choice for the functionality we want from the sensor. 
//    
//    if(inchesDistance > 156) {
//        printf("Current reading is outside of datasheet specified range!\n");
//        lowResDistance = 0;
//    } else {
//        lowResDistance = (uint8_t)(inchesDistance); //at this point, we can be confident
//        //that we've avoided an overflow on the original reading
//    }
//    
//    return lowResDistance;
//    
//    
//    
//}

//uint32_t ReadTimer1() {
//    return 0;
//}
//
//static uint32_t microseconds = 0;

//ISR:

//if I understand this correctly, this should trigger once every microsecond
//because timer 1 will rollover once every microsecond.
//void __ISR(_TIMER_1_VECTOR, IPL3SOFT) Timer1IntHandler(void) {
//    microseconds++;
//    IFS0bits.T1IF = 0; //based on the example in ES_timers.c,
//    //it looks like this is the way to clear the interrupt flag  
//}

//ping function:

//since the microsecond count is on the top level,
//we shouldn't need it as an argument
//double pingSonar(void) {
//    static uint8_t currentState = 3;
//    //I'm actually starting in the "waiting" state here so
//    //I don't have to worry about flipping the trigger high
//    //on the special case of initialization,
//    //since I write outputs on transitions and not in states
//    
//    static uint32_t prevTime = microseconds;
//    static double recentMeasurment = 0;
//    //only until we get our first ping :)
//    //this should store the most recent value, since
//    //we won't neccessarily be ready for a new ping
//    //every time this function is called
//    
//    switch(currentState) {
//        case 0: //triggering
//            if(microseconds - prevTime >= 11) {
//                //I'm adding an extra microsecond as not to use the bare minimum,
//                //I want the sensor to have a healthy window to pick this up!
//                
//                IO_PortsTogglePortBits(PORTV, PIN5); //turn off the trigger pulse
//                prevTime = microseconds;
//                currentState = 1;  
//            }
//            break;
//        case 1: //waiting
//            if( (IO_PortsReadPort(PORTV) & PIN4) == PIN4) { //if we see the echo
//                prevTime = microseconds;
//                currentState = 2;
//            }
//            
//            if(microseconds - prevTime >= 60000) {
//                //60 millisecond timeout I'm adding to catch absent responses
//                //cause I'm a g and I'm scared to move on to the next problem
//                IO_PortsWritePort(PORTV, PIN5); //turn the trigger back on
//                prevTime = microseconds; //reset the timer
//                currentState = 0; //head back to the top and try again
//                //hopefully this time our input will behave >:(
//            }
//            break;
//        case 2: //echo
//            if( (IO_PortsReadPort(PORTV) & PIN4) == 0b000000000000 ) { //when the echo turns off
//                recentMeasurment = (double)(microseconds - prevTime) / (double)(148.0);
//                
//                if(recentMeasurment > 156) {
//                    printf("Current reading is outside of data sheet specified range!\n");
//                    recentMeasurment = 0;
//                } //otherwise, let the measurment through
//                
//                //the math here is a lot easier with microsecond readings!
//                prevTime = microseconds;
//                currentState = 3;
//            }
//            break;
//        case 3: //resetting
//            if(microseconds - prevTime >= 60000) {
//                IO_PortsWritePort(PORTV, PIN5); //turn the trigger back on
//                prevTime = microseconds; //reset the timer
//                currentState = 0;
//            }
//            break;
//    }
//    
//    return recentMeasurment;
//}

void setLEDSfromInt(unsigned int input) {
    int finalResult = 0b000000000000;
    int addMe = 0b100000000000;
    
    unsigned char pat1 = 0b0000;
    if(input > 0) pat1 = 0b1000;
    if(input > 1) pat1 = 0b1100;
    if(input > 2) pat1 = 0b1110;
    if(input > 3) pat1 = 0b1111;
    
    unsigned char pat2 = 0b0000;
    if(input > 4) pat2 = 0b1000;
    if(input > 5) pat2 = 0b1100;
    if(input > 6) pat2 = 0b1110;
    if(input > 7) pat2 = 0b1111;
    
    unsigned char pat3 = 0b0000;
    if(input > 8) pat3 = 0b1000;
    if(input > 9) pat3 = 0b1100;
    if(input > 10) pat3 = 0b1110;
    if(input > 11) pat3 = 0b1111;
    
    LED_SetBank(LED_BANK1, pat1);
    LED_SetBank(LED_BANK2, pat2);
    LED_SetBank(LED_BANK3, pat3);
    
}

void main(void)
{   
    //printf("Lab3main");
    
    BOARD_Init();
    AD_Init();
    LED_Init();
    PWM_Init();
    TIMERS_Init();
    
    PWM_SetFrequency(2000);
    
    LED_AddBanks(0b111);
    
    //drive bridge control ports
    IO_PortsSetPortOutputs(PORTZ, PIN3);
    IO_PortsSetPortOutputs(PORTZ, PIN4);
    IO_PortsSetPortOutputs(PORTZ, PIN5);
    IO_PortsSetPortOutputs(PORTZ, PIN6);
    
    
    //tape sensor readers
    IO_PortsSetPortInputs(PORTV,PIN3);
    IO_PortsSetPortInputs(PORTV,PIN4);
    IO_PortsSetPortInputs(PORTV,PIN5);
    IO_PortsSetPortInputs(PORTV,PIN6);
    
    //drive bridge PWM ports
    PWM_AddPins(PWM_PORTY12);
    PWM_AddPins(PWM_PORTY10);
    
    //shooter bridge control ports
    IO_PortsSetPortOutputs(PORTW,PIN3);
    IO_PortsSetPortOutputs(PORTW,PIN4);
    IO_PortsSetPortOutputs(PORTW,PIN5);
    IO_PortsSetPortOutputs(PORTW,PIN6);
    
    //solenoid control port
    IO_PortsSetPortOutputs(PORTZ,PIN8);
    
    //shooter bridge PWM ports
    PWM_AddPins(PWM_PORTY04);
    PWM_AddPins(PWM_PORTX11);
    
    //bumper ports
    IO_PortsSetPortInputs(PORTV,PIN7);
    IO_PortsSetPortInputs(PORTV,PIN8);
    
    //beacon detector
    IO_PortsSetPortInputs(PORTW,PIN7);
    
    IO_PortsClearPortBits(PORTZ, PIN3); //clear the motor's corresponding direction bits
    IO_PortsClearPortBits(PORTZ, PIN4); 
    IO_PortsClearPortBits(PORTZ, PIN5); //clear the motor's corresponding direction bits
    IO_PortsClearPortBits(PORTZ, PIN6);
    
    IO_PortsClearPortBits(PORTZ, PIN8); //clear solenoid
    
    IO_PortsClearPortBits(PORTW, PIN3); //clear the motor's corresponding direction bits
    IO_PortsClearPortBits(PORTW, PIN4); 
    IO_PortsClearPortBits(PORTW, PIN5); //clear the motor's corresponding direction bits
    IO_PortsClearPortBits(PORTW, PIN6);
    
    
    
   
    //motor test
//    RM(1000);
//    delay(1000000);
//    RM(-1000);
//    delay(1000000);
//    RM(0);
//    LM(1000);
//    delay(1000000);
//    LM(-1000);
//    delay(1000000);
//    LM(0);
//    delay(1000000);
    
    IO_PortsTogglePortBits(PORTW,PIN3);
    IO_PortsTogglePortBits(PORTW,PIN6);

    
    // Bottom Motor
    //PWM_SetDutyCycle(PWM_PORTY04, 550);
    // Top Motor
    //PWM_SetDutyCycle(PWM_PORTX11, 750);
    //TIMERS_InitTimer(0, 2000);
    //TIMERS_StartTimer(0);
    //int state = 0;
    while(1) {
        uint8_t RB = checkRB();
        uint8_t LB = checkLB();
        uint8_t BEACON = checkBeacon();
        
        
        RunCompFSM(RB, LB, BEACON);
//        if(state == 0 && TIMERS_IsTimerExpired(0)) {
//            IO_PortsTogglePortBits(PORTZ,PIN8);
//            TIMERS_InitTimer(0, 70);
//            TIMERS_StartTimer(0);
//            state = 1;
//        }
//        if(state == 1 && TIMERS_IsTimerExpired(0)) {
//            IO_PortsTogglePortBits(PORTZ,PIN8);
//            TIMERS_InitTimer(0, 2000);
//            TIMERS_StartTimer(0);
//            state = 0;
//        }
        
        
        
        //printf("%d\n",IO_PortsReadPort(PORTW) & PIN7);
    }
    
//    LED_SetBank(LED_BANK1, 0b0000);
//    LED_SetBank(LED_BANK2, 0b0000);
//    LED_SetBank(LED_BANK3, 0b0000);
    
    //PART 1: RC servo controller
//    while(1) {
//        unsigned int pot = AD_ReadADPin(AD_PORTV4);
//        
//        
//        unsigned int scaled = (int)( ( (double)(12)/(double)(970) ) * (double)(pot));
//        printf("%d  %d\n",pot,scaled);
//        setLEDSfromInt(scaled);
//        RC_SetPulseTime(RC_PORTV03, 1000 + pot);
//        
//        
//        
//    }
    
    //PART 2: unidirectional DC motor control
//    PWM_SetFrequency(2000);
//    
//    PWM_AddPins(PWM_PORTZ06);
//    while(1) {
//        unsigned int pot = AD_ReadADPin(AD_PORTV4);
//        
//        
//        unsigned int scaled = (int)( ( (double)(12)/(double)(970) ) * (double)(pot));
//        printf("%d  %d\n",pot,scaled);
//        setLEDSfromInt(scaled);
//        PWM_SetDutyCycle(PWM_PORTZ06, pot);
//        
//        
//        
//    }
    
    //PART 4: bidirectional control of a DC motor
    
    
//    PWM_AddPins(PWM_PORTZ06 | PWM_PORTY10 | PWM_PORTY12);
//    while(1) {
//        unsigned int pot = AD_ReadADPin(AD_PORTV4);
//        unsigned int sw = AD_ReadADPin(AD_PORTV6);
//        
//        unsigned int scaled = (int)( ( (double)(12)/(double)(970) ) * (double)(pot));
//        printf("%d  %d %d\n",pot,scaled, sw);
//        setLEDSfromInt(scaled);
//        PWM_SetDutyCycle(PWM_PORTZ06, pot);
//        
//        if(sw < 600) {
//            PWM_SetDutyCycle(PWM_PORTY10, 1000);
//            PWM_SetDutyCycle(PWM_PORTY12, 0);
//        } else {
//            PWM_SetDutyCycle(PWM_PORTY10, 0);
//            PWM_SetDutyCycle(PWM_PORTY12, 1000);
//        }
//    }
    
    //part 6: controlling the DRV8811
    //IO_PortsSetPortOutputs(PORTW, 0b111111111111);
//    PWM_AddPins(PWM_PORTY12);
//    
//    
//    while(1) {
//        unsigned int pot = AD_ReadADPin(AD_PORTV4);
//
//        unsigned int scaled = (int)( ( (double)(12)/(double)(970) ) * (double)(pot));
//        printf("%d  %d\n",pot,scaled);
//        setLEDSfromInt(scaled);
//        //PWM_SetFrequency(pot);
//        PWM_SetDutyCycle(PWM_PORTY12, 10); 
//        
//    }
}