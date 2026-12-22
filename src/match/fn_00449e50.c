// MATCH: exact
// Oracle function at virtual address 0x00449e50.

extern unsigned char DAT_0069c8c4;
extern unsigned char DAT_0069c8cc;
extern unsigned char text_colour;
extern unsigned char DAT_00717398;
extern unsigned char DAT_007173a8;
extern unsigned char DAT_007173b8;
extern unsigned char DAT_007173c8;
extern unsigned char DAT_007173d8;
extern unsigned char DAT_007173e4;
extern unsigned char DAT_007173f0;
extern unsigned char DAT_00717414;
extern char s_f__gpm2_flis__s_cpal_fli_007173f8[];
int draw_text(unsigned char *text, int x, int y, int font);
int fill_area(int x, int y, int width, int height, int colour);
int show_career_options_page(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int play_movie(char *name, unsigned int script, int rate, unsigned int x, unsigned int y, unsigned int flags, unsigned int callback);
int sprintf();
int strcpy();

void FUN_00449e50(void)
{
    struct {
        int flag;
        unsigned char *local_3c[7];
        char text[20];
        char text_2[8];
    } f;

    f.local_3c[0] = &DAT_00717398;
    f.local_3c[1] = &(unsigned char)DAT_007173a8;
    f.local_3c[2] = &(unsigned char)DAT_007173b8;
    f.local_3c[3] = &DAT_007173c8;
    f.local_3c[4] = &DAT_007173d8;
    f.local_3c[5] = &DAT_007173e4;
    f.local_3c[6] = &DAT_007173f0;
    f.flag = 0;
    if (DAT_0069c8c4 >= 7) {
        f.text_2[0] = DAT_0069c8c4 + 0x3a;
        f.text_2[1] = 0;
    }
    else {
        strcpy(f.text_2, f.local_3c[DAT_0069c8c4]);
    }
    sprintf(f.text, s_f__gpm2_flis__s_cpal_fli_007173f8, f.text_2, DAT_0069c8cc + 0x41);
    fill_area(0, 0, 100, 0x14, 0xb);
    text_colour = 10;
    draw_text(f.text, 2, 2, 0);
    show_area(0, 0, 100, 0x14);
    if (play_movie(f.text, &DAT_00717414, 10, 0x9b, 0x7e, 0, (void *)FUN_00449e50) == 0) {
        if (0x13 < DAT_0069c8c4) {
            show_career_options_page();
        }
        else {
            f.flag = 1;
        }
    }
    if (DAT_0069c8cc < 0xc) {
        DAT_0069c8cc++;
    }
    else {
        DAT_0069c8c4++;
        DAT_0069c8cc = 0;
    }
    if (f.flag != 0) {
        FUN_00449e50();
    }
}
