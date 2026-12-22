// MATCH: exact
// Oracle function at virtual address 0x004cd1d0.

extern unsigned char DAT_0069d240;
extern unsigned char DAT_0069d241;
extern unsigned char DAT_0069d242;
extern unsigned char DAT_0069d244;
extern unsigned char DAT_0069d248;
extern unsigned char DAT_0069d24c;
extern unsigned char DAT_0069d254;
extern unsigned char DAT_0069d256;
extern unsigned char DAT_0069d25a;
extern unsigned char DAT_0069d27c;
extern unsigned char DAT_0069dc50;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006ac4e0;
extern unsigned char DAT_006ac4e1;
extern unsigned char DAT_006ac4e2;
extern unsigned char DAT_006ac4e4;
extern unsigned char DAT_006ac4e8;
extern unsigned char DAT_006ac4ec;
extern unsigned char DAT_006ac4f4;
extern unsigned char DAT_006ac4f8;
extern unsigned char DAT_006ac51a;
extern unsigned char DAT_006aceb0;
extern unsigned char DAT_006ad150;
extern unsigned char DAT_006ad151;
extern unsigned char DAT_006ad152;
extern unsigned char DAT_006ad154;
extern unsigned char DAT_006ad158;
extern unsigned char DAT_006ad15c;
extern unsigned char DAT_006ad164;
extern unsigned char DAT_006ad168;
extern unsigned char DAT_006ad18a;
extern unsigned char DAT_006b10e0;
extern unsigned char DAT_006b30e0;
extern unsigned char DAT_006b3d30;
extern unsigned char DAT_006b3d31;
extern unsigned char DAT_006b3d32;
extern unsigned char DAT_006b3d34;
extern unsigned char DAT_006b3d38;
extern unsigned char DAT_006b3d3c;
extern unsigned char DAT_006b3d44;
extern unsigned char DAT_006b3d48;
extern unsigned char DAT_006b3d6a;
int strcpy();

void FUN_004cd1d0(int param_1, int param_2, int param_3)
{
    char *iVar1;

    iVar1 = (&DAT_0069eb30 + param_1 * 0xe78 + (param_2 - 4) * 0x34) + 0x3b4;
    switch(param_2) {
    case 4:
        (&DAT_006b3d32)[param_3 * 0x4c] = (&DAT_006b3d31)[param_3 * 0x4c];
        *(unsigned int *)(&DAT_006b3d34 + param_3 * 0x4c) = *(unsigned int *)(iVar1 + 2);
        *(unsigned int *)(&DAT_006b3d44 + param_3 * 0x4c) = *(unsigned int *)(iVar1 + 8);
        *(unsigned int *)(&DAT_006b3d48 + param_3 * 0x4c) = *(unsigned int *)(iVar1 + 0xc);
        (&DAT_006b3d3c)[param_3 * 0x4c] = iVar1[6];
        *(unsigned int *)(&DAT_006b3d38 + param_3 * 0x4c) = (unsigned int)(unsigned char)(&DAT_006b3d3c)[param_3 * 0x4c];
        (&DAT_006b3d31)[param_3 * 0x4c] = (unsigned char)param_1;
        (&DAT_006b3d6a)[param_3 * 0x4c] = 0;
        strcpy(&DAT_006b10e0 + (char)(&DAT_006b3d30)[param_3 * 0x4c] * 0x14, iVar1 + 0x12);
        break;
    case 5:
        (&DAT_006ac4e2)[param_3 * 0x4c] = (&DAT_006ac4e1)[param_3 * 0x4c];
        *(unsigned int *)(&DAT_006ac4e4 + param_3 * 0x4c) = *(unsigned int *)(iVar1 + 2);
        *(unsigned int *)(&DAT_006ac4f4 + param_3 * 0x4c) = *(unsigned int *)(iVar1 + 8);
        *(unsigned int *)(&DAT_006ac4f8 + param_3 * 0x4c) = *(unsigned int *)(iVar1 + 0xc);
        (&DAT_006ac4ec)[param_3 * 0x4c] = iVar1[6];
        *(unsigned int *)(&DAT_006ac4e8 + param_3 * 0x4c) = (unsigned int)(unsigned char)(&DAT_006ac4ec)[param_3 * 0x4c];
        (&DAT_006ac4e1)[param_3 * 0x4c] = (unsigned char)param_1;
        (&DAT_006ac51a)[param_3 * 0x4c] = 0;
        strcpy(&DAT_006aceb0 + (char)(&DAT_006ac4e0)[param_3 * 0x4c] * 0x14, iVar1 + 0x12);
        break;
    case 6:
        (&DAT_006ad152)[param_3 * 0x4c] = (&DAT_006ad151)[param_3 * 0x4c];
        *(unsigned int *)(&DAT_006ad154 + param_3 * 0x4c) = *(unsigned int *)(iVar1 + 2);
        *(unsigned int *)(&DAT_006ad164 + param_3 * 0x4c) = *(unsigned int *)(iVar1 + 8);
        *(unsigned int *)(&DAT_006ad168 + param_3 * 0x4c) = *(unsigned int *)(iVar1 + 0xc);
        (&DAT_006ad15c)[param_3 * 0x4c] = iVar1[6];
        *(unsigned int *)(&DAT_006ad158 + param_3 * 0x4c) = (unsigned int)(unsigned char)(&DAT_006ad15c)[param_3 * 0x4c];
        (&DAT_006ad151)[param_3 * 0x4c] = (unsigned char)param_1;
        (&DAT_006ad18a)[param_3 * 0x4c] = 0;
        strcpy(&DAT_0069dc50 + (char)(&DAT_006ad150)[param_3 * 0x4c] * 0x14, iVar1 + 0x12);
        break;
    case 7:
        (&DAT_0069d242)[param_3 * 0x4e] = (&DAT_0069d241)[param_3 * 0x4e];
        *(unsigned int *)(&DAT_0069d244 + param_3 * 0x4e) = *(unsigned int *)(iVar1 + 2);
        (&DAT_0069d254)[param_3 * 0x4e] = iVar1[8];
        *(unsigned int *)(&DAT_0069d256 + param_3 * 0x4e) = *(unsigned int *)(iVar1 + 8);
        *(unsigned int *)(&DAT_0069d25a + param_3 * 0x4e) = *(unsigned int *)(iVar1 + 0xc);
        (&DAT_0069d24c)[param_3 * 0x4e] = iVar1[6];
        *(unsigned int *)(&DAT_0069d248 + param_3 * 0x4e) = (unsigned int)(unsigned char)(&DAT_0069d24c)[param_3 * 0x4e];
        (&DAT_0069d241)[param_3 * 0x4e] = (unsigned char)param_1;
        (&DAT_0069d27c)[param_3 * 0x4e] = 0;
        strcpy(&DAT_006b30e0 + (char)(&DAT_0069d240)[param_3 * 0x4e] * 0x14, iVar1 + 0x12);
        break;
    }
}
