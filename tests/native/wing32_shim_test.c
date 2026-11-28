#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef HDC (WINAPI *WinGCreateDCFn)(void);
typedef BOOL (WINAPI *WinGRecommendDIBFormatFn)(BITMAPINFO *);
typedef HBITMAP (WINAPI *WinGCreateBitmapFn)(HDC, BITMAPINFO *, void **);
typedef void * (WINAPI *WinGGetDIBPointerFn)(HBITMAP, BITMAPINFO *);
typedef UINT (WINAPI *WinGSetDIBColorTableFn)(HDC, UINT, UINT, RGBQUAD *);
typedef BOOL (WINAPI *WinGBitBltFn)(HDC, INT, INT, INT, INT, HDC, INT, INT);
typedef BOOL (WINAPI *WinGStretchBltFn)(HDC, INT, INT, INT, INT, HDC, INT, INT, INT, INT);

int main(void) {
    HMODULE dll = LoadLibraryA("WING32.DLL");
    if (!dll) {
        printf("load_failed\n");
        return 1;
    }
    WinGCreateDCFn create_dc = (WinGCreateDCFn)GetProcAddress(dll, "WinGCreateDC");
    WinGRecommendDIBFormatFn recommend = (WinGRecommendDIBFormatFn)GetProcAddress(dll, "WinGRecommendDIBFormat");
    WinGCreateBitmapFn create_bitmap = (WinGCreateBitmapFn)GetProcAddress(dll, "WinGCreateBitmap");
    WinGGetDIBPointerFn get_pointer = (WinGGetDIBPointerFn)GetProcAddress(dll, "WinGGetDIBPointer");
    WinGSetDIBColorTableFn set_colors = (WinGSetDIBColorTableFn)GetProcAddress(dll, "WinGSetDIBColorTable");
    WinGBitBltFn bit_blt = (WinGBitBltFn)GetProcAddress(dll, "WinGBitBlt");
    WinGStretchBltFn stretch_blt = (WinGStretchBltFn)GetProcAddress(dll, "WinGStretchBlt");
    if (!create_dc || !recommend || !create_bitmap || !get_pointer || !set_colors || !bit_blt || !stretch_blt) {
        printf("missing_export\n");
        return 2;
    }
    HDC dc = create_dc();
    if (!dc) {
        printf("create_dc_failed\n");
        return 3;
    }
    unsigned char storage[sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD)] = {0};
    BITMAPINFO *info = (BITMAPINFO *)storage;
    if (!recommend(info) || info->bmiHeader.biBitCount != 8) {
        printf("recommend_failed\n");
        return 4;
    }
    info->bmiHeader.biWidth = 8;
    info->bmiHeader.biHeight = -4;
    info->bmiHeader.biSizeImage = 8 * 4;
    info->bmiHeader.biClrUsed = 256;
    for (int i = 0; i < 256; i++) {
        info->bmiColors[i].rgbRed = (BYTE)i;
        info->bmiColors[i].rgbGreen = (BYTE)i;
        info->bmiColors[i].rgbBlue = (BYTE)i;
    }
    void *bits = NULL;
    HBITMAP bitmap = create_bitmap(dc, info, &bits);
    if (!bitmap || !bits) {
        printf("create_bitmap_failed\n");
        return 5;
    }
    memset(bits, 0x5a, 8 * 4);
    unsigned char header_storage[sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD)] = {0};
    void *again = get_pointer(bitmap, (BITMAPINFO *)header_storage);
    if (again != bits || ((BITMAPINFO *)header_storage)->bmiHeader.biWidth != 8) {
        printf("get_pointer_failed\n");
        return 6;
    }
    HGDIOBJ old = SelectObject(dc, bitmap);
    if (!old || set_colors(dc, 0, 1, info->bmiColors) != 1) {
        printf("set_colors_failed\n");
        return 7;
    }
    HDC target = create_dc();
    void *target_bits = NULL;
    HBITMAP target_bitmap = create_bitmap(target, info, &target_bits);
    if (!target_bitmap || !target_bits) {
        printf("target_create_failed\n");
        return 8;
    }
    SelectObject(target, target_bitmap);
    if (!bit_blt(target, 0, 0, 8, 4, dc, 0, 0) || ((unsigned char *)target_bits)[0] != 0x5a) {
        printf("bit_blt_failed\n");
        return 9;
    }
    memset(target_bits, 0, 8 * 4);
    if (!stretch_blt(target, 0, 0, 8, 4, dc, 0, 0, 4, 2) || ((unsigned char *)target_bits)[0] != 0x5a) {
        printf("stretch_blt_failed\n");
        return 10;
    }
    DeleteObject(bitmap);
    DeleteObject(target_bitmap);
    DeleteDC(dc);
    DeleteDC(target);
    FreeLibrary(dll);
    printf("ok\n");
    return 0;
}
