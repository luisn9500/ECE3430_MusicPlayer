#ifndef TEST_FSM_H_
#define TEST_FSM_H_

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "FSM.h"


//COPITED FROM TEST_FSM.h in previous assignment
/**
 * @brief Runs an in-memory automated self-test of the active FSM implementation.
 *
 * Tests all 16 state transitions (8 states x 2 inputs) using the active
 * NextStateFuncPtr configured in the provided FSM struct (e.g. NextStateTable
 * when FSM_TECHNIQUE == 1, or NextStateDiagram when FSM_TECHNIQUE == 2).
 *
 * Visual feedback on the LaunchPad:
 *   - PASS (16/16): LED2 Green blinks 3 times (250ms on / 250ms off).
 *   - FAIL: LED1 Red turns on solid. main() checks the return value and halts
 *     before its FSM loop when fewer than 16 pass, so the red LED stays on.
 *
 * @param fsm Pointer to the active FSMType instance (e.g. &LED_Pushbutton_FSM)
 * @return Number of passing transitions (16 max).
 */
int RunFSMSelfTest(FSMType *fsm);
#endif /* TEST_FSM_H_ */
