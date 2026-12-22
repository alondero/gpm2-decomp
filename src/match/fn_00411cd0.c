// MATCH: exact
// Oracle function at virtual address 0x00411cd0.

extern int DAT_006b7610;
int load_file();

void FUN_00411cd0()
{
    load_file("mtcstrip.pcx", &DAT_006b7610, 0x1f40);
}
