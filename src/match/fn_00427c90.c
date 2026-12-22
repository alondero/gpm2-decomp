// MATCH: exact
// Oracle function at virtual address 0x00427c90.

int draw_letter(unsigned int letter, unsigned int x, unsigned int y, unsigned char font);
unsigned int FUN_00427d10(unsigned char param_1);

void FUN_00427c90(char *text, int x, int y)
{
    unsigned char bVar1;
    int the_x;

    the_x = x;
    while ((bVar1 = *text++) != 0) {
        if (bVar1 == 0x7e) {
            x = the_x;
            y = y + 0x10;
            continue;
        }
        draw_letter(bVar1 - 0x20, x, y, 8);
        x = x + FUN_00427d10(bVar1);
    }
}
