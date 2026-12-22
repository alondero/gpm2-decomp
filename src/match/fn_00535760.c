// MATCH: exact
// Oracle function at virtual address 0x00535760.

extern int network_player;
extern int DAT_0054cb58;
extern int DAT_00548900[];
extern int DAT_005498f0[];
extern int DAT_0054a8a0[];
extern int DAT_0054cf90[];
extern int DAT_0054bb60[];
int FUN_00535b30();

int FUN_00535760(int param_1, int param_2, int param_3, int param_4)
{
    int i;
    int jj;

    if (network_player != 0) {
        return 0;
    }
    for (i = 0; (i + 0) < DAT_0054cb58; i++) {
        jj = DAT_00548900[i];
        if (DAT_005498f0[i] != param_2) {
            goto next;
        }
        if (DAT_0054a8a0[i] == param_1) {
            DAT_00548900[i] = FUN_00535b30(i);
            if (DAT_00548900[i] != 0) {
                DAT_0054cf90[i] = param_4;
                DAT_0054bb60[i] = param_3;
                DAT_0054a8a0[i] = param_1;
                DAT_005498f0[i] = param_2;
            } else {
                DAT_00548900[i] = jj;
                return 0;
            }
            return 1;
        }
    next:
        goto after;
    after:
        ;
    }
    return 0;
}
