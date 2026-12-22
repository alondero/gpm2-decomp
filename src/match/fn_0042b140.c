// MATCH: exact
// Oracle function at virtual address 0x0042b140.

extern unsigned char DAT_006adb29;
unsigned char * FUN_0042aef0(int param_1, int param_2);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);

unsigned int FUN_0042b140(unsigned int param_1, unsigned int param_2)
{
    int row;
    int info;

    row = FUN_004417d0(param_1, param_2) - 1;
    info = FUN_0042aef0(param_1, param_2);
    if ((unsigned int)(unsigned char)*(char *)(info + 0x30) != 0) {
        if (row >= 0) {
            if ((int)(unsigned char)(&DAT_006adb29)[row * 0xae] >= (int)*(short *)(info + 0x32)) {
                return 0;
            }
        }
    }
    return 1;
}
