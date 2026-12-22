// MATCH: exact
// Oracle function at virtual address 0x004f5540.

extern unsigned int DAT_006e932c;
extern unsigned int DAT_00713d40;
extern unsigned int DAT_0071b324;
extern unsigned int DAT_0071b33c;
int FUN_004f56e0(int param_1);
int FUN_004f7d80(int param_1, unsigned int param_2);

void FUN_004f5540(void)
{
    int local_8;

    for (local_8 = 1, DAT_0071b324 = DAT_0071b33c; local_8 < 7; local_8 = local_8 + 1) {
        FUN_004f56e0(local_8);
    }
    if (DAT_00713d40 == DAT_006e932c) {
        FUN_004f7d80(0, DAT_006e932c);
    }
}
