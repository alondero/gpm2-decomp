// MATCH: exact
// Oracle function at virtual address 0x00462e80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_00681188;
extern unsigned char DAT_00681194;
extern unsigned char DAT_006909da;
extern unsigned int DAT_00695f00;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_0069f050;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e5738;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f734c;
extern unsigned int DAT_00715088;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00450010(int param_1);
int FUN_004544d0(void);
int FUN_00457870(void);
int FUN_00463140(void);
int FUN_00463a80(void);

void FUN_00462e80(void)
{
    struct {
        int cache3;
        int cache2;
        int cache1;
        int local_4c;
        int local_48;
        unsigned int local_44[16];
    } f;

    f.local_48 = 0;
    f.local_44[0] = 0x31;
    f.local_44[1] = 0x32;
    f.local_44[2] = 0x33;
    f.local_44[3] = 0x34;
    f.local_44[4] = 0x35;
    f.local_44[5] = 0x36;
    f.local_44[6] = 0x37;
    f.local_44[7] = 0x38;
    f.local_44[8] = 0x71;
    f.local_44[9] = 0x77;
    f.local_44[10] = 0x65;
    f.local_44[0xb] = 0x72;
    f.local_44[0xc] = 0x74;
    f.local_44[0xd] = 0x79;
    f.local_44[0xe] = 0x75;
    f.local_44[0xf] = 0x69;
    DAT_0069c99c = 0xffffffff;
    if (DAT_00695f00 == FUN_004544d0) {
        DAT_00681188 = 0;
        DAT_00681194 = 8;
    }
    else if (DAT_00695f00 == FUN_00457870) {
        DAT_00681188 = 0xb;
        DAT_00681194 = 8;
    }
    else {
        DAT_00681188 = 0x13;
        DAT_00681194 = 9;
    }
    if (DAT_006909da == '') {
        LoadStringA(DAT_006f7348, 0x2431, &DAT_006dace0, 0xff);
        f.cache1 = (int)&DAT_006dace0;
        FUN_00405b30(f.cache1, 0x140, 0x180, 0, FUN_00463140, FUN_00463a80);
    }
    else {
        LoadStringA(DAT_006f7348, 0x242c, &DAT_006dace0, 0xff);
        f.cache2 = (int)&DAT_006dace0;
        FUN_00405b30(f.cache2, 0x140, 0x180, 0, FUN_00463140, FUN_00463a80);
    }
    DAT_006be744 = DAT_006be744 - 8;
    FUN_00405c90(1);
    LoadStringA(DAT_006f7348, 0x12f4, &DAT_006dace0, 0xff);
    f.cache3 = (int)&DAT_006dace0;
    FUN_00405f00(0, f.cache3, 0, 0, 2, 0x79, 1, 0, 0x5000);
    FUN_00450010(DAT_00715088 - 1);
    f.local_4c = 0;
    for (; f.local_48 < (int)(unsigned int)DAT_00681194; f.local_48 = f.local_48 + 1) {
        if ((((DAT_00681188 != 0x13) || ((&DAT_0069f050)[DAT_0069c994 * 0xe78 + f.local_48] != 0)) &&
            ((unsigned int)DAT_00681188 + f.local_48 != 0x12)) && ((unsigned int)DAT_00681188 + f.local_48 != 0x10)) {
            FUN_00406630((unsigned int)DAT_00681188 + f.local_48, 0x10, f.local_4c * 0x12 + 0x32, DAT_006f734c - 0x20,
                0x12);
            *(unsigned int *)(&DAT_006e5738 + (DAT_00715088 - 1) * 0x40) = f.local_44[f.local_4c];
            f.local_4c = f.local_4c + 1;
        }
    }
    FUN_00406770(0);
}
