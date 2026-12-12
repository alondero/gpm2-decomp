// MATCH: exact
// Oracle function at virtual address 0x00508030. Workflow: docs/MATCHING.md

extern unsigned char DAT_0054e7fa;
extern int DAT_0055dbcc;
extern unsigned char DAT_0055dbd0;
extern int DAT_0057b294;
extern int DAT_0057b2e6;
extern int DAT_0057b3c8;
extern int DAT_0057b3cc;
extern unsigned char DAT_00589f00[];
extern unsigned char DAT_0071b940;

void FUN_00508030()
{
    DAT_0057b3c8 = 0xa;
    DAT_0055dbcc = 0xa;
    DAT_0057b3cc = 0;
    DAT_0057b294 = 0;
    DAT_0055dbd0 = 0;
    DAT_0071b940 = 0;
    if ((unsigned char)DAT_00589f00[DAT_0057b2e6 * 34] == 1) {
        DAT_0054e7fa = 1;
    } else {
        DAT_0054e7fa = 0;
    }
}
