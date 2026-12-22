// MATCH: exact
// Oracle function at virtual address 0x00513300.

extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern char DAT_0067db2b;
extern unsigned int DAT_00718758;
extern unsigned int DAT_0071be78;
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_005134f0(int param_1, int param_2);
int FUN_005131c0(int param_1, unsigned int param_2, int param_3);
int FUN_00531520(int param_1);

void FUN_00513300(int param_1, unsigned int param_2, unsigned int param_3)
{
    struct {
        unsigned int local_44;
        int local_40;
        unsigned int local_3c;
        unsigned int local_38;
        unsigned int local_34;
        unsigned int local_30;
        unsigned int local_2c;
        unsigned int local_28;
        unsigned int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        unsigned int local_10;
        unsigned int local_c;
        unsigned int local_8;
    } s;

    s.local_44 = 2;
    s.local_40 = (int)DAT_0067db2b;
    s.local_3c = (unsigned int)DAT_0066dc37;
    s.local_38 = 0;
    s.local_34 = 0;
    s.local_30 = 0;
    s.local_2c = param_2;
    s.local_28 = param_3;
    s.local_24 = (unsigned int)DAT_0066e508;
    s.local_20 = DAT_00718758;
    s.local_1c = 0;
    s.local_18 = 0;
    s.local_14 = 0;
    s.local_10 = 0;
    s.local_c = 0;
    s.local_8 = 0;
    if (DAT_0057b2ee != 0) {
        FUN_00531520(param_1);
        s.local_38 = FUN_005134f0(param_1, 0);
        s.local_34 = FUN_005134f0(param_1, 1);
        s.local_30 = FUN_005134f0(param_1, 2);
        s.local_1c = (int)*(short *)(param_1 * 0x1212 + 6 + DAT_00638ba8);
        s.local_18 = (int)*(short *)((param_1 * 3 + 1) * 0x606 + 6 + DAT_00638ba8);
        s.local_14 = (int)*(short *)((param_1 * 3 + 2) * 0x606 + 6 + DAT_00638ba8);
        s.local_10 = (unsigned int)*(unsigned char *)(param_1 * 0x1212 + 0x21 + DAT_00638ba8);
        s.local_c = (unsigned int)*(unsigned char *)((param_1 * 3 + 1) * 0x606 + 0x21 + DAT_00638ba8);
        s.local_8 = (unsigned int)*(unsigned char *)((param_1 * 3 + 2) * 0x606 + 0x21 + DAT_00638ba8);
        if ((DAT_00718758 == 0) && (DAT_0071be78 != 0)) {
        }
        else {
            FUN_00506c40(0x1d, 0, param_1, 0, &s.local_44, 0x40);
        }
        goto done;
        FUN_005131c0(param_1, param_2, 1);
    }
done:
    ;
}
