// MATCH: exact
// Oracle function at virtual address 0x0050a390.

extern int network_mode;
void FUN_00535a00();
void cull_packets();

void FUN_0050a390()
{
    if (network_mode != 0) {
        if (network_mode == 2) {
            FUN_00535a00();
        } else {
            cull_packets();
        }
    }
}
