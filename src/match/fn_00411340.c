// MATCH: exact
// Oracle function at virtual address 0x00411340.

extern unsigned int panel_y;
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int panel_width;
extern unsigned char panel_title;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00411410(int param_1, int param_2);
int FUN_0044c800(char *param_1);
int memmove();
int strchr();
int strcpy();
int strlen();

int draw_panel_title(int param_1)
{
    struct frame {
        int result;
        char *colon;
        char text[100];
    } f;

    FUN_00411410(panel_x + 7, panel_width - 0xe, 0);
    if (param_1 != 0) {
        f.result = FUN_0044c800(&panel_title);
    }
    else {
        text_colour = 0xb;
        strcpy(f.text, &panel_title);
        f.colon = strchr(f.text, 0x3a);
        if (f.colon != (char *)0x0) {
            memmove(f.colon, f.colon + 1, strlen(f.colon));
        }
        text_colour = 0xb;
        f.result = draw_text(f.text, panel_x + 0xe, panel_y + 2, 4) + 2;
    }
    return f.result;
}
