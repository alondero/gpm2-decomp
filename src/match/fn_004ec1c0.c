// MATCH: exact
// Oracle function at virtual address 0x004ec1c0.

extern int DAT_0071b168;
int no_key_action();
int open_page();
int add_control();
int show_page();
int FUN_004b3d40();
int FUN_004ec220();
int FUN_004ec2a0();

void FUN_004ec1c0()
{
    FUN_004b3d40(0);
    open_page(FUN_004ec220, FUN_004ec2a0, no_key_action);
    add_control(2, &DAT_0071b168, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    show_page(0);
}
