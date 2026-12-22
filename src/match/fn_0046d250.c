// MATCH: exact
// Oracle function at virtual address 0x0046d250.

extern char DAT_006b4780[];

int FUN_0046d250(int param_1, int param_2, int param_3)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = (int)(DAT_006b4780 + param_2 * 0x1b0 + param_3 * 0x90);
    *(int *)(param_1) = param_2;
    param_1 += 4;
    *(int *)(param_1) = param_3;
    param_1 += 4;
    *(int *)(param_1) = 7;
    param_1 += 4;
    *(int *)(param_1) = *(short *)(_f.local_8 + 0x2a);
    param_1 += 4;
    for (_f.local_4 = 0; _f.local_4 < 7; _f.local_4++) {
        *(int *)(param_1) = *(short *)(_f.local_8 + _f.local_4 * 2 + 0x1c);
        param_1 += 4;
    }
    *(int *)(param_1) = *(short *)(_f.local_8 + 0x1a);
    param_1 += 4;
    *(int *)(param_1) = *(short *)(_f.local_8 + 0x16);
    param_1 += 4;
    *(int *)(param_1) = *(short *)(_f.local_8 + 0x18);
    param_1 += 4;
    *(int *)(param_1) = *(short *)(_f.local_8 + 0x1a);
    param_1 += 4;
    *(int *)(param_1) = *(short *)(_f.local_8 + 0x72);
    param_1 += 4;
    *(int *)(param_1) = *(short *)(_f.local_8 + 0x76);
    param_1 += 4;
    *(int *)(param_1) = *(short *)(_f.local_8 + 0x74);
    param_1 += 4;
    *(int *)(param_1) = *(short *)(_f.local_8 + 0x2c);
    param_1 += 4;
    *(int *)(param_1) = *(unsigned char *)(_f.local_8 + 0x89);
    param_1 += 4;
    *(int *)(param_1) = *(unsigned char *)(_f.local_8 + 0x8a);
    param_1 += 4;
    *(int *)(param_1) = *(unsigned char *)(_f.local_8 + 0x8b);
    param_1 += 4;
    *(int *)(param_1) = *(unsigned char *)(_f.local_8 + 0x8c);
    param_1 += 4;
    return param_1;
}
