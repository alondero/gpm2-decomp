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
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    for (_f.local_8 = 0; *(short *)(param_1 + 6) > _f.local_8; _f.local_8++) {
        _f.local_4 = param_2;
        param_2 += *(int *)(_f.local_4);
        switch (*(unsigned short *)(_f.local_4 + 4)) {
        case 0xc:
            FUN_004ed860(_f.local_4 + 6);
            break;
        case 0xf:
            FUN_004ed780(_f.local_4 + 6);
            break;
        case 4:
            DAT_005b04a8 = 0;
            FUN_004ed5e0(_f.local_4 + 6);
            break;
        case 7:
            FUN_004ed9a0(_f.local_4 + 6);
            break;
        case 0xb:
            DAT_005b04a8 = 2;
            FUN_004ed5e0(_f.local_4 + 6);
            break;
        case 0xd:
            FUN_004edb60(_f.local_4 + 6);
            break;
        case 0x10:
            FUN_004edb80(_f.local_4 + 6);
            break;
        default:
            break;
        }
    }
    return 0;
}
