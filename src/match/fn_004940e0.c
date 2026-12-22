// MATCH: exact
// Oracle function at virtual address 0x004940e0.

extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern short DAT_00638cf0;
extern unsigned char DAT_00638d00;
extern unsigned short DAT_0066e508;
extern unsigned char DAT_0069eb33;
extern unsigned char DAT_0069eb3b;
int FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
unsigned int FUN_0051ef20(int param_1);

unsigned int FUN_004940e0(unsigned int param_1)
{
    int local_c;
    int local_8;

    if ((FUN_0051ef20(param_1) != 0) && (*(unsigned char *)(param_1 * 0x606 + 0x18 + DAT_00638ba8) == 0)) {
        local_8 = (unsigned int)(unsigned char)(&DAT_0069eb33)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78]
            * 0x10 + (int)*(short *)(param_1 * 0x606 + 10 + DAT_00638ba8);
        if ((DAT_0066e508 & 0x10) != 0) {
            if (*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) != DAT_00638cf0) {
                local_c = 0;
                local_8 = *(short *)(param_1 * 0x606 + 10 + DAT_00638ba8) + 0x50;
                if ((DAT_0057b2ee != 0) &&
                    ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1)) {
                    local_c = 4;
                }
            }
            else {
                local_c = *(unsigned char *)(param_1 * 0x606 + 0x26 + DAT_00638ba8) + 1;
            }
        }
        if ((*(short *)(param_1 * 0x606 + 4 + DAT_00638ba8) & 3) != 0) {
            FUN_004091c0(local_8, (int)*(short *)(param_1 * 0x606 + DAT_00638ba8),
                (int)*(short *)(param_1 * 0x606 + 2 + DAT_00638ba8), 8, 8, &DAT_00638d00);
        }
        else {
            FUN_004091c0(local_8, (int)*(short *)(param_1 * 0x606 + DAT_00638ba8),
                (int)*(short *)(param_1 * 0x606 + 2 + DAT_00638ba8), 8, 8, &DAT_00638d00 + 0x36b0);
        }
        if ((DAT_0066e508 & 0x10) != 0) {
            switch(local_c) {
            case 1:
                FUN_00407de0((int)*(short *)(param_1 * 0x606 + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 2 + DAT_00638ba8),
                    *(short *)(param_1 * 0x606 + DAT_00638ba8) + 7,
                    *(short *)(param_1 * 0x606 + 2 + DAT_00638ba8) + 7, 0xe0, 0xe0, 0);
                break;
            case 2:
                FUN_00407de0((int)*(short *)(param_1 * 0x606 + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 2 + DAT_00638ba8),
                    *(short *)(param_1 * 0x606 + DAT_00638ba8) + 7,
                    *(short *)(param_1 * 0x606 + 2 + DAT_00638ba8) + 7, 0xdc, 0xdc, 0);
                break;
            case 3:
                FUN_00407de0((int)*(short *)(param_1 * 0x606 + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 2 + DAT_00638ba8),
                    *(short *)(param_1 * 0x606 + DAT_00638ba8) + 7,
                    *(short *)(param_1 * 0x606 + 2 + DAT_00638ba8) + 7, 0xb, 0xb, 0);
                break;
            case 4:
                FUN_00407de0((int)*(short *)(param_1 * 0x606 + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 2 + DAT_00638ba8),
                    *(short *)(param_1 * 0x606 + DAT_00638ba8) + 7,
                    *(short *)(param_1 * 0x606 + 2 + DAT_00638ba8) + 7, 0x16, 0x16, 0);
                break;
            }
        }
        return 1;
    }
    else {
        return 0;
    }
}
