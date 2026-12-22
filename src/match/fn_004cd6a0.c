// MATCH: exact
// Oracle function at virtual address 0x004cd6a0.

extern unsigned char DAT_0069d240;
extern unsigned char DAT_0069d241;
extern unsigned char DAT_0069d242;
extern unsigned char DAT_0069d244;
extern unsigned char DAT_0069d248;
extern unsigned char DAT_0069d24c;
extern unsigned char DAT_0069d24e;
extern unsigned char DAT_0069d250;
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
extern unsigned char DAT_006ac4ee;
extern unsigned char DAT_006ac4f0;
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
extern unsigned char DAT_006ad15e;
extern unsigned char DAT_006ad160;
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
extern unsigned char DAT_006b3d3e;
extern unsigned char DAT_006b3d40;
extern unsigned char DAT_006b3d44;
extern unsigned char DAT_006b3d48;
extern unsigned char DAT_006b3d6a;
int FUN_00426e40(unsigned int param_1, int param_2);
int memcpy();
int strcpy();

void FUN_004cd6a0(unsigned int param_1, int param_2, int param_3, int param_4)
{
    unsigned char *puVar2;

    if (param_4 == 0x20) {
        param_4 = FUN_00426e40(param_2, param_3);
    }
    puVar2 = &DAT_0069eb30 + param_1 * 0xe78 + (param_2 - 4) * 0x34 + 0x3b4;
    switch(param_2) {
    case 4:
        (&DAT_006b3d32)[param_4 * 0x4c] = (&DAT_006b3d31)[param_4 * 0x4c];
        memcpy(&DAT_006b3d30 + param_4 * 0x4c, &DAT_006b3d30 + param_3 * 0x4c, 0x4c);
        *(unsigned int *)(&DAT_006b3d34 + param_4 * 0x4c) = *(unsigned int *)(puVar2 + 2);
        *(unsigned int *)(&DAT_006b3d44 + param_4 * 0x4c) = *(unsigned int *)(puVar2 + 8);
        *(unsigned int *)(&DAT_006b3d48 + param_4 * 0x4c) = *(unsigned int *)(puVar2 + 0xc);
        (&DAT_006b3d3c)[param_4 * 0x4c] = puVar2[6];
        *(unsigned int *)(&DAT_006b3d38 + param_4 * 0x4c) = (unsigned int)(unsigned char)(&DAT_006b3d3c)[param_4 * 0x4c];
        *(unsigned short *)(&DAT_006b3d3e + param_4 * 0x4c) = (unsigned short)(unsigned char)puVar2[0x10];
        (&DAT_006b3d40)[param_4 * 0x4c] = puVar2[0x11];
        strcpy(&DAT_006b10e0 + (char)(&DAT_006b3d30)[param_4 * 0x4c] * 0x14, (char *)(puVar2 + 0x12));
        (&DAT_006b3d31)[param_4 * 0x4c] = (unsigned char)param_1;
        (&DAT_006b3d6a)[param_4 * 0x4c] = 0;
        if (puVar2[6] == 1) {
            *puVar2 = 0x21;
        }
        break;
    case 5:
        (&DAT_006ac4e2)[param_4 * 0x4c] = (&DAT_006ac4e1)[param_4 * 0x4c];
        memcpy(&DAT_006ac4e0 + param_4 * 0x4c, &DAT_006ac4e0 + param_3 * 0x4c, 0x4c);
        *(unsigned int *)(&DAT_006ac4e4 + param_4 * 0x4c) = *(unsigned int *)(puVar2 + 2);
        *(unsigned int *)(&DAT_006ac4f4 + param_4 * 0x4c) = *(unsigned int *)(puVar2 + 8);
        *(unsigned int *)(&DAT_006ac4f8 + param_4 * 0x4c) = *(unsigned int *)(puVar2 + 0xc);
        (&DAT_006ac4ec)[param_4 * 0x4c] = puVar2[6];
        *(unsigned int *)(&DAT_006ac4e8 + param_4 * 0x4c) = (unsigned int)(unsigned char)(&DAT_006ac4ec)[param_4 * 0x4c];
        *(unsigned short *)(&DAT_006ac4ee + param_4 * 0x4c) = (unsigned short)(unsigned char)puVar2[0x10];
        (&DAT_006ac4f0)[param_4 * 0x4c] = puVar2[0x11];
        strcpy(&DAT_006aceb0 + (char)(&DAT_006ac4e0)[param_4 * 0x4c] * 0x14, (char *)(puVar2 + 0x12));
        (&DAT_006ac4e1)[param_4 * 0x4c] = (unsigned char)param_1;
        (&DAT_006ac51a)[param_4 * 0x4c] = 0;
        if (puVar2[6] == 1) {
            *puVar2 = 0x21;
        }
        break;
    case 6:
        (&DAT_006ad152)[param_4 * 0x4c] = (&DAT_006ad151)[param_4 * 0x4c];
        memcpy(&DAT_006ad150 + param_4 * 0x4c, &DAT_006ad150 + param_3 * 0x4c, 0x4c);
        *(unsigned int *)(&DAT_006ad154 + param_4 * 0x4c) = *(unsigned int *)(puVar2 + 2);
        *(unsigned int *)(&DAT_006ad164 + param_4 * 0x4c) = *(unsigned int *)(puVar2 + 8);
        *(unsigned int *)(&DAT_006ad168 + param_4 * 0x4c) = *(unsigned int *)(puVar2 + 0xc);
        (&DAT_006ad15c)[param_4 * 0x4c] = puVar2[6];
        *(unsigned int *)(&DAT_006ad158 + param_4 * 0x4c) = (unsigned int)(unsigned char)(&DAT_006ad15c)[param_4 * 0x4c];
        *(unsigned short *)(&DAT_006ad15e + param_4 * 0x4c) = (unsigned short)(unsigned char)puVar2[0x10];
        (&DAT_006ad160)[param_4 * 0x4c] = puVar2[0x11];
        strcpy(&DAT_0069dc50 + (char)(&DAT_006ad150)[param_4 * 0x4c] * 0x14, (char *)(puVar2 + 0x12));
        (&DAT_006ad151)[param_4 * 0x4c] = (unsigned char)param_1;
        (&DAT_006ad18a)[param_4 * 0x4c] = 0;
        if (puVar2[6] == 1) {
            *puVar2 = 0x21;
        }
        break;
    case 7:
        (&DAT_0069d242)[param_4 * 0x4e] = (&DAT_0069d241)[param_4 * 0x4e];
        memcpy(&DAT_0069d240 + param_4 * 0x4e, &DAT_0069d240 + param_3 * 0x4e, 0x4e);
        *(unsigned int *)(&DAT_0069d244 + param_4 * 0x4e) = *(unsigned int *)(puVar2 + 2);
        (&DAT_0069d254)[param_4 * 0x4e] = puVar2[8];
        *(unsigned int *)(&DAT_0069d256 + param_4 * 0x4e) = *(unsigned int *)(puVar2 + 8);
        *(unsigned int *)(&DAT_0069d25a + param_4 * 0x4e) = *(unsigned int *)(puVar2 + 0xc);
        (&DAT_0069d24c)[param_4 * 0x4e] = puVar2[6];
        *(unsigned int *)(&DAT_0069d248 + param_4 * 0x4e) = (unsigned int)(unsigned char)(&DAT_0069d24c)[param_4 * 0x4e];
        *(unsigned short *)(&DAT_0069d24e + param_4 * 0x4e) = (unsigned short)(unsigned char)puVar2[0x10];
        (&DAT_0069d250)[param_4 * 0x4e] = puVar2[0x11];
        strcpy(&DAT_006b30e0 + (char)(&DAT_0069d240)[param_4 * 0x4e] * 0x14, (char *)(puVar2 + 0x12));
        (&DAT_0069d241)[param_4 * 0x4e] = (unsigned char)param_1;
        (&DAT_0069d27c)[param_4 * 0x4e] = 0;
        if (puVar2[6] == 1) {
            *puVar2 = 0x21;
        }
        break;
    }
}
