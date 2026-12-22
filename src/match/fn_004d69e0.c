// MATCH: exact
// Oracle function at virtual address 0x004d69e0.

extern int network_players;
extern int DAT_005c9490;
extern char DAT_005c94a0;
extern char DAT_005c94a4;
extern int DAT_00695f00;
int FUN_0044ead0(unsigned int param_1);
int FUN_004d6290(void);
int FUN_004d62f0(void);
int FUN_004d6460(int param_1, int param_2);
int FUN_004d64d0(int param_1, unsigned char param_2);
int FUN_004d6600(void);
int FUN_004d66d0(int param_1, unsigned int param_2);
int FUN_004d6d80(void);
int memcpy();

void FUN_004d69e0(int *param_1)
{
    int value;

    if (*param_1 == 1) {
        param_1 = param_1 + 1;
        value = *param_1;
        param_1 = param_1 + 1;
        FUN_004d6460(value, 1);
        *(int *)(&DAT_005c94a0 + value * 0xc) = *param_1;
        param_1 = param_1 + 1;
        *(int *)(&DAT_005c94a4 + value * 0xc) = *param_1;
        param_1 = param_1 + 1;
        for (value = 0; (network_players + 0) > value; value = value + 1) {
            FUN_004d64d0(value, 1);
        }
        FUN_004d6d80();
    }
    else if (*param_1 == 2) {
        param_1 = param_1 + 1;
        DAT_005c9490 = *param_1;
        param_1 = param_1 + 1;
        memcpy(&DAT_005c94a0, param_1, 0x30);
        if (DAT_00695f00 == FUN_004d62f0) {
            FUN_0044ead0(0);
        }
        else {
            FUN_004d6290();
        }
    }
    else if (*param_1 == 3) {
        param_1 = param_1 + 1;
        value = *param_1;
        param_1 = param_1 + 1;
        FUN_004d66d0(value, *param_1);
    }
    else if (*param_1 == 4) {
        FUN_004d6600();
    }
}
