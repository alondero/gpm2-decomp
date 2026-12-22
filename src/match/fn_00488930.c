// MATCH: exact
// Oracle function at virtual address 0x00488930.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#include <windows.h>
#undef memset

extern int unused_0;
extern unsigned int DAT_0054df34;
extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
extern unsigned short DAT_00645fe0;
extern unsigned short DAT_00645fe2;
extern unsigned short DAT_0064604a;
extern unsigned char DAT_00647460;
extern unsigned char DAT_006515a0;
extern unsigned char DAT_006515b6;
extern unsigned char DAT_006515b8;
extern unsigned char DAT_006515d4;
extern unsigned char DAT_006515fa;
extern unsigned char DAT_00661137;
extern unsigned short DAT_00661208;
extern unsigned short DAT_00662c78;
extern unsigned short DAT_0066d19a;
extern unsigned char DAT_0066d19c;
extern unsigned char DAT_0066d19d;
extern unsigned short DAT_0066d19e;
extern short DAT_0066d26a;
extern unsigned char DAT_0066d1c0;
extern short DAT_0066d262;
extern unsigned char DAT_0066d3b2;
extern short DAT_0066d3b4;
extern unsigned char DAT_0066dc37;
extern short DAT_00678a00;
extern unsigned char DAT_00678a02;
extern unsigned short DAT_0067d82c;
extern unsigned int DAT_0067dbd0;
extern unsigned char DAT_006811a6;
extern unsigned short DAT_0069d23c;
extern unsigned short DAT_006b1cb2;
extern unsigned char DAT_006b47f4;
extern unsigned short _DAT_00645dac;
extern unsigned short _DAT_00645fc8;
extern unsigned short _DAT_0064604c;
extern unsigned short _DAT_006514d0;
extern unsigned short _DAT_0066d3b0;
extern unsigned int _DAT_0066d40c;
extern char s_racepan_pcx_0071889c[];
unsigned int FUN_00411de0(LPCSTR param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_00481270(int param_1);
unsigned int FUN_00489540(int param_1);
int FUN_00489770(void);
int FUN_00489800(void);
int FUN_00489940(int param_1);
unsigned int FUN_004a1b80(int param_1, int param_2);
int FUN_00516ca0(int param_1);
int FUN_00526e60(void);
int memset();

void FUN_00488930(int param_1)
{
    struct {
        int inner;
        int row;
        int coordinate_pair;
        unsigned int total_time;
        int initial_seed;
    } f;

    f.row = 0;
    f.initial_seed = (int)DAT_0066d26a;
    FUN_00489800();
    DAT_00661208 = (unsigned short)(((unsigned int)DAT_0066d19a * 100) / (unsigned int)(int)DAT_00678a00);
    f.total_time = (unsigned int)DAT_0066d19c * 60000;
    f.total_time += (unsigned int)DAT_0066d19d * 1000 + 5000;
    f.total_time += (unsigned int)DAT_0066d19e;
    f.total_time = f.total_time / (unsigned int)(int)DAT_00678a00;
    DAT_0067dbd0 = f.total_time;
    for (f.row = 0; (int)f.row < 0x10; f.row = f.row + 1) {
        (&DAT_006515a0)[f.row] = 0;
    }
    _DAT_0066d40c = (unsigned int)DAT_0066d19c * 6000 + (unsigned int)DAT_0066d19d * 100 + DAT_0066d19e / 10;
    DAT_00645fe0 = 1;
    if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
        DAT_00645fe2 = DAT_0057b2e6 * 3;
    }
    else {
        DAT_00645fe2 = 0;
    }
    _DAT_0064604c = 0;
    DAT_0067d82c = 0;
    DAT_0054df34 = 0;
    DAT_0066d3b2 = 0;
    DAT_00661137 = 0;
    FUN_00489770();
    if (DAT_0066dc37 != 5) {
        for (f.row = 0; (int)f.row < 0xd; f.row = f.row + 1) {
            (&DAT_006515fa)[f.row * 0x62] = 0;
        }
    }
    DAT_0069d23c = 0;
    for (f.row = 0; f.row < 0x27; f.row = f.row + 1) {
        *(short *)(f.row * 0x606 + 0x24 + DAT_00638ba8) = (short)((int)f.row / 3);
        *(char *)(f.row * 0x606 + 0x26 + DAT_00638ba8) = (char)((int)f.row % 3);
        *(short *)(f.row * 0x606 + 0x22 + DAT_00638ba8) =
            FUN_004417d0((int)*(short *)(f.row * 0x606 + 0x24 + DAT_00638ba8),
            *(unsigned char *)(f.row * 0x606 + 0x26 + DAT_00638ba8)) - 1;
        *(unsigned char *)(f.row * 0x606 + 0x2a + DAT_00638ba8) = 0;
        *(unsigned short *)(f.row * 0x606 + 0x74 + DAT_00638ba8) =
            *(short *)(f.row * 0x606 + 0x74 + DAT_00638ba8) & 0x220;
        *(unsigned char *)(f.row * 0x606 + 0x21 + DAT_00638ba8) = 0;
        *(unsigned char *)(f.row * 0x606 + 0x18 + DAT_00638ba8) = 0;
        *(unsigned short *)(f.row * 0x606 + 0xe + DAT_00638ba8) = 0;
        *(unsigned short *)(f.row * 0x606 + 0x6c + DAT_00638ba8) = 0x73;
        *(unsigned short *)(f.row * 0x606 + 0x7a + DAT_00638ba8) = 1;
        *(unsigned short *)(f.row * 0x606 + 0x28 + DAT_00638ba8) = 4;
        *(unsigned short *)(f.row * 0x606 + 0x576 + DAT_00638ba8) =
            *(unsigned short *)
            (&DAT_006b47f4 +
            *(short *)(f.row * 0x606 + 0x24 + DAT_00638ba8) * 0x1b0 +
            (unsigned int)*(unsigned char *)(f.row * 0x606 + 0x26 + DAT_00638ba8) * 0x90);
        *(unsigned short *)(f.row * 0x606 + 0x50e + DAT_00638ba8) = 0;
        *(unsigned char *)(f.row * 0x606 + 0x50d + DAT_00638ba8) = 0;
        (&DAT_00647460)[f.row] = 0;
        *(unsigned short *)(f.row * 0x606 + 100 + DAT_00638ba8) = 0;
        *(unsigned short *)(f.row * 0x606 + 0x78 + DAT_00638ba8) = 0;
        *(unsigned char *)(f.row * 0x606 + 0x7e + DAT_00638ba8) = 5;
        *(unsigned char *)(f.row * 0x606 + 0x510 + DAT_00638ba8) = 0;
        FUN_00489940(f.row);
        if (param_1 != 1) {
            *(unsigned short *)(f.row * 0x606 + 0x4fc + DAT_00638ba8) = 9999;
            *(unsigned short *)(f.row * 0x606 + 0x4fe + DAT_00638ba8) = 9999;
            *(unsigned short *)(f.row * 0x606 + 0x500 + DAT_00638ba8) = 9999;
            *(unsigned short *)(f.row * 0x606 + 0x502 + DAT_00638ba8) = 0;
        }
        if (DAT_0066d262 == 0) {
            *(short *)(f.row * 0x606 + 4 + DAT_00638ba8) = DAT_0066d3b4 - (f.row * 10 + 2);
            *(short *)(f.row * 0x606 + DAT_00638ba8) =
                (&DAT_00678a00)[*(short *)(f.row * 0x606 + 4 + DAT_00638ba8)] - 4;
            *(short *)(f.row * 0x606 + 2 + DAT_00638ba8) =
                *(short *)(&DAT_00678a02 + *(short *)(f.row * 0x606 + 4 + DAT_00638ba8) * 2) - 4;
            *(unsigned short *)(f.row * 0x606 + 10 + DAT_00638ba8) =
                *(unsigned short *)((int)&DAT_006811a6 +
                ((int)*(short *)(f.row * 0x606 + 4 + DAT_00638ba8) >> 1) * 0xe);
            if ((f.row & 1) != 0) {
                *(unsigned short *)(f.row * 0x606 + 0x62 + DAT_00638ba8) = 4;
                *(unsigned short *)(f.row * 0x606 + 0x66 + DAT_00638ba8) = 4;
            }
            else {
                *(unsigned short *)(f.row * 0x606 + 0x62 + DAT_00638ba8) = 0xfffc;
                *(unsigned short *)(f.row * 0x606 + 0x66 + DAT_00638ba8) = 0xfffc;
            }
            f.coordinate_pair = (int)FUN_004a1b80(f.row, (int)*(short *)(f.row * 0x606 + 0x66 + DAT_00638ba8));
            *(unsigned short *)(f.row * 0x606 + DAT_00638ba8) = *(unsigned short *)&f.coordinate_pair;
            *(unsigned short *)(f.row * 0x606 + 2 + DAT_00638ba8) = *(unsigned short *)((int)&f.coordinate_pair + 2);
        }
        *(unsigned short *)(f.row * 0x606 + 0x6e + DAT_00638ba8) = 0x17;
        *(unsigned short *)(f.row * 0x606 + 0x70 + DAT_00638ba8) = 0x17;
        *(unsigned short *)(f.row * 0x606 + 0x72 + DAT_00638ba8) = 0x17;
        if (param_1 != 1) {
            *(unsigned short *)(f.row * 0x606 + 0x4f8 + DAT_00638ba8) = 9999;
            *(unsigned short *)(f.row * 0x606 + 0x4f6 + DAT_00638ba8) =
                *(unsigned short *)(f.row * 0x606 + 0x4f8 + DAT_00638ba8);
            *(unsigned short *)(f.row * 0x606 + 0x4f4 + DAT_00638ba8) =
                *(unsigned short *)(f.row * 0x606 + 0x4f6 + DAT_00638ba8);
        }
        memset((void *)(f.row * 0x606 + DAT_00638ba8 + 0x3ca), 0, 0xdc);
        memset((void *)(f.row * 0x606 + DAT_00638ba8 + 0x19a), 0, 0xdc);
        if (param_1 != 1) {
            for (f.inner = 1; f.inner < 8; f.inner = f.inner + 1) {
                *(unsigned char *)(f.inner * 3 + f.row * 0x606 + 0x517 + DAT_00638ba8) = 0;
            }
            *(unsigned char *)(f.row * 0x606 + 0x517 + DAT_00638ba8) = 9;
            *(unsigned char *)(f.row * 0x606 + 0x519 + DAT_00638ba8) = 100;
            *(unsigned char *)(f.row * 0x606 + 0x518 + DAT_00638ba8) = 0;
            *(unsigned char *)(f.row * 0x606 + 0x511 + DAT_00638ba8) = 0;
            *(unsigned char *)(f.row * 0x606 + 0x510 + DAT_00638ba8) = 0;
            FUN_00516ca0(f.row);
            if ((((*(short *)(&DAT_006515d4 + *(short *)(f.row * 0x606 + 0x24 + DAT_00638ba8) * 0x62)
                & 1) != 0) ||
                (*(short *)(&DAT_006515b6 + *(short *)(f.row * 0x606 + 0x24 + DAT_00638ba8) * 0x62) <=
                (short)(unsigned short)*(unsigned char *)(f.row * 0x606 + 0x26 + DAT_00638ba8)) ||
                (*(short *)(&DAT_006515b8 + *(short *)(f.row * 0x606 + 0x24 + DAT_00638ba8) * 0x62) <=
                (short)(unsigned short)*(unsigned char *)(f.row * 0x606 + 0x26 + DAT_00638ba8)) ||
                (FUN_00489540(f.row) == 0))) {
                *(unsigned short *)(f.row * 0x606 + 6 + DAT_00638ba8) = 0x8e;
                *(unsigned char *)(f.row * 0x606 + 0x514 + DAT_00638ba8) = 100;
                goto LAB_00488afd;
            }
            *(unsigned char *)(f.row * 0x606 + 0x514 + DAT_00638ba8) = 0;
        }
    LAB_00488afd:
        *(unsigned short *)(f.row * 0x606 + 0x5b0 + DAT_00638ba8) = 9999;
        *(unsigned short *)(f.row * 0x606 + 0x5b2 + DAT_00638ba8) = 9999;
        *(unsigned short *)(f.row * 0x606 + 0x5b4 + DAT_00638ba8) = 9999;
        *(unsigned short *)(f.row * 0x606 + 0x5aa + DAT_00638ba8) = 9999;
        memset((void *)(f.row * 0x606 + DAT_00638ba8 + 0x5b8), 0, 0x4e);
    }
    for (f.row = 0; (int)f.row < 0x1e; f.row = f.row + 1) {
        (&DAT_006b1cb2)[f.row * 0xd] = 0;
    }
    FUN_00411de0(s_racepan_pcx_0071889c, 0, 0, 0x280, 0x1cc, 0x14);
    DAT_00662c78 = DAT_0066d3b4 / 0xdc / 2;
    FUN_00526e60();
    DAT_0064604a = 0xffff;
    _DAT_0066d3b0 = 0;
    _DAT_006514d0 = 0;
    _DAT_00645dac = 0;
    _DAT_00645fc8 = 0;
    for (f.row = 0; (int)f.row < 0x32; f.row = f.row + 1) {
        (&DAT_0066d1c0)[f.row] = 0;
    }
    FUN_00481270(0);
}
