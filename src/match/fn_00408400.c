// MATCH: exact
// Oracle function at virtual address 0x00408400.

extern char text_buffer[];
extern char game_folder;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern char media_folder[];
extern char DAT_007152e0[];
extern char DAT_007152f8[];
extern int load_file();
extern int show_message();
__declspec(dllimport) int __stdcall GetPrivateProfileStringA(int, int, int, int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _llseek(int, int, int);
__declspec(dllimport) int __stdcall _lopen(int, int);
__declspec(dllimport) int __stdcall _lread(int, int, int);
extern int sprintf();
extern int toupper();

int find_media_folder(void)
{
    int title;
    int this_format;
    int f;
    int file;
    char this_name[200];
    char buffer[4];
    unsigned char letter;
    char local_90_a;
    char local_8c_p[16];
    char buffer_a[20];
    char text_9[100];
    int local_4_l;

    local_4_l = 0;
    GetPrivateProfileStringA((int)DAT_007152f8, "CD", "d:\\", (int)&local_90_a, 0x14, (int)DAT_007152e0);
    letter = game_folder;
    *(char *)media_folder = local_90_a;
    sprintf((int)(media_folder + 1), ":\\gpm2\\tunnel1.wtd");
    while (local_4_l == 0) {
        if (toupper(*(char *)media_folder) == toupper(letter)) {
        }
        else {
            local_4_l = load_file((int)media_folder, (int)buffer_a, 0x14);
        }
        if (load_file("clear.bat", (int)buffer_a, 2) != 0) {
            if (local_4_l == 0) {
                *(char *)media_folder = 0;
            }
            local_4_l = 1;
        }
        else {
            if (local_4_l != 0) {
                for (f = 0; f < 4; f++) {
                    sprintf((int)this_name, "%c:\\gpm2\\wal\\ig%d_m.wav", *(char *)media_folder, f + 1);
                    file = _lopen((int)this_name, 0);
                    _llseek(file, 0x1ea45c, 0);
                    if (_lread(file, (int)buffer, 2) != 2) {
                        local_4_l = 0;
                    }
                    _lclose(file);
                }
            }
        }
        if (local_4_l == 0) {
            LoadStringA(app_instance, 0x21fc, (int)text_buffer, 0xff);
            this_format = (int)text_buffer;
            sprintf((int)text_9, this_format, *(char *)media_folder);
            LoadStringA(app_instance, 0x21fd, (int)title_buffer, 0xff);
            title = (int)title_buffer;
            if (show_message(main_window, (int)text_9, title, 5) == 2) {
                local_4_l = 1;
                *(char *)media_folder = 0;
                return 0;
            }
        }
        else {
            sprintf((int)(media_folder + 1), ":\\gpm2\\");
        }
    }
}
