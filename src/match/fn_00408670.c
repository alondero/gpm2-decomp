// MATCH: exact
// Oracle function at virtual address 0x00408670.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char s_resulcar_edy_00715348[];
extern char s_tc_rc_d_edy_00715358[];
int sprintf();

void FUN_00408670(void)
{
    struct {
        HFILE hFile;
        int local_f2c;
        HFILE hFile_00;
        char local_f24[32];
        CHAR local_f04[3840];
    } s;

    s.local_f2c = 0;
    s.hFile = _lopen(s_resulcar_edy_00715348, 0);
    for (; s.local_f2c < 0x10; s.local_f2c = s.local_f2c + 1) {
        _lread(s.hFile, s.local_f04, 0xf00);
        sprintf(s.local_f24, s_tc_rc_d_edy_00715358, s.local_f2c);
        s.hFile_00 = _lcreat(s.local_f24, 0);
        _lwrite(s.hFile_00, s.local_f04, 0xf00);
        _lclose(s.hFile_00);
    }
    _lclose(s.hFile);
}
