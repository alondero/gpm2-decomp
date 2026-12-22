// MATCH: exact
// Oracle function at virtual address 0x004f55b0.

extern unsigned char DAT_0071b320;
extern unsigned int DAT_0071b324;
int activate_window(int param_1);
int FUN_004f5610(int param_1);

void FUN_004f55b0(void)
{
    int local_8;

    local_8 = 1;
    if (DAT_0071b320 != 0) {
        for (; local_8 < 7; local_8 = local_8 + 1) {
            FUN_004f5610(local_8);
        }
    }
    activate_window(DAT_0071b324);
}
