// MATCH: exact
// Oracle function at virtual address 0x0043b8a0.

#define WIN32_LEAN_AND_MEAN
#define DragAcceptFiles DragAcceptFiles_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef DragAcceptFiles
#undef strcat
#undef strcpy

extern unsigned char DAT_00697439;
extern unsigned char DAT_006b3d28;
extern unsigned char DAT_006b4700;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00715000;
extern unsigned short _DAT_00716256;
extern char s__talk_2_wav_00717018[];
extern char s__talk_3_wav_00717024[];
extern char s__talk_4_wav__00717030[];
extern char s_dumgame_pcx_00717000[];
extern char s_talk_1_wav_0071700c[];
int __stdcall DragAcceptFiles(int, int);
int FUN_00401350(void);
int FUN_0040d7b0(void);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_0042bf40(void);
int FUN_0042cc20(void);
int FUN_0043bc70(void);
int FUN_0043bc80(void);
int FUN_0043bcf0(void);
int FUN_0043d790(void);
int FUN_004488d0(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_004a3cf0(void);
int FUN_004a3d20(void);
int FUN_004b3bb0(void);
int FUN_004f4b30(void);
int FUN_004f7d80(int param_1, unsigned int param_2);
unsigned int FUN_00504ca0(void);
int FUN_00507e90(void);
HCURSOR FUN_00509e50(LPCSTR param_1);
int FUN_0050ab30(void);
int FUN_0050aba0(void);
int FUN_00533c90(int param_1);
int strcat();
int strcpy();

void FUN_0043b8a0(void)
{
    struct {
        int cc;
        int ss;
        int ff;
        int vv;
        int ii;
        char local_d4[200];
        int local_c;
        int local_8;
    } frame;

    FUN_00504ca0();
    FUN_00507e90();
    FUN_00533c90(0);
    if (DAT_00715000 != (HWND)0x0) {
        DestroyWindow(DAT_00715000);
    }
    DAT_00697439 = 1;
    FUN_004488d0();
    FUN_004f4b30();
    FUN_0050aba0();
    FUN_0050ab30();
    _DAT_00716256 = 0;
    DAT_006b3d28 = 0;
    FUN_0040d7b0();
    FUN_0042cc20();
    FUN_0043d790();
    FUN_0042bf40();
    FUN_004a3d20();
    FUN_004a3cf0();
    FUN_00509e50(0x7f00);
    DragAcceptFiles(DAT_006e932c, 1);
    FUN_00411d80(s_dumgame_pcx_00717000, 0x104);
    if (FUN_00401350() != 0) {
    }
    else {
        FUN_00411d80(&DAT_006b4700, 4);
        FUN_0044e0e0(FUN_0043bc80, FUN_0043bcf0, FUN_0043bc70);
        frame.local_8 = 0x22;
        frame.local_c = 0x46;
        frame.local_c = frame.local_c + 8;
        frame.local_c = frame.local_c + 0x23;
        LoadStringA(DAT_006f7348, 0x1130, &DAT_006dace0, 0xff);
        frame.ii = (int)&DAT_006dace0;
        FUN_0044e240(1, frame.ii, frame.local_8, frame.local_c, 6, 0x71, 1, 0, 0);
        frame.local_c = frame.local_c + 0xe;
        frame.local_c = frame.local_c + 0x23;
        LoadStringA(DAT_006f7348, 0x113c, &DAT_006dace0, 0xff);
        frame.vv = (int)&DAT_006dace0;
        FUN_0044e240(2, frame.vv, frame.local_8, frame.local_c, 6, 0x6c, 1, 0, 0);
        frame.local_c = frame.local_c + 0x23;
        LoadStringA(DAT_006f7348, 0x113d, &DAT_006dace0, 0xff);
        frame.ff = (int)&DAT_006dace0;
        FUN_0044e240(3, frame.ff, frame.local_8, frame.local_c, 6, 0x73, 1, 0, 0);
        frame.local_c = frame.local_c + 0x23;
        LoadStringA(DAT_006f7348, 0x3a9f, &DAT_006dace0, 0xff);
        frame.ss = (int)&DAT_006dace0;
        FUN_0044e240(5, frame.ss, frame.local_8, frame.local_c, 6, 0x6b, 4, 0, 0);
        frame.local_c = frame.local_c + 0xe;
        frame.local_c = frame.local_c + 0x23;
        LoadStringA(DAT_006f7348, 0x1131, &DAT_006dace0, 0xff);
        frame.cc = (int)&DAT_006dace0;
        FUN_0044e240(2, frame.cc, frame.local_8, frame.local_c, 6, 0x6c, 2, 0, 0);
        FUN_004f7d80(0, DAT_006e932c);
        FUN_0044ead0(0);
        FUN_004b3bb0();
        strcpy(frame.local_d4, s_talk_1_wav_0071700c);
        strcat(frame.local_d4, s__talk_2_wav_00717018);
        strcat(frame.local_d4, s__talk_3_wav_00717024);
        strcat(frame.local_d4, s__talk_4_wav__00717030);
    }
}
