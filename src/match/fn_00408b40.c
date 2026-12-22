// MATCH: exact
// Oracle function at virtual address 0x00408b40.

extern int glyph_index;
extern int framebuffer;
extern int DAT_006e9340;
int FUN_00408c30(char param_1, char param_2, int param_3, int param_4);

void FUN_00408b40(char param_1, char param_2)
{
    int saved_mode;
    int table;

    saved_mode = framebuffer;
    table = (int)&DAT_006e9340;
    if ((glyph_index < 0) || (glyph_index == 0x83)) {
        goto function_done;
    }
    {
        if (param_2 == 4) {
            FUN_00408c30(param_1, param_2, 0x10, 0x18);
        }
        else if (param_2 == 6) {
            FUN_00408c30(param_1, param_2, 0x14, 0x10);
        }
        else if (param_2 == 9) {
            FUN_00408c30(param_1, param_2, 0x1a, 0x1a);
        }
        else if (param_2 == '\n') {
            FUN_00408c30(param_1, param_2, 0x1a, 0x1a);
        }
        else {
            FUN_00408c30(param_1, param_2, 0x10, 0x10);
        }
    }
    return;
function_done:
    ;
}
