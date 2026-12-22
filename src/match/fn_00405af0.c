// MATCH: exact
// Oracle function at virtual address 0x00405af0.

extern char ui_mode;
void FUN_0044ead0();

void FUN_00405af0(int param_1)
{
    int aa;

    aa = ui_mode;
    ui_mode = 0xb;
    FUN_0044ead0(param_1);
    ui_mode = aa;
}
