// MATCH: exact
// Oracle function at virtual address 0x0043bcf0.

extern unsigned short DAT_0066d40a;
extern unsigned char session_type;
extern unsigned char DAT_00697439;
extern unsigned short DAT_00716250;
extern unsigned char DAT_00717040;
extern unsigned int active_control;
extern unsigned short _DAT_00716252;
extern unsigned short _DAT_00716254;
int show_main_page(void);
int FUN_004499a0(unsigned int param_1);
int FUN_004ac150(int param_1, char *param_2);
int play_commentary();

void FUN_0043bcf0(void)
{
    _DAT_00716254 = 10;
    switch(active_control) {
    case 1:
        DAT_00716250 = 0;
        _DAT_00716252 = 0x1a;
        _DAT_00716254 = 10;
        FUN_004499a0(0);
        break;
    case 2:
        FUN_004499a0(1);
        if (0) {
            DAT_0066d40a = 1;
            play_commentary(0x45, 0, 4, 10, 3, 0, 0);
        }
        break;
    case 3:
        _DAT_00716254 = 3;
        FUN_004499a0(2);
        break;
    case 5:
        if (FUN_004ac150(8, &DAT_00717040) == 0) {
            DAT_00697439 = 0;
            if (session_type != 0) {
            }
            else {
                show_main_page();
            }
        }
        break;
    case 4:
        _DAT_00716254 = 10;
        FUN_004499a0(3);
        break;
    }
}
