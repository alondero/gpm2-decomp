// MATCH: exact
// Oracle function at virtual address 0x00411d80.

extern char DAT_006e9328;
extern char team_bar_shown;
extern char DAT_00715c44;
int load_page_picture();
int strncmp();

void load_backdrop(char *param_1, int param_2)
{
    if ((DAT_006e9328 == 0xb) && (strncmp(param_1, &DAT_00715c44, 3) != 0)) {
        team_bar_shown = 0;
    }
    load_page_picture(param_1, 0, 0, 0x280, 0x1cc, param_2);
    return;
}
