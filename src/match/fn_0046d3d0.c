// MATCH: exact
// Oracle function at virtual address 0x0046d3d0.

extern int DAT_0057b2ee;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern short DAT_006dc7e0;
extern unsigned char DAT_006b4809;
int FUN_004555a0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0046d070(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0046d490(int param_1, int param_2);
int FUN_0046edc0(int param_1, int param_2, int param_3);
unsigned int FUN_004c17b0(int param_1, int param_2);

void FUN_0046d3d0(char param_1, unsigned char param_2)
{
    if (param_1 != -1) {
        if (FUN_004c17b0((int)DAT_006dc7e0, 10) != 0) {
            *(char *)((unsigned int)(param_2 - 0x10) + (DAT_0069c994 * 0x1b0 + 0) + DAT_0069c998 * 0x90 + (int)&DAT_006b4809) = param_1;
            FUN_0046d490(param_2 - 0x10, 1);
            FUN_004555a0(0x56, 0x3a, 1);
            FUN_0046edc0(DAT_0069c994, DAT_0069c998, 5);
            if (DAT_0057b2ee != 0) {
                FUN_0046d070(0xfe, DAT_0069c994, DAT_0069c998);
            }
        }
    }
}
