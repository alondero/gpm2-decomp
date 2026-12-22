// MATCH: exact
// Oracle function at virtual address 0x004ebd80.

extern int graphics_buffer;
extern int DAT_0071b164;
int load_file();
int FUN_00407550();
int FUN_0044e0e0();
int FUN_0044e240();
int FUN_0044ead0();
int FUN_004ebdf0();
int FUN_004ec130();

void FUN_004ebd80()
{
    load_file("resulcar.edy", graphics_buffer, 0xf230);
    FUN_0044e0e0(FUN_004ebdf0, FUN_004ec130, FUN_00407550);
    FUN_0044e240(2, &DAT_0071b164, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    FUN_0044ead0(0);
}
