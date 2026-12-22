// MATCH: exact
// Oracle function at virtual address 0x0050b0c0.

extern short DAT_0061b262;
extern short DAT_00645d02;
extern short DAT_0066d40a;
extern int page_choice_1;
int FUN_005191d0();

void FUN_0050b0c0()
{
    DAT_00645d02 = 0;
    page_choice_1 = 12;
    DAT_0066d40a = 1;
    DAT_0061b262 = 4;
    FUN_005191d0();
}
