// MATCH: exact
// Oracle function at virtual address 0x004d81c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_005beb96;
extern char DAT_005beb9a;
extern char DAT_005beb9e;
extern char DAT_005beba2;
extern char DAT_005c80e0;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00717610;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ead0(int a1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_0044fe90(int param_1, int param_2);
int FUN_0047a3e0(int param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4);
int FUN_004c3df0(void);
int FUN_004d7f60(void);
int FUN_004d8130(int param_1, int param_2, unsigned int param_3);

void FUN_004d81c0(void)
{
    int pp;
    char *jj;
    char *mm;

    pp = (int)DAT_006dc7e0;
    switch(DAT_00717610) {
    case 0:
        break;
    case 1:
        DAT_0069c99c = DAT_0069c99c + 1;
        if (*(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) - 1 <= DAT_0069c99c) {
            FUN_0044fe20(1, 0);
        }
        DAT_0069c998 = (int)*(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) | DAT_0069c99c << 8;
        FUN_0044fe90(2, 0);
        FUN_004d8130((int)DAT_006dc7e0, DAT_0069c99c, 3);
        FUN_0044ead0(0);
        break;
    case 2:
        DAT_0069c99c = DAT_0069c99c - 1;
        if (DAT_0069c99c <= 0) {
            FUN_0044fe20(2, 0);
        }
        DAT_0069c998 = (int)*(short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) | DAT_0069c99c << 8;
        FUN_0044fe90(1, 0);
        FUN_004d8130((int)DAT_006dc7e0, DAT_0069c99c, 3);
        FUN_0044ead0(0);
        break;
    case 3:
        FUN_0047a3e0(*(unsigned int *)(&DAT_005beb96 + (pp * 1) * 0xb7c + DAT_0069c99c * 0x2a),
            *(unsigned int *)(&DAT_005beb9a + (pp * 1) * 0xb7c + DAT_0069c99c * 0x2a),
            *(unsigned int *)(&DAT_005beb9e + (pp * 1) * 0xb7c + DAT_0069c99c * 0x2a),
            *(unsigned int *)(&DAT_005beba2 + (pp * 1) * 0xb7c + DAT_0069c99c * 0x2a));
        break;
    case 4:
        LoadStringA(DAT_006f7348, 0x9f9, &DAT_006e8a00, 0xff);
        mm = &DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x23a3, &DAT_006dace0, 0xff);
        jj = &DAT_006dace0;
        if (FUN_0044d760(DAT_006e932c, jj, mm, 0x31) == 1) {
            *(unsigned short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) = 0;
            FUN_004d7f60();
        }
        break;
    case 5:
        FUN_004c3df0();
        break;
    }
}
