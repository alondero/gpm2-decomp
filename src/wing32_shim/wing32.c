#include <windows.h>

HDC WINAPI WinGCreateDC(void)
{
    return CreateCompatibleDC(NULL);
}

BOOL WINAPI WinGRecommendDIBFormat(BITMAPINFO *format)
{
    if (!format) {
        return FALSE;
    }
    format->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    format->bmiHeader.biWidth = 320;
    format->bmiHeader.biHeight = 1;
    format->bmiHeader.biPlanes = 1;
    format->bmiHeader.biBitCount = 8;
    format->bmiHeader.biCompression = BI_RGB;
    format->bmiHeader.biSizeImage = 0;
    format->bmiHeader.biXPelsPerMeter = 0;
    format->bmiHeader.biYPelsPerMeter = 0;
    format->bmiHeader.biClrUsed = 0;
    format->bmiHeader.biClrImportant = 0;
    return TRUE;
}

HBITMAP WINAPI WinGCreateBitmap(HDC dc, BITMAPINFO *format, void **bits)
{
    void *surface = NULL;
    HBITMAP bitmap = CreateDIBSection(dc, format, DIB_RGB_COLORS, &surface, NULL, 0);
    if (bits) {
        *bits = bitmap ? surface : NULL;
    }
    return bitmap;
}

void * WINAPI WinGGetDIBPointer(HBITMAP bitmap, BITMAPINFO *format)
{
    DIBSECTION section;
    if (GetObjectW(bitmap, sizeof(section), &section) != sizeof(section)) {
        return NULL;
    }
    if (format) {
        format->bmiHeader = section.dsBmih;
    }
    return section.dsBm.bmBits;
}

UINT WINAPI WinGGetDIBColorTable(HDC dc, UINT start, UINT entries, RGBQUAD *colors)
{
    return GetDIBColorTable(dc, start, entries, colors);
}

UINT WINAPI WinGSetDIBColorTable(HDC dc, UINT start, UINT entries, RGBQUAD *colors)
{
    return SetDIBColorTable(dc, start, entries, colors);
}

HPALETTE WINAPI WinGCreateHalftonePalette(void)
{
    HDC screen = GetDC(NULL);
    HPALETTE palette = CreateHalftonePalette(screen);
    ReleaseDC(NULL, screen);
    return palette;
}

HBRUSH WINAPI WinGCreateHalftoneBrush(HDC dc, COLORREF color, INT type)
{
    (void)dc;
    (void)type;
    return CreateSolidBrush(color);
}

BOOL WINAPI WinGStretchBlt(HDC destination, INT x_destination, INT y_destination, INT width_destination, INT height_destination, HDC source, INT x_source, INT y_source, INT width_source, INT height_source)
{
    INT old_mode = SetStretchBltMode(destination, COLORONCOLOR);
    BOOL result = StretchBlt(destination, x_destination, y_destination, width_destination, height_destination, source, x_source, y_source, width_source, height_source, SRCCOPY);
    SetStretchBltMode(destination, old_mode);
    return result;
}

BOOL WINAPI WinGBitBlt(HDC destination, INT x_destination, INT y_destination, INT width, INT height, HDC source, INT x_source, INT y_source)
{
    return BitBlt(destination, x_destination, y_destination, width, height, source, x_source, y_source, SRCCOPY);
}

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, void *reserved)
{
    (void)instance;
    (void)reason;
    (void)reserved;
    return TRUE;
}
