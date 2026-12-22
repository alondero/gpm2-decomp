// MATCH: exact
// Oracle function at virtual address 0x00521d40.

extern char text_buffer[];
extern int app_instance;
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int strcpy();

void retirement_reason(int incident, int text)
{
    int text_e;
    int text_16;
    int text_b;
    int text_d;
    int text_4;
    int text_h;
    int text_9;
    int text_g;
    int text_a;
    int text_f;
    int this_text;
    int text_6;
    int text_8;
    int text_3;
    int the_text;
    int text_2;
    int text_5;
    int text_7;

    switch (incident) {
    case 1:
        LoadStringA(app_instance, 0x2324, (int)text_buffer, 0xff);
        text_9 = (int)text_buffer;
        strcpy(text, text_9);
        return;
    case 2:
        LoadStringA(app_instance, 0x2325, (int)text_buffer, 0xff);
        this_text = (int)text_buffer;
        strcpy(text, this_text);
        return;
    case 0xa:
        LoadStringA(app_instance, 0x2357, (int)text_buffer, 0xff);
        text_16 = (int)text_buffer;
        strcpy(text, text_16);
        return;
    case 0xb:
        LoadStringA(app_instance, 0x2326, (int)text_buffer, 0xff);
        text_a = (int)text_buffer;
        strcpy(text, text_a);
        return;
    case 0xc:
        LoadStringA(app_instance, 0x2327, (int)text_buffer, 0xff);
        text_2 = (int)text_buffer;
        strcpy(text, text_2);
        return;
    case 3:
        LoadStringA(app_instance, 0x2328, (int)text_buffer, 0xff);
        the_text = (int)text_buffer;
        strcpy(text, the_text);
        return;
    case 4:
        LoadStringA(app_instance, 0x2329, (int)text_buffer, 0xff);
        text_b = (int)text_buffer;
        strcpy(text, text_b);
        return;
    case 5:
        LoadStringA(app_instance, 0x232a, (int)text_buffer, 0xff);
        text_3 = (int)text_buffer;
        strcpy(text, text_3);
        return;
    case 6:
        LoadStringA(app_instance, 0x232b, (int)text_buffer, 0xff);
        text_4 = (int)text_buffer;
        strcpy(text, text_4);
        return;
    case 7:
        LoadStringA(app_instance, 0x232c, (int)text_buffer, 0xff);
        text_d = (int)text_buffer;
        strcpy(text, text_d);
        return;
    case 8:
        LoadStringA(app_instance, 0x232d, (int)text_buffer, 0xff);
        text_5 = (int)text_buffer;
        strcpy(text, text_5);
        return;
    case 9:
        LoadStringA(app_instance, 0x232e, (int)text_buffer, 0xff);
        text_e = (int)text_buffer;
        strcpy(text, text_e);
        return;
    case 0xd:
        LoadStringA(app_instance, 0x232f, (int)text_buffer, 0xff);
        text_6 = (int)text_buffer;
        strcpy(text, text_6);
        return;
    case 0xe:
        LoadStringA(app_instance, 0x2330, (int)text_buffer, 0xff);
        text_f = (int)text_buffer;
        strcpy(text, text_f);
        return;
    case 0xf:
        LoadStringA(app_instance, 0x2331, (int)text_buffer, 0xff);
        text_7 = (int)text_buffer;
        strcpy(text, text_7);
        return;
    case 0x46:
        LoadStringA(app_instance, 0x2408, (int)text_buffer, 0xff);
        text_g = (int)text_buffer;
        strcpy(text, text_g);
        return;
    case 0x11:
        LoadStringA(app_instance, 0x276e, (int)text_buffer, 0xff);
        text_8 = (int)text_buffer;
        strcpy(text, text_8);
        return;
    default:
        LoadStringA(app_instance, 0x2332, (int)text_buffer, 0xff);
        text_h = (int)text_buffer;
        strcpy(text, text_h);
        return;
    }
}
