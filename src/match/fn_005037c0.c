// MATCH: exact
// Oracle function at virtual address 0x005037c0.

extern int link_choice;
extern int main_window;
extern int DAT_0071b828;
void centre_window(int handle, int other_handle);
unsigned int strlen(char *text);
int strcat(char *text, char *text_2);
__declspec(dllimport) int __stdcall GetDlgItem(int handle, int item);
__declspec(dllimport) int __stdcall SetWindowTextA(int handle, char *text);
__declspec(dllimport) int __stdcall GetWindowTextA(int window, char *text, int length);
__declspec(dllimport) int __stdcall EndDialog(int handle, int result);
__declspec(dllimport) int __stdcall GetDC(int handle);
__declspec(dllimport) int __stdcall ReleaseDC(int handle, int dc);

int __stdcall network_folder_dialog(int dialog, int message, int wparam, int lparam)
{
    int dc;

    switch (message) {
    case 0x110:
        centre_window(dialog, main_window);
        SetWindowTextA(GetDlgItem(dialog, 0x3e8), (char *)&link_choice + 0x34);
        return 1;
    case 0xf:
        dc = GetDC(dialog);
        ReleaseDC(dialog, dc);
        return 0;
    case 0x111:
        switch (wparam) {
        case 1:
            GetWindowTextA(GetDlgItem(dialog, 0x3e8), (char *)&link_choice + 0x34, 0xc8);
            if (strlen((char *)&link_choice + 0x34) > 1 && ((char *)&link_choice)[strlen((char *)&link_choice + 0x34) + 0x33] != 0x5c) {
                strcat((char *)&link_choice + 0x34, (char *)&DAT_0071b828);
            }
        case 2:
            EndDialog(dialog, 1);
            return 1;
        }
        break;
    }
    return 0;
}
