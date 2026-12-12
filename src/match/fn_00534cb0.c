// MATCH: exact
// Oracle function at virtual address 0x00534cb0. Workflow: docs/MATCHING.md

extern int DAT_0054cb58[];
extern int DAT_005498d8;
extern int DAT_00548900[];
extern int DAT_00548904[];
extern int DAT_0054cf90[];
extern int DAT_0054cf94[];
extern int DAT_0054bb60[];
extern int DAT_0054bb64[];
extern int DAT_0054a8a0[];
extern int DAT_0054a8a4[];
extern unsigned char DAT_0071c800;
extern int DAT_0054cca4;
extern int DAT_005498e4;
extern int DAT_0071c8dc;
void FUN_00535420();
int FUN_0050a9b0();
void FUN_00537b30();
void FUN_00537b70();
void FUN_00535470();

void FUN_00534cb0(int param_1)
{
    int ii;

    FUN_00535420();
    if (FUN_0050a9b0(param_1) == 0) {
        return;
    }
    if (DAT_0054cb58[0] != 0) {
        FUN_00537b30(DAT_00548900[DAT_005498d8]);
        DAT_0054cb58[0]--;
        for (ii = 0; ii < (DAT_0054cb58[0] + 0); ii++) {
            DAT_00548900[ii] = DAT_00548904[ii];
            DAT_0054cf90[ii] = DAT_0054cf94[ii];
            DAT_0054bb60[ii] = DAT_0054bb64[ii];
            DAT_0054a8a0[ii] = DAT_0054a8a4[ii];
        }
        DAT_00548900[DAT_0054cb58[0]] = 0;
    }
    FUN_00537b70();
    if (DAT_00548900[DAT_005498d8] != 0) {
        DAT_0071c800 = 1;
        FUN_00535470(DAT_0071c8dc, DAT_005498e4, DAT_0054cca4);
    } else {
        DAT_0071c800 = 1;
    }
}
