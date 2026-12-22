// MATCH: exact
// Oracle function at virtual address 0x004092f0.

extern int DAT_006ba6f4;
extern int DAT_006be6e0;
extern int DAT_006dd4f4;

void FUN_004092f0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        char local_4;
        char pad_1[3];
    } _f;
#pragma pack(pop)

    _f.local_c = param_6;
    if (param_1 < 0) {
    }
    else {
        DAT_006ba6f4 = DAT_006dd4f4;
        _f.local_4 = *(char *)(DAT_006ba6f4);
        DAT_006be6e0 = DAT_006dd4f4;
        if (param_2 < 0) {
        }
        else {
            if (param_4 + param_2 > 0x27f) {
            }
            else {
                if (param_3 < 0) {
                }
                else {
                    if (((&param_3)[0] + 0) + param_5 > 0x1cb) {
                    }
                    else {
                        param_6 += (int)((unsigned int)param_4 * param_1) * param_5;
                        DAT_006ba6f4 += param_3 * 0x280 + param_2;
                        _f.local_8 = DAT_006ba6f4;
                        for (_f.local_14 = 0; _f.local_14 < param_5; _f.local_14++) {
                            for (_f.local_10 = 0; ((&param_4)[0] + 0) > _f.local_10; _f.local_10++) {
                                if (*(unsigned char *)(param_6) != 0) {
                                    *(char *)(DAT_006ba6f4) = *(char *)(param_6);
                                }
                                param_6++;
                                DAT_006ba6f4++;
                            }
                            DAT_006ba6f4 -= param_4;
                            DAT_006ba6f4 += 0x280;
                        }
                    }
                }
            }
        }
    }
}
