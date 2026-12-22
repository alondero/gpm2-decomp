// MATCH: exact
// Oracle function at virtual address 0x0050a390.

extern int network_mode;
void cull_dde_packets();
void cull_packets();

void cull_waiting_packets()
{
    if (network_mode != 0) {
        if (network_mode == 2) {
            cull_dde_packets();
        } else {
            cull_packets();
        }
    }
}
