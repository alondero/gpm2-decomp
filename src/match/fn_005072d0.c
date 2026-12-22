// MATCH: exact
// Oracle function at virtual address 0x005072d0.

extern char DAT_0055d43c[];
extern char DAT_0055d444[];
extern char DAT_0055d451[];
extern char DAT_0055d530[];
extern int DAT_0055d540;
extern int DAT_0055d548;
extern int DAT_0055d54c;
extern char DAT_0055d550[];
extern int DAT_0055d5b0;
extern char DAT_0055dbb0[];
extern int DAT_0057b2d2;
extern int DAT_0057b2d6;
extern int network_player;
extern int DAT_0057b2f2;
extern int DAT_0057b2f6;
extern int DAT_0057b2fa;
extern int main_window;
extern int DAT_0071b958;
extern int DAT_0071b95c;
extern int DAT_0071b960;
struct block_24 { char bytes[24]; };
extern int centre_window();
extern int FUN_00504bb0();
extern int send_packet();
extern int FUN_00508460();
__declspec(dllimport) int __stdcall BringWindowToTop(int);
__declspec(dllimport) int __stdcall MessageBeep(int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

void FUN_005072d0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_30;
        int local_2c;
        int local_28;
        char pad_1[8];
        int local_1c;
        char pad_2[8];
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_2c = param_2;
    _f.local_4 = param_2;
    _f.local_c = param_2;
    _f.local_8 = _f.local_4;
    _f.local_10 = _f.local_4;
    switch (*(int *)(param_1 + 2)) {
    case 0:
        _f.local_30 = SendMessageA(DAT_0057b2d6, 0x180, 0, param_2);
        SendMessageA(DAT_0057b2d6, 0x186, _f.local_30, 0);
        if (((&network_player)[0] + 0) != *(int *)(param_1 + 0xa)) {
            if (DAT_0071b958 != 0) {
                MessageBeep(0);
            }
            if (DAT_0071b95c != 0) {
                BringWindowToTop(DAT_0057b2d2);
            }
            if (DAT_0071b960 != 0) {
                centre_window(DAT_0057b2d2, main_window);
            }
        }
        return;
    case 8:
        *(char *)(DAT_0055d444 + *(int *)(param_1 + 0xa) + *(int *)(param_2) * 0x32) = 1;
        (*(int *)(DAT_0055d43c + *(int *)(param_2) * 0x32))--;
        if (*(int *)(DAT_0055d43c + *(int *)(param_2) * 0x32) == 0) {
            FUN_00504bb0(*(int *)(param_2));
            if ((*(unsigned char *)(DAT_0055d451 + *(int *)(param_2) * 0x32) & 1) != 0) {
                FUN_00508460();
            }
        }
        return;
    case 0xa:
        send_packet(9, 0, *(int *)(param_1 + 0xa), 0, *(int *)(param_2));
        return;
    case 9:
        return;
    case 1:
        return;
    case 3:
        if (DAT_0057b2f2 != 0) {
            (*(int (*)())DAT_0057b2f2)(_f.local_4, (int)&_f.local_28);
        }
        send_packet(4, 0, *(int *)(param_1 + 0xa), 0, (int)&_f.local_28);
        return;
    case 4:
        *(int *)(_f.local_10 + 0x14) = 1;
        *(int *)(_f.local_10 + 0x10) = DAT_0055d540;
        *(struct block_24 *)(DAT_0055d550 + *(int *)(param_1 + 0xa) * 0x18) = *(struct block_24 *)(_f.local_10);
        DAT_0055d54c++;
        if ((DAT_0055d548 + 0) <= DAT_0055d54c && DAT_0055d5b0 != 0 && DAT_0055d548 != 0) {
            (*(int (*)())DAT_0055d5b0)((int)DAT_0055d530);
        }
        return;
    case 5:
        if (DAT_0057b2fa != 0) {
            (*(int (*)())DAT_0057b2fa)(param_1, _f.local_c + 4, (int)&_f.local_28);
        }
        send_packet(6, 0, *(int *)(param_1 + 0xa), 0, _f.local_1c, _f.local_28);
        return;
    case 6:
        if (*(int *)DAT_0055dbb0 != 0) {
            (*(int (*)())*(int *)DAT_0055dbb0)(param_1, (int)(DAT_0055dbb0 + 4), param_2);
        }
        return;
    case 7:
        if (DAT_0057b2f2 != 0) {
            (*(int (*)())DAT_0057b2f2)(_f.local_4, (int)&_f.local_28);
        }
        return;
    default:
        if (DAT_0057b2f6 != 0) {
            (*(int (*)())DAT_0057b2f6)(param_1, param_2);
        }
        return;
    }
}
