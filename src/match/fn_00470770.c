// MATCH: exact
// Oracle function at virtual address 0x00470770.

extern int DAT_006803a8;
extern int DAT_006803ac;
extern int mouse_x;
extern int mouse_y;
extern unsigned char ui_mode;
int FUN_0046f490(int param_1);
int FUN_00470100(void);

void FUN_00470770(int param_1)
{
    int uVar1;
    unsigned int uVar2;

    uVar1 = mouse_x;
    uVar2 = mouse_y;
    mouse_x = DAT_006803a8;
    mouse_y = DAT_006803ac;
    ui_mode = 0xc;
    FUN_0046f490(param_1);
    FUN_00470100();
    mouse_x = uVar1;
    mouse_y = uVar2;
}
