// MATCH: exact
// Oracle function at virtual address 0x0040f900.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef memset
#undef sprintf

extern unsigned int saved_screen;
extern unsigned int framebuffer;
extern char s_c__gpm2_work_map_d_dat_00715a00[];
extern char s_c__gpm2_work_new3_allcols_pcx_007159c0[];
extern char s_c__gpm2_work_new3_mapcols_pcx_007159e0[];
unsigned int save_file(LPCSTR name, LPCCH buffer, UINT size);
int load_backdrop(char *name, unsigned int flags);
int save_screen(void);
int memset();
int sprintf();

void make_colour_maps(void)
{
    unsigned char tt;
    unsigned int j;
    int i;
    unsigned char *the_screen;
    unsigned char buffer [256];
    unsigned char the_buffer [256];
    unsigned char *saved_o;
    char other_name [100];

    the_screen = framebuffer;
    saved_o = saved_screen;
    load_backdrop(s_c__gpm2_work_new3_allcols_pcx_007159c0, 0);
    save_screen();
    load_backdrop(s_c__gpm2_work_new3_mapcols_pcx_007159e0, 0);
    for (i = 0; i < 0xc; i = i + 1) {
        memset(buffer, 0xe, 0x100);
        memset(the_buffer, 0, 0x100);
        for (j = 0; j < 0x280; j = j + 1) {
            tt = *saved_o;
            if (the_buffer[tt] == 0) {
                buffer[tt] = *the_screen;
                the_buffer[tt] = 1;
            }
            saved_o = saved_o + 1;
            the_screen = the_screen + 1;
        }
        sprintf(other_name, s_c__gpm2_work_map_d_dat_00715a00, i);
        save_file(other_name, buffer, 0x100);
    }
}
