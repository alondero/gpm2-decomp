// MATCH: exact
// Oracle function at virtual address 0x004d2240.

extern unsigned int DAT_006803a8;
extern unsigned int DAT_006803ac;
extern unsigned char DAT_00690a10;
extern unsigned char DAT_00690a42;
extern unsigned char DAT_00692f88;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_006be730;
extern unsigned int DAT_006be734;
extern unsigned char DAT_006e8ef0;
extern unsigned int DAT_0071760c;
extern unsigned char DAT_00719f48;
extern unsigned char DAT_00719f4c;
extern unsigned char DAT_00719f50;
extern unsigned char DAT_00719f54;
extern unsigned char DAT_00719f60;
extern unsigned char DAT_00719f64;
extern unsigned char DAT_00719f68;
extern unsigned char DAT_00719f6c;
extern unsigned char DAT_00719f70;
extern unsigned char DAT_00719f74;
extern char s_welcome_00719f58[];
int FUN_00407550(void);
int FUN_00407790(unsigned int param_1, unsigned int param_2);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e7c0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6);
int FUN_0044e800(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_0044e9c0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_0044ead0(unsigned int param_1);
int FUN_0046f490(int param_1);
int FUN_0046f600(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int FUN_00470100(void);
int FUN_004d2660(void);
int FUN_004d2690(void);
int FUN_004d39c0(void);
int strcpy();

void FUN_004d2240(void)
{
    struct frame {
        int saved2;
        int saved1;
        int count;
        int index;
        char keys[12];
    } f;

    f.count = 4;
    f.index = 0;
    f.keys[0] = '1';
    f.keys[1] = '2';
    f.keys[2] = '3';
    f.keys[3] = '4';
    f.keys[4] = '5';
    f.keys[5] = '6';
    f.keys[6] = '7';
    f.keys[7] = '8';
    f.keys[8] = '9';
    f.keys[9] = '0';
    f.keys[10] = '-';
    f.keys[11] = '=';
    FUN_0044e0e0((void *)FUN_004d2660, (void *)FUN_004d2690, (void *)FUN_00407550);
    if (DAT_0069c994 == 0) {
        DAT_00690a42 = 0;
        FUN_0046f600(0x15e, 0x8c, 0x1d6, 0x9e, 0, 0x14, &DAT_00690a10 + 0x32, 8);
    }
    else if (DAT_0069c994 == 10) {
        for (f.count = 0; f.count < 0xe; f.count = f.count + 1) {
            FUN_0044e800(f.count, 100, f.count * 0xf + 0x3c, 100, 0xf);
        }
    }
    else if (DAT_0069c994 == 0xb) {
        FUN_0046f600(100, 0x8c, 200, 0x9e, 0, 0x14, &DAT_00719f48, 8);
        FUN_0046f600(100, 0xaa, 200, 0xbc, 0, 0x14, &DAT_00719f4c, 0);
        FUN_0046f600(100, 200, 200, 0xda, 0, 0x14, &DAT_00719f50, 0);
        FUN_0046f600(100, 0xe6, 200, 0xf8, 0, 0x14, &DAT_00719f54, 0);
        strcpy(&DAT_00690a10 + 0x32, s_welcome_00719f58);
        strcpy(&DAT_00690a10 + 100, &DAT_00719f60);
        strcpy(&DAT_00690a10 + 150, &DAT_00719f64);
        strcpy(&DAT_00690a10 + 200, &DAT_00719f68);
        FUN_0044e7c0(0, 0x32, 0x104, 100, 0x14, 0x400d);
        FUN_0044e7c0(0, 0x32, 0x122, 100, 0x14, 0x61);
        FUN_0046f600(0xa0, 0x122, 200, 0x134, 0, 0x14, &DAT_00719f6c, 0);
        strcpy(&DAT_00690a10 + (DAT_0071760c - 1) * 5 * 10, &DAT_00719f70);
    }
    else {
        switch (DAT_0069c994) {
        case 2:
            f.count = 9;
            break;
        case 3:
            f.count = 0xb;
            break;
        case 4:
            f.count = 6;
            break;
        }
        for (; 0 < f.count; f.count = f.count - 1) {
            FUN_0044e800(f.index, 200, f.index * 0x14 + 0x50, 300, 0x14);
            *(int *)(&DAT_00692f88 + (f.index + 1) * 0x40) = (int)f.keys[f.index];
            f.index = f.index + 1;
        }
        FUN_0044e800(f.index + 5, 0x1b8, 0x127, 0x82, 0x1e);
        *(unsigned int *)(&DAT_00692f88 + (f.index + 1) * 0x40) = 0x400d;
        FUN_00407790((void *)FUN_004d39c0, 3);
    }
    FUN_0044e240(0x66, &DAT_00719f74, 0x235, 0x19d, 0, 0x401b, 0, 1, 0);
    FUN_0044e9c0(100, 0x20a, 0x182, 0x2c, 0x23);
    FUN_0044e9c0(0x65, 0, 0, 0x280, 0x1e0);
    FUN_0044ead0(0);
    if (DAT_0069c994 == 0) {
        f.saved1 = DAT_006be730;
        f.saved2 = DAT_006be734;
        DAT_006be730 = DAT_006803a8;
        DAT_006be734 = DAT_006803ac;
        DAT_006e8ef0 = 0xc;
        FUN_00470100();
        FUN_0046f490(1);
        DAT_006be730 = f.saved1;
        DAT_006be734 = f.saved2;
    }
}
