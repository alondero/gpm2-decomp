// MATCH: exact
// Oracle function at virtual address 0x0051c460.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int unused_0;
extern int DAT_00638ba8;
extern short DAT_00645d00;
extern char DAT_00647460;
extern char DAT_00651254;
extern char DAT_00651256;
extern char DAT_00651258;
extern char DAT_0065125a;
extern char DAT_0065125c;
extern short DAT_0066d24e;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern unsigned char DAT_0069eb33;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern char s___2d___2d___3d_0071c280[];
extern char s__d___2d___2d_0071c2a4[];
extern char s__d___2d___2d_0071c2b4[];
extern char s__d___2d___2d___3d_0071c290[];
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
unsigned char * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040d810();
int FUN_004a0a20(int param_1);
char * FUN_00520450(char *param_1);
int * FUN_00522750(int *param_1, int param_2, int param_3);
unsigned int FUN_00522ac0(int param_1, int param_2, char *param_3, unsigned char param_4);
int FUN_00527180(int param_1);
int sprintf();

struct time_value {
    int unused0;
    short minutes;
    short seconds;
    short milliseconds;
    short unused10;
};

void FUN_0051c460(void)
{
    struct frame {
        unsigned char *str_310;
        unsigned char *str_30c;
        unsigned char *str_308;
        unsigned char *str_304;
        unsigned char *str_300;
        unsigned char *str_2fc;
        unsigned char *str_2f8;
        unsigned char *str_2f4;
        unsigned char *str_2f0;
        unsigned char *str_2ec;
        unsigned char local_2ec[12];
        unsigned char *local_2e0;
        unsigned char *local_2dc;
        unsigned char *local_2d8;
        unsigned char *local_2d4;
        unsigned char *local_2d0;
        unsigned char *local_2cc;
        int local_2c8;
        unsigned int local_2c4;
        int local_2c0;
        int local_2bc;
        int local_2b8;
        int local_2b4;
        int local_2b0;
        int local_2ac[40];
        int local_20c[40];
        int local_16c;
        int local_168;
        unsigned int local_164;
        int local_160;
        int local_15c;
        int local_158;
        struct time_value local_150;
        int local_148;
        char local_144[152];
        int local_ac;
        int local_a8;
        int aiStack_a4[39];
        int local_8;
    } f;

    for (f.local_2b0 = 0; f.local_2b0 < 0x27; f.local_2b0 = f.local_2b0 + 1) {
        f.local_2ac[f.local_2b0 + 1] = f.local_2b0;
        if (8 <= *(unsigned char *)(f.local_2b0 * 0x606 + 0x514 + DAT_00638ba8)) {
            f.local_20c[f.local_2b0 + 1] = -3;
            f.aiStack_a4[f.local_2b0] = -3;
        }
        else {
            f.local_20c[f.local_2b0 + 1] =
                (((*(short *)(&DAT_00651258 + f.local_2b0 * 0xe) * 6000 +
                (int)*(short *)(&DAT_0065125c + f.local_2b0 * 0xe) / 100) * 1 +
                *(short *)(&DAT_0065125a + f.local_2b0 * 0xe) * 100) * 1 +
                *(short *)(&DAT_00651256 + f.local_2b0 * 0xe) * 360000) * 1;
            f.aiStack_a4[f.local_2b0] = (int)*(short *)(&DAT_00651254 + f.local_2b0 * 0xe);
        }
    }
    for (f.local_2b0 = 0; f.local_2b0 < 0x26; f.local_2b0 = f.local_2b0 + 1) {
        for (f.local_2b4 = 0; f.local_2b4 < 0x26; f.local_2b4 = f.local_2b4 + 1) {
            if (f.aiStack_a4[f.local_2b4] < f.aiStack_a4[f.local_2b4 + 1]) {
                f.local_2ac[0] = f.local_20c[f.local_2b4 + 2];
                f.local_20c[f.local_2b4 + 2] = f.local_20c[f.local_2b4 + 1];
                f.local_20c[f.local_2b4 + 1] = f.local_2ac[0];
                f.local_16c = f.aiStack_a4[f.local_2b4 + 1];
                f.aiStack_a4[f.local_2b4 + 1] = f.aiStack_a4[f.local_2b4];
                f.aiStack_a4[f.local_2b4] = f.local_16c;
                f.local_16c = f.local_2ac[f.local_2b4 + 2];
                f.local_2ac[f.local_2b4 + 2] = f.local_2ac[f.local_2b4 + 1];
                f.local_2ac[f.local_2b4 + 1] = f.local_16c;
                continue;
            }
            if ((f.aiStack_a4[f.local_2b4 + 1] == f.aiStack_a4[f.local_2b4]) &&
                (f.local_20c[f.local_2b4 + 2] < f.local_20c[f.local_2b4 + 1])) {
                f.local_2ac[0] = f.local_20c[f.local_2b4 + 2];
                f.local_20c[f.local_2b4 + 2] = f.local_20c[f.local_2b4 + 1];
                f.local_20c[f.local_2b4 + 1] = f.local_2ac[0];
                f.local_16c = f.aiStack_a4[f.local_2b4 + 1];
                f.aiStack_a4[f.local_2b4 + 1] = f.aiStack_a4[f.local_2b4];
                f.aiStack_a4[f.local_2b4] = f.local_16c;
                f.local_16c = f.local_2ac[f.local_2b4 + 2];
                f.local_2ac[f.local_2b4 + 2] = f.local_2ac[f.local_2b4 + 1];
                f.local_2ac[f.local_2b4 + 1] = f.local_16c;
                continue;
            }
        }
    }
    LoadStringA(DAT_006f7348, 0x233b, &DAT_006dace0, 0xff);
    f.local_2cc = &DAT_006dace0;
    f.local_2c8 = FUN_0040d810(f.local_2cc, 0x20, 0x14, 10, 0, 0);
    FUN_0040d810(FUN_004087b0((int)*(short *)(DAT_00645d00 * 0x606 + 0x22 + DAT_00638ba8)),
        f.local_2c8, 0x14, 10, 0, 0);
    LoadStringA(DAT_006f7348, 0x233b, &DAT_006dace0, 0xff);
    f.local_2d0 = &DAT_006dace0;
    f.local_2c8 = FUN_0040d810(f.local_2d0, 0x1e, 0x12, 0xdc, 0, 0);
    FUN_0040d810(FUN_004087b0((int)*(short *)(DAT_00645d00 * 0x606 + 0x22 + DAT_00638ba8)),
        f.local_2c8, 0x12, 0xe0, 0, 0);
    LoadStringA(DAT_006f7348, 0x233c, &DAT_006dace0, 0xff);
    f.local_2d4 = &DAT_006dace0;
    FUN_0040d810(f.local_2d4, 0x20, 0x48, 10, 0, 0);
    LoadStringA(DAT_006f7348, 0x233c, &DAT_006dace0, 0xff);
    f.local_2d8 = &DAT_006dace0;
    FUN_0040d810(f.local_2d8, 0x1e, 0x46, 0xe0, 0, 0);
    LoadStringA(DAT_006f7348, 0x233d, &DAT_006dace0, 0xff);
    f.local_2dc = &DAT_006dace0;
    FUN_0040d810(f.local_2dc, 0x142, 0x48, 10, 0, 0);
    LoadStringA(DAT_006f7348, 0x233d, &DAT_006dace0, 0xff);
    f.local_2e0 = &DAT_006dace0;
    FUN_0040d810(f.local_2e0, 0x140, 0x46, 0xe0, 0, 0);
    f.local_ac = (int)*(short *)(DAT_00645d00 * 0x606 + 0x22 + DAT_00638ba8);
    f.local_2c4 = FUN_00520450(FUN_004087b0(f.local_ac));
    f.local_2bc = (int)*(short *)(DAT_00645d00 * 0x606 + 0x24 + DAT_00638ba8);
    f.local_148 = (int)*(short *)(DAT_00645d00 * 0x606 + 0xc + DAT_00638ba8) + (int)DAT_0066d24e;
    f.local_2c0 = f.local_148;
    for (f.local_2b8 = 0; f.local_2b8 < 0x1a; f.local_2b8 = f.local_2b8 + 1) {
        if (f.local_2ac[f.local_2b8 + 1] == (int)DAT_00645d00) break;
    }
    f.local_20c[0] = f.local_2b8;
    f.local_a8 = 200;
    FUN_004091c0(f.local_2c0, 0x1e, f.local_a8, 0x21, 0x21, DAT_00713cf0);
    f.local_2c8 = FUN_0040d810(f.local_2c4, 0x43, f.local_a8, 0xdc, 0, 0);
    DAT_006dd4f8 = 0xb;
    f.local_2c8 = FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[f.local_2bc * 0xe78] * 0x14,
        0x43, f.local_a8 + 0x20, 0);
    DAT_006dd4f8 = 0xdc;
    f.local_150 = *(struct time_value *)FUN_00522750((int *)f.local_2ec, (int)DAT_00645d00, (int)DAT_00645d00);
    sprintf(f.local_144, s___2d___2d___3d_0071c280, (int)f.local_150.minutes, (int)f.local_150.seconds,
        (int)f.local_150.milliseconds);
    f.local_2c8 = FUN_004039a0(f.local_144, f.local_2c8 + 10, f.local_a8 + 0x20, 0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x233e, &DAT_006dace0, 0xff);
    f.str_2ec = &DAT_006dace0;
    f.local_2c8 = FUN_004039a0(f.str_2ec, f.local_2c8 + 0x11, f.local_a8 + 0x20, 0);
    DAT_006dd4f8 = 0xdc;
    f.local_164 = FUN_00527180((int)DAT_00645d00);
    FUN_004037b0(f.local_164, f.local_2c8, f.local_a8 + 0x20, 0);
    FUN_004091c0((&DAT_0069eb33)[f.local_2bc * 0xe78], 0x43, f.local_a8 + 0x30, 0x80, 0x1e, DAT_006f7344);
    f.local_a8 = 200;
    FUN_004091c0(f.local_20c[0], 0x140, f.local_a8, 0x21, 0x21, DAT_00713cf0);
    f.local_2c8 = FUN_0040d810(f.local_2c4, 0x165, f.local_a8, 0xdc, 0, 0);
    DAT_006dd4f8 = 0xb;
    f.local_2c8 = FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[f.local_2bc * 0xe78] * 0x14,
        0x165, f.local_a8 + 0x20, 0);
    DAT_006dd4f8 = 0xdc;
    sprintf(f.local_144, s__d___2d___2d___3d_0071c290, (int)*(short *)(&DAT_00651256 + DAT_00645d00 * 0xe)
        , (int)*(short *)(&DAT_00651258 + DAT_00645d00 * 0xe),
        (int)*(short *)(&DAT_0065125a + DAT_00645d00 * 0xe),
        (int)*(short *)(&DAT_0065125c + DAT_00645d00 * 0xe));
    f.local_2c8 = FUN_004039a0(f.local_144, f.local_2c8 + 10, f.local_a8 + 0x20, 0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x233e, &DAT_006dace0, 0xff);
    f.str_2f0 = &DAT_006dace0;
    f.local_2c8 = FUN_004039a0(f.str_2f0, f.local_2c8 + 0x11, f.local_a8 + 0x20, 0);
    DAT_006dd4f8 = 0xdc;
    FUN_004037b0(f.local_164, f.local_2c8, f.local_a8 + 0x20, 0);
    FUN_004091c0((&DAT_0069eb33)[f.local_2bc * 0xe78], 0x165, f.local_a8 + 0x30, 0x80, 0x1e, DAT_006f7344);
    if (0 < f.local_2c0) {
        f.local_2b8 = FUN_004a0a20((f.local_2c0 - 1) - (int)DAT_0066d24e);
        f.local_ac = (int)*(short *)(f.local_2b8 * 0x606 + 0x22 + DAT_00638ba8);
        f.local_2c4 = FUN_00520450(FUN_004087b0(f.local_ac));
        f.local_2bc = (int)*(short *)(f.local_2b8 * 0x606 + 0x24 + DAT_00638ba8);
        f.local_148 = (int)*(short *)(f.local_2b8 * 0x606 + 0xc + DAT_00638ba8);
        f.local_a8 = 100;
        FUN_004091c0((int)(&DAT_0066d24e)[0] + f.local_148, 0x1e, f.local_a8, 0x21, 0x21, DAT_00713cf0);
        f.local_2c8 = FUN_0040d810(f.local_2c4, 0x43, f.local_a8, 0xdc, 0, 0);
        DAT_006dd4f8 = 0xb;
        f.local_2c8 = FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[f.local_2bc * 0xe78] * 0x14,
            0x43, f.local_a8 + 0x20, 0);
        DAT_006dd4f8 = 0xdc;
        if (*(unsigned char *)((0 + DAT_00645d00) * 0x606 + 0x21 + DAT_00638ba8) <
            *(unsigned char *)(f.local_2b8 * 0x606 + 0x21 + DAT_00638ba8)) {
            LoadStringA(DAT_006f7348, 0x12e0, &DAT_006dace0, 0xff);
            f.str_2f4 = &DAT_006dace0;
            sprintf(f.local_144, f.str_2f4,
                (unsigned int)*(unsigned char *)(f.local_2b8 * 0x606 + 0x21 + DAT_00638ba8) -
                (unsigned int)*(unsigned char *)((0 + DAT_00645d00) * 0x606 + 0x21 + DAT_00638ba8));
        }
        else {
            FUN_00522ac0((int)DAT_00645d00, f.local_2b8, f.local_144, 1);
        }
        f.local_2c8 = FUN_004039a0(f.local_144, f.local_2c8 + 10, f.local_a8 + 0x20, 0);
        DAT_006dd4f8 = 0xb;
        LoadStringA(DAT_006f7348, 0x233e, &DAT_006dace0, 0xff);
        f.str_2f8 = &DAT_006dace0;
        f.local_2c8 = FUN_004039a0(f.str_2f8, f.local_2c8 + 0x11, f.local_a8 + 0x20, 0);
        DAT_006dd4f8 = 0xdc;
        f.local_164 = FUN_00527180(f.local_2b8);
        FUN_004037b0(f.local_164, f.local_2c8, f.local_a8 + 0x20, 0);
        FUN_004091c0((&DAT_0069eb33)[f.local_2bc * 0xe78], 0x43, f.local_a8 + 0x30, 0x80, 0x1e, DAT_006f7344);
    }
    if (0 < f.local_20c[0]) {
        f.local_2b8 = f.local_2ac[f.local_20c[0]];
        f.local_ac = (int)*(short *)(f.local_2b8 * 0x606 + 0x22 + DAT_00638ba8);
        f.local_2c4 = FUN_00520450(FUN_004087b0(f.local_ac));
        f.local_2bc = (int)*(short *)(f.local_2b8 * 0x606 + 0x24 + DAT_00638ba8);
        f.local_148 = f.local_20c[0] - 1;
        f.local_a8 = 100;
        FUN_004091c0(f.local_148, 0x140, f.local_a8, 0x21, 0x21, DAT_00713cf0);
        f.local_2c8 = FUN_0040d810(f.local_2c4, 0x165, f.local_a8, 0xdc, 0, 0);
        DAT_006dd4f8 = 0xb;
        f.local_2c8 = FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[f.local_2bc * 0xe78] * 0x14,
            0x165, f.local_a8 + 0x20, 0);
        DAT_006dd4f8 = 0xdc;
        f.local_158 = f.local_20c[f.local_20c[0] + 1];
        f.local_8 = f.local_20c[f.local_20c[0]];
        if (*(unsigned char *)((0 + DAT_00645d00) * 0x606 + 0x21 + DAT_00638ba8) <
            *(unsigned char *)(f.local_2b8 * 0x606 + 0x21 + DAT_00638ba8)) {
            LoadStringA(DAT_006f7348, 0x12e0, &DAT_006dace0, 0xff);
            f.str_2fc = &DAT_006dace0;
            sprintf(f.local_144, f.str_2fc,
                (unsigned int)*(unsigned char *)(f.local_2b8 * 0x606 + 0x21 + DAT_00638ba8) -
                (unsigned int)*(unsigned char *)((0 + DAT_00645d00) * 0x606 + 0x21 + DAT_00638ba8));
        }
        else {
            if ((&f.local_158)[0] > f.local_8) {
                f.local_8 = f.local_158 - f.local_8;
            }
            else {
                f.local_8 = f.local_8 - f.local_158;
            }
            f.local_2ac[0] = f.local_8 / 360000;
            f.local_16c = f.local_2ac[0];
            f.local_8 = f.local_8 - f.local_2ac[0] * 360000;
            f.local_2ac[0] = f.local_8 / 6000;
            f.local_15c = f.local_2ac[0];
            f.local_8 = f.local_8 - f.local_2ac[0] * 6000;
            f.local_2ac[0] = f.local_8 / 100;
            f.local_160 = f.local_2ac[0];
            f.local_8 = f.local_8 - f.local_2ac[0] * 100;
            f.local_168 = f.local_8;
            sprintf(f.local_144, s__d___2d___2d_0071c2a4, f.local_15c, f.local_160, f.local_168);
        }
        f.local_2c8 = FUN_004039a0(f.local_144, f.local_2c8 + 10, f.local_a8 + 0x20, 0);
        DAT_006dd4f8 = 0xb;
        LoadStringA(DAT_006f7348, 0x233e, &DAT_006dace0, 0xff);
        f.str_300 = &DAT_006dace0;
        f.local_2c8 = FUN_004039a0(f.str_300, f.local_2c8 + 0x11, f.local_a8 + 0x20, 0);
        DAT_006dd4f8 = 0xdc;
        f.local_164 = FUN_00527180(f.local_2b8);
        FUN_004037b0(f.local_164, f.local_2c8, f.local_a8 + 0x20, 0);
        FUN_004091c0((&DAT_0069eb33)[f.local_2bc * 0xe78], 0x165, f.local_a8 + 0x30, 0x80, 0x1e, DAT_006f7344);
    }
    if (f.local_2c0 < 0x19) {
        f.local_2b8 = FUN_004a0a20((f.local_2c0 + 1) - (int)DAT_0066d24e);
        if ((&DAT_00647460)[f.local_2b8] == 0) {
            f.local_ac = (int)*(short *)(f.local_2b8 * 0x606 + 0x22 + DAT_00638ba8);
            f.local_2c4 = FUN_00520450(FUN_004087b0(f.local_ac));
            f.local_2bc = (int)*(short *)(f.local_2b8 * 0x606 + 0x24 + DAT_00638ba8);
            f.local_148 = (int)*(short *)(f.local_2b8 * 0x606 + 0xc + DAT_00638ba8);
            f.local_a8 = 300;
            FUN_004091c0((int)(&DAT_0066d24e)[0] + f.local_148, 0x1e, f.local_a8, 0x21, 0x21, DAT_00713cf0);
            f.local_2c8 = FUN_0040d810(f.local_2c4, 0x43, f.local_a8, 0xdc, 0, 0);
            DAT_006dd4f8 = 0xb;
            f.local_2c8 = FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[f.local_2bc * 0xe78] * 0x14,
                0x43, f.local_a8 + 0x20, 0);
            DAT_006dd4f8 = 0xdc;
            if (*(unsigned char *)(f.local_2b8 * 0x606 + 0x21 + DAT_00638ba8) <
                *(unsigned char *)((0 + DAT_00645d00) * 0x606 + 0x21 + DAT_00638ba8)) {
                LoadStringA(DAT_006f7348, 0x12e0, &DAT_006dace0, 0xff);
                f.str_304 = &DAT_006dace0;
                sprintf(f.local_144, f.str_304,
                    (unsigned int)*(unsigned char *)((0 + DAT_00645d00) * 0x606 + 0x21 + DAT_00638ba8) -
                    (unsigned int)*(unsigned char *)(f.local_2b8 * 0x606 + 0x21 + DAT_00638ba8));
            }
            else {
                FUN_00522ac0((int)DAT_00645d00, f.local_2b8, f.local_144, 1);
            }
            f.local_2c8 = FUN_004039a0(f.local_144, f.local_2c8 + 10, f.local_a8 + 0x20, 0);
            DAT_006dd4f8 = 0xb;
            LoadStringA(DAT_006f7348, 0x233e, &DAT_006dace0, 0xff);
            f.str_308 = &DAT_006dace0;
            f.local_2c8 = FUN_004039a0(f.str_308, f.local_2c8 + 0x11, f.local_a8 + 0x20, 0);
            DAT_006dd4f8 = 0xdc;
            f.local_164 = FUN_00527180(f.local_2b8);
            FUN_004037b0(f.local_164, f.local_2c8, f.local_a8 + 0x20, 0);
            FUN_004091c0((&DAT_0069eb33)[f.local_2bc * 0xe78], 0x43, f.local_a8 + 0x30, 0x80, 0x1e, DAT_006f7344);
        }
    }
    if (f.local_20c[0] < 0x19) {
        f.local_2b8 = f.local_2ac[f.local_20c[0] + 2];
        if ((&DAT_00647460)[f.local_2b8] == 0) {
            f.local_ac = (int)*(short *)(f.local_2b8 * 0x606 + 0x22 + DAT_00638ba8);
            f.local_2c4 = FUN_00520450(FUN_004087b0(f.local_ac));
            f.local_2bc = (int)*(short *)(f.local_2b8 * 0x606 + 0x24 + DAT_00638ba8);
            f.local_148 = f.local_20c[0] + 1;
            f.local_a8 = 300;
            FUN_004091c0(f.local_148, 0x140, f.local_a8, 0x21, 0x21, DAT_00713cf0);
            f.local_2c8 = FUN_0040d810(f.local_2c4, 0x165, f.local_a8, 0xdc, 0, 0);
            DAT_006dd4f8 = 0xb;
            f.local_2c8 = FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[f.local_2bc * 0xe78] * 0x14,
                0x165, f.local_a8 + 0x20, 0);
            DAT_006dd4f8 = 0xdc;
            f.local_158 = f.local_20c[f.local_20c[0] + 1];
            f.local_8 = f.local_20c[f.local_20c[0] + 2];
            if (*(unsigned char *)(f.local_2b8 * 0x606 + 0x21 + DAT_00638ba8) <
                *(unsigned char *)((0 + DAT_00645d00) * 0x606 + 0x21 + DAT_00638ba8)) {
                LoadStringA(DAT_006f7348, 0x12e0, &DAT_006dace0, 0xff);
                f.str_30c = &DAT_006dace0;
                sprintf(f.local_144, f.str_30c,
                    (unsigned int)*(unsigned char *)((0 + DAT_00645d00) * 0x606 + 0x21 + DAT_00638ba8) -
                    (unsigned int)*(unsigned char *)(f.local_2b8 * 0x606 + 0x21 + DAT_00638ba8));
            }
            else {
                if ((&f.local_158)[0] > f.local_8) {
                    f.local_8 = f.local_158 - f.local_8;
                }
                else {
                    f.local_8 = f.local_8 - f.local_158;
                }
                f.local_2ac[0] = f.local_8 / 360000;
                f.local_16c = f.local_2ac[0];
                f.local_8 = f.local_8 - f.local_2ac[0] * 360000;
                f.local_2ac[0] = f.local_8 / 6000;
                f.local_15c = f.local_2ac[0];
                f.local_8 = f.local_8 - f.local_2ac[0] * 6000;
                f.local_2ac[0] = f.local_8 / 100;
                f.local_160 = f.local_2ac[0];
                f.local_8 = f.local_8 - f.local_2ac[0] * 100;
                f.local_168 = f.local_8;
                sprintf(f.local_144, s__d___2d___2d_0071c2b4, f.local_15c, f.local_160, f.local_168);
            }
            f.local_2c8 = FUN_004039a0(f.local_144, f.local_2c8 + 10, f.local_a8 + 0x20, 0);
            DAT_006dd4f8 = 0xb;
            LoadStringA(DAT_006f7348, 0x233e, &DAT_006dace0, 0xff);
            f.str_310 = &DAT_006dace0;
            f.local_2c8 = FUN_004039a0(f.str_310, f.local_2c8 + 0x11, f.local_a8 + 0x20, 0);
            DAT_006dd4f8 = 0xdc;
            f.local_164 = FUN_00527180(f.local_2b8);
            FUN_004037b0(f.local_164, f.local_2c8, f.local_a8 + 0x20, 0);
            FUN_004091c0((&DAT_0069eb33)[f.local_2bc * 0xe78], 0x165, f.local_a8 + 0x30, 0x80, 0x1e, DAT_006f7344);
        }
    }
}
