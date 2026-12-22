// MATCH: exact
// Oracle function at virtual address 0x00477030.

extern unsigned int DAT_0069c994[];
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb50;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_00717e68;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
unsigned int FUN_00464e40(unsigned int param_1);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void FUN_00477030(void)
{
    struct {
        int local_10;
        int local_c;
        int iVar1;
    } s;

    for (s.local_c = 0, s.local_10 = 0; s.local_c < 0xd; s.local_c = s.local_c + 1) {
        if ((s.local_c != (DAT_006dc7e0 + 0)) && ((&DAT_0069eb3b)[s.local_c * 0xe78] != 2)) {
            if (FUN_00464e40(s.local_c) == 0) {
                if (s.local_c == DAT_0069c994[0] + 0) {
                    DAT_006dd4f8 = 0xdc;
                }
                else {
                    DAT_006dd4f8 = 0xb;
                }
                s.iVar1 = s.local_10 * 0x10 + 0x6e;
                s.local_10 = s.local_10 + 1;
                FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[s.local_c * 0xe78] * 0x14, 0x32, s.iVar1,
                    0);
                FUN_004039a0((&PTR_s_Flavio_Briatore_0071d168)[(unsigned char)(&DAT_0069eb31)[s.local_c * 0xe78]], 0xa0,
                    s.iVar1, 0);
                FUN_004a61e0(&DAT_00717e68, (6 - (unsigned int)(unsigned char)(&DAT_0069eb50)[s.local_c * 0xe78]) * 10000, 0x125,
                    s.iVar1, 0);
            }
        }
    }
}
