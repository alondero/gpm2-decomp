// MATCH: exact
// Oracle function at virtual address 0x00450a70.

extern unsigned char DAT_00690a04;
extern unsigned int DAT_00692f64;
extern unsigned int DAT_00692f68;
extern unsigned int DAT_00695ef4;
extern unsigned int DAT_00695f0c;
extern unsigned int DAT_00717614;
extern unsigned int _DAT_006909f8;

void FUN_00450a70(void)
{
    if (DAT_00690a04 != 0) {
        DAT_00695ef4 = 0xffffffff;
        _DAT_006909f8 = 0xffffffff;
        DAT_00695f0c = 0xffffffff;
        DAT_00692f64 = 0xffffffff;
        DAT_00692f68 = 0xffffffff;
        DAT_00717614 = 0;
    }
}
