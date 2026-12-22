// MATCH: exact
// Oracle function at virtual address 0x0050bab0.

extern int network_mode;
extern unsigned char session_type;
extern int active_control;
void FUN_004b3530();
void FUN_00450010();
void FUN_00407920();
void FUN_00407790();
int FUN_0050b920();
void FUN_0050bca0();
void FUN_00507f90();
void FUN_00523150();

void FUN_0050bab0()
{
    if (active_control == 0) {
    } else {
        if (session_type == 5) {
            FUN_004b3530(0x30, 0);
            FUN_00450010(0);
            FUN_00450010(1);
            FUN_00407920();
            FUN_00407790(FUN_0050b920, 8);
        } else {
            FUN_0050bca0();
            FUN_00507f90(0x5dc);
            if (network_mode != 0 && network_mode == 2) {
                FUN_00523150();
            }
        }
    }
}
