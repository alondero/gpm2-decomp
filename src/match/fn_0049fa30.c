// MATCH: exact
// Oracle function at virtual address 0x0049fa30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_00638ba8;
extern unsigned short DAT_0066e508;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004039a0();
int FUN_00407d40(int param_1, unsigned int param_2);
unsigned char * FUN_004087b0(int param_1);
int FUN_004a0a20(int param_1);

void FUN_0049fa30(void)
{
    struct {
        int final_output;
        int final_measure;
        int second_output;
        int second_measure;
        int first_output;
        int first_measure;
        int row;
        int car;
        int row_count;
        int y;
    } f;

    f.row = 0;
    f.y = 0x20;
    if ((DAT_0066e508 & 8) != 0) {
        f.row_count = 3;
    }
    else {
        f.row_count = 6;
    }
    DAT_006dd4f8 = 10;
    goto row_loop_test;
row_loop_increment:
    f.row = f.row + 1;
row_loop_test:
    if (f.row < (f.row_count + 0)) {
        {
            f.y = f.y + 0xf;
            f.car = FUN_004a0a20(f.row);
            FUN_004039a0(FUN_004087b0((int)*(short *)(f.car * 0x606 + 0x22 + DAT_00638ba8)), 0x2e, f.y, 0);
            LoadStringA(DAT_006f7348, 0x1c02, &DAT_006dace0, 0xff);
            f.first_measure = (int)&DAT_006dace0;
            LoadStringA(DAT_006f7348, 0x1c02, &DAT_006dace0, 0xff);
            f.first_output = (int)&DAT_006dace0;
            FUN_004039a0(f.first_output, 0x11c - FUN_00407d40(f.first_measure, 0), f.y, 0);
            FUN_004039a0(&DAT_0069e0f0 +
                (unsigned int)(unsigned char)(&DAT_0069eb30)
                [*(short *)(f.car * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] * 0x14, 0x9f,
                f.y, 0);
            if (f.row != 0) {
                LoadStringA(DAT_006f7348, 0x1c03, &DAT_006dace0, 0xff);
                f.second_measure = (int)&DAT_006dace0;
                LoadStringA(DAT_006f7348, 0x1c03, &DAT_006dace0, 0xff);
                f.second_output = (int)&DAT_006dace0;
                FUN_004039a0(f.second_output, 0x10e - FUN_00407d40(f.second_measure, 0), f.y, 0);
            }
            FUN_004037b0(f.row + 1, 0x21, f.y, 0);
        }
        goto row_loop_increment;
    }
row_loop_done:
    LoadStringA(DAT_006f7348, 0x1c04, &DAT_006dace0, 0xff);
    f.final_measure = (int)&DAT_006dace0;
    LoadStringA(DAT_006f7348, 0x1c04, &DAT_006dace0, 0xff);
    f.final_output = (int)&DAT_006dace0;
    FUN_004039a0(f.final_output, 0x10e - FUN_00407d40(f.final_measure, 0), 0x2f, 0);
}
