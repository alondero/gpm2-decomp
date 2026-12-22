// MATCH: exact
// Oracle function at virtual address 0x004725b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char DAT_0069c874;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_0069ec14;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_00717d80;
int draw_panel_text();
unsigned char * driver_name(int param_1);
int FUN_0040bd30(char param_1);
int FUN_00472930(void);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int sprintf();

void FUN_004725b0(void)
{
    struct {
        char *row_format;
        char *row3;
        char *row2;
        char *row1;
        char *fallback;
        char *label3;
        char *label2;
        char *label1;
        char *heading2;
        char *heading1;
        int loop;
        int position;
        int width;
        char text[92];
    } frame;

    frame.position = 0x172;
    FUN_0040bd30(0x19);
    LoadStringA(app_instance, 0x3afe, &text_buffer, 0xff);
    frame.heading1 = &text_buffer;
    frame.width = draw_panel_text(frame.heading1, 0x1e, 0x40, 4, 0xb) + 10;
    LoadStringA(app_instance, 0x17c0, &text_buffer, 0xff);
    frame.heading2 = &text_buffer;
    draw_panel_text(frame.heading2, frame.width, 0x40, 6, 0xb);
    LoadStringA(app_instance, 0x2234, &text_buffer, 0xff);
    frame.label1 = &text_buffer;
    draw_panel_text(frame.label1, 0x22, 0x68, 0, 100);
    LoadStringA(app_instance, 0x2235, &text_buffer, 0xff);
    frame.label2 = &text_buffer;
    draw_panel_text(frame.label2, 0x22, 0x9a, 0, 100);
    LoadStringA(app_instance, 0x2236, &text_buffer, 0xff);
    frame.label3 = &text_buffer;
    draw_panel_text(frame.label3, 0x22, 0xcc, 0, 100);
    draw_panel_text(driver_name(DAT_0069c994), 0x22, 0x7c, 0, 100);
    draw_panel_text(driver_name(DAT_0069c998), 0x22, 0xae, 0, 100);
    if (0 <= DAT_0069c99c) {
        draw_panel_text(driver_name(DAT_0069c99c), 0x22, 0xe0, 0, 100);
    }
    else {
        LoadStringA(app_instance, 0x85c, &text_buffer, 0xff);
        frame.fallback = &text_buffer;
        draw_panel_text(frame.fallback, 0x22, 0xe0, 0, 100);
    }
    LoadStringA(app_instance, 0x2237, &text_buffer, 0xff);
    frame.row1 = &text_buffer;
    draw_panel_text(frame.row1, 0x56, 0x54, 0, 0xdc);
    LoadStringA(app_instance, 0x2238, &text_buffer, 0xff);
    frame.row2 = &text_buffer;
    draw_panel_text(frame.row2, 0xb5, 0x54, 0, 0xdc);
    LoadStringA(app_instance, 0x2239, &text_buffer, 0xff);
    frame.row3 = &text_buffer;
    draw_panel_text(frame.row3, 0x10b, 0x54, 0, 0xdc);
    LoadStringA(app_instance, 0x223a, &text_buffer, 0xff);
    frame.row_format = &text_buffer;
    sprintf(frame.text, frame.row_format, (unsigned int)(unsigned char)DAT_0069c874);
    draw_panel_text(frame.text, 0x161, 0x54, 0, 0xdc);
    frame.position = 0x36;
    text_colour = 0xb;
    for (frame.loop = 0; frame.loop < 3; frame.loop = frame.loop + 1) {
        frame.position = frame.position + 0x32;
        FUN_004a61e0(&DAT_00717d80, *(unsigned int *)(&DAT_0069ec14 + (player_team * 0xe78 + 0) + frame.loop * 4),
            0x16a, frame.position, 0);
    }
    FUN_00472930();
}
