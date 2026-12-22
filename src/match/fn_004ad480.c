// MATCH: exact
// Oracle function at virtual address 0x004ad480.

extern int file_dialog;
extern int file_dialog_owner;
extern int file_dialog_name;
extern int file_dialog_short_name;
extern int file_dialog_flags;
extern int file_dialog_extension;
int __stdcall FUN_00539b40();

int ask_save_name(int handle, int param_2, int param_3)
{
    file_dialog_owner = handle;
    if ((file_dialog_name == 0) || (*(char *)file_dialog_name == 0)) {
        file_dialog_name = file_dialog_extension;
    }
    file_dialog_short_name = param_3;
    file_dialog_flags = 2;
    return FUN_00539b40(&file_dialog);
}
