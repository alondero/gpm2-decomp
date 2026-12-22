// MATCH: exact
// Oracle function at virtual address 0x0040ed20.

extern unsigned char DAT_0069c880;
extern unsigned char DAT_006b9558;
extern unsigned char DAT_006ba680;
extern unsigned char DAT_006ba681;
extern unsigned char DAT_006ba6f1;

void FUN_0040ed20(void)
{
    int this_count;
    unsigned char the_auStack[48];
    unsigned int i;
    unsigned int j;

    this_count = 0;
    DAT_006b9558 = 0;
    DAT_006ba6f1 = 0;
    for (j = 0; (int)j < 10; j = j + 1) {
        if (*(unsigned short *)(&DAT_0069c880 + j * 4) != 0xfa) {
            (&DAT_006ba680)[this_count * 2] = (&DAT_0069c880)[j * 4];
            (&DAT_006ba681)[this_count * 2] = 1;
            this_count = this_count + 1;
            DAT_006ba6f1++;
        }
    }
    for (j = 0; (int)j < 0x30; j = j + 1) {
        i = 0;
        for (; (int)(unsigned int)DAT_006ba6f1 > (int)i; i = i + 1) {
            if ((unsigned int)(unsigned char)(&DAT_006ba680)[i * 2] == j) {
                break;
            }
        }
        if (DAT_006ba6f1 == i) {
            the_auStack[DAT_006b9558] = (unsigned char)j;
            DAT_006b9558++;
        }
    }
    for (j = 0; (int)j < (int)(unsigned int)DAT_006b9558; j = j + 1) {
        (&DAT_006ba680)[this_count * 2] = the_auStack[j];
        (&DAT_006ba681)[this_count * 2] = 0;
        this_count = this_count + 1;
    }
}
