// MATCH: exact
// Oracle function at virtual address 0x0044ddc0.

void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
__declspec(dllimport) int __stdcall CreatePalette(int);
__declspec(dllimport) int __stdcall DeleteObject(int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall RealizePalette(int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SelectPalette(int, int, int);

void clear_system_palette(void)
{
    struct {
        char buffer[1];
        char local_3ff[1];
        char local_3fe[1];
        char local_3fd[1021];
    } packet_2;
    struct {
        short local_404;
        short local_402;
    } the_record;
    int i;
    int local_40c;
    int the_dc;

    the_record.local_404 = 0x300;
    the_record.local_402 = 0x100;
    memset(packet_2.buffer, 0, 0x400);
    local_40c = 0;
    for (i = 0; i < 0x100; i++) {
        *(char *)(packet_2.buffer + i * 4) = 0;
        *(char *)(packet_2.local_3ff + i * 4) = 0;
        *(char *)(packet_2.local_3fe + i * 4) = 0;
        *(char *)(packet_2.local_3fd + i * 4) = 4;
    }
    the_dc = GetDC(0);
    local_40c = CreatePalette((int)&the_record.local_404);
    local_40c = SelectPalette(the_dc, local_40c, 0);
    RealizePalette(the_dc);
    local_40c = SelectPalette(the_dc, local_40c, 0);
    DeleteObject(local_40c);
    ReleaseDC(0, the_dc);
}
