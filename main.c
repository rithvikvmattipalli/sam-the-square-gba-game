#include "main.h"
#include <stdio.h>
#include <stdlib.h>
#include "gba.h"
#include "images/SAM.h"
#include "images/HOME_SCREEN.h"
#include "images/WIN_SCREEN.h"
#include "images/LOSE_SCREEN.h"

enum gba_state {
  START,
  PLAY,
  WIN,
  LOSE,
};

int rectCollision(struct rectangle sam, struct rectangle opp);

void initialize(struct rectangle* SamP, struct rectangle* opp1P, struct rectangle* opp2P, struct rectangle* opp3P, struct rectangle* pinkP) {
  vBlankCounter = 0;

  SamP->row = 145;
  SamP->col = 10;
  SamP->width = 11;
  SamP->height = 11;

  opp1P->row = 85;
  opp1P->col = 226;
  opp1P->width = 5;
  opp1P->height = 5;

  opp2P->row = 67;
  opp2P->col = 67;
  opp2P->width = 5;
  opp2P->height = 5;

  opp3P->row = 150;
  opp3P->col = 150;
  opp3P->width = 5;
  opp3P->height = 5;

  pinkP->row = 5;
  pinkP->col = 220;
  pinkP->width = 17;
  pinkP->height = 7;
}

