#include "FSM.h"
#include "test_fsm.h"
#include "PrecalculatedClockCycles.h"
#include "../LP_MSPM0G3507/ADC.h"
#include "../LP_MSPM0G3507/LCD.h"
#include "../LP_MSPM0G3507/MKII.h"
#include <ti/devices/msp/msp.h>
#include "../LP_MSPM0G3507/bsp.h" 
#include <stdio.h> // for snprintf
#include "music_player.h" // new file

FSMState NextStateAlgorithm(void *FSM);

// Function prototypes
void UpdateOutput(FSMType *FSM);
void TimerG12CallbackFunction(void *CallbackObject);
Callback_s TimerG12 = {(void *) 0,TimerG12CallbackFunction};
void Group1CallbackFunction(void *CallbackObject);
Callback_s Group1 = {(void *) 0,Group1CallbackFunction};
void UpdateLoadVal(GPTIMER_Regs *timer, uint32_t loadValue);
uint32_t GetLoadForFreq(uint32_t);

// flag to tell main when scrren needs updated
volatile uint32_t DisplayUpdateNeeded = 1;

// ranging from 0 to 4096 to show joystick position
volatile uint32_t JoystickVal = 0;

// function prototype for joystick interrupt callback object
void RecordSample(void *CallbackObject);

// global variable for ______ for joystick interurpt callback function
Callback_s TimerG8 = {(void *) 0, RecordSample};

// new prototype for music_player
void DisplayPlayer(const FSMType *FSM);

#pragma region TimerConfig
// Global variables for timer configurations.

// Timer G12 used for Note-Duration interrupt
Timer_ClockConfig TimerG12ClockConfig =
{
 .clockSel = GPTIMER_CLKSEL_BUSCLK_SEL_ENABLE,
 .divideRatio = GPTIMER_CLKDIV_RATIO_DIV_BY_1,
 .prescale = 0
};
Timer_TimerConfig TimerG12TimerConfig =
{
 .period = QUARTER_NOTE_LOAD,
 .timerMode = (GPTIMER_CTRCTL_CM_DOWN | GPTIMER_CTRCTL_REPEAT_REPEAT_1)
};

Timer_InterruptConfig TimerG12InterruptConfig =
{
    .imask = GPTIMER_CPU_INT_IMASK_Z_SET,   // interrupt on the Zero event
    .priority = 1,
    .IRQnum = TIMG12_INT_IRQn
};

// TimerA0 for Buzzer Tone PWM
Timer_ClockConfig TimerA0ClockConfig =
{
 .clockSel = GPTIMER_CLKSEL_BUSCLK_SEL_ENABLE,
 .divideRatio = GPTIMER_CLKDIV_RATIO_DIV_BY_1,
 .prescale = 31
};
Timer_TimerConfig TimerA0TimerConfig =
{
 .period = 0, //This will be changed for each note.
 .timerMode = (GPTIMER_CTRCTL_CM_DOWN | GPTIMER_CTRCTL_REPEAT_REPEAT_1)
};
// Timer 6 used to produce PWM on LED2. LED2 red RGB output is PB26,
// connected to Timer G6, capture/compare register C0 (mode 5)
Timer_PWMConfig TimerA0PWMConfig =
{
 .index = PB4INDEX, // Buzzer launchpad pin
 .iomuxMode = (IOMUX_PINCM_PC_CONNECTED | IOMUX_MODE5),
 .ccr = 2,
 .ccpd = GPTIMER_CCPD_C0CCP2_OUTPUT,
 .ccctl = GPTIMER_CCCTL_23_COC_COMPARE,
 .octl = GPTIMER_OCTL_23_CCPO_FUNCVAL,
 .ccact = (GPTIMER_CCACT_23_CDACT_CCP_LOW | GPTIMER_CCACT_23_LACT_CCP_HIGH),
 .duty = 0, // This will change between 0 and 50.
};

// TimerG8 to generate the joystick sample interrupt
Timer_ClockConfig TimerG8ClockConfig = 
{
    .clockSel = GPTIMER_CLKSEL_BUSCLK_SEL_ENABLE,
    .divideRatio = GPTIMER_CLKDIV_RATIO_DIV_BY_1,
    .prescale = 31 // convenient 1 microsecond per tick
};

Timer_TimerConfig TimerG8TimerConfig = 
{
    .period = 19999, // 20ms period
    .timerMode = (GPTIMER_CTRCTL_CM_DOWN | GPTIMER_CTRCTL_REPEAT_REPEAT_1)
};

