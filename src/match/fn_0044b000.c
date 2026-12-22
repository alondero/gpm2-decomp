// MATCH: exact
// Oracle function at virtual address 0x0044b000.

int shade_area();
int FUN_0044b050();

void shade_box(int x, int y, int width, int height, int shade)
{
    shade_area(x, y, width, height, shade);
    return;
    FUN_0044b050(x, y, width, height, 0xd, 0xc);
}
