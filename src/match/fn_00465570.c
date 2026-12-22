// MATCH: exact
// Oracle function at virtual address 0x00465570.

extern char text_colour;
int draw_centred_text();
int FUN_00411d00();

void FUN_00465570(int a1)
{
    FUN_00411d00();
    text_colour = 10;
    draw_centred_text(a1, 0x140, 4, 7);
}
