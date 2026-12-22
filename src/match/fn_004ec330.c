// MATCH: exact
// Oracle function at virtual address 0x004ec330.

extern char DAT_005b0ae0;
extern int DAT_005b0b04;
extern int graphics_buffer;
extern int DAT_0071b16c;
int load_file();
int FUN_00407550();
int FUN_00407790();
int FUN_0044e0e0();
int FUN_0044e240();
int FUN_0044ead0();
int FUN_004b3530();
int FUN_004ec3d0();
int FUN_004ec3f0();
int FUN_004ec420();
int FUN_004ec540();

void FUN_004ec330()
{
    FUN_004b3530(0x22, 0);
    FUN_004ec420();
    DAT_005b0ae0 = 0;
    DAT_005b0b04 = 350;
    FUN_0044e0e0(FUN_004ec3d0, FUN_004ec3f0, FUN_00407550);
    FUN_0044e240(2, &DAT_0071b16c, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    FUN_0044ead0(0);
    load_file("resulcar.edy", graphics_buffer, 0xf230);
    FUN_00407790(FUN_004ec540, 0xf);
}
