// MATCH: exact
// Oracle function at virtual address 0x00416f20.

extern short DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_006adb24;
extern char DAT_006adb28;
extern char DAT_006adb38;
extern char DAT_006adb3c;
extern unsigned char DAT_006adb50;
extern char DAT_006b3d28;
extern int DAT_006b742c;
extern int DAT_006ba6e4;
extern short DAT_006dc7e0;
extern int DAT_006e8b04;
extern char DAT_00715d08;
extern char DAT_00715d0c;
extern char DAT_00715d10;
extern char DAT_00715d18;
extern char DAT_00715d1c;
extern char DAT_00715d20;
extern char DAT_00715d24;
extern char DAT_00715d28;
extern char DAT_00715d2c;
extern char DAT_00715d30;
extern char DAT_00715d34;
extern int DAT_0071760c;
extern char s_25000_00715d00[];
int FUN_00407550(void);
int FUN_0040bd00(void);
int FUN_00417310(int param_1, int param_2);
int FUN_00417c60(void);
int FUN_004189d0(void);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450010(int param_1);
int FUN_0046f600(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int sprintf();

void FUN_00416f20(void)
{
    int iVar1;
    char local_9c [152];

    iVar1 = FUN_004417d0((int)DAT_006dc7e0, DAT_0069c998) - 1;
    DAT_006b742c = 0xf4;
    DAT_006b3d28 = 1;
    if (DAT_00645d02 == 10) {
        FUN_0044e0e0(FUN_00417c60, FUN_004189d0, FUN_00407550);
    }
    else {
        FUN_0044e0e0(FUN_00417c60, FUN_004189d0, FUN_0040bd00);
    }
    if (iVar1 < 0) {
        FUN_0046f600(0x226, 0x104, 0x264, 0x114, 0, 8, s_25000_00715d00, 0x100);
        FUN_0046f600(0x238, 0x11e, 0x264, 0x12e, 0, 2, &DAT_00715d08, 0x100);
        FUN_0046f600(0x21b, 0x138, 0x264, 0x148, 0, 8, &DAT_00715d0c, 0x100);
        FUN_0046f600(0x21b, 0x14c, 0x264, 0x15c, 0, 8, &DAT_00715d10, 0x100);
    }
    else {
        sprintf(local_9c, &DAT_00715d18, *(unsigned int *)(&DAT_006adb24 + iVar1 * 0xae));
        FUN_0046f600(0x226, 0x104, 0x264, 0x114, 0, 8, local_9c, 0x100);
        sprintf(local_9c, &DAT_00715d1c, (unsigned int)(unsigned char)(&DAT_006adb28)[iVar1 * 0xae]);
        FUN_0046f600(0x238, 0x11e, 0x264, 0x12e, 0, 2, local_9c, 0x100);
        sprintf(local_9c, &DAT_00715d20, *(unsigned int *)(&DAT_006adb38 + iVar1 * 0xae));
        FUN_0046f600(0x21b, 0x138, 0x264, 0x148, 0, 8, local_9c, 0x100);
        sprintf(local_9c, &DAT_00715d24, *(unsigned int *)(&DAT_006adb3c + iVar1 * 0xae));
        FUN_0046f600(0x21b, 0x14c, 0x264, 0x15c, 0, 8, local_9c, 0x100);
    }
    if ((&DAT_006adb50)[DAT_0069c994 * 0xae] != 0) {
        FUN_00450010(DAT_0071760c - 1);
        FUN_00450010(DAT_0071760c - 2);
    }
    FUN_0044e240(0, &DAT_00715d28, 0x4e, 0x61, 1, 0, 0, 0, 0x20);
    FUN_00450010(DAT_0071760c - 1);
    FUN_0044e240(2, &DAT_00715d2c, 0x229, 0x195, 2, 0x401b, 0, 5, 0);
    if ((DAT_006dc7e0 == DAT_006e8b04) && (DAT_0069c998 == 2)) {
        FUN_0044e240(4, &DAT_00715d30, 0x1e3, 0x164, 2, 100, 0, 3, 0);
    }
    if (FUN_00417310((int)DAT_006dc7e0, DAT_0069c994) != 0) {
        FUN_0044e240(1, &DAT_00715d34, 0x1e3, 0x195, 2, 0x6f, 0, 7, 0);
    }
    DAT_0069c99c = DAT_0069c998;
    DAT_006ba6e4 = DAT_0071760c;
    FUN_0044ead0(0);
}
