// MATCH: exact
// Oracle function at virtual address 0x005387b0.

extern int network_player;
extern int network_players;
extern unsigned char DAT_00589f00[];
extern int DAT_005487a0;
extern int DAT_005487b0;
extern int DAT_005487dc;
extern int DAT_00589f1c;
int FUN_00538030(int);
int FUN_00537fc0(int, int, int, int, int);
int FUN_00509e50(int);
int FUN_00538a50();
int FUN_00538390(int);
void FUN_00509b10(char *);
void FUN_00538980(int);
int sprintf(char *, char *, ...);
__declspec(dllimport) int __stdcall GetComputerNameA(char *name, int *length);

int FUN_005387b0(int param_1, int param_2)
{
    struct frame {
        int length;
        int result;
        char text[200];
    } f;

    f.length = 0x14;
    GetComputerNameA((char *)DAT_00589f00 + 4, &f.length);
    DAT_005487b0 = param_2;
    if (param_2 != 0) {
        f.result = FUN_00538030(param_1);
        if (f.result < 0) {
            return 0;
        }
        network_player = 0;
        f.result = FUN_00537fc0((int)&DAT_005487dc, (int)(DAT_00589f00 + 4), 0, 0, 0);
        DAT_00589f00[network_player * 0x22 + 0x21] = 0;
        DAT_00589f00[network_player * 0x22] = 1;
    } else {
        FUN_00509e50(0x7f00);
        if (FUN_00538a50() == 0) {
            return 0;
        }
        f.result = FUN_00538390((int)&DAT_005487a0);
        if (f.result < 0) {
            return 0;
        }
        f.result = FUN_00537fc0((int)&DAT_005487dc, (int)(DAT_00589f00 + 4), 0, 0, 0);
    }
    if (f.result < 0) {
        return 0;
    }
    DAT_00589f1c = DAT_005487dc;
    network_players++;
    sprintf(f.text, "num=%d", network_players);
    FUN_00509b10(f.text);
    FUN_00538980(0);
    return 1;
}
