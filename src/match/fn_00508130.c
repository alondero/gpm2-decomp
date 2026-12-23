// MATCH: exact
// Oracle function at virtual address 0x00508130.


#include "network_state.h"

int read_serial_port(int port, int buffer, int size)
{
    int this_link_app;
    int result;
    this_link_app = network.app;
    if (this_link_app == 0) {
        return 0;
    }
    (*(int (__fastcall **)(int, int, int))(*(int *)(this_link_app + 0x866) + 0x5c))(*(int *)(this_link_app + 0x866), buffer, size);
    result = *(int *)(*(int *)(this_link_app + 0x866) + 0x18);
    if (*(int *)(*(int *)(this_link_app + 0x866) + 0xc) < 0) {
        result = result * -1;
    }
    return result;
}
