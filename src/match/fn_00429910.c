// MATCH: exact
// Oracle function at virtual address 0x00429910.

extern int DAT_0057b2ee;
extern char DAT_00690a10;
extern int DAT_0069c994;
extern int DAT_0069c99c;
extern char DAT_0069d250;
extern char DAT_0069dc50;
extern char DAT_0069eb30;
extern char DAT_0069eee4;
extern char DAT_0069eee6;
extern char DAT_0069eeea;
extern char DAT_0069eeec;
extern char DAT_0069eef0;
extern char DAT_0069eef4;
extern char DAT_0069eef5;
extern char DAT_006ac4f0;
extern char DAT_006aceb0;
extern char DAT_006ad160;
extern char DAT_006adb20;
extern char DAT_006b10e0;
extern char DAT_006b30e0;
extern char DAT_006b3d40;
extern int DAT_006b7420;
extern char DAT_006b7574;
extern short DAT_006dc7e0;
extern int DAT_006e8b04;
extern char DAT_006e9328;
int FUN_00413200(void);
int FUN_00424860(void);
int FUN_00427330(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned char param_5, unsigned int param_6, unsigned int param_7);
int FUN_0042b430(void);
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);
int atoi();
int atol();
int memcpy();
int strcpy();

void FUN_00429910(void)
{
    struct {
        unsigned char local_ec;
        unsigned char local_eb;
        unsigned char local_ea [52];
        unsigned char local_b6 [2];
        unsigned char local_b4;
        unsigned char local_b3;
        unsigned char local_b2 [174];
        int local_8;
    } frame;

    if (DAT_006e9328 == 8) {
        frame.local_8 = FUN_00427330(DAT_0069c994, (int)DAT_006dc7e0, DAT_0069c99c,
            atol(&DAT_00690a10 + 0x32), atoi(&DAT_00690a10 + 0x64),
            atol(&DAT_00690a10 + 0x96), atol(&DAT_00690a10 + 0xc8));
        if (DAT_0057b2ee != 0) {
            memcpy(frame.local_b2, &DAT_006adb20 + DAT_0069c994 * 0xae, 0xae);
            frame.local_b4 = (unsigned char)DAT_0069c994;
            frame.local_b3 = 0;
            FUN_00506c40(0x4b, 0, 0xfb, 0, &frame.local_b4, 0xb0);
            if (frame.local_8 != -1) {
                frame.local_b4 = (unsigned char)frame.local_8;
                memcpy(frame.local_b2, &DAT_006adb20 + frame.local_8 * 0xae, 0xae);
                FUN_00506c40(0x4b, 0, 0xfb, 0, &frame.local_b4, 0xb0);
            }
            FUN_0042b430();
        }
        DAT_0069c994 = (int)DAT_006dc7e0;
        DAT_006e8b04 = DAT_0069c994;
        FUN_00413200();
    }
    else {
        *(long *)(&DAT_0069eee6 + (DAT_006e9328 - 4) * 0x34 + DAT_006dc7e0 * 0xe78) =
            atol(&DAT_00690a10 + 0x64);
        (&DAT_0069eeea)[(DAT_006e9328 - 4) * 0x34 + DAT_006dc7e0 * 0xe78] =
            (unsigned char)atoi(&DAT_00690a10 + 0x96);
        *(long *)(&DAT_0069eeec + (DAT_006e9328 - 4) * 0x34 + DAT_006dc7e0 * 0xe78) =
            atol(&DAT_00690a10 + 0xc8);
        *(long *)(&DAT_0069eef0 + (DAT_006e9328 - 4) * 0x34 + DAT_006dc7e0 * 0xe78) =
            atol(&DAT_00690a10 + 0xfa);
        (&DAT_0069eee4)[(DAT_006e9328 - 4) * 0x34 + DAT_006dc7e0 * 0xe78] = (unsigned char)DAT_0069c994;
        (&DAT_0069eef4)[(DAT_006e9328 - 4) * 0x34 + DAT_006dc7e0 * 0xe78] = DAT_006b7574;
        switch(DAT_006e9328) {
        case 4:
            (&DAT_0069eef5)[(DAT_006e9328 - 4) * 0x34 + DAT_006dc7e0 * 0xe78] =
                (&DAT_006b3d40)[DAT_0069c994 * 0x4c];
            strcpy((char *)(DAT_006dc7e0 * 0xe78 + (DAT_006e9328 - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
                &DAT_006b10e0 + DAT_0069c994 * 0x14);
            break;
        case 5:
            (&DAT_0069eef5)[(DAT_006e9328 - 4) * 0x34 + DAT_006dc7e0 * 0xe78] =
                (&DAT_006ac4f0)[DAT_0069c994 * 0x4c];
            strcpy((char *)(DAT_006dc7e0 * 0xe78 + (DAT_006e9328 - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
                &DAT_006aceb0 + DAT_0069c994 * 0x14);
            break;
        case 6:
            (&DAT_0069eef5)[(DAT_006e9328 - 4) * 0x34 + DAT_006dc7e0 * 0xe78] =
                (&DAT_006ad160)[DAT_0069c994 * 0x4c];
            strcpy((char *)(DAT_006dc7e0 * 0xe78 + (DAT_006e9328 - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
                &DAT_0069dc50 + DAT_0069c994 * 0x14);
            break;
        case 7:
            (&DAT_0069eef5)[(DAT_006e9328 - 4) * 0x34 + DAT_006dc7e0 * 0xe78] =
                (&DAT_0069d250)[DAT_0069c994 * 0x4e];
            strcpy((char *)(DAT_006dc7e0 * 0xe78 + (DAT_006e9328 - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3c6),
                &DAT_006b30e0 + DAT_0069c994 * 0x14);
            break;
        }
        if (DAT_0057b2ee != 0) {
            memcpy(frame.local_ea, (char *)(DAT_006dc7e0 * 0xe78 + (DAT_006e9328 - 4) * 0x34 + (int)&DAT_0069eb30 + 0x3b4), 0x34);
            frame.local_ec = (unsigned char)DAT_006dc7e0;
            frame.local_eb = DAT_006e9328 - 4;
            FUN_00506c40(0x48, 0, 0xfb, 0, &frame.local_ec, 0x36);
        }
        DAT_006b7420 = (int)DAT_006e9328;
        DAT_0069c994 = (int)DAT_006dc7e0;
        FUN_00424860();
    }
}
