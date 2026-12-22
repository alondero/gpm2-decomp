// MATCH: exact
// Oracle function at virtual address 0x005242b0.

#include "course.h"

extern char track_path[];
extern int track_picture;
extern int DAT_0068ec66;
extern int main_window;
extern int show_message();
extern int pit_course_from_picture();

void course_from_picture(void)
{
#pragma pack(push, 1)
    struct {
        int local_2c;
        int i;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = (int)(track_path + 4);
    _f.local_18 = 0x55f0;
    _f.local_14 = 0x4a38;
    _f.local_10 = 0x3e80;
    _f.local_c = 0x32c8;
    _f.local_8 = 0x2710;
    _f.i = 0;
    _f.local_20 = 1;
    _f.local_1c = _f.local_18;
    _f.local_2c = 0;
    if (show_message(main_window, "Are you sure. This clear out all information in the data file?", "Track Edit", 1) == 2) {
    }
    else {
        for (; ; _f.i++) {
            if (*(short *)(_f.local_4) == 0) {
                course.point_count = _f.i;
                return;
            }
            course.points[_f.i].x = *(short *)(_f.local_4);
            _f.local_4 += 2;
            course.points[_f.i].y = *(short *)(_f.local_4);
            _f.local_4 += 2;
            course.points[_f.i].marker = 0;
            _f.local_24 = *(unsigned char *)(course.points[_f.i].y * 0x280 + course.points[_f.i].x + track_picture);
            if (_f.local_24 >= 0x61 && _f.local_24 <= 0x68) {
                _f.local_2c = _f.local_24 - 0x61;
            }
            else {
                if (_f.local_24 >= 0x69 && _f.local_24 <= 0x6d) {
                    _f.local_1c = *(int *)((char *)(((char *)&_f - 0x190)) + _f.local_24 * 4);
                }
                else {
                    if (_f.local_24 == 0x70) {
                        DAT_0068ec66 = _f.i;
                        pit_course_from_picture();
                    }
                    else {
                        if (_f.local_24 >= 0x71 && _f.local_24 <= 0x73) {
                            course.points[_f.i].marker = _f.local_24;
                        }
                        else {
                            if (_f.local_24 == 0x75) {
                                _f.local_20 = 1 - _f.local_20;
                            }
                        }
                    }
                }
            }
            course.points[_f.i].field_0a = _f.local_20;
            course.points[_f.i].speed = _f.local_1c;
            course.points[_f.i].heading = _f.local_2c;
        }
    }
}