Timer_InterruptConfig TimerG8InterruptConfig = 
{
    .imask = GPTIMER_CPU_INT_IMASK_Z_SET,
    .priority = 2, // priority 2 so this has lower priority than note duration interrupt
    .IRQnum = TIMG8_INT_IRQn
};

ADC_Config JoystickADCConfig = 
{
    .channel = 2,
    .reference = ADCVREF_VDDA,
    .ClockFrequency = 32000000
};


// // look at this whole section a bit more
// volatile uint32_t Recording = FALSE;
// volatile uint32_t SampleIndex = 0;
// uint16_t RecordedMovement[] // look at this more?

#pragma endregion TimerConfig

int main(void) {
    Song happyBirthday = {"Happy Birthday", HappyBirthday, sizeof(HappyBirthday) / sizeof(Note)}; //Ignore warning

    FSMType SongFSM = {
        INACTIVE, INACTIVE, Stop, 0, happyBirthday, 0, happyBirthday.Notes[0].Length, NextStateAlgorithm
    };

    FSMType DisplaySnapshot; // will be same as SongFSM
    uint32_t JoystickSnapshot; // joystcik value to be displayed on LCD

    Group1.CallbackObject = (void *) &SongFSM;
    TimerG12.CallbackObject = (void *) &SongFSM;

    InitializeLaunchpad(CLOCK_FREQUENCY);
    InitializeBoosterpack(CLOCK_FREQUENCY);
    InitializeADC(ADC0, &JoystickADCConfig);

    RunFSMSelfTest(&SongFSM);
    BP_TurnOnGreenLED();

    // initialize LCD
    LCD_Init();
    LCD_FillScreen(LCD_BLACK);
    LCD_SetTextColor(LCD_CYAN);
    DisplayPlayer(&SongFSM);

    // Configure timer A0 to generate the PWM output.
    InitializeTimerClock(TIMA0,&TimerA0ClockConfig);
    InitializeTimerCompare(TIMA0,&TimerA0TimerConfig);
    InitializeTimerPWM(TIMA0,&TimerA0PWMConfig);
    UpdateLoadVal(TIMA0, GetLoadForFreq(SongFSM.Song.Notes[0].Freq)); //Do this so first note lo
    EnableTimer(TIMA0);

    // Configure timer G12 to use for the time delay.
    __disable_irq();
    //TIMER INTERRUPTS
    InitializeTimerClock(TIMG12,&TimerG12ClockConfig);
    InitializeTimerCompare(TIMG12,&TimerG12TimerConfig);
    InitializeTimerInterrupt(TIMG12,&TimerG12InterruptConfig); //Priority 1
    EnableTimer(TIMG12);

    InitializeTimerClock(TIMG8, &TimerG8ClockConfig);
    InitializeTimerCompare(TIMG8, &TimerG8TimerConfig);
    InitializeTimerInterrupt(TIMG8, &TimerG8InterruptConfig); // priority 2
    EnableTimer(TIMG8);

    BP_S1_PORT->POLARITY15_0 |= GPIO_POLARITY15_0_DIO11_FALL;    // Falling-edge interrupt
    BP_S1_PORT->CPU_INT.ICLR |= BP_S1_MASK;            // Clear interrupt bit
    BP_S1_PORT->CPU_INT.IMASK |= BP_S1_MASK;           // Enable the S1 interrupt.
    BP_S2_PORT->POLARITY15_0 |= GPIO_POLARITY15_0_DIO12_FALL;
    BP_S2_PORT->CPU_INT.ICLR |= BP_S2_MASK;
    BP_S2_PORT->CPU_INT.IMASK |= BP_S2_MASK;
    __NVIC_EnableIRQ(S1_INTERRUPT);
    __NVIC_SetPriority(S1_INTERRUPT, 2); //Priotity 2
    __NVIC_EnableIRQ(S2_INTERRUPT);
    __NVIC_SetPriority(S2_INTERRUPT, 3); //Priority 3
    __enable_irq();

    while (1) {
        __disable_irq();

        if (DisplayUpdateNeeded) {
            DisplaySnapshot = SongFSM;
            JoystickSnapshot = JoystickVal;
            DisplayUpdateNeeded = 0;

            __enable_irq();

            DisplayPlayer(&DisplaySnapshot);
            DisplayJoystick(JoystickSnapshot);
        }
        else {
            __WFI(); // wait for interrupt
            __enable_irq();
        }
    }
}

