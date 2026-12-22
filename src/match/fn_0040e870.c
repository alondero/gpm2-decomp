// MATCH: exact
// Oracle function at virtual address 0x0040e870.

extern unsigned short game_options;
extern unsigned int panel_control;
extern unsigned int _DAT_00716122;
extern unsigned int _DAT_00716126;
extern unsigned int _DAT_0071612a;
extern unsigned int _DAT_0071612e;
int close_panel(unsigned char param_1);
int FUN_00523390(void);
int FUN_005270a0(void);

void FUN_0040e870(void)
{
    switch(panel_control) {
    case 0:
        game_options = game_options | 8;
        _DAT_00716122 = 0;
        _DAT_00716126 = 0;
        _DAT_0071612a = 0;
        _DAT_0071612e = 0;
        break;
    case 1:
        game_options = game_options & 0xfff7;
        break;
    }
    close_panel(0);
    FUN_00523390();
    FUN_005270a0();
}
