// MATCH: exact
// Oracle function at virtual address 0x00431880.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "driver.h"

#pragma intrinsic(memset)

void set_driver_teams(void)
{
    unsigned char t54_2[48];
    unsigned char zero_74[30];
    int this_counter = 0;
    unsigned char a4_2[48] = {
        1, 0xc, 7, 7, 2, 0, 1, 3, 6, 4, 0xb, 6, 5, 2, 0xc, 0xe, 0xe, 10, 0xe, 0xe, 5, 0xe, 0, 0, 0xe, 0xe, 9, 2, 9,
        8, 3, 4, 6, 7, 8, 0xe, 0xe, 0xe, 10, 0xe, 4, 0xe, 0xb, 0xb, 3, 0xc, 5, 1
    };
    unsigned char f4_4[48];
    unsigned char the_zero_c4[30];
    unsigned char zero_24[30];

    memset(zero_74, 0, 0x1e);
    f4_4[0] = 0;
    f4_4[1] = 0;
    f4_4[2] = 0;
    f4_4[3] = 2;
    f4_4[4] = 0;
    f4_4[5] = 2;
    f4_4[6] = 1;
    f4_4[7] = 0;
    f4_4[8] = 2;
    f4_4[9] = 2;
    f4_4[10] = 2;
    f4_4[0xb] = 0;
    f4_4[0xc] = 0;
    f4_4[0xd] = 1;
    f4_4[0xe] = 2;
    f4_4[0xf] = 2;
    f4_4[0x10] = 2;
    f4_4[0x11] = 1;
    f4_4[0x12] = 2;
    f4_4[0x13] = 2;
    f4_4[0x14] = 1;
    f4_4[0x15] = 0;
    f4_4[0x16] = 0;
    f4_4[0x17] = 1;
    f4_4[0x18] = 0;
    f4_4[0x19] = 2;
    f4_4[0x1a] = 0;
    f4_4[0x1b] = 2;
    f4_4[0x1c] = 1;
    f4_4[0x1d] = 1;
    f4_4[0x1e] = 1;
    f4_4[0x1f] = 0;
    f4_4[0x20] = 1;
    f4_4[0x21] = 1;
    f4_4[0x22] = 0;
    f4_4[0x23] = 2;
    f4_4[0x24] = 2;
    f4_4[0x25] = 0;
    f4_4[0x26] = 0;
    f4_4[0x27] = 1;
    f4_4[0x28] = 1;
    f4_4[0x29] = 1;
    f4_4[0x2a] = 0;
    f4_4[0x2b] = 1;
    f4_4[0x2c] = 2;
    f4_4[0x2d] = 1;
    f4_4[0x2e] = 2;
    f4_4[0x2f] = 2;
    memset(the_zero_c4, 0, 0x1e);
    t54_2[0] = 0xd;
    t54_2[1] = 6;
    t54_2[2] = 4;
    t54_2[3] = 9;
    t54_2[4] = 2;
    t54_2[5] = 6;
    t54_2[6] = 5;
    t54_2[7] = 0x13;
    t54_2[8] = 7;
    t54_2[9] = 0xd;
    t54_2[10] = 6;
    t54_2[0xb] = 0xd;
    t54_2[0xc] = 0;
    t54_2[0xd] = 0xd;
    t54_2[0xe] = 9;
    t54_2[0xf] = 9;
    t54_2[0x10] = 6;
    t54_2[0x11] = 6;
    t54_2[0x12] = 0;
    t54_2[0x13] = 6;
    t54_2[0x14] = 0xd;
    t54_2[0x15] = 0xd;
    t54_2[0x16] = 9;
    t54_2[0x17] = 0x11;
    t54_2[0x18] = 0x11;
    t54_2[0x19] = 0x13;
    t54_2[0x1a] = 0xb;
    t54_2[0x1b] = 6;
    t54_2[0x1c] = 6;
    t54_2[0x1d] = 0;
    t54_2[0x1e] = 0xd;
    t54_2[0x1f] = 9;
    t54_2[0x20] = 2;
    t54_2[0x21] = 0x13;
    t54_2[0x22] = 0x12;
    t54_2[0x23] = 4;
    t54_2[0x24] = 6;
    t54_2[0x25] = 9;
    t54_2[0x26] = 6;
    t54_2[0x27] = 4;
    t54_2[0x28] = 0;
    t54_2[0x29] = 6;
    t54_2[0x2a] = 9;
    t54_2[0x2b] = 9;
    t54_2[0x2c] = 0x16;
    t54_2[0x2d] = 6;
    t54_2[0x2e] = 6;
    t54_2[0x2f] = 9;
    memset(zero_24, 0, 0x1e);
    for (this_counter = 0; this_counter < 0x30; this_counter = this_counter + 1) {
        drivers[this_counter].seat = f4_4[this_counter];
        drivers[this_counter].team = a4_2[this_counter];
        drivers[this_counter].country = t54_2[this_counter];
    }
}
