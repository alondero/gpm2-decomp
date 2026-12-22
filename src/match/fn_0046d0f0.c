// MATCH: exact
// Oracle function at virtual address 0x0046d0f0.

extern char DAT_006b4780[];

int FUN_0046d0f0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = *(int *)(param_1);
    param_1 += 4;
    _f.local_8 = (int)(DAT_006b4780 + ((&*(int *)(param_1))[0] + 0) * 0x90 + _f.local_4 * 0x1b0);
    param_1 += 4;
    _f.local_4 = *(int *)(param_1);
    param_1 += 4;
    *(short *)(_f.local_8 + 0x2a) = *(int *)(param_1);
    param_1 += 4;
    for (_f.local_4 = 0; _f.local_4 < 7; _f.local_4++) {
        *(short *)(_f.local_8 + _f.local_4 * 2 + 0x1c) = *(int *)(param_1);
        param_1 += 4;
    }
    *(short *)(_f.local_8 + 0x1a) = *(int *)(param_1);
    param_1 += 4;
    *(short *)(_f.local_8 + 0x16) = *(int *)(param_1);
    param_1 += 4;
    *(short *)(_f.local_8 + 0x18) = *(int *)(param_1);
    param_1 += 4;
    *(short *)(_f.local_8 + 0x1a) = *(int *)(param_1);
    param_1 += 4;
    *(short *)(_f.local_8 + 0x72) = *(int *)(param_1);
    param_1 += 4;
    *(short *)(_f.local_8 + 0x76) = *(int *)(param_1);
    param_1 += 4;
    *(short *)(_f.local_8 + 0x74) = *(int *)(param_1);
    param_1 += 4;
    *(short *)(_f.local_8 + 0x2c) = *(int *)(param_1);
    param_1 += 4;
    *(char *)(_f.local_8 + 0x89) = *(char *)(param_1);
    param_1 += 4;
    *(char *)(_f.local_8 + 0x8a) = *(char *)(param_1);
    param_1 += 4;
    *(char *)(_f.local_8 + 0x8b) = *(char *)(param_1);
    param_1 += 4;
    *(char *)(_f.local_8 + 0x8c) = *(char *)(param_1);
    param_1 += 4;
    return param_1;
}
