#ifndef FSM_H_
#define FSM_H_

#include <ti/devices/msp/msp.h>
#include "../LP_MSPM0G3507/bsp.h"
#include "music.h"
#include "../LP_MSPM0G3507/MKII.h"
#include "../LP_MSPM0G3507/timer.h"
#include "../LP_MSPM0G3507/mspm0g350x_int.h"

#define MARY_LEN 26
#define HAPPY_LEN 25

extern const Note MaryHadALittleLamb[MARY_LEN];
extern const Note HappyBirthday[HAPPY_LEN];

// Defines for pushbutton values
#define INACTIVE 0
#define ACTIVE 1

// Defines for direction values
#define FORWARD 1
#define BACKWARD 0

// FSM state type
typedef enum {
    Start, Stop
} FSMState;

typedef struct {
    uint32_t CurrentInputS1;                    // Current input at S1
    uint32_t CurrentInputS2;                    // Current input at S2
    FSMState CurrentState;                      // Current state of the FSM
    uint32_t DutyCycle;                         // Duty Cycle from 0 to 100
    Song Song;
    uint32_t CurNoteIndex;
    uint32_t CurNoteTimeLeft;
    FSMState (*NextStateFuncPtr)(void *FSM);    // Next-state function pointer
} FSMType;

// Function Prototypes
FSMState NextStateFunction(void *FSM);
void OutputFunction(void *FSM);

#endif /* FSM_H_ */
