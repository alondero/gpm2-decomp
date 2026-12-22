// MATCH: exact
// Oracle function at virtual address 0x00431410.

#include "engine.h"

int set_engine_acceleration(void);
int find_engine_ranges(void);

void set_up_engines(void)
{
    unsigned char gg [16];
    int this_engine;
    unsigned char jj [16];
    unsigned int mm [16];
    unsigned char pp [32];

    this_engine = 0;
    gg[0] = 9;
    gg[1] = 4;
    gg[2] = 0xf;
    gg[3] = 4;
    gg[4] = 0xd;
    gg[5] = 6;
    gg[6] = 6;
    gg[7] = 0xd;
    gg[8] = 9;
    gg[9] = 4;
    gg[10] = 2;
    gg[0xb] = 2;
    gg[0xc] = 0xd;
    gg[0xd] = 0xd;
    gg[0xe] = 4;
    gg[0xf] = 0xd;
    pp[0] = 2;
    pp[1] = 2;
    pp[2] = 2;
    pp[3] = 1;
    pp[4] = 0;
    pp[5] = 1;
    pp[6] = 2;
    pp[7] = 0;
    pp[8] = 2;
    pp[9] = 1;
    pp[10] = 1;
    pp[0xb] = 2;
    pp[0xc] = 1;
    pp[0xd] = 1;
    pp[0xe] = 0;
    pp[0xf] = 0;
    pp[0x10] = 9;
    pp[0x11] = 6;
    pp[0x12] = 7;
    pp[0x13] = 5;
    pp[0x14] = 6;
    pp[0x15] = 4;
    pp[0x16] = 8;
    pp[0x17] = 3;
    pp[0x18] = 7;
    pp[0x19] = 7;
    pp[0x1a] = 6;
    pp[0x1b] = 7;
    pp[0x1c] = 5;
    pp[0x1d] = 4;
    pp[0x1e] = 5;
    pp[0x1f] = 6;
    mm[0] = 0;
    mm[1] = 3000000;
    mm[2] = 0;
    mm[3] = 1500000;
    mm[4] = 2000000;
    mm[5] = 1000000;
    mm[6] = 4000000;
    mm[7] = 750000;
    mm[8] = 0;
    mm[9] = 0x225510;
    mm[10] = 0x1ab3f0;
    mm[0xb] = 10000;
    mm[0xc] = 3500000;
    mm[0xd] = 2500000;
    mm[0xe] = 900000;
    mm[0xf] = 500000;
    jj[0] = 0;
    jj[1] = 1;
    jj[2] = 2;
    jj[3] = 3;
    jj[4] = 4;
    jj[5] = 5;
    jj[6] = 6;
    jj[7] = 7;
    jj[8] = 8;
    jj[9] = 9;
    jj[10] = 10;
    jj[0xb] = 0xb;
    jj[0xc] = 2;
    jj[0xd] = 2;
    jj[0xe] = 0xe;
    jj[0xf] = 0xf;
    for (; this_engine < 0x10; this_engine = this_engine + 1) {
        engines[this_engine].country = (unsigned short)gg[this_engine];
        engines[this_engine].contract_type = (unsigned short)pp[this_engine];
        engines[this_engine].price = 0;
        if (engines[this_engine].contract_type < 2) {
            engines[this_engine].price = mm[this_engine];
        }
        engines[this_engine].quality = pp[this_engine + 0x10];
        engines[this_engine].manufacturer = jj[this_engine];
    }
    engines[0].weight = 0x87;
    engines[1].weight = 0x7d;
    engines[2].weight = 0x82;
    engines[3].weight = 0x99;
    engines[4].weight = 0x7f;
    engines[5].weight = 0x9d;
    engines[6].weight = 0x8e;
    engines[7].weight = 0x7e;
    engines[8].weight = 0x85;
    engines[9].weight = 0x99;
    engines[10].weight = 0x8d;
    engines[11].weight = 0x7b;
    engines[12].weight = 0x82;
    engines[13].weight = 0x82;
    engines[14].weight = 0x6e;
    engines[15].weight = 0xaf;
    engines[0].horsepower = 0x2c6;
    engines[1].horsepower = 0x29e;
    engines[2].horsepower = 0x2a8;
    engines[3].horsepower = 0x2a3;
    engines[4].horsepower = 0x294;
    engines[5].horsepower = 0x2da;
    engines[6].horsepower = 700;
    engines[7].horsepower = 0x280;
    engines[8].horsepower = 0x2b2;
    engines[9].horsepower = 0x2d0;
    engines[10].horsepower = 0x2c6;
    engines[11].horsepower = 0x2b7;
    engines[12].horsepower = 0x2ad;
    engines[13].horsepower = 0x280;
    engines[14].horsepower = 0x28a;
    engines[15].horsepower = 700;
    find_engine_ranges();
    set_engine_acceleration();
}
