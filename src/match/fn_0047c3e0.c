// MATCH: exact
// Oracle function at virtual address 0x0047c3e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int memory_dc;
extern unsigned int palette;

void draw_3d_bar(int x, int y, int width, int height, int depth_x, int depth_y,
    int front_colour, int side_colour, int top_colour)
{
    struct frame {
        HBRUSH brush_second;
        HBRUSH brush_first;
        PALETTEENTRY colours [256];
        HGDIOBJ old_object;
        int y;
        int coord [8];
        int local_8;
    } f;

    f.local_8 = width + x;
    f.y = y;
    GetPaletteEntries(palette, 0, 0x100, f.colours);
    f.brush_first = CreateSolidBrush(RGB(f.colours[front_colour].peRed, f.colours[front_colour].peGreen, f.colours[front_colour].peBlue));
    f.old_object = SelectObject(memory_dc, f.brush_first);
    SelectObject(memory_dc, GetStockObject(7));
    y = y + height;
    height = -height;
    f.coord[0] = x;
    f.coord[1] = y;
    f.coord[2] = depth_x + x;
    f.coord[3] = y - depth_y;
    f.coord[4] = depth_x + width + x;
    f.coord[5] = y - depth_y;
    f.coord[6] = width + x;
    f.coord[7] = y;
    Polygon(memory_dc, (POINT *)f.coord, 4);
    f.brush_second = CreateSolidBrush(RGB(f.colours[top_colour].peRed, f.colours[top_colour].peGreen, f.colours[top_colour].peBlue));
    DeleteObject(SelectObject(memory_dc, f.brush_second));
    f.coord[0] = width + x;
    f.coord[1] = f.y;
    f.coord[2] = depth_x + width + x;
    f.coord[3] = f.y - depth_y;
    Polygon(memory_dc, (POINT *)f.coord, 4);
    if (height == 0) {
    }
    else {
        f.brush_first = CreateSolidBrush(RGB(f.colours[side_colour].peRed, f.colours[side_colour].peGreen, f.colours[side_colour].peBlue));
        DeleteObject(SelectObject(memory_dc, f.brush_first));
        f.coord[2] = x;
        f.coord[3] = f.y;
        f.coord[4] = x;
        f.coord[5] = y;
        Polygon(memory_dc, (POINT *)f.coord, 4);
        DeleteObject(SelectObject(memory_dc, f.old_object));
    }
}
