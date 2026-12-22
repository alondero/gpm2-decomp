// MATCH: exact
// Oracle function at virtual address 0x00533ff0.

extern int DAT_0054cc2c;
extern int connection_window;
extern int dde_instance_handle;
extern unsigned char dde_dialog_result;
int master_or_slave_dialog();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

int ask_master_or_slave()
{
    DAT_0054cc2c = (int)master_or_slave_dialog;
    DialogBoxParamA(dde_instance_handle, 0x66, connection_window, DAT_0054cc2c, 0);
    return dde_dialog_result;
}
