// MATCH: exact
// Oracle function at virtual address 0x004fb070.

extern unsigned int DAT_0058a5f8;
extern unsigned int DAT_00638ba8;
int FUN_004fb150(int param_1);
int FUN_00516ca0(int param_1);

void FUN_004fb070(char param_1)
{
    if (param_1 != -1) {
        *(unsigned char *)(DAT_0058a5f8 * 0x606 + 0x519 + DAT_00638ba8) = 100;
        *(unsigned char *)(DAT_0058a5f8 * 0x606 + 0x518 + DAT_00638ba8) = 0;
        if (param_1 == 0) {
            *(unsigned char *)(DAT_0058a5f8 * 0x606 + 0x517 + DAT_00638ba8) = 9;
        }
        else {
            *(unsigned char *)(DAT_0058a5f8 * 0x606 + 0x517 + DAT_00638ba8) = 6;
        }
        *(unsigned char *)(DAT_0058a5f8 * 0x606 + 0x511 + DAT_00638ba8) = 0;
        FUN_00516ca0(DAT_0058a5f8);
    }
    FUN_004fb150(1);
}
