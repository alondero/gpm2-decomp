// MATCH: exact
// Oracle function at virtual address 0x004f0ae0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern char DAT_00692f9c;
extern int DAT_0069c998;
extern char DAT_0069eb3c;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e574c;
extern char DAT_006e8a00;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450ad0(void);
int FUN_004c3df0(void);
int FUN_004ef350(void);
int FUN_004f2e30(unsigned int param_1);

void FUN_004f0ae0(void)
{
    struct {
        int control;
        char *bodytext;
        char *titletext;
    } frame;

    switch (DAT_00717610) {
    case 0:
        if ((int)(short)DAT_00645d02 == 10) {
        }
        else {
            FUN_00409dc0(0);
        }
        break;
    case 1:
        if ((unsigned int)(unsigned char)(&DAT_0069eb3c)[DAT_006dc7e0 * 0xe78] == 5) {
            LoadStringA(DAT_006f7348, 0x2221, &DAT_006e8a00, 0xff);
            frame.titletext = &DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x22ea, &DAT_006dace0, 0xff);
            frame.bodytext = &DAT_006dace0;
            FUN_0044d760(DAT_006e932c, frame.bodytext, frame.titletext, 0);
            goto screen_done;
        }
        if ((int)(short)DAT_00645d02 == 10) {
            FUN_004c3df0();
        }
        else {
            FUN_004ef350();
        }
        break;
    default:
        if ((int)(char)DAT_006e8ef0 == 10) {
            frame.control = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
        }
        else {
            frame.control = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
        }
        if (frame.control < 100) {
            DAT_0069c998 = DAT_00717610 - 2;
            if ((int)(char)DAT_006e8ef0 == 10) {
                DAT_0069c998 = *(unsigned int *)(&DAT_006e574c + DAT_00715090 * 0x40);
            }
            else {
                DAT_0069c998 = *(unsigned int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
            }
            FUN_0044ead0(0);
            FUN_004f2e30(1);
        }
        else {
            FUN_00450ad0();
        }
        break;
    }
screen_done:
    ;
}
