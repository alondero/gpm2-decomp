// MATCH: exact
// Oracle function at virtual address 0x004e5760.

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_0069f2b2;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
extern unsigned short _DAT_0069f61c;
extern char s_Benetton_0071abe0[];
extern char s_Benetton_0071ac18[];
extern char s_Footwork_0071ac50[];
extern char s_Jase_The_Man_0071ac08[];
extern char s_Martin_O_Neil_0071ac24[];
extern char s_Phil_McDonnell_0071abec[];
extern char s_Phil_McDonnell_0071ac5c[];
extern char s_Speed_Team_0071abfc[];
extern char s_Thomas_Kirky_0071ac40[];
extern char s_Williams_0071ac34[];
int FUN_004e5330(int param_1);
int FUN_004e54c0(void);
int strcpy();

void FUN_004e5760(void)
{
    FUN_004e54c0();
    DAT_0069f2a6 = 8;
    _DAT_0069f61c = 3;
    DAT_0069f2b2 = 0;
    strcpy(&DAT_0069e0f0 + (unsigned int)DAT_0069eb30 * 0x14, s_Benetton_0071abe0);
    strcpy((&PTR_s_Flavio_Briatore_0071d168)[DAT_0069eb31], s_Phil_McDonnell_0071abec);
    FUN_004e5330(0);
    DAT_0069f2a6 = 0xc;
    _DAT_0069f61c = 0;
    DAT_0069f2b2 = 0;
    strcpy(&DAT_0069e0f0 + (unsigned int)DAT_0069eb30 * 0x14, s_Speed_Team_0071abfc);
    strcpy((&PTR_s_Flavio_Briatore_0071d168)[DAT_0069eb31], s_Jase_The_Man_0071ac08);
    FUN_004e5330(0);
    DAT_0069f2a6 = 0xc;
    _DAT_0069f61c = 1;
    DAT_0069f2b2 = 0;
    strcpy(&DAT_0069e0f0 + (unsigned int)DAT_0069eb30 * 0x14, s_Benetton_0071ac18);
    strcpy((&PTR_s_Flavio_Briatore_0071d168)[DAT_0069eb31], s_Martin_O_Neil_0071ac24);
    FUN_004e5330(0);
    DAT_0069f2a6 = 9;
    _DAT_0069f61c = 1;
    DAT_0069f2b2 = 0;
    strcpy(&DAT_0069e0f0 + (unsigned int)DAT_0069eb30 * 0x14, s_Williams_0071ac34);
    strcpy((&PTR_s_Flavio_Briatore_0071d168)[DAT_0069eb31], s_Thomas_Kirky_0071ac40);
    FUN_004e5330(0);
    DAT_0069f2a6 = 10;
    _DAT_0069f61c = 1;
    DAT_0069f2b2 = 0;
    strcpy(&DAT_0069e0f0 + (unsigned int)DAT_0069eb30 * 0x14, s_Footwork_0071ac50);
    strcpy((&PTR_s_Flavio_Briatore_0071d168)[DAT_0069eb31], s_Phil_McDonnell_0071ac5c);
    FUN_004e5330(0);
}
