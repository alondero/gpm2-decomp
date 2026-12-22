// MATCH: exact
// Oracle function at virtual address 0x00533c90.

extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern unsigned char DAT_0071c7f0;
int strcpy();
int strcat();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, char *);

void set_window_title(int mode)
{
    char the_buffer[200];
    int the_text;

    strcpy(the_buffer, "Grand Prix Manager 2");
    switch (mode) {
    case 1:
        strcat(the_buffer, (char *)&DAT_0071c7f0);
        LoadStringA(app_instance, 0x3b24, text_buffer, 0xff);
        the_text = (int)text_buffer;
        strcat(the_buffer, the_text);
        break;
    }
    SetWindowTextA(main_window, the_buffer);
}
