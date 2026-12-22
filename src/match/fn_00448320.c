// MATCH: exact
// Oracle function at virtual address 0x00448320.

extern char DAT_006dd500[];
extern int panel_control;
extern char DAT_00716258;
extern char DAT_00716259;
extern char DAT_0071625a;
extern int FUN_00406770();
extern int FUN_00406e20();
extern int FUN_0040b0a0();
extern int FUN_00448530();
extern int FUN_00450160();
extern int FUN_00450270();
extern int atoi();

void FUN_00448320(void)
{
    switch (panel_control) {
    case 0:
        FUN_00406e20(4);
        FUN_00448530();
        FUN_0040b0a0();
        return;
    case 1:
        if ((char)atoi((int)(DAT_006dd500 + 0x96)) > 1) {
            DAT_00716258 = atoi((int)(DAT_006dd500 + 0x96));
        }
        else {
            DAT_00716258 = 1;
        }
        DAT_00716259 = 0;
        FUN_00450270(3, 0);
        FUN_00406770(0);
        return;
    case 2:
        DAT_00716259 = 0;
        DAT_00716258 = 0;
        FUN_00450160(3, 0);
        FUN_00406770(0);
        return;
    case 3:
        if ((char)atoi((int)(DAT_006dd500 + 0x96)) > 1) {
            DAT_00716258 = atoi((int)(DAT_006dd500 + 0x96));
        }
        else {
            DAT_00716258 = 1;
        }
        return;
    case 4:
        if ((char)atoi((int)(DAT_006dd500 + 0x12c)) > 1) {
            DAT_0071625a = atoi((int)(DAT_006dd500 + 0x12c));
        }
        else {
            DAT_0071625a = 1;
        }
        FUN_00450270(6, 0);
        FUN_00406770(0);
        return;
    case 5:
        DAT_0071625a = 0;
        FUN_00450160(6, 0);
        FUN_00406770(0);
        return;
    case 6:
        if ((char)atoi((int)(DAT_006dd500 + 0x12c)) > 1) {
            DAT_0071625a = atoi((int)(DAT_006dd500 + 0x12c));
        }
        else {
            DAT_0071625a = 1;
        }
        return;
    }
}
