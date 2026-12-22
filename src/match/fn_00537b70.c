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
    int i;
    struct pair {
        int zz;
        int i;
    } pp;

    if (0) {
        if (network_player != 0) {
            goto done;
        }
        for (i = 0; DAT_0054cb58[0] > i; i++) {
            if (DAT_00548900[i] != 0) {
                pp.zz = i;
                for (pp.i = i + 1; pp.i < DAT_0054cb58[0]; pp.i++) {
                    if (DAT_00548900[0 + (i * 1)] == DAT_00548900[pp.i]) {
                        DAT_00548900[pp.zz] = 0;
                        pp.zz = pp.i;
                    }
                }
            }
        }
        for (i = 0; DAT_0054cb58[0] > i; i++) {
            if (DAT_00548900[i] == 0) {
                for (pp.i = i; pp.i < DAT_0054cb58[0]; pp.i++) {
                    DAT_005498f0[pp.i] = DAT_005498f0[pp.i + 1];
                    DAT_00548900[pp.i] = DAT_00548900[pp.i + 1];
                    DAT_0054a8a0[pp.i] = DAT_0054a8a0[pp.i + 1];
                    DAT_0054bb60[pp.i] = DAT_0054bb60[pp.i + 1];
                    DAT_0054cf90[pp.i] = DAT_0054cf90[pp.i + 1];
                }
                i--;
                DAT_0054cb58[0]--;
            }
        }
    done:;
    }
}
