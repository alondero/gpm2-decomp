// MATCH: exact
// Oracle function at virtual address 0x004a2080.

void FUN_004f5540();
int palette_is_black();
void fade_to_black();
void FUN_004f55b0();

void FUN_004a2080(void (*param_1)(), int param_2)
{
    FUN_004f5540();
    if (palette_is_black() != 0) {
        (*param_1)();
    } else {
        fade_to_black(param_1);
    }
    if (param_2 != 0) {
        FUN_004f55b0();
    }
}
