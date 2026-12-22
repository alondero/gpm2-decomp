// MATCH: exact
// Oracle function at virtual address 0x00405150.

extern unsigned char DAT_006dc7f0;
extern unsigned int DAT_006e5714;
extern unsigned int DAT_006e5718;
extern unsigned int _DAT_006dfb08;
int FUN_00408fa0(char *param_1);

void FUN_00405150(int param_1, unsigned int param_2, int param_3)
{
    int local_8;

    param_3 = param_3 - 2;
    _DAT_006dfb08 = 9;
    DAT_006e5714 = param_1;
    DAT_006e5718 = DAT_006e5718 + 0x10;
    FUN_00408fa0(&DAT_006dc7f0);
    _DAT_006dfb08 = 10;
    for (local_8 = 0; param_3 > (local_8 + 0); local_8 = local_8 + 1) {
        DAT_006e5714 = DAT_006e5714 + 0x10;
        FUN_00408fa0(&DAT_006dc7f0);
    }
    _DAT_006dfb08 = 0xb;
    DAT_006e5714 = DAT_006e5714 + 0x10;
    FUN_00408fa0(&DAT_006dc7f0);
}
