// MATCH: exact
// Oracle function at virtual address 0x00507cc0.

extern int DAT_0058abe0;
extern unsigned char session_type;
extern int DAT_00695f00;
extern char ui_mode;
int FUN_00481250();
int FUN_0052c400();
void FUN_00507e90();
int FUN_00507d60();

int FUN_00507cc0(int param_1, int param_2, int param_3)
{
    FUN_00507e90();
    if (ui_mode == 0xa) {
        return 0;
    }
    if (session_type != 0) {
        if (DAT_00695f00 == (int)FUN_0052c400 || DAT_0058abe0 == (int)FUN_0052c400 ||
            DAT_00695f00 == (int)FUN_00481250 || DAT_0058abe0 == (int)FUN_00481250) {
        } else {
            return 0;
        }
    }
    FUN_00507d60(param_1, param_2, param_3);
}
