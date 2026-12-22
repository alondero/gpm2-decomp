// MATCH: exact
// Oracle function at virtual address 0x004463c0.

extern unsigned char DAT_00690a10;
extern int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_007172f8;
extern int DAT_00717610;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
extern char s_flitest_007172e8[];
extern char s_flitest_007172f0[];
int FUN_00406e20(int param_1);
int FUN_0040b0a0(void);
int FUN_00430b50(void);
int FUN_0043b8a0(void);
int FUN_0043c3a0(void);
int FUN_0043d810(void);
int FUN_00446550(void);
int FUN_00449e00();
int FUN_00449e50(void);
int FUN_0046f7d0(int param_1, int param_2);
unsigned int FUN_004ed300(char *param_1, unsigned int param_2, int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7);
int _stricmp();
int strcpy();

void FUN_004463c0(void)
{
    strcpy(&DAT_0069e0f0 + (unsigned int)DAT_0069eb30 * 0x14, (char *)&DAT_00690a10 + 0x96);
    strcpy((&PTR_s_Flavio_Briatore_0071d168)[DAT_0069eb31], (char *)&DAT_00690a10 + 0xc8);
    switch(DAT_00717610) {
    case 0:
        break;
    case -1:
        FUN_0046f7d0(3, 4);
        break;
    case 1:
        FUN_00406e20(4);
        FUN_0043c3a0();
        FUN_00430b50();
        FUN_0040b0a0();
        break;
    case 2:
        FUN_00406e20(4);
        FUN_0043b8a0();
        break;
    case 5:
        if (_stricmp(&DAT_0069e0f0, s_flitest_007172e8) == 0) {
            FUN_00449e00();
        }
        else {
            DAT_0069c994 = 0;
            DAT_0069c998 = 2;
            FUN_00406e20(4);
            FUN_0043d810();
        }
        break;
    case 6:
        if (_stricmp(&DAT_0069e0f0, s_flitest_007172f0) == 0) {
            FUN_004ed300(PTR_s_Flavio_Briatore_0071d168, &DAT_007172f8, 10, 0x9b, 0x7e, 0, (void *)FUN_00449e50);
        }
        else {
            FUN_00406e20(4);
            FUN_00446550();
        }
        break;
    }
}
