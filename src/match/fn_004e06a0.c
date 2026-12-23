// MATCH: exact
// Oracle function at virtual address 0x004e06a0.

extern char draw_advice_panel[];
extern char advice_panel_action[];
extern char advice_number;
extern unsigned short game_options;
extern int panel_y;
extern char text_buffer[];
extern short player_team;
extern int app_instance;
extern char advice_seen[];
extern int open_panel();
extern int add_panel_buttons();
extern int show_panel();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int strcpy();

void show_advice_panel(int advice)
{
    int unread_9;
    int this_text;
    int text_4;
    int text_3;
    int text_5;
    int title_l;
    int height_2;
    int text_2;
    int text_6;
    int unread_8;
    int text_7;
    char text_10[92];
    int width_9;
    int the_text;
    int text;

    height_2 = 0xe4;
    width_9 = 0x1a0;
    unread_8 = 0x32;
    unread_9 = 0x32;
    switch (advice) {
        break;
    default:
        if ((game_options & 8) == 0) {
            return;
        }
        if ((*(int *)(advice_seen + player_team * 4) & 1 << advice - 0x14) != 0) {
            return;
        }
    case 0x25:
    case 0x26:
    case 0x27:
        ;
    }
    switch (advice) {
    case 0x24:
        LoadStringA(app_instance, 0x22b6, (int)text_buffer, 0xff);
        this_text = (int)text_buffer;
        strcpy((int)text_10, this_text);
        break;
    case 0x1b:
        LoadStringA(app_instance, 0x2358, (int)text_buffer, 0xff);
        text = (int)text_buffer;
        strcpy((int)text_10, text);
        break;
    case 0x1a:
    case 0x23:
    case 0x27:
        LoadStringA(app_instance, 0x22b7, (int)text_buffer, 0xff);
        the_text = (int)text_buffer;
        strcpy((int)text_10, the_text);
        break;
    case 0x25:
        width_9 -= 0x40;
        height_2 -= 0x20;
    case 0x15:
    case 0x22:
        LoadStringA(app_instance, 0x22b8, (int)text_buffer, 0xff);
        text_2 = (int)text_buffer;
        strcpy((int)text_10, text_2);
        break;
    case 0x1c:
    case 0x20:
        LoadStringA(app_instance, 0x7d4, (int)text_buffer, 0xff);
        text_3 = (int)text_buffer;
        strcpy((int)text_10, text_3);
        break;
    case 0x1d:
    case 0x28:
    case 0x29:
        LoadStringA(app_instance, 0x22b9, (int)text_buffer, 0xff);
        text_4 = (int)text_buffer;
        strcpy((int)text_10, text_4);
        break;
    case 0x17:
    case 0x18:
    case 0x21:
        LoadStringA(app_instance, 0x7d5, (int)text_buffer, 0xff);
        text_5 = (int)text_buffer;
        strcpy((int)text_10, text_5);
        break;
    case 0x14:
        LoadStringA(app_instance, 0x7d6, (int)text_buffer, 0xff);
        text_6 = (int)text_buffer;
        strcpy((int)text_10, text_6);
        break;
    default:
        LoadStringA(app_instance, 0x7d7, (int)text_buffer, 0xff);
        text_7 = (int)text_buffer;
        strcpy((int)text_10, text_7);
        break;
    }
    switch (advice) {
    case 0x15:
        unread_8 = 0x17;
        unread_9 = 0x30;
        break;
    case 0x21:
        unread_8 = 0x16;
        unread_9 = 0x33;
        break;
    case 0x1b:
        unread_8 = 0x17;
        unread_9 = 0x30;
        break;
    case 0x24:
        unread_8 = 0xf;
        unread_9 = 0x30;
        break;
    case 0x1d:
        unread_8 = 0x16;
        unread_9 = 0x2b;
        break;
    }
    LoadStringA(app_instance, 0x3b01, (int)text_buffer, 0xff);
    title_l = (int)text_buffer;
    open_panel(title_l, width_9, height_2, 0, (int)draw_advice_panel, (int)advice_panel_action);
    panel_y = 0x3c;
    advice_number = (char)advice;
    add_panel_buttons(1);
    show_panel(0);
}
