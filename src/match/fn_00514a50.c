// MATCH: exact
// Oracle function at virtual address 0x00514a50.

extern unsigned char *DAT_00638ba8;
extern int DAT_0069c99c;
extern unsigned char text_colour;
void FUN_00407de0();
void show_area(int, int, int, int);
void restore_area();

void FUN_00514a50(int draw)
{
    int pp;
    int mm;
    int jj;

    mm = 0x4d;
    pp = 0xab;
    text_colour = 0xb;
    jj = 0;
    for (; jj < 4; jj++) {
        if (DAT_00638ba8[(&jj)[0] + DAT_0069c99c * 0x606 + 0x5e] == 0xff) {
            restore_area(mm, pp, 0x28, 0x14);
            FUN_00407de0(mm, pp, mm + 0x28, pp + 0x12, 0xb, 0xa, 0);
        } else {
        }
        mm += 0x4a;
    }
    if (draw != 0) {
        show_area(0x4d, 0xab, 0x12c, 0x1a);
    }
}
