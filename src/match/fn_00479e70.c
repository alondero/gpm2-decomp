// MATCH: exact
// Oracle function at virtual address 0x00479e70.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069ed20;
extern int DAT_0067dc3c;
extern char DAT_00692f9c;
extern int DAT_0069c998;
extern int DAT_0069c99c;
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
int FUN_0040b0a0(void);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00450ad0(void);
int FUN_0047b280(void);
int FUN_0047e8e0(void);
int FUN_004d77a0(void);

void FUN_00479e70(void)
{
    struct {
        int ss;
        int ff;
        int local_c;
        int local_8;
    } frame;

    if (DAT_0069c998 == 0) {
        switch(DAT_00717610) {
        case 0:
            FUN_004d77a0();
            FUN_00409dc0(0);
            break;
        case 1:
            FUN_004d77a0();
            if (DAT_0067dc3c == 1) {
                FUN_0047e8e0();
            }
            else {
                FUN_0040b0a0();
            }
            break;
        default:
            if (DAT_006e8ef0 == '\n') {
                frame.local_8 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
            }
            else {
                frame.local_8 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
            }
            if (frame.local_8 >= 100) {
                FUN_004d77a0();
                FUN_00450ad0();
                break;
            }
            {
                if (DAT_006e8ef0 == '\n') {
                    frame.local_c = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
                }
                else {
                    frame.local_c = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
                }
                DAT_0069c99c = frame.local_c - 0x14;
                if (*(unsigned char *)(&DAT_0069ed20 + DAT_006dc7e0 * 0xe78 + DAT_0069c99c) != 0xff) {
                    LoadStringA(DAT_006f7348, 0x187b, &DAT_006e8a00, 0xff);
                    frame.ff = (int)&DAT_006e8a00;
                    LoadStringA(DAT_006f7348, 0x187a, &DAT_006dace0, 0xff);
                    frame.ss = (int)&DAT_006dace0;
                    FUN_0044d760(DAT_006e932c, frame.ss, frame.ff, 0);
                }
                else {
                    FUN_0047b280();
                }
            }
            break;
        }
    }
}
