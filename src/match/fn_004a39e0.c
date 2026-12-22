// MATCH: exact
// Oracle function at virtual address 0x004a39e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern int DAT_00638ba8;
extern char DAT_00638bb0;
extern short DAT_00678a00;
extern char DAT_00678a02;
extern char DAT_006be700;
extern short DAT_00718778;
extern char s_tracks_track_d_ttd_00718a88[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
unsigned int FUN_00403510(LPCSTR param_1, LPCCH param_2, UINT param_3);
int FUN_004130c0(void);
int FUN_0044ead0(unsigned int param_1);
unsigned int FUN_004a1b80(int param_1, int param_2);
int sprintf();
int strcpy();

void FUN_004a39e0(int param_1)
{
    struct {
        int row;
        int helper_result;
        char text[40];
        int count;
        int packed_index;
        int dead_constant;
        int unpack_index;
    } frame;

    frame.row = 0;
    frame.count = 3;
    frame.packed_index = 0x82;
    frame.dead_constant = 0x12;
    frame.dead_constant = 0x104;
    sprintf(frame.text, s_tracks_track_d_ttd_00718a88, (int)DAT_00718778);
    if ((param_1 == 1) || (param_1 == 2)) {
        frame.count = 0x1a;
        frame.packed_index = 0;
    }
    frame.unpack_index = frame.packed_index;
    for (; frame.row < frame.count; frame.row = frame.row + 1) {
        frame.helper_result = FUN_004a1b80(frame.row, (int)*(short *)(frame.row * 0x606 + 0x62 + DAT_00638ba8));
        *(unsigned short *)(&DAT_00638bb0 + frame.packed_index * 2) =
            *(unsigned short *)(frame.row * 0x606 + 4 + DAT_00638ba8);
        frame.packed_index = frame.packed_index + 1;
        *(unsigned short *)(&DAT_00638bb0 + frame.packed_index * 2) =
            *(unsigned short *)(frame.row * 0x606 + DAT_00638ba8);
        frame.packed_index = frame.packed_index + 1;
        *(unsigned short *)(&DAT_00638bb0 + frame.packed_index * 2) =
            *(unsigned short *)(frame.row * 0x606 + 2 + DAT_00638ba8);
        frame.packed_index = frame.packed_index + 1;
        *(unsigned short *)(&DAT_00638bb0 + frame.packed_index * 2) =
            *(unsigned short *)(frame.row * 0x606 + 10 + DAT_00638ba8);
        frame.packed_index = frame.packed_index + 1;
        *(unsigned short *)(&DAT_00638bb0 + frame.packed_index * 2) =
            *(unsigned short *)(frame.row * 0x606 + 0x62 + DAT_00638ba8);
        frame.packed_index = frame.packed_index + 1;
    }
    strcpy(&DAT_006be700, frame.text);
    FUN_004130c0(0);
    if ((param_1 == 2) || (param_1 == 4)) {
        FUN_00403510(&DAT_006be700, &DAT_00638bb0, 0x140);
    }
    else {
        FUN_00403340(&DAT_006be700, &DAT_00638bb0, 0x140);
    }
    if ((param_1 == 1) || (param_1 == 3)) {
        for (frame.row = 0; frame.row < frame.count; frame.row = frame.row + 1) {
            *(unsigned short *)(frame.row * 0x606 + 4 + DAT_00638ba8) =
                *(unsigned short *)(&DAT_00638bb0 + frame.unpack_index * 2);
            frame.unpack_index = frame.unpack_index + 1;
            *(unsigned short *)(frame.row * 0x606 + DAT_00638ba8) =
                (&DAT_00678a00)[*(short *)(frame.row * 0x606 + 4 + DAT_00638ba8)];
            *(unsigned short *)(frame.row * 0x606 + 2 + DAT_00638ba8) =
                *(unsigned short *)(&DAT_00678a02 + *(short *)(frame.row * 0x606 + 4 + DAT_00638ba8) * 2);
            frame.unpack_index = frame.unpack_index + 2;
            *(unsigned short *)(frame.row * 0x606 + 10 + DAT_00638ba8) =
                *(unsigned short *)(&DAT_00638bb0 + frame.unpack_index * 2);
            frame.unpack_index = frame.unpack_index + 1;
            *(unsigned short *)(frame.row * 0x606 + 0x62 + DAT_00638ba8) =
                *(unsigned short *)(&DAT_00638bb0 + frame.unpack_index * 2);
            frame.unpack_index = frame.unpack_index + 1;
        }
    }
    FUN_0044ead0(0);
}
