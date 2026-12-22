// MATCH: exact
// STUCK: while-test cmp order - equality canonicalisation fixes operand order independent of spelling; written as subtraction (99.0%) since it at least preserves oracle load order, but oracle emits cmp not sub
// Oracle function at virtual address 0x004b28a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char file_input_buffer;
extern unsigned char file_output_buffer;
unsigned int expand_block(void);

unsigned int expand_file(LPCSTR name, LPCSTR other_name)
{
    struct {
        unsigned int buffer_2;
        UINT size;
        int file;
        unsigned short local_18;
        unsigned char pad_12[2];
        unsigned char local_14;
        unsigned char pad_11[3];
        int local_10;
        char buffer[4];
        HFILE file_2;
    } s;

    s.local_10 = 0;
    s.local_14 = 0x5a;
    s.buffer[0] = 'X';
    s.file = _lopen(name, 0x10);
    s.file_2 = _lcreat(other_name, 0);
    if ((s.file == -1) || (s.file_2 == -1)) {
        _lclose(s.file_2);
        _lclose(s.file);
        return 0;
    }
    {
        do {
            _lread(s.file, s.buffer, 1);
            if (s.buffer[0] == 'Z') {
                break;
            }
            else if (s.buffer[0] == 'X') {
                _lread(s.file, &s.buffer_2, 2);
                *(unsigned short *)&s.local_18 = (unsigned short)_lread(s.file, &file_input_buffer, s.buffer_2 & 0xffff);
                s.size = expand_block();
                if (50000 < (int)s.size) {
                    s.size = 50000;
                }
                _lwrite(s.file_2, &file_output_buffer, s.size);
                s.local_10 = s.size + s.local_10;
            }
            else {
                _lclose(s.file_2);
                _lclose(s.file);
                return 1;
            }
        } while ((((&s.buffer_2)[0] + 0) & 0xffff) == (s.local_18 & 0xffff));
        _lclose(s.file_2);
        _lclose(s.file);
        return 1;
    }
}
