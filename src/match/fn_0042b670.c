// MATCH: exact
// Oracle function at virtual address 0x0042b670.

#include "driver.h"

extern unsigned char DAT_006adb2b;
extern unsigned char DAT_006adbd7;
extern unsigned char DAT_006af7b5;
int memset();
int rand();

void FUN_0042b670(void)
{
    struct {
        int random;
        int index;
        unsigned int loop;
        int values[13];
        char zero[96];
        int table[56];
    } frame;

    frame.table[0xc] = 0x19;
    frame.table[0xd] = 0x18;
    frame.table[0xe] = 0x15;
    frame.table[0xf] = 0x2d;
    frame.table[0x10] = 0x25;
    frame.table[0x11] = 0x29;
    frame.table[0x12] = 0x13;
    frame.table[0x13] = 10;
    frame.table[0x14] = 0xe;
    frame.table[0x15] = 0xf;
    frame.table[0x16] = 0x10;
    frame.table[0x17] = 0x12;
    frame.table[0x18] = 0x23;
    frame.table[0x19] = 0x24;
    frame.table[0] = 0x2b;
    frame.table[1] = 0x4b;
    frame.table[2] = 0x3b;
    frame.table[3] = 0x43;
    frame.table[4] = 0x3d;
    frame.table[5] = 0x49;
    frame.table[6] = 0x32;
    frame.table[7] = 0x36;
    frame.table[8] = 0x33;
    frame.table[9] = 0x37;
    frame.table[10] = 0x3c;
    frame.table[0xb] = 0x44;
    frame.values[0] = 0x1e;
    frame.values[1] = 0x1a;
    frame.values[2] = 0x19;
    frame.values[3] = 0x21;
    frame.values[4] = 0x1d;
    frame.values[5] = 0x20;
    frame.values[6] = 0x1c;
    frame.values[7] = 0x1e;
    frame.values[8] = 0x1e;
    frame.values[9] = 0x19;
    frame.values[10] = 0x1b;
    frame.values[0xb] = 0x19;
    frame.loop = 0;
    frame.table[0x1a] = 0;
    frame.table[0x1b] = 1;
    frame.table[0x1c] = 2;
    frame.table[0x1d] = 2;
    frame.table[0x1e] = 3;
    frame.table[0x1f] = 4;
    frame.table[0x20] = 5;
    frame.table[0x21] = 6;
    frame.table[0x22] = 6;
    frame.table[0x23] = 7;
    frame.table[0x24] = 0xc;
    frame.table[0x25] = 9;
    frame.table[0x26] = 9;
    frame.table[0x27] = 10;
    frame.table[0x28] = 0xb;
    frame.table[0x29] = 0xc;
    frame.table[0x2a] = 0xd;
    frame.table[0x2b] = 0xd;
    frame.table[0x2c] = 0xe;
    frame.table[0x2d] = 0xf;
    frame.table[0x2e] = 0xf;
    frame.table[0x2f] = 0x10;
    frame.table[0x30] = 0x11;
    frame.table[0x31] = 0x12;
    frame.table[0x32] = 0x12;
    frame.table[0x33] = 4;
    frame.table[0x34] = 0x14;
    frame.table[0x35] = 9;
    frame.table[0x36] = 9;
    frame.table[0x37] = 9;
    memset(frame.zero, 0, 0x60);
    for (frame.loop = 0x30, frame.index = 0; (int)frame.loop < 0x4e; frame.loop = frame.loop + 1, frame.index = frame.index + 1) {
        drivers[frame.loop].id = (unsigned char)frame.loop;
        drivers[frame.loop].team = 0xe;
        drivers[frame.loop].field_68 = (unsigned char)frame.loop;
        drivers[frame.loop].age = (rand() * 6) / 0x7fff + 0x12;
        drivers[frame.loop].salary = 10000;
        drivers[frame.loop].race_bonus = 500;
        drivers[frame.loop].championship_bonus = 5000;
        drivers[frame.loop].team = 0xe;
        drivers[frame.loop].seat = 2;
        drivers[frame.loop].contract_races_left = 0;
        drivers[frame.loop].contract_races = 0;
        drivers[frame.loop].country = (char)frame.table[frame.index + 0x1a];
        drivers[frame.loop].field_5f = 0xff;
        memset(drivers[frame.loop].result, -1, 0x11);
    }
    for (frame.loop = 0; (int)frame.loop < 7; frame.loop = frame.loop + 1) {
        do {
            frame.values[0xc] = (rand() * 0x1e) / 0x7fff + 0x1e;
        } while (drivers[frame.values[0xc]].field_30 != 0);
        frame.random = (rand() * 6) / 0x7fff;
        frame.random = (frame.random < 7 ? frame.random : 7) > 1 ? (frame.random < 7 ? frame.random : 7) : 1;
        drivers[frame.values[0xc]].field_30 = 1;
        drivers[frame.values[0xc]].field_2c = frame.random * 500000;
        drivers[frame.values[0xc]].race_bonus = 0;
        drivers[frame.values[0xc]].championship_bonus = 0;
        drivers[frame.values[0xc]].salary =
            drivers[frame.values[0xc]].field_2c;
    }
    for (frame.loop = 0; frame.loop < 0xe; frame.loop = frame.loop + 1) {
        drivers[frame.table[frame.loop + 0xc]].field_68 = 99;
        drivers[frame.table[frame.loop + 0xc]].age = (rand() * 5) / 0x7fff + 0x12;
        for (frame.index = 0; frame.index < 0xc; frame.index = frame.index + 1) {
            (&DAT_006adb2b)[frame.index + frame.table[frame.loop + 0xc] * 0xae] = (unsigned char)((rand() * 2) / 0x7fff);
        }
        drivers[frame.table[frame.loop + 0xc]].experience = 0;
        drivers[frame.table[frame.loop + 0xc]].races = 0;
        drivers[frame.table[frame.loop + 0xc]].contract_races_left = 0;
        drivers[frame.table[frame.loop + 0xc]].contract_races = 0;
    }
    for (frame.loop = 0; frame.loop < 0xc; frame.loop = frame.loop + 1) {
        drivers[frame.table[frame.loop]].age = (char)frame.values[frame.loop];
        drivers[frame.table[frame.loop]].experience = (rand() * 3) / 0x7fff + 1;
    }
    DAT_006adbd7 = 0;
    DAT_006af7b5 = 0;
}
