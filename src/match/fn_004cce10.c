// MATCH: exact
// Oracle function at virtual address 0x004cce10.

extern unsigned char DAT_0069d241;
extern unsigned char DAT_0069d242;
extern unsigned char DAT_0069d244;
extern unsigned char DAT_0069d248;
extern unsigned char DAT_0069d24c;
extern unsigned char DAT_0069d254;
extern unsigned char DAT_0069d256;
extern unsigned char DAT_0069d25a;
extern unsigned char DAT_0069d27c;
extern unsigned int DAT_0069dc04;
extern unsigned int DAT_0069dc08;
extern unsigned char DAT_0069dc14;
extern unsigned int DAT_0069dc16;
extern unsigned int DAT_0069dc1a;
extern unsigned char DAT_006ac4e1;
extern unsigned char DAT_006ac4e2;
extern unsigned char DAT_006ac4e4;
extern unsigned char DAT_006ac4e8;
extern unsigned char DAT_006ac4ec;
extern unsigned char DAT_006ac4f4;
extern unsigned char DAT_006ac4f8;
extern unsigned char DAT_006ac51a;
extern unsigned int DAT_006ace64;
extern unsigned int DAT_006ace68;
extern unsigned int DAT_006ace74;
extern unsigned int DAT_006ace78;
extern unsigned char DAT_006ad151;
extern unsigned char DAT_006ad152;
extern unsigned char DAT_006ad154;
extern unsigned char DAT_006ad158;
extern unsigned char DAT_006ad15c;
extern unsigned char DAT_006ad164;
extern unsigned char DAT_006ad168;
extern unsigned char DAT_006ad18a;
extern unsigned int DAT_006adad4;
extern unsigned int DAT_006adad8;
extern unsigned int DAT_006adae4;
extern unsigned int DAT_006adae8;
extern unsigned char DAT_006b3d31;
extern unsigned char DAT_006b3d32;
extern unsigned char DAT_006b3d34;
extern unsigned char DAT_006b3d38;
extern unsigned char DAT_006b3d3c;
extern unsigned char DAT_006b3d44;
extern unsigned char DAT_006b3d48;
extern unsigned char DAT_006b3d6a;
extern unsigned int DAT_006b46b4;
extern unsigned int DAT_006b46b8;
extern unsigned int DAT_006b46c4;
extern unsigned int DAT_006b46c8;

void FUN_004cce10(unsigned char param_1, unsigned int param_2, int param_3)
{
    switch(param_2) {
    case 4:
        (&DAT_006b3d32)[param_3 * 0x4c] = (&DAT_006b3d31)[param_3 * 0x4c];
        *(unsigned int *)(&DAT_006b3d34 + param_3 * 0x4c) = DAT_006b46b4;
        *(unsigned int *)(&DAT_006b3d44 + param_3 * 0x4c) = DAT_006b46c4;
        *(unsigned int *)(&DAT_006b3d48 + param_3 * 0x4c) = DAT_006b46c8;
        *(unsigned int *)(&DAT_006b3d38 + param_3 * 0x4c) = DAT_006b46b8;
        (&DAT_006b3d3c)[param_3 * 0x4c] = (&DAT_006b3d38)[param_3 * 0x4c];
        (&DAT_006b3d31)[param_3 * 0x4c] = param_1;
        (&DAT_006b3d6a)[param_3 * 0x4c] = 0;
        break;
    case 5:
        (&DAT_006ac4e2)[param_3 * 0x4c] = (&DAT_006ac4e1)[param_3 * 0x4c];
        *(unsigned int *)(&DAT_006ac4e4 + param_3 * 0x4c) = DAT_006ace64;
        *(unsigned int *)(&DAT_006ac4f4 + param_3 * 0x4c) = DAT_006ace74;
        *(unsigned int *)(&DAT_006ac4f8 + param_3 * 0x4c) = DAT_006ace78;
        *(unsigned int *)(&DAT_006ac4e8 + param_3 * 0x4c) = DAT_006ace68;
        (&DAT_006ac4ec)[param_3 * 0x4c] = (&DAT_006ac4e8)[param_3 * 0x4c];
        (&DAT_006ac4e1)[param_3 * 0x4c] = param_1;
        (&DAT_006ac51a)[param_3 * 0x4c] = 0;
        break;
    case 6:
        (&DAT_006ad152)[param_3 * 0x4c] = (&DAT_006ad151)[param_3 * 0x4c];
        *(unsigned int *)(&DAT_006ad154 + param_3 * 0x4c) = DAT_006adad4;
        *(unsigned int *)(&DAT_006ad164 + param_3 * 0x4c) = DAT_006adae4;
        *(unsigned int *)(&DAT_006ad168 + param_3 * 0x4c) = DAT_006adae8;
        *(unsigned int *)(&DAT_006ad158 + param_3 * 0x4c) = DAT_006adad8;
        (&DAT_006ad15c)[param_3 * 0x4c] = (&DAT_006ad158)[param_3 * 0x4c];
        (&DAT_006ad151)[param_3 * 0x4c] = param_1;
        (&DAT_006ad18a)[param_3 * 0x4c] = 0;
        break;
    case 7:
        (&DAT_0069d242)[param_3 * 0x4e] = (&DAT_0069d241)[param_3 * 0x4e];
        *(unsigned int *)(&DAT_0069d244 + param_3 * 0x4e) = DAT_0069dc04;
        (&DAT_0069d254)[param_3 * 0x4e] = DAT_0069dc14;
        *(unsigned int *)(&DAT_0069d256 + param_3 * 0x4e) = DAT_0069dc16;
        *(unsigned int *)(&DAT_0069d25a + param_3 * 0x4e) = DAT_0069dc1a;
        *(unsigned int *)(&DAT_0069d248 + param_3 * 0x4e) = DAT_0069dc08;
        (&DAT_0069d24c)[param_3 * 0x4e] = (&DAT_0069d248)[param_3 * 0x4e];
        (&DAT_0069d241)[param_3 * 0x4e] = param_1;
        (&DAT_0069d27c)[param_3 * 0x4e] = 0;
        break;
    }
}
