// MATCH: exact
// Oracle function at virtual address 0x004e7a80.

extern unsigned char DAT_006ba644;
extern unsigned int DAT_00715078;
int FUN_004e59b0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_004e82b0(void);
int FUN_004e8320(void);
int FUN_004e8390(void);

void FUN_004e7a80(void)
{
    if (DAT_006ba644 != 0) {
        if (DAT_00715078 == 0x61) {
            FUN_004e82b0();
        }
        if (DAT_00715078 == 100) {
            FUN_004e8390();
        }
        if (DAT_00715078 == 0x74) {
            FUN_004e8320();
        }
        if (DAT_00715078 == 99) {
            FUN_004e59b0(0, 0, 0);
        }
    }
}
