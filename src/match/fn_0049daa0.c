// MATCH: exact
// Oracle function at virtual address 0x0049daa0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern int DAT_00638ba8;
extern short DAT_00638cf0;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_0069f621;
extern char DAT_006dace0;
extern int DAT_006f7348;
extern char DAT_00718948;
extern char s___2d___2d___3d_0071894c[];
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004039a0();
unsigned char * FUN_004087b0(int param_1);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_004f5fd0(void);
int sprintf();
int strcpy();

void FUN_0049daa0(void)
{
    struct {
        int cache;
        int driver;
        int dead;
        int y;
        char text[100];
        int loop;
    } f;

    f.dead = (int)DAT_00638cf0;
    f.y = 0x20;
    for (f.loop = 0; f.loop < 3; f.loop = f.loop + 1) {
        f.driver = (int)(char)(&DAT_0069f621)[DAT_00638cf0 * 0xe78 + f.loop];
        if (f.driver >= 0) {
            f.y = f.y + 0xf;
            FUN_00427b70(0x1e, f.y, 0x104, 0xf, 0xb);
            FUN_004039a0(FUN_004087b0((int)*(short *)(f.driver * 0x606 + 0x22 + DAT_00638ba8)), 0x2e, f.y, 0);
            FUN_004039a0(&DAT_0069e0f0 +
                (unsigned int)(unsigned char)(&DAT_0069eb30)
                [*(short *)(f.driver * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] * 0x14, 0x9f,
                f.y, 0);
            if (*(short *)(f.driver * 0x606 + 0x4fc + DAT_00638ba8) == 9999) {
                LoadStringA(DAT_006f7348, 0x2672, &DAT_006dace0, 0xff);
                f.cache = (int)&DAT_006dace0;
                strcpy(f.text, f.cache);
                FUN_004039a0(&DAT_00718948, 0x21, f.y, 0);
            }
            else {
                FUN_004037b0(*(short *)(f.driver * 0x606 + 0x502 + DAT_00638ba8) + 1, 0x21, f.y, 0);
                sprintf(f.text, s___2d___2d___3d_0071894c,
                    (int)*(short *)(f.driver * 0x606 + 0x4fc + DAT_00638ba8),
                    (int)*(short *)(f.driver * 0x606 + 0x4fe + DAT_00638ba8),
                    (int)*(short *)(f.driver * 0x606 + 0x500 + DAT_00638ba8));
            }
            FUN_004039a0(f.text, 0xd8, f.y, 0);
        }
    }
    FUN_004f5fd0();
}
