#include "test_fsm.h"

FSMState NextStateAlgorithm(void *FSM);

// Expected 8x2 Transition Table (Col 0 = INACTIVE-INACTIVE, Col 1 = ACTIVE-INACTIVE, Col 2 = INACTIVE-ACTIVE, Col 3 = ACTIVE-ACTIVE)
// Row 0 = Start
// Row 1 = Stop
static const FSMState ExpectedTransitions[2][4] = {
    {Start, Start, Stop, Stop},
    {Stop, Start, Stop, Stop}
};

int RunFSMSelfTest(FSMType *fsm)
{
    FSMType local_fsm;
    if (fsm == NULL) {
        local_fsm.CurrentInputS1 = INACTIVE;
        local_fsm.CurrentInputS2 = INACTIVE;
        local_fsm.CurrentState = Stop;
        local_fsm.DutyCycle = 0;
        local_fsm.CurNoteIndex = 0;
        local_fsm.CurNoteTimeLeft = 1;
        local_fsm.NextStateFuncPtr = NextStateAlgorithm;
        fsm = &local_fsm;
    }

    if (fsm->NextStateFuncPtr == NULL) {
        BP_TurnOnRedLED();
        return 0;
    }

    int pass_count = 0;
    FSMType test_fsm = *fsm;

    // 1. Verify all 8 state transitions (2 states x 4 inputs)
    for (int s = 0; s < 2; s++) {
        for (int inp = 0; inp < 4; inp++) {
            test_fsm.CurrentState = (FSMState)s;
            test_fsm.CurrentInputS1 = ((uint32_t)inp) % 2;
            test_fsm.CurrentInputS2 = ((uint32_t)inp) >> 1;

            FSMState next = test_fsm.NextStateFuncPtr((void *)&test_fsm);
            if (next == ExpectedTransitions[s][inp]) {
                pass_count++;
            }
        }
    }

    // 2. Visual indication on the LaunchPad
    if (pass_count == 8) {
        // All transitions correct: blink Green LED 3 times
        BP_TurnOffRedLED();
        BP_TurnOnGreenLED();
        for (int i = 0; i < 3; i++) {
            BP_TurnOnGreenLED();
            ClockDelay(250 * ONE_MILLISECOND_DELAY);
            BP_TurnOffGreenLED();
            ClockDelay(250 * ONE_MILLISECOND_DELAY);
        }
    } else {
        // Errors found: turn on Red LED solid
        BP_TurnOffGreenLED();
        BP_TurnOnRedLED();
    }

    return pass_count;
}