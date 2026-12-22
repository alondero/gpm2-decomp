// MATCH: exact
// Oracle function at virtual address 0x004e5330.

extern unsigned int DAT_0057b2ee;
extern int DAT_005be7c0;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb31;
extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_0069f2b2;
extern unsigned char DAT_0069f61c;
extern unsigned short DAT_00716120;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
int FUN_004e5490(void);
int FUN_004e5540(unsigned short *param_1);
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);
int _strdate();
int strcpy();

void FUN_004e5330(int param_1)
{
    struct Record {
        unsigned short id;
        char name[20];
        char team[20];
        unsigned short value1;
        unsigned short value2;
        unsigned short value3;
        char date[10];
        unsigned char valid;
    } *record;

    FUN_004e5490();
    record = (struct Record *)&DAT_005be7c0 + 15;
    record->id = DAT_00716120;
    strcpy(record->name, &DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[param_1 * 0xe78] * 0x14);
    strcpy(record->team, (&PTR_s_Flavio_Briatore_0071d168)[(unsigned char)(&DAT_0069eb31)[param_1 * 0xe78]]);
    record->value1 = (unsigned short)(unsigned char)(&DAT_0069f2a6)[param_1 * 0xe78];
    record->value2 = *(unsigned short *)(&DAT_0069f61c + param_1 * 0xe78);
    record->value3 = (unsigned short)(unsigned char)(&DAT_0069f2b2)[param_1 * 0xe78];
    record->valid = 1;
    _strdate(record->date);
    if (DAT_0057b2ee != 0) {
        FUN_00506c40(0x69, 0, 0xfe, 0, record, 0x3c);
    }
    FUN_004e5540(record);
}
