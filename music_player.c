#include "music_player.h"
#include  <stdio.h> // for snprintf
#include "../LP_MSPM0G3507/LCD.h"

void DisplayPlayer(const FSMType *FSM) {
    char OutputBuffer[32];
    
    // song name
    LCD_SetCursor(0, 0);
    LCD_OutString("Song: ");
    snprintf(OutputBuffer, sizeof(OutputBuffer), "%-20.20s", FSM->Song.Name);

    // current note
    LCD_SetCursor(0, 1);
    LCD_OutString(OutputBuffer);
    snprintf(OutputBuffer, sizeof(OutputBuffer), "%-20.20s", FSM->Song.Notes[FSM->CurNoteIndex].Name);

    // playback status
    LCD_SetCursor(0, 2);
    LCD_OutString(OutputBuffer);
    LCD_SetCursor(0, 3);
    if (FSM->CurrentState == Start) {
        LCD_OutString("Status: Playing :)");
    }
    else {
        LCD_OutString("Status: Stopped :(");
    }
}