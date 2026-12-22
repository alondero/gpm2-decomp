// MATCH: exact
// Oracle function at virtual address 0x0040f750.

extern char DAT_006f7390[];
extern unsigned char DAT_0071540c;
extern int draw_picture();
extern int show_area();
extern int restore_area();

void FUN_0040f750(void)
{
#pragma pack(push, 1)
    struct {
        int local_4;
    } _f;
#pragma pack(pop)

    return;
    _f.local_4 = 0x1e;
    restore_area(_f.local_4, 0x172, 0x14, 0x14);
    draw_picture(DAT_0071540c == 0 ? 0 : 1, _f.local_4, 0x172, 0x14, 0x14, (int)DAT_006f7390);
    show_area(_f.local_4, 0x172, 0x14, 0x14);
}
