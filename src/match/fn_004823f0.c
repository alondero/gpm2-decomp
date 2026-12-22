// MATCH: exact
// Oracle function at virtual address 0x004823f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00651108;
extern unsigned char DAT_00651b80;
extern unsigned int DAT_0066d1a8;
extern short DAT_0066d40a;
extern unsigned short DAT_0066e508;
extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00692fac[];
int FUN_004097f0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0044ff50(int param_1);
int FUN_004f5890(int param_1);

void FUN_004823f0(unsigned int param_1, int param_2)
{
    struct frame {
        int sprite;
        int index;
    } f;

    if ((short)DAT_0066d40a == 0) {
        return;
        goto LAB_0048242e;
    }
    if (DAT_00651108 != 0) {
        DAT_0066d1a8 = 1;
        return;
    }
LAB_0048242e:
    f.index = FUN_0044ff50(0xb);
    if ((f.index != -1) && (((DAT_00692fac[f.index * 0x40] & 1) == 1) == 0)) {
        f.sprite = 0xd;
        if (FUN_004f5890(3) != 0) {
            f.sprite = f.sprite - 1;
        }
        FUN_004097f0(f.sprite, *(unsigned int *)(&DAT_00692f74 + f.index * 0x40),
            *(unsigned int *)(&DAT_00692f78 + f.index * 0x40), 0x1e, 0x1c, &DAT_00651b80);
        if (param_2 != 0) {
            FUN_0044d6a0(*(unsigned int *)(&DAT_00692f74 + f.index * 0x40),
                *(unsigned int *)(&DAT_00692f78 + f.index * 0x40), 0x1e, 0x1c);
        }
    }
NEXT0:
    f.index = FUN_0044ff50(10);
    if ((f.index != -1) && (((DAT_00692fac[f.index * 0x40] & 1) == 1) == 0)) {
        f.sprite = 0xb;
        if (FUN_004f5890(5) != 0) {
            f.sprite = f.sprite - 1;
        }
        FUN_004097f0(f.sprite, *(unsigned int *)(&DAT_00692f74 + f.index * 0x40),
            *(unsigned int *)(&DAT_00692f78 + f.index * 0x40), 0x1e, 0x1c, &DAT_00651b80);
        if (param_2 != 0) {
            FUN_0044d6a0(*(unsigned int *)(&DAT_00692f74 + f.index * 0x40),
                *(unsigned int *)(&DAT_00692f78 + f.index * 0x40), 0x1e, 0x1c);
        }
    }
NEXT1:
    f.index = FUN_0044ff50(0xc);
    if ((f.index != -1) && (((DAT_00692fac[f.index * 0x40] & 1) == 1) == 0)) {
        f.sprite = 0xf;
        if (FUN_004f5890(6) != 0) {
            f.sprite = f.sprite - 1;
        }
        FUN_004097f0(f.sprite, *(unsigned int *)(&DAT_00692f74 + f.index * 0x40),
            *(unsigned int *)(&DAT_00692f78 + f.index * 0x40), 0x1e, 0x1c, &DAT_00651b80);
        if (param_2 != 0) {
            FUN_0044d6a0(*(unsigned int *)(&DAT_00692f74 + f.index * 0x40),
                *(unsigned int *)(&DAT_00692f78 + f.index * 0x40), 0x1e, 0x1c);
        }
    }
NEXT2:
    f.index = FUN_0044ff50(0x1b);
    if ((f.index != -1) && (((DAT_00692fac[f.index * 0x40] & 1) == 1) == 0)) {
        f.sprite = 0x2f;
        if (FUN_004f5890(1) != 0) {
            f.sprite = f.sprite - 1;
        }
        FUN_004097f0(f.sprite, *(unsigned int *)(&DAT_00692f74 + f.index * 0x40),
            *(unsigned int *)(&DAT_00692f78 + f.index * 0x40), 0x1e, 0x1c, &DAT_00651b80);
        if (param_2 != 0) {
            FUN_0044d6a0(*(unsigned int *)(&DAT_00692f74 + f.index * 0x40),
                *(unsigned int *)(&DAT_00692f78 + f.index * 0x40), 0x1e, 0x1c);
        }
    }
NEXT3:
    f.index = FUN_0044ff50(0x10);
    if ((f.index != -1) && (((DAT_00692fac[f.index * 0x40] & 1) == 1) == 0)) {
        f.sprite = 0x11;
        if ((DAT_0066e508 & 0x10) != 0) {
            f.sprite = f.sprite - 1;
        }
        FUN_004097f0(f.sprite, *(unsigned int *)(&DAT_00692f74 + f.index * 0x40),
            *(unsigned int *)(&DAT_00692f78 + f.index * 0x40), 0x1e, 0x1c, &DAT_00651b80);
        if (param_2 != 0) {
            FUN_0044d6a0(*(unsigned int *)(&DAT_00692f74 + f.index * 0x40),
                *(unsigned int *)(&DAT_00692f78 + f.index * 0x40), 0x1e, 0x1c);
        }
    }
NEXT4:
    f.index = FUN_0044ff50(0x1d);
    if (!((DAT_0057b2ee == 0) || (DAT_0057b2e6 == 0))) {
    }
    else {
        if (f.index != -1) {
            if ((DAT_0066e508 & 0x100) != 0) {
                FUN_004097f0(0x25, *(unsigned int *)(&DAT_00692f74 + f.index * 0x40),
                    *(unsigned int *)(&DAT_00692f78 + f.index * 0x40), 0x1e, 0x1c, &DAT_00651b80);
            }
            else {
                FUN_004097f0(0x24, *(unsigned int *)(&DAT_00692f74 + f.index * 0x40),
                    *(unsigned int *)(&DAT_00692f78 + f.index * 0x40), 0x1e, 0x1c, &DAT_00651b80);
            }
            if (param_2 != 0) {
                FUN_0044d6a0(*(unsigned int *)(&DAT_00692f74 + f.index * 0x40),
                    *(unsigned int *)(&DAT_00692f78 + f.index * 0x40), 0x1e, 0x1c);
            }
        }
    }
LAB_0048283b:
    ;
}
