// MATCH: exact
// Oracle function at virtual address 0x00469930.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#define strrchr strrchr_hidden
#include <windows.h>
#undef strcpy
#undef strrchr

extern char DAT_00680f70;
extern char DAT_00692f7c;
extern int DAT_0069c994;
extern unsigned char DAT_0069f2a1;
extern char DAT_006adb8b;
extern char DAT_006b47ae;
extern char DAT_006b47fa;
extern char DAT_006b9560;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern char DAT_00715080;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
unsigned char * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040bd30(char param_1);
int FUN_004126e0(void);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_004a7e80(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_004a8dd0(int param_1, int param_2, unsigned int *param_3);
unsigned int FUN_004ce400(unsigned int param_1, unsigned int param_2, int param_3);
char * FUN_00520450(char *param_1);
int strcpy();
int strrchr();

void FUN_00469930(void)
{
    struct frame {
        int stringptr;
        int row;
        int x;
        int pit;
        char *split;
        char *name;
        int total;
        int status;
        int iconx;
        int rowcopy;
        int target;
        char text[52];
        int driver;
        int modeflag;
        int scan;
        unsigned int out[1];
    } f;

    f.iconx = 0x8b;
    f.x = 0x10;
    f.modeflag = 0;
    if (DAT_00715080 != ']') {
        f.modeflag = 1;
    }
    FUN_0040bd30(0x5d);
    if (f.modeflag != 0) {
        for (f.row = 0; f.row < 3; f.row = f.row + 1) {
            if (*(short *)((&DAT_006b47fa + ((DAT_006dc7e0 * 0x1b0) + 0) + f.row * 0x90)) >= 0) {
                FUN_004a7e80((int)DAT_006dc7e0, f.row, f.row, 0x7fff);
            }
        }
        for (f.row = 0; f.row < 3; f.row = f.row + 1) {
            if (*(short *)((&DAT_006b47fa + ((DAT_006dc7e0 * 0x1b0) + 0) + f.row * 0x90)) >= 0) {
                if (!((unsigned int)(unsigned char)(&DAT_0069f2a1)[DAT_006dc7e0 * 0xe78] == 0 &&
                    (FUN_004a8dd0((int)DAT_006dc7e0, f.row, f.out) != 0))) {
                    f.status = 3;
                }
                else {
                    f.target = 0;
                    f.total = 0;
                    for (f.pit = 0; f.pit < 0x13; f.pit = f.pit + 1) {
                        if (FUN_004ce400(DAT_0069c994, f.row, f.pit) != 0) {
                            f.target = f.target + 100;
                            f.total = f.total + ((short *)((int)(&DAT_006b47ae) + f.row * 0x90 + DAT_0069c994 * 0x1b0))[f.pit];
                        }
                    }
                    if ((f.total + 0) == f.target) {
                        f.status = 0;
                    }
                    else if (f.total < f.target / 2) {
                        f.status = 2;
                    }
                    else {
                        f.status = 1;
                    }
                }
            PIT_DRAW:
                FUN_004091c0(f.status, f.row * 0xd7 + 10, 0x14d, 0x28, 0x2c, DAT_006f7344 + 15000);
            }
        SECOND_ROW_DONE:
            ;
        }
        FUN_004126e0();
    }
    for (f.row = 0; f.row < 3; f.row = f.row + 1) {
        f.driver = FUN_004417d0((int)DAT_006dc7e0, f.row);
        if (f.driver != 0) {
            f.driver = f.driver - 1;
            f.rowcopy = f.row;
            FUN_004091c0(f.rowcopy, f.x, 0xfd, 0x21, 0x21, DAT_00713cf0);
            for (f.scan = 0; f.scan < 3; f.scan = f.scan + 1) {
                if (*(int *)(&DAT_00680f70 + f.scan * 4) == f.driver) break;
            }
            FUN_004091c0(f.scan, f.iconx, 0xdd, 0x40, 0x40, DAT_006f7344);
            if ((&DAT_006adb8b)[f.driver * 0xae] != 0) {
                FUN_004091c0(0, f.iconx + 0xc, 0xeb, 0x28, 0x24, &DAT_006b9560);
            }
            DAT_006dd4f8 = 0xb;
            strcpy(f.text, (char *)FUN_004087b0(f.driver));
            f.name = FUN_00520450(f.text);
            FUN_004039a0(f.name, *(int *)(&DAT_00692f7c + (f.row + 3) * 0x40) + 5, 0x1b2, 0);
            f.split = strrchr(f.text, 0x20);
            if (f.split != (char *)0x0) {
                *f.split = 0;
                FUN_004039a0(f.text, *(int *)(&DAT_00692f7c + (f.row + 3) * 0x40) + 5, 0x1a2, 0);
            }
        }
        else {
            LoadStringA(DAT_006f7348, 0x1c01, &DAT_006dace0, 0xff);
            f.stringptr = (int)&DAT_006dace0;
            FUN_004039a0(f.stringptr, f.x + 0x46, 0x1a5, 0);
        }
        f.iconx = f.iconx + 0xd7;
        f.x = f.x + 0xd7;
    }
}
