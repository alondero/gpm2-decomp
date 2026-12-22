// MATCH: exact
// Oracle function at virtual address 0x004e5490.

extern int DAT_005be7c0;
int load_file();
void FUN_004e54c0();

void FUN_004e5490()
{
    if (load_file("records.dat", &DAT_005be7c0, 0x3c2) == 0) {
        FUN_004e54c0();
    }
}
