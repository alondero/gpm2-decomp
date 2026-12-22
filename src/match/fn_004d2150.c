// MATCH: exact
// Oracle function at virtual address 0x004d2150.

#include "team.h"

extern int network_player;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern unsigned char season_number;
int FUN_004ce7e0(void);

void FUN_004d2150(void)
{
    DAT_0069c998 = network_player;
    if (season_number == '\n') {
        DAT_0069c99c = 0x19;
    }
    else if ((unsigned int)teams[DAT_0069c998].cash <= 0) {
        DAT_0069c99c = 0x18;
    }
    else {
        DAT_0069c99c = 0x39;
    }
    FUN_004ce7e0();
}
