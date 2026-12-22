// MATCH: exact
// Oracle function at virtual address 0x004725b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char DAT_0069c874;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_0069ec14;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_00717d80;
int FUN_00406de0();
unsigned char * FUN_004087b0(int param_1);
int FUN_0040bd30(char param_1);
int FUN_00472930(void);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int sprintf();

void FUN_004725b0(void)
{
    struct {
        char *row_format;
        char *row3;
        char *row2;
        char *row1;
        char *fallback;
        char *label3;
        char *label2;
        char *label1;
        char *heading2;
        char *heading1;
        int loop;
        int position;
        int width;
        char text[92];
    } frame;

    frame.position = 0x172;
    FUN_0040bd30(0x19);
    LoadStringA(DAT_006f7348, 0x3afe, &DAT_006dace0, 0xff);
    frame.heading1 = &DAT_006dace0;
    frame.width = FUN_00406de0(frame.heading1, 0x1e, 0x40, 4, 0xb) + 10;
    LoadStringA(DAT_006f7348, 0x17c0, &DAT_006dace0, 0xff);
    frame.heading2 = &DAT_006dace0;
    FUN_00406de0(frame.heading2, frame.width, 0x40, 6, 0xb);
    LoadStringA(DAT_006f7348, 0x2234, &DAT_006dace0, 0xff);
    frame.label1 = &DAT_006dace0;
    FUN_00406de0(frame.label1, 0x22, 0x68, 0, 100);
    LoadStringA(DAT_006f7348, 0x2235, &DAT_006dace0, 0xff);
    frame.label2 = &DAT_006dace0;
    FUN_00406de0(frame.label2, 0x22, 0x9a, 0, 100);
    LoadStringA(DAT_006f7348, 0x2236, &DAT_006dace0, 0xff);
    frame.label3 = &DAT_006dace0;
    FUN_00406de0(frame.label3, 0x22, 0xcc, 0, 100);
    FUN_00406de0(FUN_004087b0(DAT_0069c994), 0x22, 0x7c, 0, 100);
    FUN_00406de0(FUN_004087b0(DAT_0069c998), 0x22, 0xae, 0, 100);
    if (0 <= DAT_0069c99c) {
        FUN_00406de0(FUN_004087b0(DAT_0069c99c), 0x22, 0xe0, 0, 100);
    }
    else {
        LoadStringA(DAT_006f7348, 0x85c, &DAT_006dace0, 0xff);
        frame.fallback = &DAT_006dace0;
        FUN_00406de0(frame.fallback, 0x22, 0xe0, 0, 100);
    }
    LoadStringA(DAT_006f7348, 0x2237, &DAT_006dace0, 0xff);
    frame.row1 = &DAT_006dace0;
    FUN_00406de0(frame.row1, 0x56, 0x54, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x2238, &DAT_006dace0, 0xff);
    frame.row2 = &DAT_006dace0;
    FUN_00406de0(frame.row2, 0xb5, 0x54, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x2239, &DAT_006dace0, 0xff);
    frame.row3 = &DAT_006dace0;
    FUN_00406de0(frame.row3, 0x10b, 0x54, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x223a, &DAT_006dace0, 0xff);
    frame.row_format = &DAT_006dace0;
    sprintf(frame.text, frame.row_format, (unsigned int)(unsigned char)DAT_0069c874);
    FUN_00406de0(frame.text, 0x161, 0x54, 0, 0xdc);
    frame.position = 0x36;
    DAT_006dd4f8 = 0xb;
    for (frame.loop = 0; frame.loop < 3; frame.loop = frame.loop + 1) {
        frame.position = frame.position + 0x32;
        FUN_004a61e0(&DAT_00717d80, *(unsigned int *)(&DAT_0069ec14 + (DAT_006dc7e0 * 0xe78 + 0) + frame.loop * 4),
            0x16a, frame.position, 0);
    }
    FUN_00472930();
}
