// MATCH: exact
// Oracle function at virtual address 0x004a2050.

typedef int code();

int fade_to_black(code *param_1);
int FUN_004f5540(void);
int FUN_004f55b0(void);

void FUN_004a2050(unsigned int param_1, int param_2)
{
    FUN_004f5540();
    fade_to_black(param_1);
    if (param_2 != 0) {
        FUN_004f55b0();
    }
}
