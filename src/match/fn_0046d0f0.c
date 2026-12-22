// MATCH: exact
// Oracle function at virtual address 0x0046d0f0.

extern char DAT_006b4780[];

int FUN_0046d0f0(int buffer)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int team;
    } _f;
#pragma pack(pop)

    _f.team = *(int *)(buffer);
    buffer += 4;
    _f.local_8 = (int)(DAT_006b4780 + ((&*(int *)(buffer))[0] + 0) * 0x90 + _f.team * 0x1b0);
    buffer += 4;
    _f.team = *(int *)(buffer);
    buffer += 4;
    *(short *)(_f.local_8 + 0x2a) = *(int *)(buffer);
    buffer += 4;
    for (_f.team = 0; _f.team < 7; _f.team++) {
        *(short *)(_f.local_8 + _f.team * 2 + 0x1c) = *(int *)(buffer);
        buffer += 4;
    }
    *(short *)(_f.local_8 + 0x1a) = *(int *)(buffer);
    buffer += 4;
    *(short *)(_f.local_8 + 0x16) = *(int *)(buffer);
    buffer += 4;
    *(short *)(_f.local_8 + 0x18) = *(int *)(buffer);
    buffer += 4;
    *(short *)(_f.local_8 + 0x1a) = *(int *)(buffer);
    buffer += 4;
    *(short *)(_f.local_8 + 0x72) = *(int *)(buffer);
    buffer += 4;
    *(short *)(_f.local_8 + 0x76) = *(int *)(buffer);
    buffer += 4;
    *(short *)(_f.local_8 + 0x74) = *(int *)(buffer);
    buffer += 4;
    *(short *)(_f.local_8 + 0x2c) = *(int *)(buffer);
    buffer += 4;
    *(char *)(_f.local_8 + 0x89) = *(char *)(buffer);
    buffer += 4;
    *(char *)(_f.local_8 + 0x8a) = *(char *)(buffer);
    buffer += 4;
    *(char *)(_f.local_8 + 0x8b) = *(char *)(buffer);
    buffer += 4;
    *(char *)(_f.local_8 + 0x8c) = *(char *)(buffer);
    buffer += 4;
    return buffer;
}
