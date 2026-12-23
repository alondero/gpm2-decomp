// MATCH: exact
// Oracle function at virtual address 0x00412fd0.

extern char grouped_text[];
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

int __stdcall ask_amount_dialog(int handle, int param_2, int param_3, int param_4)
{
    int item_handle;

    switch (param_2 & 0xffff) {
    case 0x110:
        item_handle = GetDlgItem(handle, 0x3e8);
        SendMessageA(item_handle, 0xc, 0, (int)grouped_text);
        return 1;
    case 0x111:
        switch (param_3 & 0xffff) {
        case 1:
            item_handle = GetDlgItem(handle, 0x3e8);
            SendMessageA(item_handle, 0xd, 0x13, (int)grouped_text);
        case 2:
            EndDialog(handle, 0);
            return 1;
        }
        break;
    }
    return 0;
}
