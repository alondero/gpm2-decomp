// MATCH: exact
// Oracle function at virtual address 0x004793d0.

extern unsigned int network_mode;
int show_sponsor_zones_page(int param_1);
int FUN_00502670();
int FUN_00506b90(unsigned int param_1, unsigned int param_2, unsigned int *param_3, int param_4);
int FUN_00509ed0(void);

void FUN_004793d0(void)
{
    struct {
        unsigned char text[16];
        unsigned int val;
        unsigned int pad;
    } frame;

    if (network_mode != 0) {
        FUN_00509ed0();
        frame.val = 0x4d;
        FUN_00506b90(0xfe, 0, frame.text, FUN_00502670);
        goto prompt_done;
    }
    else {
        show_sponsor_zones_page(1);
    }
prompt_done:
    ;
}