// notes for joystick:
//      Vertical movement (Y) is J3.26 on boosterpack, PA18 on launcpad
//      Horizontal movement (X) is J1.2 on boosterpack, PA25 on launchpad. Use either G12 or A0 timer

void RecordSample(void *CallbackObject) {
    static uint32_t JoystickIsReading = 0; // keep value between interrupts

    if ((TIMG8->CPU_INT.IIDX == GPTIMER_CPU_INT_IIDX_STAT_Z)) {
        if (JoystickIsReading) {
            if (!ADCResultReady(ADC0)) {
                return;
            }

            JoystickVal = GetADCResult(ADC0);
            DisplayUpdateNeeded = 1;
        }

        StartADC(ADC0);
        JoystickIsReading = 1;
    }
}

FSMState NextStateAlgorithm(void *FSM) {
    FSMType * FSM_l = (FSMType *) FSM;
    FSMState NextState = FSM_l->CurrentState;
    
    switch (FSM_l->CurrentState) {
        case Start:
            if (FSM_l->CurrentInputS2)
                NextState = Stop;
            else
                NextState = Start;
            break;
        case Stop:
            if (FSM_l->CurrentInputS1 && !FSM_l->CurrentInputS2) {
                NextState = Start;
            }
            else
                NextState = Stop;
            break;
    }
    return NextState;
}

void Group1CallbackFunction(void *CallbackObject)
{
    FSMType *FSM = (FSMType *)CallbackObject;

    uint32_t S1S2_IIDXValue = BP_S1_PORT->CPU_INT.IIDX; //These should be the same now

    if (S1S2_IIDXValue == (BP_S1_PIN+1)) {
        FSM->CurrentInputS1 = true;
    }
    else
    if (S1S2_IIDXValue == (BP_S2_PIN + 1)) {
        FSM->CurrentInputS2 = true;
    }
    FSM->CurrentState = NextStateAlgorithm((void*)FSM);
    FSM->CurrentInputS1 = false;
    FSM->CurrentInputS2 = false;

    DisplayUpdateNeeded = 1; // to request a display pudate when a button is pressed
}

void TimerG12CallbackFunction(void *CallbackObject)
{
    if (TIMG12->CPU_INT.IIDX == GPTIMER_CPU_INT_IIDX_STAT_Z) {
        UpdateOutput((FSMType *)CallbackObject);
    }
}

void UpdateOutput(FSMType *FSM)
{
    if (FSM->CurrentState == Start) {
        FSM->CurNoteTimeLeft--;
        if (FSM->CurNoteTimeLeft == 0) {
            FSM->CurNoteIndex++;
            BP_ToggleGreenLED();
            if (FSM->CurNoteIndex == FSM->Song.Length) {
                FSM->CurNoteIndex = 0;
            }
            FSM->CurNoteTimeLeft = FSM->Song.Notes[FSM->CurNoteIndex].Length;
            UpdateLoadVal(TIMA0, GetLoadForFreq(FSM->Song.Notes[FSM->CurNoteIndex].Freq));

            DisplayUpdateNeeded = 1; // refresh current note when we change notes
            
        }
        TimerA0PWMConfig.duty = 50;
        UpdateDutyCycle(TIMA0, &TimerA0PWMConfig);
    }
    else {
        TimerA0PWMConfig.duty = 0;
        UpdateDutyCycle(TIMA0, &TimerA0PWMConfig);
        BP_TurnOnGreenLED();
    }
    
}

void UpdateLoadVal(GPTIMER_Regs *timer, uint32_t loadValue) {
    timer->COUNTERREGS.LOAD = loadValue;
}

uint32_t GetLoadForFreq(uint32_t freq) {
    switch (freq) {
    case (NOTE_C4 ):
        return loads[0];
    case (NOTE_CS4):
        return loads[1];
    case (NOTE_D4 ):
        return loads[2];
    case (NOTE_DS4):
        return loads[3];
    case (NOTE_E4 ):
        return loads[4];
    case (NOTE_F4 ):
        return loads[5];
    case (NOTE_FS4):
        return loads[6];
    case (NOTE_G4 ):
        return loads[7];
    case (NOTE_GS4):
        return loads[8];
    case (NOTE_A4 ):
        return loads[9];
    case (NOTE_AS4):
        return loads[10];
    case (NOTE_B4 ):
        return loads[11];
    case (NOTE_C5 ):
        return loads[12];
    }
    return 0;
}
