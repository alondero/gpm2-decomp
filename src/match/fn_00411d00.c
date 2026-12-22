// MATCH: exact
// Oracle function at virtual address 0x00411d00.

extern unsigned int DAT_0058aa10;
extern unsigned char DAT_006b7610;
unsigned int FUN_00412380(unsigned char *param_1, unsigned char *param_2, int param_3, int param_4, int param_5, unsigned int param_6);

void FUN_00411d00(void)
{
    FUN_00412380(DAT_0058aa10, &(&DAT_006b7610)[0x80], 0, 0x280, 0x15, 0);
}
