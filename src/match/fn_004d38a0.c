// MATCH: exact
// Oracle function at virtual address 0x004d38a0.

extern unsigned int DAT_0069c994;
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_004d38a0(int param_1, int param_2)
{
    int val;

    switch (DAT_0069c994) {
    case 3:
        if (param_1 == 10) {
            val = 0x12;
        }
        else {
            val = 9;
        }
        break;
    case 4:
        val = 0x14;
        break;
    case 2:
        val = 0;
        break;
    }
    if (param_2 != 0) {
        FUN_0044d6a0(0x172, param_1 * 0x14 + 0x50, 100, 0x10);
    }
}
