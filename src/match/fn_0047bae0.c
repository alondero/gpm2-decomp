// MATCH: exact
// Oracle function at virtual address 0x0047bae0.

extern unsigned char DAT_006b2e34;
extern unsigned char DAT_006b2e36;

int FUN_0047bae0(int param_1)
{
    int i;
    int result;

    for (i = 0, result = 0; i < 0x1a; i = i + 1) {
        if (*(short *)(&DAT_006b2e34 + i * 0x1a) == param_1) {
            result = result + *(int *)(&DAT_006b2e36 + i * 0x1a);
        }
    }
    return result;
}
