// MATCH: exact
// Oracle function at virtual address 0x0050b040. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern unsigned short DAT_0066e508;
extern char DAT_0067db2b;
int FUN_00506c40();

void FUN_0050b040(int param_1)
{
    int pp;

    if (DAT_0057b2ee != 0 && DAT_0057b2e6 == 0 && DAT_0067db2b != param_1 && (DAT_0066e508 & 8) == 0) {
        pp = param_1;
        FUN_00506c40(0x88, 0, 0xfe, 0, &pp, 4);
    }
    DAT_0067db2b = param_1;
}
