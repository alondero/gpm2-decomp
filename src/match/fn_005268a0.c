// MATCH: exact
// Oracle function at virtual address 0x005268a0.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort

extern int DAT_00638ba8;
extern short DAT_00645fe2;
extern char DAT_00645fe6;
extern short DAT_00646046;
extern short DAT_00646048;
extern short DAT_0066d26a;
extern char DAT_006dace0;
extern int DAT_006e932c;
extern int DAT_006f7348;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_004f7d80(int param_1, unsigned int param_2);
unsigned int FUN_00511610();
int FUN_005232f0(void);
int FUN_00526b00(void);
int FUN_00526d10(void);
int FUN_00527180(int param_1);
int qsort();

void FUN_005268a0(void)
{
    struct frame {
        int local_100;
        int string_ptr;
        int local_f8;
        unsigned int local_f4;
        unsigned char abStack_f0 [232];
        size_t local_8;
    } f;

    f.local_f8 = 0;
    f.local_8 = 0;
    for (; f.local_f8 < (DAT_0066d26a + 0); f.local_f8 = f.local_f8 + 1) {
        if ((*(unsigned char *)(f.local_f8 * 0x606 + 0x514 + DAT_00638ba8) < 8) && (f.local_f8 >= 0)) {
            *(unsigned int *)((int)&f.local_f4 + f.local_8 * 6) = FUN_00527180(f.local_f8);
            f.abStack_f0[f.local_8 * 6] = (unsigned char)f.local_f8;
            f.local_8 = f.local_8 + 1;
        }
    }
    qsort(&f.local_f4, f.local_8, 6, (void *)FUN_00511610);
    for (f.local_f8 = 0; f.local_f8 < (int)(f.local_8 + 0); f.local_f8 = f.local_f8 + 1) {
        *(unsigned short *)(&DAT_00645fe6 + f.local_f8 * 2) = (unsigned short)f.abStack_f0[f.local_f8 * 6];
        if (f.abStack_f0[f.local_f8 * 6] == DAT_00645fe2) {
            DAT_00646048 = (unsigned short)f.local_f8;
        }
    }
    DAT_00646046 = (unsigned short)f.local_8;
    FUN_005232f0();
    LoadStringA(DAT_006f7348, 0x2687, &DAT_006dace0, 0xff);
    f.string_ptr = (int)&DAT_006dace0;
    FUN_00405b30(f.string_ptr, 0x1e2, 0x170, 0, (void *)FUN_00526b00, (void *)FUN_00526d10);
    FUN_00405c90(2);
    for (f.local_f8 = 0; f.local_f8 < (int)(f.local_8 + 0); f.local_f8 = f.local_f8 + 1) {
        if (f.local_f8 >= 0xd) {
            f.local_100 = (f.local_f8 - 0xd) * 0x10;
        }
        else {
            f.local_100 = f.local_f8 << 4;
        }
        FUN_00406630(f.local_f8, (((f.local_f8 < 0xd) - 1 & 0xcd) + 0x23) - (0xa + sizeof(char) - 1), f.local_100 + 0x24, 200, 0x10);
    }
    FUN_00406770(0);
    FUN_004f7d80(0, DAT_006e932c);
}
