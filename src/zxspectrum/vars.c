#ifdef BUILD_ZXSPECTRUM

#include "vars.h"

// 32x24 seats for two-card hands. A card is two cells wide and four tall, so
// a hand is four columns: 1-4 on the left, 14-17 in the middle and 27-30 on
// the right, whose cards run leftward from column 29; the felt's corner cells
// (columns 0 and 31 of rows 0 and 21) stay clear. Names sit on the row above
// the cards and purses on the row above that, except our own purse, which
// sits on the row above our cards. The middle holds the street label (row 8),
// the board (rows 9-12, columns 11-20) and the pot (rows 14-16, columns
// 12-18). Bets go beside the cards, towards the middle: right of the left
// seats (columns 6-10), left of the right seats (21-25), under the top seat
// (rows 6-7) and right of the pot for our own (rows 14-15), clear of the
// bottom right seat's purse on row 16.
unsigned char playerXMaster[] = { 14, 1, 1, 1, 14, 29, 29, 29 };
unsigned char playerYMaster[] = { 18, 18, 10, 2, 2, 2, 10, 18 };

char playerDirMaster[] = { 1, 1, 1, 1, 1, -1, -1, -1 };
char playerBetXMaster[] = { 6, 5, 5, 5, 0, -3, -3, -3 };
char playerBetYMaster[] = { -4, 1, 1, 1, 4, 1, 1, 1 };

//                               2                3                4
char playerCountIndex[] = {0,4,0,0,0,0,0,0, 0,2,6,0,0,0,0,0, 0,2,4,6,0,0,0,0,
// 5                6                 7                8
    0,2,3,5,6,0,0,0, 0,2,3,4,5,6,0,0,  0,2,3,4,5,6,7,0, 0,1,2,3,4,5,6,7};

#endif /* BUILD_ZXSPECTRUM */
