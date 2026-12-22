// MATCH: exact
// Oracle function at virtual address 0x005235a0.

extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
extern unsigned short DAT_0066e508;
extern unsigned char DAT_006b4780;

void FUN_005235a0(void)
{
    struct frame {
        int local_34;
        int sVar1;
        int local_2c;
        int local_28;
        int iVar2;
        int local_20 [7];
    } f;

    f.local_28 = 0;
    if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0) && ((DAT_0066e508 & 8) == 0)) {
        goto function_end;
    }
    {
        for (; f.local_28 < 0x27; f.local_28 = f.local_28 + 1) {
            f.iVar2 = (unsigned int)*(unsigned char *)(f.local_28 * 0x606 + 0x26 + DAT_00638ba8) * 0x90 +
                *(short *)(f.local_28 * 0x606 + 0x24 + DAT_00638ba8) * 0x1b0 + (int)&DAT_006b4780;
            *(unsigned short *)(f.local_28 * 0x606 + 0x5a2 + DAT_00638ba8) =
                *(unsigned short *)(f.iVar2 + 0x7c);
            *(unsigned short *)(f.local_28 * 0x606 + 0x5a4 + DAT_00638ba8) =
                *(unsigned short *)(f.iVar2 + 0x7c);
            *(unsigned short *)(f.local_28 * 0x606 + 0x53a + DAT_00638ba8) =
                *(unsigned short *)(f.iVar2 + 0x80);
            *(char *)(f.local_28 * 0x606 + 0x535 + DAT_00638ba8) = *(unsigned char *)(f.iVar2 + 0x2a) - 1;
            f.local_34 = (unsigned int)*(unsigned char *)(f.local_28 * 0x606 + 0x535 + DAT_00638ba8);
            if (6 < f.local_34) {
                f.local_34 = 4;
            }
            *(unsigned short *)(f.local_28 * 0x606 + 0x530 + DAT_00638ba8) = 0;
            *(unsigned char *)(f.local_28 * 0x606 + 0x534 + DAT_00638ba8) = 0;
            *(unsigned int *)(f.local_28 * 0x606 + 0x536 + DAT_00638ba8) = 0;
            f.local_20[0] = 0;
            for (f.local_2c = 1; f.local_2c <= (int)f.local_34; f.local_2c = f.local_2c + 1) {
                f.local_20[f.local_2c] = (int)*(short *)(f.iVar2 + f.local_2c * 2 + 0x1c);
            }
            f.sVar1 = *(short *)(f.iVar2 + 0x82) - 7000;
            for (f.local_2c = 1; f.local_2c <= (int)f.local_34; f.local_2c = f.local_2c + 1) {
                *(int *)(f.local_28 * 0x606 + f.local_2c * 8 + 0x540 + DAT_00638ba8) =
                    (f.local_20[f.local_2c] * f.sVar1) / f.local_20[f.local_34] + 7000;
                if (*(int *)(f.local_28 * 0x606 + f.local_2c * 8 + 0x540 + DAT_00638ba8) < 2000) {
                    *(unsigned int *)(f.local_28 * 0x606 + f.local_2c * 8 + 0x53c + DAT_00638ba8) = 100;
                }
                else {
                    *(int *)(f.local_28 * 0x606 + f.local_2c * 8 + 0x53c + DAT_00638ba8) =
                        *(int *)(f.local_28 * 0x606 + f.local_2c * 8 + 0x540 + DAT_00638ba8) - 2000;
                }
            }
            *(int *)(f.local_28 * 0x606 + f.local_34 * 8 + 0x540 + DAT_00638ba8) =
                (int)*(short *)(f.iVar2 + 0x82);
            *(unsigned int *)(f.local_28 * 0x606 + 0x540 + DAT_00638ba8) = 7000;
            *(unsigned int *)(f.local_28 * 0x606 + 0x53c + DAT_00638ba8) = 0;
        }
    }
function_end:
    ;
}
