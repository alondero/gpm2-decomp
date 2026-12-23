// MATCH: exact
// Oracle function at virtual address 0x005082b0.

extern int closing_packet_number;
extern int link_window;
extern int link_instance;
int closing_dialog_proc();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void show_closing_dialog(int packet)
{
    int dialog_procedure;

    closing_packet_number = packet;
    dialog_procedure = (int)closing_dialog_proc;
    DialogBoxParamA(link_instance, 0x71, link_window, dialog_procedure, 0);
}
