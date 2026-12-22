// MATCH: exact
// Oracle function at virtual address 0x00450a70.

extern unsigned char page_has_icon_bar;
extern unsigned int icon_label_x;
extern unsigned int icon_label_y;
extern unsigned int icon_at_mouse;
extern unsigned int icon_label;
extern unsigned int icon_label_is_shown;
extern unsigned int _DAT_006909f8;

void clear_icon_bar(void)
{
    if (page_has_icon_bar != 0) {
        icon_at_mouse = 0xffffffff;
        _DAT_006909f8 = 0xffffffff;
        icon_label = 0xffffffff;
        icon_label_x = 0xffffffff;
        icon_label_y = 0xffffffff;
        icon_label_is_shown = 0;
    }
}
