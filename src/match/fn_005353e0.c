// MATCH: exact
// Oracle function at virtual address 0x005353e0.

extern int DAT_0054cb58;
extern char DAT_0071c800;
int sprintf();
void log_network_text();

void __stdcall FUN_005353e0(int param_1, int param_2, int param_3, int param_4)
{
    char aa[100];

    sprintf(aa, "q_dde_ptr = %d", DAT_0054cb58);
    log_network_text(aa);
    DAT_0071c800 = 1;
}
