// MATCH: exact
// Oracle function at virtual address 0x00476520.

extern int DAT_0069c994;
extern char DAT_0069ee9c;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char s__d____00717e50[];
extern char s__d____00717e58[];
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_00476520(int param_1)
{
    struct {
        int sVar1;
        int local_34;
        char local_30[40];
        int local_8;
    } s;

    s.sVar1 = *(short *)(&DAT_0069ee9c + DAT_006dc7e0 * 0xe78 + DAT_0069c994 * 0x18);
    if (DAT_0069c994 == 0) {
        s.local_34 = 0xc5;
    }
    else if (DAT_0069c994 == 1) {
        s.local_34 = 0xa8;
    }
    else {
        s.local_34 = 0xda;
    }
    s.local_8 = 0x103;
    FUN_0049d850(s.local_34, 0x54, 0x28, 0x14);
    DAT_006dd4f8 = 0xb;
    sprintf(s.local_30, s__d____00717e50, (int)s.sVar1);
    FUN_004039a0(s.local_30, s.local_34, 0x5a, 6);
    FUN_0049d850(s.local_8, 0x6a, 0x28, 0x14);
    sprintf(s.local_30, s__d____00717e58, 100 - s.sVar1);
    FUN_004039a0(s.local_30, s.local_8, 0x6a, 0);
    if (param_1 == 1) {
        FUN_0044d6a0(s.local_34, 0x54, 0x28, 0x14);
        FUN_0044d6a0(s.local_8, 0x6a, 0x28, 0x14);
    }
}
