// MATCH: exact
// Oracle function at virtual address 0x004777f0.

#include "supplier.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern char compare_unsigned[];
extern int qsort();
extern int rand();

int spying_succeeds(int team, int other_team)
{
#pragma pack(push, 1)
    struct {
        char local_bc[4];
        char local_b8[28];
        int i;
        int j;
        int local_94;
        int local_90;
        int local_8c;
        int local_88;
        int local_84;
        int local_80;
        int local_7c;
        int local_78;
        int local_74;
        int local_70;
        int local_6c;
        int local_68;
        int local_64;
        int local_60;
        int local_5c;
        int local_58;
        int local_54;
        int local_50;
        int local_4c;
        int local_48;
        int local_44;
        int local_40;
        int local_3c;
        int local_38;
        int local_34;
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int k;
    } _f;
#pragma pack(pop)

    _f.local_94 = 0xa;
    _f.local_90 = 0x23;
    _f.local_8c = 0x3c;
    _f.local_88 = 0x50;
    _f.local_84 = 0x5f;
    _f.local_80 = 0x64;
    _f.local_7c = 7;
    _f.local_78 = 0x1e;
    _f.local_74 = 0x2d;
    _f.local_70 = 0x41;
    _f.local_6c = 0x50;
    _f.local_68 = 0x5a;
    _f.local_64 = 6;
    _f.local_60 = 0x19;
    _f.local_5c = 0x23;
    _f.local_58 = 0x32;
    _f.local_54 = 0x41;
    _f.local_50 = 0x50;
    _f.local_4c = 4;
    _f.local_48 = 0xf;
    _f.local_44 = 0x19;
    _f.local_40 = 0x23;
    _f.local_3c = 0x32;
    _f.local_38 = 0x46;
    _f.local_34 = 2;
    _f.local_30 = 0xa;
    _f.local_2c = 0xf;
    _f.local_28 = 0x19;
    _f.local_24 = 0x28;
    _f.local_20 = 0x3c;
    _f.local_1c = 1;
    _f.local_18 = 2;
    _f.local_14 = 5;
    _f.local_10 = 0xf;
    _f.local_c = 0x1e;
    _f.local_8 = 0x32;
    for (_f.i = 0; _f.i < 5; _f.i++) {
        *(char *)(_f.local_b8 + _f.i * 6) = (char)_f.i;
        *(int *)(_f.local_bc + _f.i * 6) = 0xa - security_firms[_f.i].quality;
    }
    qsort((int)_f.local_bc, 5, 6, (int)compare_unsigned);
    for (_f.k = 0; _f.k < 5 && *(unsigned char *)(_f.local_b8 + _f.k * 6) != teams[team].security_adviser; _f.k++) {
    }
    for (_f.j = 0; _f.j < 5 && *(unsigned char *)(_f.local_b8 + _f.j * 6) != teams[other_team].security_adviser; _f.j++) {
    }
    if ((1 << (char)other_team & teams[team].enquiries) != 0) {
        return 0;
    }
    if (*(int *)((char *)&_f.local_94 + (_f.j << 2) + _f.k * 0x18) > rand() * 0x64 / 0x7fff) {
        return 1;
    }
    else {
        return 0;
    }
}
