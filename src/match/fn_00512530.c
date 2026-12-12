// MATCH: exact
// Oracle function at virtual address 0x00512530. Workflow: docs/MATCHING.md

#include <windows.h>

extern short DAT_0066d40a;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
extern short DAT_00645d00;
extern char DAT_006dace0[];
extern char DAT_00646080[];
extern int DAT_0057b2ee;
extern int DAT_0057b2e6;
extern unsigned short DAT_0066e508;
int sprintf();
int strlen();
int FUN_00527180();
void FUN_00506c40();
void FUN_00512650();

void FUN_00512530(int param_1, int param_2)
{
    struct {
        char *text;
        char buf[200];
    } f;

    if (DAT_0066d40a == 0) {
        return;
    }
    DAT_006dd4f8 = 0xb;
    if (param_1 == 1) {
        LoadStringA(DAT_006f7348, param_2, DAT_006dace0, 0xff);
        f.text = DAT_006dace0;
        sprintf(f.buf, "%d: %s", FUN_00527180(DAT_00645d00), f.text);
    } else {
        strcpy(f.buf, &DAT_00646080[param_2 * 151]);
        if (DAT_0057b2ee != 0 && DAT_0057b2e6 == 0 && (DAT_0066e508 & 8) == 0) {
            FUN_00506c40(0x36, 2, 0xfd, 0, f.buf, strlen(f.buf) + 1);
        }
    }
    FUN_00512650(f.buf);
}
