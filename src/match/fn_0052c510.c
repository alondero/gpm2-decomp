// MATCH: exact
// Oracle function at virtual address 0x0052c510. Workflow: docs/MATCHING.md

extern int DAT_0058ac3c[];
extern int DAT_0058ac40[];
extern int DAT_00692f90[];
extern int DAT_00692f94[];
extern int DAT_00695f00;
void FUN_00481250();
int FUN_0044ff50();
int FUN_0052c4f0();
void FUN_0044eb90();

void FUN_0052c510(int apply,unsigned int flags)
{
    struct {
        int slot;
        int pair;
    } s;

    if (DAT_00695f00 == (int)FUN_00481250) {
        s.slot = FUN_0044ff50(0x1f);
    } else {
        s.slot = FUN_0044ff50(0x25);
    }
    if (s.slot != -1) {
        s.pair = FUN_0052c4f0();
        DAT_00692f90[s.slot * 16] = s.pair - 1;
        DAT_00692f94[s.slot * 16] = s.pair;
        DAT_0058ac3c[s.slot * 16] = DAT_00692f90[s.slot * 16];
        DAT_0058ac40[s.slot * 16] = DAT_00692f94[s.slot * 16];
        if (apply != 0) {
            FUN_0044eb90(s.slot,flags < 1 ? 4 : 0);
        }
    }
}
