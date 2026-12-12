// MATCH: exact
// Oracle function at virtual address 0x00507950. Workflow: docs/MATCHING.md

extern unsigned char DAT_0055dbd0;
int FUN_00509060();
int _stricmp();

void __fastcall FUN_00507950(char *param_1)
{
    int pp;

    pp = 0;
    if (_stricmp(param_1, "GetPad: timeout on ZPAD") == 0) {
        DAT_0055dbd0++;
        if (DAT_0055dbd0 >= 3) {
            FUN_00509060(4, 0);
        }
    }
}
