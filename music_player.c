#include "music_player.h"
#include  <stdio.h> // for snprintf
#include "../LP_MSPM0G3507/LCD.h"

void DisplayPlayer(const FSMType *FSM) {
    char OutputBuffer[32];
    
    // song name
    LCD_SetCursor(0, 0);
    LCD_OutString("Song: ");
    snprintf(OutputBuffer, sizeof(OutputBuffer), "%-20.20s", FSM->Song.Name);
    LCD_SetCursor(0, 1);
    LCD_OutString(OutputBuffer);

    //current note
    snprintf(OutputBuffer, sizeof(OutputBuffer), "Note: %-20.20s", FSM->Song.Notes[FSM->CurNoteIndex].Name);
    LCD_SetCursor(0, 3);
    LCD_OutString(OutputBuffer);
    
    //playback statuys
    LCD_SetCursor(0, 5);
    if (FSM->CurrentState == Start) {
        LCD_OutString("Status: Playing :)");
    }
    else {
        LCD_OutString("Status: Stopped :(");
    }
}

void DisplayJoystick(uint32_t value) {
    char OutputBuffer[32];

    snprintf(OutputBuffer, sizeof(OutputBuffer), "Joystick Value: %-4u", value);
    LCD_SetCursor(0, 7);
    LCD_OutString(OutputBuffer);
}