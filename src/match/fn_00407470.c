// MATCH: exact
// Oracle function at virtual address 0x00407470.

extern int panel_y[];
extern int panel_height;
extern int panel_x[];
extern int panel_width;
void FUN_0044d670();

void FUN_00407470()
{
    FUN_0044d670(panel_x[0], panel_y[0], panel_x[0] + panel_width, panel_y[0] + panel_height);
}
