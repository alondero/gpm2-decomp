// MATCH: exact
// Oracle function at virtual address 0x0052aa70.

extern int network_player;
extern int network_mode;
extern int DAT_00589fa4;
extern int control_count;
extern int DAT_0071c558;
extern int DAT_0071c55c;
extern int DAT_0071c560;
extern int DAT_0071c564;
int FUN_00407550();
int FUN_0052b340();
int FUN_0052abb0();
void FUN_0044e0e0();
void FUN_0044e240();
void FUN_00450010();
void FUN_0044ead0();

void FUN_0052aa70(int param_1)
{
    FUN_0044e0e0((int)FUN_0052abb0, (int)FUN_0052b340, (int)FUN_00407550);
    FUN_0044e240(param_1, (int)&DAT_0071c558, 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
    FUN_0044e240(2, (int)&DAT_0071c55c, 0x23a, 0x167, 2, 0x6c, 1, 0x13, 0);
    FUN_0044e240(2, (int)&DAT_0071c560, 0x1f4, 0x199, 2, 0x4027, 1, 0xf, 0);
    FUN_0044e240(2, (int)&DAT_0071c564, 0x1ae, 0x199, 2, 0x4025, 1, 0xd, 0);
    if (network_mode != 0 && DAT_00589fa4 != 0xc8 && DAT_00589fa4 != (network_player + 0)) {
        FUN_00450010(control_count - 1);
        FUN_00450010(control_count - 2);
        FUN_00450010(control_count - 3);
        FUN_00450010(control_count - 4);
    }
    FUN_0044ead0(0);
}
