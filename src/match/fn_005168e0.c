// MATCH: exact
// Oracle function at virtual address 0x005168e0.

extern int DAT_0054e138;
extern int panel_y;
extern char text_buffer[];
extern int panel_x;
extern int main_window;
extern int app_instance;
extern int panel_flags;
extern int DAT_0071bfc0;
void FUN_00405b30();
void FUN_00405f00();
void FUN_00406630();
void FUN_00406770();
void FUN_004f7d80();
int FUN_005169e0();
int FUN_00516ab0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_005168e0(int mode)
{
    struct frame {
        int text;
        int ii;
    } f;

    f.ii = 0;
    DAT_0054e138 = mode;
    FUN_00405b30((int)&DAT_0071bfc0, 0xa0, 0x70, 0, (int)FUN_005169e0, (int)FUN_00516ab0);
    panel_flags |= 0x20;
    panel_y = mode * 0x16 + 0xca;
    panel_x = 0x9c;
    LoadStringA(app_instance, 0x11de, (int)text_buffer, 0xff);
    f.text = (int)text_buffer;
    FUN_00405f00(0, f.text, 0x57, 0x3d, 2, 0x63, 1, 0, 0);
    for (; f.ii < 4; f.ii++) {
        FUN_00406630(f.ii, 8, f.ii * 0x10 + 5, 0x8c, 0x10);
    }
    FUN_00406770(0);
    FUN_004f7d80(0, main_window);
}
