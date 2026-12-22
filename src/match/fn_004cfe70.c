// MATCH: exact
// Oracle function at virtual address 0x004cfe70.

extern unsigned char DAT_005ca094;
extern unsigned char DAT_005ca180;
extern unsigned char DAT_005ca184;
extern unsigned char DAT_005ca188;
extern short player_team;
extern unsigned int panel_control;
int FUN_00406e20(unsigned char param_1);
int FUN_00419450(int param_1, int param_2, unsigned char param_3);
int FUN_00426e40(unsigned int param_1, int param_2);
int FUN_004c3df0(void);
int FUN_004cf780(void);

void FUN_004cfe70(void)
{
    if (panel_control == 0) {
        FUN_00406e20(4);
        if ((&DAT_005ca180)[(unsigned int)DAT_005ca094 * 0x2c] == 17) {
            FUN_00419450((int)player_team, *(unsigned int *)(&DAT_005ca184 + (unsigned int)DAT_005ca094 * 0x2c),
                *(unsigned int *)(&DAT_005ca188 + (unsigned int)DAT_005ca094 * 0x2c));
        }
        else {
            FUN_00426e40((unsigned char)(&DAT_005ca180)[(unsigned int)DAT_005ca094 * 0x2c] - 9, (int)player_team);
        }
        FUN_004c3df0();
    }
    else {
        FUN_004cf780();
    }
}
