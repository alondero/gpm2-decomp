// MATCH: exact
// Oracle function at virtual address 0x00537620.

extern int network_player;
extern int DAT_0071c7f8;
extern int dde_conversation;
extern int DAT_0054cca8;
int __stdcall DdeGetData(int, int, int, int);
int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);
int allocate();
void wait_for_network();
void FUN_005354c0();
void release();
void FUN_005072d0();

void FUN_00537620(int param_1)
{
    int the_service;
    int the_scan;
    int this_zero;
    int the_ptr;
    int data_5;
    int this_type;
    int the_zero2;

    data_5 = DdeGetData(param_1, 0, 0, 0);
    if (allocate(&the_ptr, data_5) == 0) {
        DdeGetData(param_1, the_ptr, data_5, 0);
        this_type = *(signed char *)the_ptr;
        if ((network_player + 0) != this_type) {
            the_scan = the_ptr + 1;
            if (*(int *)(the_scan + 2) != 0x4b && *(int *)(the_scan + 2) != 0x50) {
            } else {
                wait_for_network(0x5dc);
            }
            FUN_005354c0(*(signed char *)the_ptr, the_ptr, data_5);
            release(&the_ptr);
            goto done;
        }
        DAT_0071c7f8 = 0;
        this_type = 1;
        FUN_005072d0((this_type * 1) + the_ptr, (this_type * 1) + the_ptr + 0x12);
        release(&the_ptr);
    }
    if (network_player != 0 && DAT_0071c7f8 == 0) {
        the_service = network_player;
        this_zero = 0;
        the_zero2 = 0;
        DdeClientTransaction((int)&the_service, 4, dde_conversation, DAT_0054cca8, 1, 0x4090, -1, 0);
    }
done:
    ;
}
