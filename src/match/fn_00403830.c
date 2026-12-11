// MATCH: exact
// Oracle function at virtual address 0x00403830. Workflow: docs/MATCHING.md

extern char DAT_006dbc60[];
int FUN_004039a0();
int _ltoa();

void FUN_00403830(int param_1, int param_2, int param_3, int param_4)
{
    char pp;
    char *mm;
    int ii;

    _ltoa(param_1, DAT_006dbc60, 0xa);
    mm = DAT_006dbc60;
    for (ii = 0; ii < 0x11; ii++) {
        if (*mm == 0) {
            break;
        }
        mm++;
    }
    pp = (char)((ii - 1) / 3);
    if (pp > 0) {
        DAT_006dbc60[ii + pp] = 0;
        while (pp > 0) {
            ii--;
            DAT_006dbc60[ii + pp] = DAT_006dbc60[ii];
            ii--;
            DAT_006dbc60[ii + pp] = DAT_006dbc60[ii];
            ii--;
            DAT_006dbc60[ii + pp] = DAT_006dbc60[ii];
            pp--;
            DAT_006dbc60[ii + pp] = 0x2c;
        }
    }
    FUN_004039a0(DAT_006dbc60, param_2, param_3, param_4);
    return;
}
