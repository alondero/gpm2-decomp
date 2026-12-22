// MATCH: exact
// Oracle function at virtual address 0x00489940.

extern unsigned int DAT_00638ba8;
unsigned int FUN_00489a20(int param_1);

void FUN_00489940(int param_1)
{
    *(unsigned char *)(param_1 * 0x606 - -0x7f + DAT_00638ba8) = FUN_00489a20(param_1);
    if ((int)*(char *)(param_1 * 0x606 - -0x7f + DAT_00638ba8) <
        (int)((unsigned int)*(unsigned char *)(param_1 * 0x606 - -0x510 + DAT_00638ba8) +
        (int)*(char *)(param_1 * 0x606 - -0x7e + DAT_00638ba8))) {
        *(unsigned char *)(param_1 * 0x606 - -0x7e + DAT_00638ba8) =
            *(unsigned char *)(param_1 * 0x606 - -0x7f + DAT_00638ba8);
        *(unsigned char *)(param_1 * 0x606 - -0x510 + DAT_00638ba8) = 0;
    }
}
