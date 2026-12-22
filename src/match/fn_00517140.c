// MATCH: exact
typedef struct {
    char pad_0000[0x24];
    int metadata_0024;
    char pad_0028[0x18];
} Control517140;

extern Control517140 DAT_00692f78[];
int control_under_mouse();
void FUN_00512ff0();

void FUN_00517140()
{
    int metadata_0024_4;
    int mm;

    mm = control_under_mouse();
    if (mm != 9999) {
        metadata_0024_4 = DAT_00692f78[mm].metadata_0024;
        FUN_00512ff0(metadata_0024_4 + 0x190);
    }
}
