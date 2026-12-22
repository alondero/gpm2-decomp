// MATCH: exact
// Oracle function at virtual address 0x00535a00.

extern int DAT_00548900[];
extern int DAT_005498f0[];
extern int DAT_0054a8a0[];
extern int DAT_0054bb60[];
extern int DAT_0054cb58;
extern int DAT_0054cf90[];
extern int network_mode;
void FUN_0050a3d0();
int FUN_00535870();
void FUN_00537b70();

void FUN_00535a00(void)
{
    int p;
    int mm;
    int i;

    if (network_mode != 0) {
        if (network_mode == 0x63 || network_mode == 1) {
            FUN_0050a3d0();
        }
    } else {
        return;
    }
    for (i = 0; DAT_0054cb58 > (i + 0); i++) {
        mm = DAT_005498f0[i];
        if (FUN_00535870(mm) != 0) {
        } else {
            DAT_0054cb58--;
            for (p = i; DAT_0054cb58 > (p + 0); p++) {
                DAT_005498f0[p] = DAT_005498f0[p + 1];
                DAT_00548900[p] = DAT_00548900[p + 1];
                DAT_0054a8a0[p] = DAT_0054a8a0[p + 1];
                DAT_0054bb60[p] = DAT_0054bb60[p + 1];
                DAT_0054cf90[p] = DAT_0054cf90[p + 1];
            }
            DAT_00548900[DAT_0054cb58] = 0;
            i--;
        }
    }
    FUN_00537b70();
}
