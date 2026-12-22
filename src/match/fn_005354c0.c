// MATCH: exact
// Oracle function at virtual address 0x005354c0.

extern int DAT_005498e4;
extern int packet_topic;
extern unsigned char DAT_0071c800;
extern int dde_instance;
void FUN_00535470(int param_1, int param_2, int param_3);
void FUN_00535510();

void FUN_005354c0(int param_1, int param_2, int param_3)
{
    FUN_00535510(param_1, param_2, param_3);
    if (DAT_0071c800 != 0) {
        FUN_00535470(dde_instance, DAT_005498e4, packet_topic);
    }
}
