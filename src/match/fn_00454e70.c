// MATCH: exact
// Oracle function at virtual address 0x00454e70.

extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_006b2250;
int FUN_00456dc0(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);

int FUN_00454e70(unsigned int param_1)
{
    struct {
        int call_result;
        int outer;
        int total;
        int saved_998;
        int saved_994;
    } s;

    s.outer = 0xb;
    s.saved_994 = DAT_0069c994;
    s.saved_998 = DAT_0069c998;
    s.total = 0;
    DAT_0069c994 = param_1;
    for (; s.outer < 0x13; s.outer = s.outer + 1) {
        for (DAT_0069c998 = 0; (int)DAT_0069c998 < 3; DAT_0069c998 = DAT_0069c998 + 1) {
            s.call_result = FUN_00456dc0(DAT_0069c994, DAT_0069c998, s.outer, 0, 2);
            s.total = s.total + *(int *)(&DAT_006b2250 + (s.outer * 0x10 + s.call_result) * 6);
        }
    }
    DAT_0069c994 = s.saved_994;
    DAT_0069c998 = s.saved_998;
    return s.total;
}
