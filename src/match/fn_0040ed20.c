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
        unsigned int i;
        unsigned int j;
        unsigned char auStack_38 [48];
        int count;
    } f;

    f.count = 0;
    DAT_006b9558 = 0;
    DAT_006ba6f1 = 0;
    for (f.i = 0; (int)f.i < 10; f.i = f.i + 1) {
        if (*(unsigned short *)(&DAT_0069c880 + f.i * 4) != 0xfa) {
            (&DAT_006ba680)[f.count * 2] = (&DAT_0069c880)[f.i * 4];
            (&DAT_006ba681)[f.count * 2] = 1;
            f.count = f.count + 1;
            DAT_006ba6f1++;
        }
    }
    for (f.i = 0; (int)f.i < 0x30; f.i = f.i + 1) {
        f.j = 0;
        for (; (int)(unsigned int)DAT_006ba6f1 > (int)f.j; f.j = f.j + 1) {
            if ((unsigned int)(unsigned char)(&DAT_006ba680)[f.j * 2] == f.i) {
                break;
            }
        }
        if (DAT_006ba6f1 == f.j) {
            f.auStack_38[DAT_006b9558] = (unsigned char)f.i;
            DAT_006b9558++;
        }
    }
    for (f.i = 0; (int)f.i < (int)(unsigned int)DAT_006b9558; f.i = f.i + 1) {
        (&DAT_006ba680)[f.count * 2] = f.auStack_38[f.i];
        (&DAT_006ba681)[f.count * 2] = 0;
        f.count = f.count + 1;
    }
}
