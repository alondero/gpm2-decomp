// MATCH: exact
// Oracle function at virtual address 0x004ed570.

extern unsigned int DAT_005b03ec;
int start_page_timer(unsigned int param_1, unsigned int param_2);
unsigned int FUN_004ed300(char *param_1, unsigned int param_2, int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7);
int FUN_004ee1b0(void);

int FUN_004ed570(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4,
    unsigned int param_5, unsigned int param_6, unsigned int param_7)
{
    int result;

    result = 0;
    if ((int)FUN_004ed300(param_1, param_2, param_3, param_4, param_5, param_6, param_7) == 1) {
        start_page_timer(FUN_004ee1b0, param_3);
        result = 1;
        DAT_005b03ec = 1;
    }
    return result;
}
