// MATCH: exact
// Oracle function at virtual address 0x00538170.

extern int DAT_00548778;
extern int network_game;
int memset();

int FUN_00538170(int param_1, int param_2, int param_3, int param_4)
{
    struct copy16 {
        int data[4];
    };
    struct {
        int leading[6];
        struct copy16 guid;
        int rest[10];
        int result;
    } aa;
    aa.result = 0x80004005;
    memset(&aa, 0, 0x50);
    aa.leading[0] = 0x50;
    if (DAT_00548778 != 0) {
        aa.guid = *(struct copy16 *)DAT_00548778;
    }
    if (network_game != 0) {
        aa.result = (*(int (__stdcall **)(int, int *, int, int, int, int))(*(int *)network_game + 0x34))(network_game, &aa, param_1, param_2, param_3, param_4);
    }
    return aa.result;
}
