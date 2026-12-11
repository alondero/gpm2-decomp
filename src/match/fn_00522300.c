// MATCH: exact
// Oracle function at virtual address 0x00522300. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_0069eb3b[];
int FUN_00489a20();
int FUN_00514530();

void FUN_00522300(int param_1)
{
    int aa;
    int nn;

    for (nn = 0; nn < 0x27; nn++) {
        if (DAT_0069eb3b[*(short *)(DAT_00638ba8 + nn * 0x606 + 0x24) * 3704] == 1) {
            aa = 0;
            switch (DAT_0066dc37) {
            case 5:
                if (param_1 != 0) {
                    aa = 0;
                } else {
                    if (*(signed char *)(DAT_00638ba8 + nn * 0x606 + 0x7e) <= 5) {
                        aa = FUN_00489a20(nn);
                    }
                }
                aa = FUN_00514530(nn);
                break;
            case 4:
                if (*(signed char *)(DAT_00638ba8 + nn * 0x606 + 0x7e) <= 5) {
                    aa = FUN_00514530(nn);
                }
                break;
            case 1:
            case 3:
                aa = 5;
                break;
            case 2:
                aa = 5;
                break;
            }
            if (aa != 0) {
                DAT_00638ba8[nn * 0x606 + 0x7e] = (unsigned char)aa;
            }
        }
    }
}
