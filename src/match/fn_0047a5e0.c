// MATCH: exact
// Oracle function at virtual address 0x0047a5e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_0067dc07;
extern unsigned int DAT_0067dc08;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_00718670;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
char * FUN_00477ad0(char *param_1, char *param_2);
int FUN_004799b0(void);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
char * FUN_004a63f0(int param_1, int param_2);
int sprintf();

void FUN_0047a5e0(void)
{
    struct {
        int format4;
        int format3;
        int format2;
        int format1;
        int x;
        unsigned char team[32];
        int saved_mode;
        char text[100];
    } f;

    f.x = 0xea;
    f.saved_mode = DAT_0069c994;
    DAT_0069c994 = (unsigned int)DAT_0067dc07;
    FUN_004799b0();
    DAT_0069c994 = f.saved_mode;
    FUN_0049d850(0xd6, 0x136, 0xfa, 0x6b);
    FUN_00477ad0((&PTR_s_Alonso_Oil_0071e380)[DAT_0067dc07], f.team);
    LoadStringA(DAT_006f7348, 0x1888, &DAT_006dace0, 0xff);
    f.format1 = (int)&DAT_006dace0;
    sprintf(f.text, f.format1, f.team);
    FUN_004039a0(f.text, f.x, 0x13a, 0);
    LoadStringA(DAT_006f7348, 0x1889, &DAT_006dace0, 0xff);
    f.format2 = (int)&DAT_006dace0;
    sprintf(f.text, f.format2,
        FUN_004a63f0((int)&DAT_00718670, DAT_0067dc08),
        &DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_006dc7e0 * 0xe78] * 0x14);
    FUN_004039a0(f.text, f.x, 0x14a, 0);
    LoadStringA(DAT_006f7348, 0x188a, &DAT_006dace0, 0xff);
    f.format3 = (int)&DAT_006dace0;
    sprintf(f.text, f.format3);
    FUN_004039a0(f.text, f.x, 0x15a, 0);
    LoadStringA(DAT_006f7348, 0x188b, &DAT_006dace0, 0xff);
    f.format4 = (int)&DAT_006dace0;
    sprintf(f.text, f.format4);
    FUN_004039a0(f.text, f.x, 0x168, 0);
}
