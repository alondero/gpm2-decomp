// MATCH: exact
// Oracle function at virtual address 0x00511b00.

extern unsigned char DAT_00638b80[];
extern unsigned char DAT_00645db0[];
extern unsigned char DAT_00645e40[];
extern short focus_car;
extern unsigned char DAT_0066e510[];
extern unsigned char DAT_0067dbe0[];
void show_race_message();

void FUN_00511b00(int param_1)
{
    int pp;

    pp = 0;
    if (DAT_0067dbe0[focus_car] != param_1 || param_1 == 7 || param_1 == 8) {
        show_race_message(1, param_1 + 0x3e8);
        DAT_00645e40[focus_car * 10 + DAT_0066e510[focus_car]] = param_1;
        DAT_0067dbe0[focus_car] = param_1;
        DAT_00645db0[focus_car] = DAT_0066e510[focus_car];
        DAT_0066e510[focus_car]++;
        if (DAT_0066e510[focus_car] == 10) {
            DAT_0066e510[focus_car] = 0;
        }
        if (DAT_00638b80[0 + focus_car] == DAT_0066e510[focus_car]) {
            DAT_00638b80[focus_car]++;
            if (DAT_00638b80[focus_car] == 10) {
                DAT_00638b80[focus_car] = 0;
            }
        }
    }
}
