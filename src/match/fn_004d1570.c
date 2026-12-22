// MATCH: exact
// Oracle function at virtual address 0x004d1570.

extern unsigned char DAT_0069f62c;
unsigned int FUN_004d14f0(int param_1);

void FUN_004d1570(int param_1)
{
    if (FUN_004d14f0(param_1) != 0) {
        *(unsigned short *)(&DAT_0069f62c + param_1 * 0xe78) = 200;
    }
    else {
        *(unsigned short *)(&DAT_0069f62c + param_1 * 0xe78) = 0;
    }
}
