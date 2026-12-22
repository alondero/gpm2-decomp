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

extern unsigned int window_dc;
extern unsigned int framebuffer;
extern unsigned int main_window;
extern unsigned int memory_dc;
extern unsigned int palette;
extern unsigned char media_folder;
extern char s_I_don_t_think_this_is_a_real_PCX_00715c54[];
extern char s_PCX_loader_00715c48[];
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
unsigned int FUN_00412380(unsigned char *screen, unsigned char *param_2, int param_3, int width, int height, unsigned int flags);
int FUN_004127b0(int colours);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int set_system_colours(int colours, int count);
int __stdcall WinGSetDIBColorTable(int, int, int, int);
int free();
int malloc();
int strcat();
int strcpy();

unsigned int load_page_picture(LPCSTR name, int x, int y, int width, int height_2, unsigned int flags)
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

    f.screen = framebuffer;
    f.file = _lopen(name, 0);
    if (f.file == -1) {
        strcpy(f.filename, &media_folder);
        strcat(f.filename, name);
        f.file = _lopen(f.filename, 0);
        if (f.file == -1) {
            if ((flags & 0x20) == 0) {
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
        if ((flags & 8) != 0) {
            if (show_message(main_window, s_I_don_t_think_this_is_a_real_PCX_00715c54,
                s_PCX_loader_00715c48, 0x31) == 2) {
                return 0;
            }
            goto valid_header;
        }
        return 0;
    }
valid_header:
    if (height_2 == 0) {
        height_2 = 0x1cc;
    }
    if (width == 0) {
        width = 0x280;
    }
    f.height = (int)*(short *)(f.header + 10);
    if ((height_2 + 0) < f.height) {
        f.height = height_2;
    }
    f.file_size = _llseek(f.file, 0, 2);
    if ((flags & 2) != 0) {
        f.screen = f.screen + (((height_2 - 1) - f.height) / 2) * 0x280;
    }
    f.screen = f.screen + y * 0x280;
    f.row_width = (int)*(short *)(f.header + 0x42);
    if ((flags & 1) != 0) {
        f.x_start = (width - f.row_width) / 2;
        f.x_end = (f.x_start | 0) + f.row_width;
    }
    else {
        if ((flags & 0x40) != 0) {
            f.x_start = 0x280 - f.row_width;
            f.x_end = 0x280;
        }
        else {
            f.x_start = 0;
            f.x_end = f.row_width;
        }
    }
    f.x_start = f.x_start + x;
    f.x_end = f.x_end + x;
    f.encoded_cursor = malloc(f.file_size);
    f.encoded_allocation = f.encoded_cursor;
    if (f.encoded_cursor == (void *)0x0) {
        _lclose(f.file);
        return 0;
    }
    _llseek(f.file, 0x80, 0);
    _hread(f.file, f.encoded_cursor, f.file_size - 0x80);
    _lclose(f.file);
    if (((flags & 0x10) == 0) || ((flags & 0x80) != 0)) {
        f.encoded_cursor += f.file_size - 0x80;
        f.encoded_cursor -= 0x300;
        GetPaletteEntries(palette, 0, 0x100, f.system_palette);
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
        palette = (HPALETTE)set_system_colours(f.color_table, 0x100);
        use_palette(window_dc, palette, 0);
        WinGSetDIBColorTable(memory_dc, 0, 0x100, f.color_table);
    }
    f.encoded_cursor = f.encoded_allocation;
    if (((flags & 0x100) == 0) || 0) {
        FUN_00412380(f.screen, f.encoded_cursor, f.x_start, f.x_end, f.height, flags);
    }
    free(f.encoded_allocation);
    if ((flags & 0x80) != 0) {
        FUN_004127b0(f.color_table);
    }
    else {
        if ((flags & 4) == 0) {
            show_area(x, y, f.row_width, f.height);
        }
    }
    return 1;
}
