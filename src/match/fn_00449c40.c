// MATCH: exact
// Oracle function at virtual address 0x00449c40.

extern int DAT_006973e0;
extern char DAT_00697439;
extern int DAT_0069c94c;
extern char DAT_0069c994[];
extern char DAT_0069f98a;
extern char DAT_006e5724[];
extern char DAT_006e5728[];
extern int panel_control;
extern short DAT_00716256;
extern int FUN_00406e20();
extern int FUN_0043b8a0();
extern int FUN_0043be40();
extern int FUN_00446130();
extern int FUN_00446900();
extern int FUN_00446ac0();
extern int FUN_0044b210();

void FUN_00449c40(void)
{
    int local_4;

    switch (panel_control) {
    case 0:
        DAT_00716256 = *(int *)DAT_0069c994;
        DAT_0069f98a = *(char *)DAT_0069c994;
        switch (DAT_006973e0) {
        case 0:
            DAT_00697439 = 0;
            FUN_00446130();
            break;
        case 1:
            FUN_0043be40();
            break;
        case 2:
            FUN_00446900();
            break;
        case 3:
            DAT_0069c94c = *(int *)DAT_0069c994;
            FUN_0044b210();
            break;
        }
        return;
    case 1:
        FUN_00406e20(4);
        FUN_0043b8a0();
        return;
    case 7:
        panel_control = *(int *)DAT_0069c994 + 2;
        panel_control++;
        if (panel_control > 6) {
            panel_control = 2;
        }
        FUN_00449c40();
        return;
    default:
        local_4 = *(int *)DAT_0069c994;
        *(int *)DAT_0069c994 = panel_control - 2;
        if (*(int *)DAT_0069c994 != local_4) {
            FUN_00446ac0(*(int *)(DAT_006e5724 + (local_4 + 2 << 6)), *(int *)(DAT_006e5728 + (local_4 + 2 << 6)), 4, 0, 0x1cbb, local_4, 1);
            FUN_00446ac0(*(int *)(DAT_006e5724 + (*(int *)DAT_0069c994 + 2 << 6)), *(int *)(DAT_006e5728 + (*(int *)DAT_0069c994 + 2 << 6)), 4, 1, 0x1cbb, *(int *)DAT_0069c994, 1);
        }
        return;
    }
}
