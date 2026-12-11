// MATCH: exact
typedef struct {
    char pad_0000[0x24];
    int metadata_0024;
    char pad_0028[0x18];
} Control517140;

extern Control517140 DAT_00692f78[];
int FUN_0044fce0();
void FUN_00512ff0();

void FUN_00517140()
{
    int pp;
    int mm;

    mm = FUN_0044fce0();
    if (mm != 9999) {
        pp = DAT_00692f78[mm].metadata_0024;
        FUN_00512ff0(pp + 0x190);
    }
}
