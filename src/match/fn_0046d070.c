// MATCH: exact
// Oracle function at virtual address 0x0046d070.

extern int network_mode;
int FUN_0046d250();
int send_packet();

void FUN_0046d070(int param_1, int param_2, int param_3)
{
    char aa[128];
    int pp;

    pp = (int)aa;
    if (network_mode != 0) {
        *(int *)&aa[0] = 0;
        *(int *)&aa[4] = 7;
        *(int *)&aa[8] = param_2;
        *(int *)&aa[12] = param_3;
        pp = FUN_0046d250(&aa[16], param_2, param_3);
    }
    send_packet(0x33, 0, param_1, 0, aa, 0x80);
}
