// MATCH: exact
// Oracle function at virtual address 0x004d15d0.

extern unsigned char DAT_0069f62a;
unsigned int FUN_004d14f0(int param_1);

void FUN_004d15d0(int param_1)
{
    if (FUN_004d14f0(param_1) != 0) {
        *(unsigned short *)(&DAT_0069f62a + param_1 * 0xe78) = 0x15e;
    }
    else {
        *(unsigned short *)(&DAT_0069f62a + param_1 * 0xe78) = 0;
    }
}