int main(void) {
  REG_DISPCNT = MODE3 | BG2_ENABLE;
  u32 previousButtons = BUTTONS;
  u32 currentButtons = BUTTONS;

  struct rectangle SAM_STRUCT;
  struct rectangle EVIL_GREEN_1;
  struct rectangle EVIL_GREEN_2;
  struct rectangle EVIL_GREEN_3;
  struct rectangle PINK_GOAL;

  initialize(&SAM_STRUCT, &EVIL_GREEN_1, &EVIL_GREEN_2, &EVIL_GREEN_3, &PINK_GOAL);

  enum gba_state state = START;
  drawImageDMA(0, 0, WIDTH, HEIGHT, HOME_SCREEN);
  while (1) {
    currentButtons = BUTTONS; 

    waitForVBlank();

    if (KEY_JUST_PRESSED(BUTTON_SELECT, currentButtons, previousButtons)) {
      state = START;
      drawImageDMA(0, 0, WIDTH, HEIGHT, HOME_SCREEN);
      initialize(&SAM_STRUCT, &EVIL_GREEN_1, &EVIL_GREEN_2, &EVIL_GREEN_3, &PINK_GOAL);
    }

    switch (state) {
      case START:
        if (KEY_JUST_PRESSED(BUTTON_START, currentButtons, previousButtons)) {
          state = PLAY;
          vBlankCounter = 0;
          fillScreenDMA(BLACK);
        }
        break;
      case PLAY:
        // UNDRAW
        drawRectDMA(SAM_STRUCT.row, SAM_STRUCT.col, SAM_STRUCT.width, SAM_STRUCT.height, BLACK);
        drawRectDMA(EVIL_GREEN_1.row, EVIL_GREEN_1.col, EVIL_GREEN_1.width, EVIL_GREEN_1.height, BLACK);
        drawRectDMA(EVIL_GREEN_2.row, EVIL_GREEN_2.col, EVIL_GREEN_2.width, EVIL_GREEN_2.height, BLACK);
        drawRectDMA(EVIL_GREEN_3.row, EVIL_GREEN_3.col, EVIL_GREEN_3.width, EVIL_GREEN_3.height, BLACK);
        drawRectDMA(5, 15, 20, 20, BLACK);

        // UP, DOWN, LEFT, & RIGHT movements (speed = 1)
        if (KEY_DOWN(BUTTON_UP, currentButtons)) {
          if (SAM_STRUCT.row - 1 < 0) {
            SAM_STRUCT.row = 0;
          } else {
            SAM_STRUCT.row -= 1;
          }
        }
        if (KEY_DOWN(BUTTON_DOWN, currentButtons)) {
          if (SAM_STRUCT.row + SAM_STRUCT.height + 1 > 160) {
            SAM_STRUCT.row = HEIGHT - SAM_STRUCT.height;
          } else {
            SAM_STRUCT.row += 1;
          }
        }
        if (KEY_DOWN(BUTTON_LEFT, currentButtons)) {
          if (SAM_STRUCT.col - 1 < 0) {
            SAM_STRUCT.col = 0;
          } else {
            SAM_STRUCT.col -= 1;
        }
        }
        if (KEY_DOWN(BUTTON_RIGHT, currentButtons)) {
          if (SAM_STRUCT.col + SAM_STRUCT.width + 1 > 240) {
            SAM_STRUCT.col = WIDTH - SAM_STRUCT.width;
          } else {
            SAM_STRUCT.col += 1;
          }
        }

        // EVIL_GREEN movements (speed = 1/2)
        //1
        if (EVIL_GREEN_1.col < SAM_STRUCT.col && vBlankCounter  % 2 == 0) {
          EVIL_GREEN_1.col += 1;
        } else if (EVIL_GREEN_1.col > SAM_STRUCT.col && vBlankCounter  % 2 == 0) {
          EVIL_GREEN_1.col -= 1;
        }
        if (EVIL_GREEN_1.row < SAM_STRUCT.row && vBlankCounter % 2 == 0) {
          EVIL_GREEN_1.row += 1;
        } else if (EVIL_GREEN_1.row > SAM_STRUCT.row && vBlankCounter  % 2 == 0) {
          EVIL_GREEN_1.row -= 1;
        }
        // 2
        if (EVIL_GREEN_2.col < SAM_STRUCT.col && vBlankCounter % 2 == 0) {
          EVIL_GREEN_2.col += 1;
        } else if (EVIL_GREEN_2.col > SAM_STRUCT.col && vBlankCounter % 2 == 0) {
          EVIL_GREEN_2.col -= 1;
        }
        if (EVIL_GREEN_2.row < SAM_STRUCT.row && vBlankCounter % 2 == 0) {
          EVIL_GREEN_2.row += 1;
        } else if (EVIL_GREEN_2.row > SAM_STRUCT.row && vBlankCounter % 2 == 0) {
          EVIL_GREEN_2.row -= 1;
        }
        //3
        if (EVIL_GREEN_3.col < SAM_STRUCT.col && vBlankCounter % 2 == 0) {
          EVIL_GREEN_3.col += 1;
        } else if (EVIL_GREEN_3.col > SAM_STRUCT.col && vBlankCounter % 2 == 0) {
          EVIL_GREEN_3.col -= 1;
        }
        if (EVIL_GREEN_3.row < SAM_STRUCT.row && vBlankCounter % 2 == 0) {
          EVIL_GREEN_3.row += 1;
        } else if (EVIL_GREEN_3.row > SAM_STRUCT.row && vBlankCounter % 2 == 0) {
          EVIL_GREEN_3.row -= 1;
        }

        // WIN and LOSE collisions
        if (rectCollision(SAM_STRUCT, EVIL_GREEN_1) == 1) {
          state = LOSE;
          drawImageDMA(0, 0, WIDTH, HEIGHT, LOSE_SCREEN);
          break;
        }
        if (rectCollision(SAM_STRUCT, EVIL_GREEN_2) == 1) {
          state = LOSE;
          drawImageDMA(0, 0, WIDTH, HEIGHT, LOSE_SCREEN);
          break;
        }
        if (rectCollision(SAM_STRUCT, EVIL_GREEN_3) == 1) {
          state = LOSE;
          drawImageDMA(0, 0, WIDTH, HEIGHT, LOSE_SCREEN);
          break;
        }
        if (rectCollision(SAM_STRUCT, PINK_GOAL) == 1) {
          state = WIN;
          drawImageDMA(0, 0, WIDTH, HEIGHT, WIN_SCREEN);
          break;
        }

        // DRAW
        drawRectDMA(EVIL_GREEN_1.row, EVIL_GREEN_1.col, EVIL_GREEN_1.width, EVIL_GREEN_1.height, GREEN);
        drawRectDMA(EVIL_GREEN_2.row, EVIL_GREEN_2.col, EVIL_GREEN_2.width, EVIL_GREEN_2.height, GREEN);
        drawRectDMA(EVIL_GREEN_3.row, EVIL_GREEN_3.col, EVIL_GREEN_3.width, EVIL_GREEN_3.height, GREEN);
        drawImageDMA(SAM_STRUCT.row, SAM_STRUCT.col, SAM_STRUCT.width, SAM_STRUCT.height, SAM);
        drawRectDMA(PINK_GOAL.row, PINK_GOAL.col, PINK_GOAL.width, PINK_GOAL.height, 0x6aff);
        char snum[2];
        sprintf(snum, "%d", (vBlankCounter / 60)); 
        drawString(5, 15, snum, WHITE);
        break;
      case WIN:
        break;
      case LOSE:
        break;
    }

    previousButtons = currentButtons; // Store the current state of the buttons
  }

  UNUSED(previousButtons); // You can remove this once previousButtons is used

  return 0;
}

int rectCollision(struct rectangle sam, struct rectangle opp) {
  return
    sam.col < opp.col + opp.width &&
    sam.col + sam.width > opp.col &&
    sam.row < opp.row + opp.height &&
    sam.row + sam.height > opp.row;
}