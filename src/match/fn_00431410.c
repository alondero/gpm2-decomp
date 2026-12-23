// MATCH: exact
// Oracle function at virtual address 0x00431410.

#include "engine.h"

int set_engine_acceleration(void);
int find_engine_ranges(void);

void set_up_engines(void)
{
    unsigned char country [16];
    int this_engine;
    unsigned char this_manufacturer [16];
    unsigned int the_price [16];
    unsigned char pp [32];

    this_engine = 0;
    country[0] = 9;
    country[1] = 4;
    country[2] = 0xf;
    country[3] = 4;
    country[4] = 0xd;
    country[5] = 6;
    country[6] = 6;
    country[7] = 0xd;
    country[8] = 9;
    country[9] = 4;
    country[10] = 2;
    country[0xb] = 2;
    country[0xc] = 0xd;
    country[0xd] = 0xd;
    country[0xe] = 4;
    country[0xf] = 0xd;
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
    the_price[0] = 0;
    the_price[1] = 3000000;
    the_price[2] = 0;
    the_price[3] = 1500000;
    the_price[4] = 2000000;
    the_price[5] = 1000000;
    the_price[6] = 4000000;
    the_price[7] = 750000;
    the_price[8] = 0;
    the_price[9] = 0x225510;
    the_price[10] = 0x1ab3f0;
    the_price[0xb] = 10000;
    the_price[0xc] = 3500000;
    the_price[0xd] = 2500000;
    the_price[0xe] = 900000;
    the_price[0xf] = 500000;
    this_manufacturer[0] = 0;
    this_manufacturer[1] = 1;
    this_manufacturer[2] = 2;
    this_manufacturer[3] = 3;
    this_manufacturer[4] = 4;
    this_manufacturer[5] = 5;
    this_manufacturer[6] = 6;
    this_manufacturer[7] = 7;
    this_manufacturer[8] = 8;
    this_manufacturer[9] = 9;
    this_manufacturer[10] = 10;
    this_manufacturer[0xb] = 0xb;
    this_manufacturer[0xc] = 2;
    this_manufacturer[0xd] = 2;
    this_manufacturer[0xe] = 0xe;
    this_manufacturer[0xf] = 0xf;
    for (; this_engine < 0x10; this_engine = this_engine + 1) {
        engines[this_engine].country = (unsigned short)country[this_engine];
        engines[this_engine].contract_type = (unsigned short)pp[this_engine];
        engines[this_engine].price = 0;
        if (engines[this_engine].contract_type < 2) {
            engines[this_engine].price = the_price[this_engine];
        }
        engines[this_engine].quality = pp[this_engine + 0x10];
        engines[this_engine].manufacturer = this_manufacturer[this_engine];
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
