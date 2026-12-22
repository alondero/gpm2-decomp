// MATCH: exact
// Oracle function at virtual address 0x0047f2a0.

extern int page_choice_1;
extern char DAT_0069ec30[];

int FUN_0047f2a0(int team)
{
#pragma pack(push, 1)
    struct {
        int i;
        int result;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.i = 0;
    _f.local_4 = page_choice_1;
    _f.result = 0x64;
    for (; _f.i < 0x1a; _f.i++) {
        _f.result -= *(unsigned char *)((int)((unsigned int)(int)DAT_0069ec30 + ((team + 0) * 0xe78)) + _f.i * 6);
    }
    return _f.result;
}
