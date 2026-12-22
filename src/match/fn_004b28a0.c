// MATCH: exact
// STUCK: while-test cmp order - equality canonicalisation fixes operand order independent of spelling; written as subtraction (99.0%) since it at least preserves oracle load order, but oracle emits cmp not sub
// Oracle function at virtual address 0x004b28a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0061b340;
extern unsigned char DAT_00629da0;
unsigned int FUN_004b2a00(void);

unsigned int FUN_004b28a0(LPCSTR param_1, LPCSTR param_2)
{
    struct {
        unsigned int local_24;
        UINT local_20;
        int local_1c;
        unsigned short local_18;
        unsigned char pad_12[2];
        unsigned char local_14;
        unsigned char pad_11[3];
        int local_10;
        char local_c[4];
        HFILE local_8;
    } s;

    s.local_10 = 0;
    s.local_14 = 0x5a;
    s.local_c[0] = 'X';
    s.local_1c = _lopen(param_1, 0x10);
    s.local_8 = _lcreat(param_2, 0);
    if ((s.local_1c == -1) || (s.local_8 == -1)) {
        _lclose(s.local_8);
        _lclose(s.local_1c);
        return 0;
    }
    {
        do {
            _lread(s.local_1c, s.local_c, 1);
            if (s.local_c[0] == 'Z') {
                break;
            }
            else if (s.local_c[0] == 'X') {
                _lread(s.local_1c, &s.local_24, 2);
                *(unsigned short *)&s.local_18 = (unsigned short)_lread(s.local_1c, &DAT_0061b340, s.local_24 & 0xffff);
                s.local_20 = FUN_004b2a00();
                if (50000 < (int)s.local_20) {
                    s.local_20 = 50000;
                }
                _lwrite(s.local_8, &DAT_00629da0, s.local_20);
                s.local_10 = s.local_20 + s.local_10;
            }
            else {
                _lclose(s.local_8);
                _lclose(s.local_1c);
                return 1;
            }
        } while ((((&s.local_24)[0] + 0) & 0xffff) == (s.local_18 & 0xffff));
        _lclose(s.local_8);
        _lclose(s.local_1c);
        return 1;
    }
}
