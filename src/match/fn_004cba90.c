// MATCH: exact
// Oracle function at virtual address 0x004cba90.

extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_00719908;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int strcat();
int strcpy();

void FUN_004cba90(int param_1, unsigned int param_2, unsigned int param_3, char *param_4, unsigned int param_5
    )
{
    char local_d0 [200];
    int local_8;

    local_8 = 0;
    if ((&DAT_0069eb3b)[param_1 * 0xe78] == 1) {
        strcpy(local_d0, param_4);
        strcat(local_d0, &DAT_00719908);
        strcat(local_d0, &DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[param_1 * 0xe78] * 0x14);
        if (DAT_0057b2ee != 0) {
            if (DAT_0057b2e6 == param_1) {
                local_8 = 1;
            }
            else {
            }
        }
        else {
            local_8 = 1;
        }
        if (local_8 != 0) {
            FUN_0044d760(param_2, param_3, local_d0, param_5);
        }
    }
}
