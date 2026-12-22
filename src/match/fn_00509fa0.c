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
#pragma pack(push, 1)
    struct {
        int local_10;
        int buffer;
        int local_8;
        int size;
    } _f;
#pragma pack(pop)

    _f.size = 0xff00;
    _f.local_10 = _open(name, 0x8000);
    if (_f.local_10 == -1) {
        return *(int *)(_errno());
    }
    _f.local_8 = _open(text, 0x8502, 0x180);
    if (*(int *)(_errno()) == 0x11) {
        _f.local_8 = _open(text, 0x8302, 0x180);
    }
    if (_f.local_8 == -1) {
        return *(int *)(_errno());
    }
    if ((unsigned int)_filelength(_f.local_10) < _f.size) {
        _f.size = _filelength(_f.local_10);
    }
    _f.buffer = malloc(_f.size);
    if (_f.buffer == 0) {
        _f.size = 0x2ee0;
        _f.buffer = malloc(_f.size);
        if (_f.buffer == 0) {
            return 0xc;
        }
    }
    while (_eof(_f.local_10) == 0) {
        _f.size = _read(_f.local_10, _f.buffer, _f.size);
        if (_f.size == -1) {
            return *(int *)(_errno());
        }
        _f.size = _write(_f.local_8, _f.buffer, _f.size);
        if (_f.size == -1) {
            return *(int *)(_errno());
        }
    }
    _close(_f.local_10);
    _close(_f.local_8);
    free(_f.buffer);
    return 0;
}
