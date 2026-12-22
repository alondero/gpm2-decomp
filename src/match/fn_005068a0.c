// MATCH: exact
// Oracle function at virtual address 0x005068a0.

extern char packet_buffer[];
extern char DAT_00542311;
extern char link_choice[];
extern int DAT_0054e7f2;
extern int DAT_0054e7f6;
extern char sent_file_name[];
extern char file_send_is_stored;
extern char file_being_sent[];
extern int sent_file_kind;
extern int sent_file_target;
extern int network_player;
extern int serial_transfer_wanted;
extern int send_packet();
extern int wait_for_network();
extern int write_link_packet();
extern int copy_file();
__declspec(dllimport) int __stdcall Sleep(int);
__declspec(dllimport) int __stdcall _hread(int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _llseek(int, int, int);
__declspec(dllimport) int __stdcall _lopen(int, int);
extern int free();
extern int malloc();
extern int sprintf();
extern int strcpy();
extern int strrchr();

void send_file(int target, int name, int param_3)
{
    int local_9;
    int local_2;
    int this_data;
    int local_8;
    int name_9;
    int the_file;
    int count_9;
    char this_text[200];

    goto LAB_00506937;
    strcpy((int)sent_file_name, name);
    name_9 = strrchr(name, 0x5c);
    if (name_9 != 0) {
        strcpy((int)file_being_sent, name_9 + 1);
    }
    else {
        strcpy((int)file_being_sent, name);
    }
    sent_file_kind = param_3;
    sent_file_target = target;
    serial_transfer_wanted = 0;
    file_send_is_stored = 0;
    write_link_packet(4, 0);
    return;
LAB_00506937:
    ;
    goto LAB_005069e7;
    name_9 = strrchr(name, 0x5c);
    if (name_9 != 0) {
        name_9++;
    }
    else {
        name_9 = name;
    }
    sprintf((int)this_text, "%sTempFile.Pl%d", (int)(link_choice + 0x34), network_player);
    copy_file(name, (int)this_text);
    *(char *)packet_buffer = 2;
    DAT_00542311 = (char)param_3;
    sprintf((int)(packet_buffer + 2), "TempFile.Pl%d", network_player);
    send_packet(0x17, 0, target, 0, (int)packet_buffer, 0x80);
    return;
LAB_005069e7:
    ;
    the_file = _lopen(name, 0x10);
    local_9 = _llseek(the_file, 0, 2);
    local_8 = DAT_0054e7f6;
    this_data = malloc(DAT_0054e7f6 + 3);
    if (this_data != 0) {
        send_packet(0x63, 0, target, 0, (int)&count_9, 1);
        wait_for_network(0x7d0);
        count_9 = 0;
        *(char *)(this_data) = 3;
        *(char *)(this_data + 1) = (char)param_3;
        _llseek(the_file, 0, 0);
        do {
            *(char *)(this_data + 2) = (char)count_9;
            local_2 = _hread(the_file, this_data + 3, local_8);
            if (local_8 != local_2) {
                *(char *)(this_data + 2) = *(unsigned char *)(this_data + 2) | 0x80;
            }
            send_packet(0x17, 0, target, 0, this_data, local_2 + 3);
            count_9++;
            if (DAT_0054e7f2 == 2) {
                Sleep(0x14);
            }
        } while (local_8 == local_2);
    }
    free(this_data);
    _lclose(the_file);
}
