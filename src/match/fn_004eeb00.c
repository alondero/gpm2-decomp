// MATCH: exact
// Oracle function at virtual address 0x004eeb00.

typedef int code();

int FUN_00407550(void);
int FUN_004a2100(code *param_1);
int FUN_004ef280(void);

void FUN_004eeb00(void)
{
    int aa = 0x7f;
    int bb = 0x161;

    FUN_004a2100(FUN_00407550);
    FUN_004ef280();
}
