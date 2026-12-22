// MATCH: exact
// Oracle function at virtual address 0x004a9310.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern char DAT_00645fca;
extern char DAT_0066d3b6;
extern short DAT_0066d40a;
extern unsigned short DAT_0066e508;
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);
unsigned int FUN_0051ef20(int param_1);
int FUN_005329d0(int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);

void FUN_004a9310(void)
{
    struct frame {
        int local_34;
        unsigned char count;
        unsigned char values [39];
        unsigned char *ptr;
    } f;

    f.ptr = f.values;
    if ((((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) && ((DAT_0057b2ee == 99 || (DAT_0057b2ee == 1)))
        ) && (DAT_0066d40a == 0)) {
        f.count = 0;
        for (f.local_34 = 0; f.local_34 < 0x27; f.local_34 = f.local_34 + 1) {
            if (FUN_0051ef20(f.local_34) != 0) {
                *f.ptr = (unsigned char)f.local_34;
                f.ptr = f.ptr + 1;
                f.count++;
            }
        }
        FUN_00506c40(0x61, 0, 0xfd, 0, &f.count, (int)f.ptr - (int)&f.count);
    }
    if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) && ((DAT_0066e508 & 8) == 0)) {
        FUN_005329d0(1, 0, 0x66, (int)DAT_0066d3b6, (int)DAT_00645fca);
    }
}
