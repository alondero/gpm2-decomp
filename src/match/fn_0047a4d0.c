// MATCH: exact
// Oracle function at virtual address 0x0047a4d0.

extern unsigned char DAT_00680395;
extern int graphics_buffer;
extern char DAT_00717f90[];
extern char DAT_00717fe8[];
extern char DAT_00718040[];
extern char DAT_00718098[];
extern unsigned char DAT_00718148;
extern int draw_picture();
extern int show_area();
extern int restore_area();

void FUN_0047a4d0(int param_1)
{
    if (DAT_00718148 != 0) {
        draw_picture(0, *(int *)(DAT_00717f90 + DAT_00680395 * 4), *(int *)(DAT_00717fe8 + DAT_00680395 * 4), *(int *)(DAT_00718040 + DAT_00680395 * 4), *(int *)(DAT_00718098 + DAT_00680395 * 4), graphics_buffer + 0x4e20);
        DAT_00718148 = 0;
    }
    else {
        restore_area(*(int *)(DAT_00717f90 + DAT_00680395 * 4), *(int *)(DAT_00717fe8 + DAT_00680395 * 4), *(int *)(DAT_00718040 + DAT_00680395 * 4), *(int *)(DAT_00718098 + DAT_00680395 * 4));
        DAT_00718148 = 1;
    }
    if (param_1 != 0) {
        show_area(*(int *)(DAT_00717f90 + DAT_00680395 * 4), *(int *)(DAT_00717fe8 + DAT_00680395 * 4), *(int *)(DAT_00718040 + DAT_00680395 * 4), *(int *)(DAT_00718098 + DAT_00680395 * 4));
    }
}
