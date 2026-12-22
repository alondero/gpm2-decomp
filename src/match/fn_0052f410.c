// MATCH: exact
// Oracle function at virtual address 0x0052f410.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern short DAT_00638bb0;
extern short DAT_00638cf0;
extern short DAT_00645d00;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern short DAT_0067db2c;
extern char DAT_006dace0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
unsigned char * FUN_004087b0(int param_1);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
unsigned int FUN_0044d6d0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00477ad0(int param_1, int param_2);
int FUN_00482840(unsigned int param_1, unsigned int param_2);
int FUN_00484bc0(int param_1);
int FUN_004875c0(void);
int FUN_00489aa0(unsigned int param_1, int param_2);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int FUN_004a1850(void);
int FUN_004f7d80(int param_1, unsigned int param_2);
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);
unsigned int FUN_0052fb30(int param_1, UINT param_2);
int FUN_00531b40(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_00532960(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int sprintf();
int strcpy();

void FUN_0052f410(void)
{
    struct {
        int ss;
        int cc;
        int ff;
        int vv;
        int ii;
        int cccc;
        int sprite;
        char name[52];
        char message[52];
        char text[200];
        unsigned char first;
        unsigned char second;
    } frame;

    if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
        frame.first = (unsigned char)DAT_0067db2c;
        frame.second = (unsigned char)DAT_00638cf0;
        FUN_00506c40(0x39, 0, 0xfc, 0, &frame.first, 2);  }
    else {
        if (DAT_0066dc37 != 5) {
            if ((DAT_0066dc37 == 2) && (FUN_0052fb30((int)DAT_00645d00, 0x3b6e) == 0)) {
                return;
            }
            if ((*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x87) ||
                ((*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x82 ||
                (*(unsigned char *)(DAT_00645d00 * 0x606 + 0x20 + DAT_00638ba8) <=
                *(unsigned char *)(DAT_00645d00 * 0x606 + 0x22 - 1 + DAT_00638ba8))))) {
                if ((DAT_0066dc37 == 1) || ((DAT_0066e508 & 8) != 0)) {
                    LoadStringA(DAT_006f7348, 0x240f, &DAT_006dace0, 0xff);
                    frame.cccc = (int)&DAT_006dace0;
                    strcpy(frame.message, frame.cccc);
                }
                else if (DAT_0066dc37 == 2) {
                    LoadStringA(DAT_006f7348, 0x240e, &DAT_006dace0, 0xff);
                    frame.ii = (int)&DAT_006dace0;
                    strcpy(frame.message, frame.ii);
                }
                else {
                    LoadStringA(DAT_006f7348, 0x2410, &DAT_006dace0, 0xff);
                    frame.vv = (int)&DAT_006dace0;
                    strcpy(frame.message, frame.vv);
                }
                FUN_00477ad0((int)FUN_004087b0((int)*(short *)(DAT_00645d00 * 0x606 + 0x22 + DAT_00638ba8)), (int)frame.name);
                LoadStringA(DAT_006f7348, 0x1bf5, &DAT_006dace0, 0xff);
                frame.ff = (int)&DAT_006dace0;
                sprintf(frame.text, frame.ff, frame.name, frame.message);
                if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0) &&
                    (*(short *)(DAT_00645d00 * 0x606 + 0x24 + DAT_00638ba8) != DAT_0057b2e6)) {
                    LoadStringA(DAT_006f7348, 0x1bf6, &DAT_006e8a00, 0xff);
                    frame.cc = (int)&DAT_006e8a00;
                    FUN_00531b40((int)*(short *)(DAT_00645d00 * 0x606 + 0x24 + DAT_00638ba8), DAT_006e932c,
                        frame.text, frame.cc, 0);
                }
                else {
                    LoadStringA(DAT_006f7348, 0x1bf6, &DAT_006e8a00, 0xff);
                    frame.ss = (int)&DAT_006e8a00;
                    FUN_0044d6d0(DAT_006e932c, frame.text, frame.ss, 0);
                }
            }
            else if ((*(short *)(DAT_00645d00 * 0x606 + 6 + DAT_00638ba8) == 0x8d) &&
                (*(unsigned char *)(DAT_00645d00 * 0x606 + 0x514 + DAT_00638ba8) < 8)) {
                frame.sprite = 0x82;
                FUN_0049d850((int)*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8),
                    (int)*(short *)(DAT_00645d00 * 0x606 + 2 + DAT_00638ba8), 0xc, 0xc);
                if ((*(unsigned char *)(DAT_00645d00 * 0x606 + 0x21 + DAT_00638ba8) == 0) &&
                    (*(unsigned char *)(DAT_00645d00 * 0x606 + 0x514 + DAT_00638ba8) < 8)) {
                    *(unsigned short *)(DAT_00645d00 * 0x606 + 4 + DAT_00638ba8) = (&DAT_00638bb0)[frame.sprite];
                    frame.sprite = frame.sprite + 1;
                    *(unsigned short *)(DAT_00645d00 * 0x606 + DAT_00638ba8) = (&DAT_00638bb0)[frame.sprite];
                    frame.sprite = frame.sprite + 1;
                    *(unsigned short *)(DAT_00645d00 * 0x606 + 2 + DAT_00638ba8) = (&DAT_00638bb0)[frame.sprite];
                    frame.sprite = frame.sprite + 1;
                    *(short *)(DAT_00645d00 * 0x606 + 10 + DAT_00638ba8) = (&DAT_00638bb0)[frame.sprite] * 2;
                    frame.sprite = frame.sprite + 1;
                    *(unsigned short *)(DAT_00645d00 * 0x606 + 0x66 + DAT_00638ba8) = (&DAT_00638bb0)[frame.sprite];
                    frame.sprite = frame.sprite + 1;
                    *(unsigned short *)(DAT_00645d00 * 0x606 + 0x62 + DAT_00638ba8) =
                        *(unsigned short *)(DAT_00645d00 * 0x606 + 0x66 + DAT_00638ba8);
                    *(unsigned short *)(DAT_00645d00 * 0x606 + 100 + DAT_00638ba8) = 0;
                    *(unsigned short *)(DAT_00645d00 * 0x606 + 0x512 + DAT_00638ba8) = 0;
                    FUN_0044d6a0((int)*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8),
                        (int)*(short *)(DAT_00645d00 * 0x606 + 2 + DAT_00638ba8), 0xc, 0xc);
                }
                *(unsigned short *)(DAT_00645d00 * 0x606 + 0x1a + DAT_00638ba8) = 0;
                DAT_0066e508 = DAT_0066e508 & 0xff7f;
                FUN_004a1850();
                FUN_00489aa0((int)DAT_0067db2c, (int)DAT_00638cf0);
                if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
                    FUN_00532960(0, 0, 0x74, (int)DAT_00645d00, 0);
                }
                FUN_00484bc0((int)DAT_00645d00);
                FUN_00482840(0x80, 1);
                FUN_004f7d80(0, DAT_006e932c);
                FUN_004875c0();
            }
        }
    }
}
