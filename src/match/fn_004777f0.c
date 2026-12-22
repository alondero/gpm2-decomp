// MATCH: exact
// Oracle function at virtual address 0x004777f0.

#include "supplier.h"
#include "team.h"

extern int unused_0;
extern char compare_unsigned[];
extern int qsort();
extern int rand();

int spying_succeeds(int team, int other_team)
{
    int local_26;
    int local_1c;
    int local_74;
    int local_27;
    int local_35;
    int local_40;
    int local_46;
    char local_6[28];
    int local_34;
    int local_21;
    int local_14;
    int local_15;
    int local_31;
    int local_24;
    int m;
    int local_23;
    int n;
    int local_22;
    int local_25;
    int local_68;
    int local_13;
    int local_20;
    int local_4;
    int local_1;
    int local_43;
    int local_37;
    int local_28;
    int local_3;
    int local_29;
    int local_12;
    int local_8;
    int local_18;
    int local_16;
    int p;
    int local_8c;
    int local_9;
    int local_19;
    char local_7[4];
    int local_17;
    int local_5;
    int local_2;

    local_43 = 0xa;
    local_37 = 0x23;
    local_8c = 0x3c;
    local_5 = 0x50;
    local_4 = 0x5f;
    local_35 = 0x64;
    local_3 = 7;
    local_29 = 0x1e;
    local_74 = 0x2d;
    local_40 = 0x41;
    local_34 = 0x50;
    local_68 = 0x5a;
    local_28 = 6;
    local_2 = 0x19;
    local_27 = 0x23;
    local_1 = 0x32;
    local_26 = 0x41;
    local_31 = 0x50;
    local_25 = 4;
    local_19 = 0xf;
    local_24 = 0x19;
    local_18 = 0x23;
    local_23 = 0x32;
    local_17 = 0x46;
    local_22 = 2;
    local_16 = 0xa;
    local_21 = 0xf;
    local_15 = 0x19;
    local_14 = 0x28;
    local_20 = 0x3c;
    local_1c = 1;
    local_13 = 2;
    local_9 = 5;
    local_46 = 0xf;
    local_12 = 0x1e;
    local_8 = 0x32;
    for (n = 0; n < 5; n++) {
        *(char *)(local_6 + n * 6) = (char)n;
        *(int *)(local_7 + n * 6) = 0xa - security_firms[n].quality;
    }
    qsort((int)local_7, 5, 6, (int)compare_unsigned);
    for (p = 0; p < 5 && *(unsigned char *)(local_6 + p * 6) != teams[team].security_adviser; p++) {
    }
    for (m = 0; m < 5 && *(unsigned char *)(local_6 + m * 6) != teams[other_team].security_adviser; m++) {
    }
    if ((1 << (char)other_team & teams[team].enquiries) != 0) {
        return 0;
    }
    if (*(int *)((char *)&local_43 + (m << 2) + p * 0x18) > rand() * 0x64 / 0x7fff) {
        return 1;
    }
    else {
        return 0;
    }
}
