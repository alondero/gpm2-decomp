// MATCH: exact
// Oracle function at virtual address 0x00537b70.

extern int network_player;
extern int DAT_0054cb58[];
extern int DAT_00548900[];
extern int DAT_005498f0[];
extern int DAT_0054a8a0[];
extern int DAT_0054bb60[];
extern int DAT_0054cf90[];

void FUN_00537b70(void)
{
    int ii;
    struct pair {
        int zz;
        int aa;
    } pp;

    if (0) {
        if (network_player != 0) {
            goto done;
        }
        for (ii = 0; DAT_0054cb58[0] > ii; ii++) {
            if (DAT_00548900[ii] != 0) {
                pp.zz = ii;
                for (pp.aa = ii + 1; pp.aa < DAT_0054cb58[0]; pp.aa++) {
                    if (DAT_00548900[0 + (ii * 1)] == DAT_00548900[pp.aa]) {
                        DAT_00548900[pp.zz] = 0;
                        pp.zz = pp.aa;
                    }
                }
            }
        }
        for (ii = 0; DAT_0054cb58[0] > ii; ii++) {
            if (DAT_00548900[ii] == 0) {
                for (pp.aa = ii; pp.aa < DAT_0054cb58[0]; pp.aa++) {
                    DAT_005498f0[pp.aa] = DAT_005498f0[pp.aa + 1];
                    DAT_00548900[pp.aa] = DAT_00548900[pp.aa + 1];
                    DAT_0054a8a0[pp.aa] = DAT_0054a8a0[pp.aa + 1];
                    DAT_0054bb60[pp.aa] = DAT_0054bb60[pp.aa + 1];
                    DAT_0054cf90[pp.aa] = DAT_0054cf90[pp.aa + 1];
                }
                ii--;
                DAT_0054cb58[0]--;
            }
        }
    done:;
    }
}
