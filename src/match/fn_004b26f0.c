// MATCH: exact
// Oracle function at virtual address 0x004b26f0.

#define WIN32_LEAN_AND_MEAN
#define _unlink _unlink_hidden
#include <windows.h>
#undef _unlink

extern unsigned char file_input_buffer;
extern unsigned char file_output_buffer;
int compress_block(void);
int _unlink();

unsigned int compress_file(LPCSTR name, LPCSTR other_name)
{
    struct frame {
        HFILE input;
        UINT read_count;
        CHAR end_marker[4];
        UINT write_count;
        unsigned int compressed_size;
        int failed;
        unsigned short size_word[2];
        CHAR start_marker[4];
        HFILE output;
    } f;

    f.end_marker[0] = 'Z';
    f.start_marker[0] = 'X';
    f.failed = 0;
    f.input = _lopen(name, 0x10);
    f.output = _lcreat(other_name, 0);
    if ((f.input == -1) || (f.output == -1)) {
        _lclose(f.output);
        _lclose(f.input);
        return 0;
    }
    f.read_count = 0;
    do {
        f.read_count = _lread(f.input, &file_input_buffer, 50000);
        f.compressed_size = compress_block();
        if (50000 < f.compressed_size) {
            f.compressed_size = 50000;
        }
        f.write_count = _lwrite(f.output, f.start_marker, 1);
        if ((f.write_count == 0xffffffff) || (f.write_count == 0)) {
            f.failed = 1;
        }
        else {
            f.size_word[0] = (unsigned short)f.compressed_size;
            f.write_count = _lwrite(f.output, (LPCCH)f.size_word, 2);
            if ((f.write_count == 0xffffffff) || (f.write_count == 0)) {
                f.failed = 1;
            }
            else {
                f.write_count = _lwrite(f.output, &file_output_buffer, f.compressed_size);
                if ((f.write_count == 0xffffffff) || (f.write_count == 0)) {
                    f.failed = 1;
                }
            }
        }
    } while ((f.read_count == 50000) && (f.failed == 0));
    if (f.failed == 0) {
        _lwrite(f.output, f.end_marker, 1);
    }
    _lclose(f.output);
    _lclose(f.input);
    if (f.failed != 0) {
        _unlink(other_name);
        return 0;
    }
    return 1;
}
