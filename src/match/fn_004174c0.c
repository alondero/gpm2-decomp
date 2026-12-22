// MATCH: exact
// Oracle function at virtual address 0x004174c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c99c;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb28;
extern unsigned char DAT_006adb29;
extern unsigned char DAT_006adb2a;
extern unsigned char DAT_006adb38;
extern unsigned char DAT_006adb3c;
extern unsigned char DAT_006adb50;
extern unsigned char DAT_006adb89;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00713cf0;
extern unsigned char DAT_00715d40;
extern unsigned char DAT_00715d44;
extern unsigned char DAT_00715d48;
extern unsigned char *PTR_s_Brazil_0071e800;
extern char s__d__d_00715d38[];
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004039a0();
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
unsigned char * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_00414540(unsigned int param_1);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int sprintf();

void FUN_004174c0(int param_1)
{
    struct {
        int c_f8;
        int c_f4;
        int c_f0;
        int c_ec;
        int c_e8;
        int c_e4;
        int c_e0;
        int c_dc;
        int c_d8;
        int c_d4;
        int c_d0;
        int c_cc;
        int c_c8;
        int c_c4;
        int c_c0;
        int driver;
        int width_b8;
        int width_b4;
        int x;
        int width_ac;
        int width_a8;
        char text[148];
        int pad10;
        int width_c;
        int width_8;
        int width_4;
    } frame;

    frame.driver = FUN_004417d0((int)(short)DAT_006dc7e0, DAT_0069c99c) - 1;
    frame.x = 0x24;
    if ((unsigned char)(&DAT_006adb21)[DAT_0069c994 * 0xae] == DAT_006dc7e0) {
    }
    else {
        DAT_006dd4f8 = 0xb;
        FUN_0049d850(0x154, 0x5f, 0xfa, 0x8c);
        FUN_0049d850(0x1fe, 0xaf, 0x46, 0x2d);
        LoadStringA(DAT_006f7348, 0x268a, &DAT_006dace0, 0xff);
        frame.c_c0 = &DAT_006dace0;
        FUN_00406de0(frame.c_c0, frame.x, 0x3c, 4, 0xb);
        LoadStringA(DAT_006f7348, 0x26a6, &DAT_006dace0, 0xff);
        frame.c_c4 = &DAT_006dace0;
        frame.width_b8 = FUN_00406de0(frame.c_c4, frame.x, 100, 0, 0xc1);
        LoadStringA(DAT_006f7348, 0x268c, &DAT_006dace0, 0xff);
        frame.c_c8 = &DAT_006dace0;
        frame.width_4 = FUN_00406de0(frame.c_c8, frame.x, 0x73, 0, 0xc1);
        LoadStringA(DAT_006f7348, 0x268d, &DAT_006dace0, 0xff);
        frame.c_cc = &DAT_006dace0;
        frame.width_8 = FUN_00406de0(frame.c_cc, frame.x, 0x83, 0, 0xc1);
        LoadStringA(DAT_006f7348, 0x268f, &DAT_006dace0, 0xff);
        frame.c_d0 = &DAT_006dace0;
        frame.width_c = FUN_00406de0(frame.c_d0, frame.x, 0xa1, 0, 0xc1);
        LoadStringA(DAT_006f7348, 0x26a5, &DAT_006dace0, 0xff);
        frame.c_d4 = &DAT_006dace0;
        frame.width_ac = FUN_00406de0(frame.c_d4, frame.x + 0x78, 0xa1, 0, 0xc1);
        LoadStringA(DAT_006f7348, 0x2679, &DAT_006dace0, 0xff);
        frame.c_d8 = &DAT_006dace0;
        frame.width_a8 = FUN_00406de0(frame.c_d8, frame.x, 0x91, 0, 0xc1);
        if ((&DAT_006adb50)[DAT_0069c994 * 0xae] == 0) {
            LoadStringA(DAT_006f7348, 0x2691, &DAT_006dace0, 0xff);
            frame.c_dc = &DAT_006dace0;
            frame.width_b4 = FUN_00406de0(frame.c_dc, frame.x, 0xb4, 0, 0xc1);
            LoadStringA(DAT_006f7348, 0x2692, &DAT_006dace0, 0xff);
            frame.c_e0 = &DAT_006dace0;
            FUN_00406de0(frame.c_e0, frame.width_b4 + 5, 0xb4, 0, 100);
            LoadStringA(DAT_006f7348, 0x2693, &DAT_006dace0, 0xff);
            frame.c_e4 = &DAT_006dace0;
            frame.width_b4 = FUN_00406de0(frame.c_e4, frame.width_b4 + 5, 0xc4, 0, 100);
        }
        DAT_006dd4f8 = 0xb;
        if (frame.driver < 0) {
            LoadStringA(DAT_006f7348, 0x141, &DAT_006dace0, 0xff);
            frame.c_e8 = &DAT_006dace0;
            FUN_004039a0(frame.c_e8, frame.width_4 + 5, 0x73, 0);
            LoadStringA(DAT_006f7348, 0x136, &DAT_006dace0, 0xff);
            frame.c_ec = &DAT_006dace0;
            FUN_004039a0(frame.c_ec, frame.width_b8 + 5, 100, 0);
        }
        else {
            sprintf(frame.text, s__d__d_00715d38, (unsigned int)(unsigned char)(&DAT_006adb29)[frame.driver * 0xae],
                (unsigned int)(unsigned char)(&DAT_006adb28)[frame.driver * 0xae]);
            FUN_004039a0(frame.text, frame.width_ac + 5, 0xa1, 0);
            if ((&DAT_006adb50)[DAT_0069c994 * 0xae] == 0) {
                FUN_004a61e0(&DAT_00715d40, *(unsigned int *)(&DAT_006adb38 + frame.driver * 0xae), frame.width_b4 + 5, 0xb4, 0
                    );
                FUN_004a61e0(&DAT_00715d44, *(unsigned int *)(&DAT_006adb3c + frame.driver * 0xae), frame.width_b4 + 5, 0xc4, 0
                    );
            }
            FUN_004a61e0(&DAT_00715d48, *(unsigned int *)(&DAT_006adb24 + frame.driver * 0xae), frame.width_c + 5, 0xa1, 0);
            FUN_004037b0((&DAT_006adb2a)[frame.driver * 0xae], frame.width_8 + 5, 0x83, 0);
            FUN_004039a0(FUN_004087b0(frame.driver), frame.width_4 + 5, 0x73, 0);
            FUN_004039a0((&PTR_s_Brazil_0071e800)[(unsigned char)(&DAT_006adb89)[frame.driver * 0xae]], frame.width_a8 + 5, 0x91, 0);
            if ((&DAT_006adb22)[frame.driver * 0xae] == 0) {
                LoadStringA(DAT_006f7348, 0x13e, &DAT_006dace0, 0xff);
                frame.c_f0 = &DAT_006dace0;
                FUN_004039a0(frame.c_f0, frame.width_b8 + 5, 100, 0);
            }
            else if ((&DAT_006adb22)[frame.driver * 0xae] == 1) {
                LoadStringA(DAT_006f7348, 0x13f, &DAT_006dace0, 0xff);
                frame.c_f4 = &DAT_006dace0;
                FUN_004039a0(frame.c_f4, frame.width_b8 + 5, 100, 0);
            }
            else {
                LoadStringA(DAT_006f7348, 0x136, &DAT_006dace0, 0xff);
                frame.c_f8 = &DAT_006dace0;
                FUN_004039a0(frame.c_f8, frame.width_b8 + 5, 100, 0);
            }
            FUN_00414540(frame.driver);
            FUN_004091c0(0, 0xed, 0x38, 0x40, 0x40, DAT_00713cf0);
        }
        if ((param_1 & 4) == 0) {
            FUN_0044d670(0x154, 0x37, 0x118, 0xe1);
        }
    }
}
