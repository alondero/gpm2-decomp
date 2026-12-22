// MATCH: exact
// Oracle function at virtual address 0x00537620.

extern int network_player;
extern int DAT_0071c7f8;
extern int DAT_0071c8e4;
extern int DAT_0054cca8;
int __stdcall DdeGetData(int, int, int, int);
int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);
int FUN_00534c60();
void wait_for_network();
void FUN_005354c0();
void FUN_00534e40();
void FUN_005072d0();

void FUN_00537620(int param_1)
{
    struct frame {
        int service;
        int scan;
        int zero;
        int ptr;
        int data;
        int type;
        int zero2;
    } f;

    f.data = DdeGetData(param_1, 0, 0, 0);
    if (FUN_00534c60(&f.ptr, f.data) == 0) {
        DdeGetData(param_1, f.ptr, f.data, 0);
        f.type = *(signed char *)f.ptr;
        if ((network_player + 0) != f.type) {
            f.scan = f.ptr + 1;
            if (*(int *)(f.scan + 2) != 0x4b && *(int *)(f.scan + 2) != 0x50) {
            } else {
                wait_for_network(0x5dc);
            }
            FUN_005354c0(*(signed char *)f.ptr, f.ptr, f.data);
            FUN_00534e40(&f.ptr);
            goto done;
        }
        DAT_0071c7f8 = 0;
        f.type = 1;
        FUN_005072d0((f.type * 1) + f.ptr, (f.type * 1) + f.ptr + 0x12);
        FUN_00534e40(&f.ptr);
    }
    if (network_player != 0 && DAT_0071c7f8 == 0) {
        f.service = network_player;
        f.zero = 0;
        f.zero2 = 0;
        DdeClientTransaction((int)&f.service, 4, DAT_0071c8e4, DAT_0054cca8, 1, 0x4090, -1, 0);
    }
done:
    ;
}
