// MATCH: exact
// Oracle function at virtual address 0x00408670.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char s_resulcar_edy_00715348[];
extern char s_tc_rc_d_edy_00715358[];
int sprintf();

void split_car_pictures(void)
{
    struct {
        HFILE hFile;
        int i;
        HFILE hFile_00;
        char name[32];
        CHAR buffer[3840];
    } s;

    s.i = 0;
    s.hFile = _lopen(s_resulcar_edy_00715348, 0);
    for (; s.i < 0x10; s.i = s.i + 1) {
        _lread(s.hFile, s.buffer, 0xf00);
        sprintf(s.name, s_tc_rc_d_edy_00715358, s.i);
        s.hFile_00 = _lcreat(s.name, 0);
        _lwrite(s.hFile_00, s.buffer, 0xf00);
        _lclose(s.hFile_00);
    }
    _lclose(s.hFile);
}
