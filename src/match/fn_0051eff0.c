// MATCH: exact
// Oracle function at virtual address 0x0051eff0.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf

extern unsigned int DAT_0054dfb0;
extern unsigned int DAT_0054e134;
extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
extern short DAT_00638bb0;
extern unsigned char DAT_00645de0;
extern unsigned char DAT_00651250;
extern unsigned char DAT_00651252;
extern unsigned char DAT_00651254;
extern short DAT_0066d40a;
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_006adb34;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
unsigned char * FUN_004087b0(int param_1);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int FUN_004b4010(int param_1, unsigned int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int FUN_0051f4e0(int param_1, int param_2);
int FUN_0052e690(unsigned int param_1, int param_2, int param_3);
int FUN_00531b00(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00531b70(unsigned char param_1, unsigned int param_2, unsigned int param_3, char *param_4, char *param_5, unsigned char param_6);
int rand();
int sprintf();

void FUN_0051eff0(void)
{
    struct {
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        int loop;
        int random;
        int flag;
        int counter;
        char text[100];
    } f;

    f.flag = 0;
    for (f.loop = 0; f.loop < 0x27; f.loop = f.loop + 1) {
        if (*(unsigned char *)(f.loop * 0x606 + 0x514 + DAT_00638ba8) >= 8) continue;
        if (*(short *)(f.loop * 0x606 + 6 + DAT_00638ba8) == 0x87) continue;
        if (*(short *)(f.loop * 0x606 + 6 + DAT_00638ba8) == 0x82) continue;
        if (*(short *)(f.loop * 0x606 + 6 + DAT_00638ba8) == 0x8d) continue;
        if (*(short *)(f.loop * 0x606 + 6 + DAT_00638ba8) == 0x85) continue;
        if (*(short *)(f.loop * 0x606 + 6 + DAT_00638ba8) == 0x13) continue;
        if (*(short *)(f.loop * 0x606 + 6 + DAT_00638ba8) == 0x8e) continue;
        f.random = ((int)(char)(&DAT_006adb34)[*(short *)(f.loop * 0x606 + 0x22 + DAT_00638ba8) * 0xae] * 0x23 + 0x1a) * rand() / 0x7fff;
        if ((f.random == 0) && (!f.flag)) {
            if (DAT_0066dc37 == 5) {
                *(unsigned short *)(f.loop * 0x606 + 6 + DAT_00638ba8) = 0x8f;
                LoadStringA(DAT_006f7348, 0x2345, &DAT_006dace0, 0xff);
                f.cache1 = (int)&DAT_006dace0;
                sprintf(f.text, f.cache1, FUN_004087b0((int)*(short *)(f.loop * 0x606 + 0x22 + DAT_00638ba8)));
                *(unsigned short *)(&DAT_00651250 + f.loop * 0xe) =
                    *(unsigned short *)(f.loop * 0x606 + 0x22 + DAT_00638ba8);
                *(unsigned short *)(&DAT_00651252 + f.loop * 0xe) =
                    *(unsigned short *)(f.loop * 0x606 + 0x24 + DAT_00638ba8);
                *(unsigned short *)(&DAT_00651254 + f.loop * 0xe) =
                    (unsigned short)*(unsigned char *)(f.loop * 0x606 + 0x21 + DAT_00638ba8);
                FUN_004b4010(0x40, 0, 1, (int)(char)(&DAT_006adb20)
                    [*(short *)(f.loop * 0x606 + 0x22 + DAT_00638ba8) * 0xae]
                    , 0, 0, 0);
            }
            else if (DAT_0066dc37 == 4) {
                DAT_0054dfb0 = 1;
                DAT_0054e134 = f.loop;
                (&DAT_00645de0)[f.loop] = 1;
                *(unsigned short *)(f.loop * 0x606 + 6 + DAT_00638ba8) = 0x13;
                f.counter = 0x82;
                *(unsigned short *)(f.loop * 0x606 + 4 + DAT_00638ba8) = (&DAT_00638bb0)[f.counter];
                f.counter = f.counter + 1;
                FUN_0049d850((int)*(short *)(f.loop * 0x606 + DAT_00638ba8),
                    (int)*(short *)(f.loop * 0x606 + 2 + DAT_00638ba8), 8, 8);
                FUN_0051f4e0(f.loop, 10);
                LoadStringA(DAT_006f7348, 0x2346, &DAT_006dace0, 0xff);
                f.cache2 = (int)&DAT_006dace0;
                sprintf(f.text, f.cache2, FUN_004087b0((int)*(short *)(f.loop * 0x606 + 0x22 + DAT_00638ba8)));
            }
            FUN_0052e690(0xc, f.loop, 0xffffffff);
            if (DAT_0057b2ee != 0) {
                LoadStringA(DAT_006f7348, 0x2347, &DAT_006dace0, 0xff);
                f.cache3 = (int)&DAT_006dace0;
                FUN_00531b70(1, 0xfb, DAT_006e932c, f.text, f.cache3, 0);
            }
            else if (DAT_0066d40a != 0) {
                LoadStringA(DAT_006f7348, 0x2347, &DAT_006dace0, 0xff);
                f.cache4 = (int)&DAT_006dace0;
                FUN_00531b00(DAT_006e932c, f.text, f.cache4, 0);
            }
            f.flag = 1;
        }
    }
}
