// MATCH: exact
// Oracle function at virtual address 0x004edd70.

extern short DAT_005b04a8;
extern int FUN_004ed5e0();
extern int FUN_004ed780();
extern int FUN_004ed860();
extern int FUN_004ed9a0();
extern int FUN_004edb60();
extern int FUN_004edb80();

int FUN_004edd70(int param_1, int param_2)
{
    int i;
    int local_1;

    for (i = 0; *(short *)(param_1 + 6) > i; i++) {
        local_1 = param_2;
        param_2 += *(int *)(local_1);
        switch (*(unsigned short *)(local_1 + 4)) {
        case 0xc:
            FUN_004ed860(local_1 + 6);
            break;
        case 0xf:
            FUN_004ed780(local_1 + 6);
            break;
        case 4:
            DAT_005b04a8 = 0;
            FUN_004ed5e0(local_1 + 6);
            break;
        case 7:
            FUN_004ed9a0(local_1 + 6);
            break;
        case 0xb:
            DAT_005b04a8 = 2;
            FUN_004ed5e0(local_1 + 6);
            break;
        case 0xd:
            FUN_004edb60(local_1 + 6);
            break;
        case 0x10:
            FUN_004edb80(local_1 + 6);
            break;
        default:
            break;
        }
    }
    return 0;
}
