// MATCH: exact
// Oracle function at virtual address 0x004efe60.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_0069f4ec;
extern unsigned char DAT_006be76e;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
unsigned char * FUN_004a6370(unsigned int param_1);
int sprintf();

int FUN_004efe60(int param_1, int param_2)
{
    struct {
        int address2;
        int address1;
        char text[200];
        unsigned int cost;
    } f;

    f.cost = *(short *)(&DAT_006be76e + param_2 * 0x24);
    f.cost = f.cost * 1000000;
    if (*(unsigned int *)(&DAT_0069f4ec + param_1 * 0xe78) >= f.cost) {
        return 1;
    }
    LoadStringA(DAT_006f7348, 0x2708, &DAT_006dace0, 0xff);
    f.address1 = (int)&DAT_006dace0;
    sprintf(f.text, f.address1, FUN_004a6370(f.cost));
    LoadStringA(DAT_006f7348, 0x2221, &DAT_006dace0, 0xff);
    f.address2 = (int)&DAT_006dace0;
    FUN_0044d760(DAT_006e932c, f.text, f.address2, 0);
    return 0;
}
