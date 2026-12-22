// MATCH: exact
// Oracle function at virtual address 0x004f7070.

extern int DAT_005b0138;
extern int DAT_005b01f8;
extern int DAT_005b0200;
extern int DAT_00638ba8;
extern short DAT_00645ddc;
extern short DAT_006811a0;
extern short DAT_006811a2;
extern short DAT_006811a4;
extern unsigned short DAT_0068ec6a;
extern unsigned short DAT_0068ec6c;
int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_004f7070(unsigned int param_1, int param_2)
{
    int local_c;
    int local_8;

    if ((((*(short *)(param_1 * 0x606 - -6 + DAT_00638ba8) != 0x87) &&
        (*(short *)(param_1 * 0x606 - -6 + DAT_00638ba8) != 0x82)) &&
        (*(short *)(param_1 * 0x606 - -6 + DAT_00638ba8) != 0x8d)) &&
        (*(short *)(param_1 * 0x606 - -6 + DAT_00638ba8) != 0x8e)) {
        if (((*(short *)(param_1 * 0x606 - -6 + DAT_00638ba8) == 0x84) ||
            (*(short *)(param_1 * 0x606 - -6 + DAT_00638ba8) == 0x86)) ||
            (*(short *)(param_1 * 0x606 - -6 + DAT_00638ba8) == 0x85)) {
            local_8 = ((short)(&DAT_0068ec6a)[*(short *)(param_1 * 0x606 - -0x578 + DAT_00638ba8) * 7] *
                0x10b) / 0x280 + 0x18;
            local_c = ((short)(&DAT_0068ec6c)[*(short *)(param_1 * 0x606 - -0x578 + DAT_00638ba8) * 7] *
                0x93) / 0x1cc + 0x23;
        }
        else {
            if ((((int)*(short *)(param_1 * 0x606 - -4 + DAT_00638ba8) >> 1) + 0xc >= (int)DAT_006811a0)
                || (*(short *)(param_1 * 0x606 - -4 + DAT_00638ba8) < 0xc)) {
                local_8 = (DAT_006811a2 * 0x10b) / 0x280 + 0x18;
                local_c = (DAT_006811a4 * 0x93) / 0x1cc + 0x23;
            }
            else {
                local_8 = (*(short *)((int)&DAT_006811a2 +
                    ((int)*(short *)(param_1 * 0x606 - -4 + DAT_00638ba8) >> 1) * 0xe)
                    * 0x10b) / 0x280 + 0x18;
                local_c = (*(short *)((int)&DAT_006811a4 +
                    ((int)*(short *)(param_1 * 0x606 - -4 + DAT_00638ba8) >> 1) * 0xe)
                    * 0x93) / 0x1cc + 0x23;
            }
        }
        if (DAT_005b01f8 != 0) {
            FUN_0049d850(DAT_005b0200 - 0xe, DAT_005b0138 - 0xe, 0x1c, 0x1c);
        }
        if (param_2 == 0) {
            DAT_00645ddc = 0xdc;
            FUN_00405530(local_8 - 4, local_c - 4, local_8 + 4, local_c + 4, DAT_00645ddc);
            FUN_00405530(local_8 + 4, local_c - 4, local_8 - 4, local_c + 4, (int)DAT_00645ddc);
            local_8 = local_8 - 1;
            FUN_00405530(local_8 - 4, local_c - 4, local_8 + 4, local_c + 4, (int)DAT_00645ddc);
            FUN_00405530(local_8 + 4, local_c - 4, local_8 - 4, local_c + 4, (int)DAT_00645ddc);
            DAT_005b0200 = local_8;
            DAT_005b0138 = local_c;
            DAT_005b01f8 = 1;
        }
    }
}
