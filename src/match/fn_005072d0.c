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
extern int chat_window;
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

void FUN_005072d0(int param_1, int lparam)
{
    int lparam_2;
    int this_lparam;
    char unused_4[8];
    int lparam_4;
    int wparam_l;
    int lparam_5;
    int the_lparam;
    char unused_1[8];
    int this_data;
    int data;

    the_lparam = lparam;
    lparam_2 = lparam;
    lparam_5 = lparam;
    lparam_4 = lparam_2;
    this_lparam = lparam_2;
    switch (*(int *)(param_1 + 2)) {
    case 0:
        wparam_l = SendMessageA(DAT_0057b2d6, 0x180, 0, lparam);
        SendMessageA(DAT_0057b2d6, 0x186, wparam_l, 0);
        if (((&network_player)[0] + 0) != *(int *)(param_1 + 0xa)) {
            if (DAT_0071b958 != 0) {
                MessageBeep(0);
            }
            if (DAT_0071b95c != 0) {
                BringWindowToTop(chat_window);
            }
            if (DAT_0071b960 != 0) {
                centre_window(chat_window, main_window);
            }
        }
        return;
    case 8:
        *(char *)(DAT_0055d444 + *(int *)(param_1 + 0xa) + *(int *)(lparam) * 0x32) = 1;
        (*(int *)(DAT_0055d43c + *(int *)(lparam) * 0x32))--;
        if (*(int *)(DAT_0055d43c + *(int *)(lparam) * 0x32) == 0) {
            FUN_00504bb0(*(int *)(lparam));
            if ((*(unsigned char *)(DAT_0055d451 + *(int *)(lparam) * 0x32) & 1) != 0) {
                FUN_00508460();
            }
        }
        return;
    case 0xa:
        send_packet(9, 0, *(int *)(param_1 + 0xa), 0, *(int *)(lparam));
        return;
    case 9:
        return;
    case 1:
        return;
    case 3:
        if (DAT_0057b2f2 != 0) {
            (*(int (*)())DAT_0057b2f2)(lparam_2, (int)&data);
        }
        send_packet(4, 0, *(int *)(param_1 + 0xa), 0, (int)&data);
        return;
    case 4:
        *(int *)(this_lparam + 0x14) = 1;
        *(int *)(this_lparam + 0x10) = DAT_0055d540;
        *(struct block_24 *)(DAT_0055d550 + *(int *)(param_1 + 0xa) * 0x18) = *(struct block_24 *)(this_lparam);
        DAT_0055d54c++;
        if ((DAT_0055d548 + 0) <= DAT_0055d54c && DAT_0055d5b0 != 0 && DAT_0055d548 != 0) {
            (*(int (*)())DAT_0055d5b0)((int)DAT_0055d530);
        }
        return;
    case 5:
        if (DAT_0057b2fa != 0) {
            (*(int (*)())DAT_0057b2fa)(param_1, lparam_5 + 4, (int)&data);
        }
        send_packet(6, 0, *(int *)(param_1 + 0xa), 0, this_data, data);
        return;
    case 6:
        if (*(int *)DAT_0055dbb0 != 0) {
            (*(int (*)())*(int *)DAT_0055dbb0)(param_1, (int)(DAT_0055dbb0 + 4), lparam);
        }
        return;
    case 7:
        if (DAT_0057b2f2 != 0) {
            (*(int (*)())DAT_0057b2f2)(lparam_2, (int)&data);
        }
        return;
    default:
        if (DAT_0057b2f6 != 0) {
            (*(int (*)())DAT_0057b2f6)(param_1, lparam);
        }
        return;
    }
}
