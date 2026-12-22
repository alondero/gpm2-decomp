// MATCH: exact
// Oracle function at virtual address 0x004ee590.

extern unsigned int DAT_005b03d8;

void FUN_004ee590(int param_1, int param_2, unsigned char *param_3, unsigned short param_4)
{
    unsigned char *local;

    local = (unsigned char *)DAT_005b03d8;
    local = local + param_2 * 0x140;
    local = local + param_1;
    while (param_4--) {
        *local = *param_3;
        param_3 = param_3 + 1;
        local = local + 1;
    }
}
