// MATCH: exact
// Oracle function at virtual address 0x005093e0. Workflow: docs/MATCHING.md

extern char DAT_0054e7fa;
extern int DAT_0055dbcc;
extern int DAT_0057b2e6;
extern int DAT_0057b3c8;
extern int DAT_0057b3cc;
extern int DAT_0071b998;
extern int DAT_0071b99c;
void FUN_00509060();
void FUN_0050a530();

void FUN_005093e0(void)
{
    int pp;

    pp = DAT_0055dbcc;
    if (DAT_0071b998 > 0) {
        DAT_0071b998++;
        if (DAT_0071b998 > 0xd3) {
            if (DAT_0057b2e6 == 0) {
                FUN_0050a530(3);
            } else {
                FUN_0050a530(1);
            }
            return;
        }
        if (DAT_0071b99c > 0) {
            DAT_0071b99c++;
            if (DAT_0071b99c > 0x33) {
                FUN_0050a530(2);
            }
        }
    }
    if (DAT_0054e7fa == 0) {
        return;
    }
    if (DAT_0057b2e6 == 0) {
        pp = DAT_0057b3c8;
    }
    DAT_0057b3cc++;
    if (DAT_0057b3cc > pp) {
        FUN_00509060(1,0);
    }
}
