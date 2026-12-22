// MATCH: exact
// Oracle function at virtual address 0x0042a090.

extern int page_choice_1;
extern int DAT_006b742c;
extern char DAT_006e9328;
extern int DAT_00715ca4;
int show_main_page(void);
int draw_page_background(char param_1);
int FUN_00424d80(int param_1, unsigned int param_2, unsigned int param_3);
int FUN_00425900(int param_1);
int FUN_00426fe0(int param_1, unsigned int param_2, unsigned int param_3);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0042a090(void)
{
    switch(DAT_00715ca4) {
    case 0:
        FUN_00425900(0x48);
        break;
    case 1:
        FUN_00425900(0x4a);
        break;
    case 2:
        FUN_00425900(0x49);
        break;
    case 3:
        FUN_00425900(0x47);
        break;
    default:
        if (DAT_00715ca4 < 0x11) {
            page_choice_1 = 4;
            draw_page_background(8);
            DAT_006b742c = 0x100;
            FUN_00426fe0(DAT_00715ca4 - 4, 10000, 1, 500, 5000);
            show_area(0, 0, 0x280, 0x1cc);
        }
        else if (DAT_00715ca4 < 0x88) {
            page_choice_1 = 2;
            DAT_006e9328 = 6;
            draw_page_background(7);
            DAT_006b742c = 0x100;
            FUN_00424d80((int)(DAT_00715ca4 - 0x11) / 4, 10000, 1,
                500, 5000);
            show_area(0, 0, 0x280, 0x1cc);
        }
        else {
            show_main_page();
        }
        break;
    }
}
