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
    const char *direction;

    LCD_SetCursor(0, 7);

    // We expected "center" to hover around 2048. Through testing, 
    // we found that it went as low as 1990 and as high as 2070, 
    // so we added some padding so that center is a range and not just a value.
    if (value < 1800) {
        direction = "Left";
    }
    else if (value > 2200) {
        direction = "Right";
    }
    else {
        direction = "Center";
    }

    snprintf(OutputBuffer, sizeof(OutputBuffer), "Joystick: %-6s", direction);
    LCD_OutString(OutputBuffer);
}