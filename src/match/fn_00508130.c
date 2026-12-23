// MATCH: exact
// Oracle function at virtual address 0x00508130.

extern int link_app;

int read_serial_port(int param_1, int param_2, int param_3)
{
    int this_link_app;
    int result;
    this_link_app = link_app;
    if (this_link_app == 0) {
        return 0;
    }
    (*(int (__fastcall **)(int, int, int))(*(int *)(this_link_app + 0x866) + 0x5c))(*(int *)(this_link_app + 0x866), param_2, param_3);
    result = *(int *)(*(int *)(this_link_app + 0x866) + 0x18);
    if (*(int *)(*(int *)(this_link_app + 0x866) + 0xc) < 0) {
        result = result * -1;
    }
    return result;
}
