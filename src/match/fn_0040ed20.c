// MATCH: exact
// Oracle function at virtual address 0x0040ed20.

extern unsigned char DAT_0069c880;
extern unsigned char DAT_006b9558;
extern unsigned char DAT_006ba680;
extern unsigned char DAT_006ba681;
extern unsigned char DAT_006ba6f1;

void FUN_0040ed20(void)
{
    struct frame {
        unsigned int local_40;
        unsigned int local_3c;
        unsigned char auStack_38 [48];
        int local_8;
    } f;

    f.local_8 = 0;
    DAT_006b9558 = 0;
    DAT_006ba6f1 = 0;
    for (f.local_40 = 0; (int)f.local_40 < 10; f.local_40 = f.local_40 + 1) {
        if (*(unsigned short *)(&DAT_0069c880 + f.local_40 * 4) != 0xfa) {
            (&DAT_006ba680)[f.local_8 * 2] = (&DAT_0069c880)[f.local_40 * 4];
            (&DAT_006ba681)[f.local_8 * 2] = 1;
            f.local_8 = f.local_8 + 1;
            DAT_006ba6f1++;
        }
    }
    for (f.local_40 = 0; (int)f.local_40 < 0x30; f.local_40 = f.local_40 + 1) {
        f.local_3c = 0;
        for (; (int)(unsigned int)DAT_006ba6f1 > (int)f.local_3c; f.local_3c = f.local_3c + 1) {
            if ((unsigned int)(unsigned char)(&DAT_006ba680)[f.local_3c * 2] == f.local_40) {
                break;
            }
        }
        if (DAT_006ba6f1 == f.local_3c) {
            f.auStack_38[DAT_006b9558] = (unsigned char)f.local_40;
            DAT_006b9558++;
        }
    }
    for (f.local_40 = 0; (int)f.local_40 < (int)(unsigned int)DAT_006b9558; f.local_40 = f.local_40 + 1) {
        (&DAT_006ba680)[f.local_8 * 2] = f.auStack_38[f.local_40];
        (&DAT_006ba681)[f.local_8 * 2] = 0;
        f.local_8 = f.local_8 + 1;
    }
}
