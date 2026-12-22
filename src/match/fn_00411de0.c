// MATCH: exact
// Oracle function at virtual address 0x00411de0.

#define WIN32_LEAN_AND_MEAN
#define WinGSetDIBColorTable WinGSetDIBColorTable_hidden
#define free free_hidden
#define malloc malloc_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef WinGSetDIBColorTable
#undef free
#undef malloc
#undef strcat
#undef strcpy

extern unsigned int DAT_006dacd0;
extern unsigned int DAT_006dd4f4;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7380;
extern unsigned int DAT_00713cf4;
extern unsigned char DAT_00715008;
extern char s_I_don_t_think_this_is_a_real_PCX_00715c54[];
extern char s_PCX_loader_00715c48[];
UINT FUN_00408740(HDC param_1, HPALETTE param_2, BOOL param_3);
unsigned int FUN_00412380(unsigned char *param_1, unsigned char *param_2, int param_3, int param_4, int param_5, unsigned int param_6);
int FUN_004127b0(int param_1);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044dae0(int param_1, int param_2);
int __stdcall WinGSetDIBColorTable(int, int, int, int);
int free();
int malloc();
int strcat();
int strcpy();

unsigned int FUN_00411de0(LPCSTR param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6)
{
    struct frame {
        size_t file_size;
        char filename[100];
        BYTE *encoded_cursor;
        void *encoded_allocation;
        UINT counter_or_read;
        unsigned char header[128];
        int x_start;
        int palette_index;
        PALETTEENTRY system_palette[256];
        HFILE file;
        unsigned char *screen;
        BYTE color_table[1024];
        int row_width;
        int height;
        int x_end;
    } f;

    f.screen = DAT_006dd4f4;
    f.file = _lopen(param_1, 0);
    if (f.file == -1) {
        strcpy(f.filename, &DAT_00715008);
        strcat(f.filename, param_1);
        f.file = _lopen(f.filename, 0);
        if (f.file == -1) {
            if ((param_6 & 0x20) == 0) {
                for (f.counter_or_read = 0; (int)f.counter_or_read < 0x47b80; f.counter_or_read = f.counter_or_read + 1) {
                    *f.screen = 0x11;
                    f.screen = f.screen + 1;
                }
            }
            return 0;
        }
    }
    f.counter_or_read = _lread(f.file, f.header, 0x80);
    if (((char)f.header[0] != 0xa0) && ((char)f.header[1] != 5)) {
        _lclose(f.file);
        if ((param_6 & 8) != 0) {
            if (FUN_0044d760(DAT_006e932c, s_I_don_t_think_this_is_a_real_PCX_00715c54,
                s_PCX_loader_00715c48, 0x31) == 2) {
                return 0;
            }
            goto valid_header;
        }
        return 0;
    }
valid_header:
    if (param_5 == 0) {
        param_5 = 0x1cc;
    }
    if (param_4 == 0) {
        param_4 = 0x280;
    }
    f.height = (int)*(short *)(f.header + 10);
    if ((param_5 + 0) < f.height) {
        f.height = param_5;
    }
    f.file_size = _llseek(f.file, 0, 2);
    if ((param_6 & 2) != 0) {
        f.screen = f.screen + (((param_5 - 1) - f.height) / 2) * 0x280;
    }
    f.screen = f.screen + param_3 * 0x280;
    f.row_width = (int)*(short *)(f.header + 0x42);
    if ((param_6 & 1) != 0) {
        f.x_start = (param_4 - f.row_width) / 2;
        f.x_end = (f.x_start | 0) + f.row_width;
    }
    else {
        if ((param_6 & 0x40) != 0) {
            f.x_start = 0x280 - f.row_width;
            f.x_end = 0x280;
        }
        else {
            f.x_start = 0;
            f.x_end = f.row_width;
        }
    }
    f.x_start = f.x_start + param_2;
    f.x_end = f.x_end + param_2;
    f.encoded_cursor = malloc(f.file_size);
    f.encoded_allocation = f.encoded_cursor;
    if (f.encoded_cursor == (void *)0x0) {
        _lclose(f.file);
        return 0;
    }
    _llseek(f.file, 0x80, 0);
    _hread(f.file, f.encoded_cursor, f.file_size - 0x80);
    _lclose(f.file);
    if (((param_6 & 0x10) == 0) || ((param_6 & 0x80) != 0)) {
        f.encoded_cursor += f.file_size - 0x80;
        f.encoded_cursor -= 0x300;
        GetPaletteEntries(DAT_00713cf4, 0, 0x100, f.system_palette);
        for (f.palette_index = 0; f.palette_index < 0x100; f.palette_index = f.palette_index + 1) {
            f.color_table[f.palette_index * 4 + 2] = *f.encoded_cursor;
            f.encoded_cursor = f.encoded_cursor + 1;
            f.color_table[f.palette_index * 4 + 1] = *f.encoded_cursor;
            f.encoded_cursor = f.encoded_cursor + 1;
            f.color_table[f.palette_index * 4] = *f.encoded_cursor;
            f.encoded_cursor = f.encoded_cursor + 1;
            f.color_table[f.palette_index * 4 + 3] = 0;
        }
        for (f.palette_index = 0; f.palette_index < 10; f.palette_index = f.palette_index + 1) {
            f.color_table[f.palette_index * 4 + 2] = f.system_palette[f.palette_index].peRed;
            f.color_table[f.palette_index * 4 + 1] = f.system_palette[f.palette_index].peGreen;
            f.color_table[f.palette_index * 4] = f.system_palette[f.palette_index].peBlue;
            f.color_table[f.palette_index * 4 + 3] = 0;
        }
        for (f.palette_index = 0xf5; f.palette_index < 0x100; f.palette_index = f.palette_index + 1) {
            f.color_table[f.palette_index * 4 + 2] = f.system_palette[f.palette_index].peRed;
            f.color_table[f.palette_index * 4 + 1] = f.system_palette[f.palette_index].peGreen;
            f.color_table[f.palette_index * 4] = f.system_palette[f.palette_index].peBlue;
            f.color_table[f.palette_index * 4 + 3] = 0;
        }
        DAT_00713cf4 = (HPALETTE)FUN_0044dae0(f.color_table, 0x100);
        FUN_00408740(DAT_006dacd0, DAT_00713cf4, 0);
        WinGSetDIBColorTable(DAT_006f7380, 0, 0x100, f.color_table);
    }
    f.encoded_cursor = f.encoded_allocation;
    if (((param_6 & 0x100) == 0) || 0) {
        FUN_00412380(f.screen, f.encoded_cursor, f.x_start, f.x_end, f.height, param_6);
    }
    free(f.encoded_allocation);
    if ((param_6 & 0x80) != 0) {
        FUN_004127b0(f.color_table);
    }
    else {
        if ((param_6 & 4) == 0) {
            FUN_0044d6a0(param_2, param_3, f.row_width, f.height);
        }
    }
    return 1;
}
