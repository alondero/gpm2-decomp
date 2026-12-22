// MATCH: exact
// Oracle function at virtual address 0x00447770.

extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069eb33;

void FUN_00447770(unsigned char param_1)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        if (((&DAT_0069c998)[0] != local_8) &&
            ((&DAT_0069eb33)[0 + local_8 * 0xe78] == (&DAT_0069eb33)[DAT_0069c998 * 0xe78])) {
            (&DAT_0069eb33)[local_8 * 0xe78] = param_1;
            local_8 = 0xe;
        }
    }
}
