// MATCH: exact
// Oracle function at virtual address 0x0044c800.

extern int panel_y;
extern char text_colour;
extern int panel_x;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00411bf0(unsigned char *param_1);
int strchr();
int strcpy();

int FUN_0044c800(char *param_1)
{
    char *local_70;
    int local_74;
    char local_6c [100];
    int local_8;

    local_8 = (int)text_colour;
    strcpy(local_6c, param_1);
    FUN_00411bf0(local_6c);
    local_70 = strchr(local_6c, 0x3a);
    if (local_70 != (char *)0x0) {
        local_70 = local_70 + 1;
        *local_70 = 0;
        local_70 = local_70 + 1;
    }
    text_colour = 0xb;
    local_74 = draw_text(local_6c, panel_x + 0xe, panel_y + 2, 4) + 2;
    if (*local_70 == '~') {
        local_74 = panel_x + 0xe;
    }
    if (local_70 != (char *)0x0) {
        local_74 = draw_text(local_70, local_74, panel_y + 2, 6);
    }
    text_colour = (unsigned char)local_8;
    return local_74;
}
