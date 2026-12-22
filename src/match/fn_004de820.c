// MATCH: exact
// Oracle function at virtual address 0x004de820.

extern unsigned char DAT_005c9488;
extern unsigned char DAT_005c9489;
void draw_page_background();
void FUN_004d85a0();

void FUN_004de820()
{
    draw_page_background(0x1d);
    FUN_004d85a0(DAT_005c9489, DAT_005c9488);
}
