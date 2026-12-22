// MATCH: exact
// Oracle function at virtual address 0x005184a0.

extern int page_choice_1;
extern int main_window;
extern int graphics_buffer;
extern int panel_flags;
extern int DAT_0071c0c4;
void load_file();
void open_panel();
void FUN_004066b0(int, int, int, int, int, int);
void show_panel();
void store_window();
void push_window();
void pop_window();
void FUN_00507e90();
int FUN_00518310();
void FUN_00518580();
void FUN_005185e0();
void FUN_00518af0();
void FUN_005232f0();
void FUN_00527040();
void FUN_00533c40();

int FUN_005184a0(int mode)
{
    if (FUN_00518310(mode) == 0) {
        return 0;
    }
    page_choice_1 = mode;
    load_file("pgmfont.edy", graphics_buffer, 0x2e40);
    FUN_00518580();
    FUN_00507e90();
    push_window(0);
    FUN_005232f0();
    FUN_00527040();
    open_panel((int)&DAT_0071c0c4, 0, 0, 1, FUN_005185e0, FUN_00518af0);
    panel_flags |= 0x20;
    FUN_004066b0(0, 0, 0, 0x280, 0x1cc, 0x400d);
    store_window(0, main_window);
    show_panel(0);
    pop_window();
    FUN_00533c40();
    return 1;
}
