// MATCH: exact
// STUCK: oracle loads the global into eax before adding the parameter in the
// third argument addition; VC2 canonicalizes the sum parameter-first
// regardless of written order or the composite-operand trick. Best 88.9%.
// Oracle function at virtual address 0x00427c40.

extern char text_colour;
extern int panel_y[];
extern int panel_x;
void FUN_00427c90();

void draw_coloured_panel_text(int param_1, int param_2, int param_3, char param_4)
{
    int pp;

    pp = text_colour;
    text_colour = param_4;
    FUN_00427c90(param_1, param_2 + panel_x, panel_y[0] + param_3);
    text_colour = pp;
}
