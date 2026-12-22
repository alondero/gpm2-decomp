// MATCH: exact
// Oracle function at virtual address 0x00509fa0.

extern int _close();
extern int _eof();
extern int _errno();
extern int _filelength();
extern int _open();
extern int _read();
extern int _write();
extern int free();
extern int malloc();

int FUN_00509fa0(int name, int text)
{
    int local_8;
    int size_9;
    int the_buffer;
    int local_10;

    size_9 = 0xff00;
    local_10 = _open(name, 0x8000);
    if (local_10 == -1) {
        return *(int *)(_errno());
    }
    local_8 = _open(text, 0x8502, 0x180);
    if (*(int *)(_errno()) == 0x11) {
        local_8 = _open(text, 0x8302, 0x180);
    }
    if (local_8 == -1) {
        return *(int *)(_errno());
    }
    if ((unsigned int)_filelength(local_10) < size_9) {
        size_9 = _filelength(local_10);
    }
    the_buffer = malloc(size_9);
    if (the_buffer == 0) {
        size_9 = 0x2ee0;
        the_buffer = malloc(size_9);
        if (the_buffer == 0) {
            return 0xc;
        }
    }
    while (_eof(local_10) == 0) {
        size_9 = _read(local_10, the_buffer, size_9);
        if (size_9 == -1) {
            return *(int *)(_errno());
        }
        size_9 = _write(local_8, the_buffer, size_9);
        if (size_9 == -1) {
            return *(int *)(_errno());
        }
    }
    _close(local_10);
    _close(local_8);
    free(the_buffer);
    return 0;
}
