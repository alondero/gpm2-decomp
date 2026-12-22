// MATCH: exact
// Oracle function at virtual address 0x00443f50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_00697439;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb31;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e8ed0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7344;
extern unsigned int DAT_006f7348;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
extern char s_compicon_edy_00717218[];
extern char s_custom_pcx_00717238[];
extern char s_logo_eng_edy_00717228[];
extern char s_minibutt_edy_00717208[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_004066f0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_004442c0(void);
int FUN_00444620(void);
int FUN_00449fb0(unsigned char param_1);
int FUN_0046f4f0(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
char * FUN_00477ad0(char *param_1, char *param_2);

void FUN_00443f50(void)
{
    struct {
        char *else_text;
        char *third_text;
        char *second_text;
        char *first_text;
        char *menu_text;
        int index;
        char text[32];
        int row;
        int lower;
        int base;
    } local;

    local.base = 0xea;
    FUN_00403340(s_minibutt_edy_00717208, DAT_006e8ed0, 0x18a0);
    FUN_00403340(s_compicon_edy_00717218, DAT_006f7344, 0xa000);
    FUN_00403340(s_logo_eng_edy_00717228, DAT_006f7344 + 0xa000, 0x1000);
    FUN_00411d80(s_custom_pcx_00717238, 0x14);
    LoadStringA(DAT_006f7348, 0x1234, &DAT_006dace0, 0xff);
    local.menu_text = &DAT_006dace0;
    FUN_00405b30(local.menu_text, 0x260, 0x165, 0, FUN_004442c0, FUN_00444620);
    DAT_006e8eec = 0xf;
    DAT_006be744 = 0x22;
    FUN_00449fb0(1);
    FUN_004066f0(6, 0x205, 0x5b, 0x224, local.base + 0x57);
    FUN_004066f0(7, 0x237, 0x5b, 0x256, local.base + 0x57);
    FUN_004066f0(8, 0x1d6, 0x5b, 0x1fe, local.base + 0x57);
    FUN_004066f0(9, 0x184, 0x5b, 0x1cc, local.base + 0x57);
    for (local.index = 0; local.index < 0xd; local.index = local.index + 1) {
        local.row = local.index * 0x12 + 0x37;
        FUN_00477ad0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[local.index * 0xe78] * 0x14, local.text);
        FUN_0046f4f0(0x14, local.row, 0xd2, local.row + 0x10, 0, 9, local.text, 8);
        FUN_00477ad0((&PTR_s_Flavio_Briatore_0071d168)[(unsigned char)(&DAT_0069eb31)[local.index * 0xe78]], local.text
            );
        FUN_0046f4f0(0xe0, local.row, 0x168, local.row + 0x10, 0, 0x11, local.text, 8);
    }
    local.lower = 0x1ce;
    if (DAT_00697439 != 0) {
        LoadStringA(DAT_006f7348, 0x114f, &DAT_006dace0, 0xff);
        local.first_text = &DAT_006dace0;
        FUN_00405f00(0, local.first_text, local.lower - 0x85, 0, 4, 0x73, 1, 0, 0x4000);
        LoadStringA(DAT_006f7348, 0x1150, &DAT_006dace0, 0xff);
        local.second_text = &DAT_006dace0;
        FUN_00405f00(0, local.second_text, local.lower - 0x10a, 0, 4, 0x6c, 1, 0, 0x4000);
        LoadStringA(DAT_006f7348, 0x1235, &DAT_006dace0, 0xff);
        local.third_text = &DAT_006dace0;
        FUN_00405f00(0, local.third_text, local.lower - 399, 0, 4, 0x73, 2, 0, 0x4000);
    }
    else {
        LoadStringA(DAT_006f7348, 0x1235, &DAT_006dace0, 0xff);
        local.else_text = &DAT_006dace0;
        FUN_00405f00(1, local.else_text, local.lower - 0x10, 0, 4, 0x73, 1, 0, 0x4000);
    }
    FUN_00406770(0);
}
