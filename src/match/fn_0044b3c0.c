// MATCH: exact
// Oracle function at virtual address 0x0044b3c0.

extern int DAT_006973dc;
extern char DAT_0069c8d0[];
extern char DAT_0069c9b0[];
extern int panel_width;
extern int add_panel_hotspot();
extern int malloc();
extern int strcpy();
struct block_16 { char bytes[16]; };

int __stdcall FUN_0044b3c0(int param_1, int text, int param_3, int param_4, int param_5)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int buffer;
        int x;
    } _f;
#pragma pack(pop)

    _f.local_c = param_5;
    if (DAT_006973dc >= 0xa) {
        return 0;
    }
    _f.x = (unsigned int)(panel_width - 0xe0) >> 1;
    _f.buffer = malloc(0x10);
    *(struct block_16 *)(_f.buffer) = *(struct block_16 *)(param_1);
    *(int *)(DAT_0069c8d0 + DAT_006973dc * 4) = _f.buffer;
    strcpy((int)(DAT_0069c9b0 + DAT_006973dc * 0x32), text);
    add_panel_hotspot(0, _f.x, DAT_006973dc * 0x1e + 0x20, 0xe0, 0x20);
    DAT_006973dc++;
    return 1;
}
