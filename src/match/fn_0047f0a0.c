// MATCH: exact
// Oracle function at virtual address 0x0047f0a0.

extern char DAT_0069ed1f;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char s__d____00718710[];
extern char s__d____00718718[];
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_0047f0a0(int param_1)
{
    struct {
        unsigned int bVar1;
        char local_18[12];
        unsigned int local_c;
        unsigned int local_8;
    } s;

    s.bVar1 = (unsigned int)(unsigned char)(&DAT_0069ed1f)[DAT_006dc7e0 * 0xe78];
    s.local_8 = 0xd6;
    s.local_c = 0xeb;
    FUN_0049d850(s.local_8, 0x50, 0x28, 0x10);
    DAT_006dd4f8 = 0xb;
    sprintf(s.local_18, s__d____00718710, (unsigned int)s.bVar1);
    FUN_004039a0(s.local_18, s.local_8, 0x50, 6);
    FUN_0049d850(s.local_c, 0x60, 0x28, 0x14);
    sprintf(s.local_18, s__d____00718718, 100 - (unsigned int)s.bVar1);
    FUN_004039a0(s.local_18, s.local_c, 0x60, 0);
    if (param_1 != 0) {
        FUN_0044d6a0(s.local_8, 0x49, 0x28, 0x23);
        FUN_0044d6a0(s.local_c, 0x5f, 0x28, 0x14);
    }
}
