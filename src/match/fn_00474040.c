// MATCH: exact
// Oracle function at virtual address 0x00474040.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int DAT_0069c994;
extern char DAT_0069f500;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern char DAT_00717dc0;
extern char DAT_00717dc4;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406770(int param_1);
int FUN_0046f4f0(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int FUN_004742b0(void);
int FUN_00474390(void);
int FUN_00475610(void);
int sprintf();

void FUN_00474040(int param_1)
{
    struct {
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
    } s;
    char local_54 [80];

    DAT_0069c994 = param_1;
    if (param_1 == 1) {
        LoadStringA(DAT_006f7348, 0x2430, &DAT_006dace0, 0xff);
        s.slot0 = &DAT_006dace0;
        FUN_00405b30(s.slot0, 0x118, 0xb4, 2, (void *)FUN_004742b0, (void *)FUN_00474390);
    }
    else {
        LoadStringA(DAT_006f7348, 0x2430, &DAT_006dace0, 0xff);
        s.slot1 = &DAT_006dace0;
        FUN_00405b30(s.slot1, 0x118, 0xaa, 2, (void *)FUN_004742b0, (void *)FUN_00474390);
    }
    DAT_006be744 = 0x82;
    DAT_006e8eec = DAT_006be744;
    if (param_1 == 1) {
        LoadStringA(DAT_006f7348, 0x12f0, &DAT_006dace0, 0xff);
        s.slot2 = &DAT_006dace0;
        FUN_00405f00(0, s.slot2, 0, 0, 2, 0x6f, 1, 0, 0x4100);
        LoadStringA(DAT_006f7348, 0x225e, &DAT_006dace0, 0xff);
        s.slot3 = &DAT_006dace0;
        FUN_00405f00(0, s.slot3, 0, 0, 3, 0x61, 1, 0, 0x5000);
    }
    else {
        LoadStringA(DAT_006f7348, 0x12f0, &DAT_006dace0, 0xff);
        s.slot4 = &DAT_006dace0;
        FUN_00405f00(0, s.slot4, 0, 0, 2, 0x6f, 1, 0, 0x4100);
        LoadStringA(DAT_006f7348, 0x225f, &DAT_006dace0, 0xff);
        s.slot5 = &DAT_006dace0;
        FUN_00405f00(0, s.slot5, 0, 0, 3, 0x6d, 1, 0, 0x5000);
    }
    if (param_1 == 1) {
        sprintf(local_54, &DAT_00717dc0, FUN_00475610());
        FUN_0046f4f0(0x55, 0x46, 0xaa, 0x58, 0, 8, local_54, 0);
    }
    else {
        sprintf(local_54, &DAT_00717dc4, *(unsigned int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78));
        FUN_0046f4f0(0x55, 0x46, 0xaa, 0x58, 0, 8, local_54, 0);
    }
    FUN_00406770(0);
}
