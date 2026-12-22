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

int FUN_00509fa0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 0xff00;
    _f.local_10 = _open(param_1, 0x8000);
    if (_f.local_10 == -1) {
        return *(int *)(_errno());
    }
    _f.local_8 = _open(param_2, 0x8502, 0x180);
    if (*(int *)(_errno()) == 0x11) {
        _f.local_8 = _open(param_2, 0x8302, 0x180);
    }
    if (_f.local_8 == -1) {
        return *(int *)(_errno());
    }
    if ((unsigned int)_filelength(_f.local_10) < _f.local_4) {
        _f.local_4 = _filelength(_f.local_10);
    }
    _f.local_c = malloc(_f.local_4);
    if (_f.local_c == 0) {
        _f.local_4 = 0x2ee0;
        _f.local_c = malloc(_f.local_4);
        if (_f.local_c == 0) {
            return 0xc;
        }
    }
    while (_eof(_f.local_10) == 0) {
        _f.local_4 = _read(_f.local_10, _f.local_c, _f.local_4);
        if (_f.local_4 == -1) {
            return *(int *)(_errno());
        }
        _f.local_4 = _write(_f.local_8, _f.local_c, _f.local_4);
        if (_f.local_4 == -1) {
            return *(int *)(_errno());
        }
    }
    _close(_f.local_10);
    _close(_f.local_8);
    free(_f.local_c);
    return 0;
}
