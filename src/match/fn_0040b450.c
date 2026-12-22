// MATCH: exact
// Oracle function at virtual address 0x0040b450.

extern short page_context;
extern unsigned int DAT_0067dc3c;
extern unsigned char season_number;
int FUN_00412a50(unsigned int icon);
int FUN_00453970(unsigned int icon);
int FUN_004707e0(int icon);
int FUN_00475820(int icon);
int FUN_0047f430(unsigned int icon);
int FUN_004c0ca0(void);
int FUN_004d71d0(unsigned int icon);
int FUN_004e8470(unsigned int icon);
int FUN_004ef360(unsigned int icon);

void FUN_0040b450(char icon, unsigned char param_2)
{
    if (icon != -1) {
        switch(param_2) {
        case 0:
            FUN_00453970((int)icon);
            break;
        case 1:
            if (season_number > 0) {
                FUN_004c0ca0();
            }
            FUN_00412a50((int)icon);
            break;
        case 2:
            page_context = 0;
            FUN_004e8470((int)icon);
            break;
        case 3:
            FUN_00475820((int)icon);
            break;
        case 4:
            DAT_0067dc3c = 0;
            FUN_0047f430((int)icon);
            break;
        case 7:
            page_context = 0;
            FUN_004707e0((int)icon);
            break;
        case 9:
            page_context = 0;
            FUN_004d71d0((int)icon);
            break;
        case 10:
            page_context = 0;
            FUN_004ef360((int)icon);
            break;
        }
    }
}
