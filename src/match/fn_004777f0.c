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
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern char compare_unsigned[];
extern int qsort();
extern int rand();

int spying_succeeds(int team, int other_team)
{
    int local_43_j[6][6] = {
        {0xa, 0x23, 0x3c, 0x50, 0x5f, 0x64},
        {7, 0x1e, 0x2d, 0x41, 0x50, 0x5a},
        {6, 0x19, 0x23, 0x32, 0x41, 0x50},
        {4, 0xf, 0x19, 0x23, 0x32, 0x46},
        {2, 0xa, 0xf, 0x19, 0x28, 0x3c},
        {1, 2, 5, 0xf, 0x1e, 0x32},
    };
    char local_6[28];
    int m;
    int n;
    int p;
    char local_7[4];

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
    if (local_43_j[p][m] > rand() * 0x64 / 0x7fff) {
        return 1;
    }
    else {
        return 0;
    }
}
