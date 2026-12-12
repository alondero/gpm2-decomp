// MATCH: exact
// Oracle function at virtual address 0x0051fad0. Workflow: docs/MATCHING.md

extern unsigned char DAT_0069eb58[];
extern unsigned char DAT_0069eb3b[];
extern short DAT_0066d250;
extern unsigned char DAT_0066d3e0[];
extern unsigned char DAT_006dc7e0;
int rand();
void FUN_0051fad0(void);

void FUN_0051fad0(void)
{
    int ii;
    int jj;

    ii = 0;
    jj = 0;
    for (; ii < 0xd && jj < 4; ii++) {
        if (DAT_0069eb58[ii * 3704] == DAT_0066d250 || ((rand() << 2) / 0x7fff) == 0) {
            if (DAT_0069eb3b[ii * 3704] == 0) {
                DAT_0066d3e0[jj * 10] = ii;
                DAT_0066d3e0[jj * 10 + 2] = 0;
                *(short *)(DAT_0066d3e0 + jj * 10 + 4) = 0x270f;
                *(short *)(DAT_0066d3e0 + jj * 10 + 6) = 0x270f;
                *(short *)(DAT_0066d3e0 + jj * 10 + 8) = 0x270f;
                DAT_0066d3e0[jj * 10 + 1] = 0;
                jj++;
            }
        }
    }
    if (jj < 4) {
        FUN_0051fad0();
    }
    DAT_0066d3e0[0] = DAT_006dc7e0;
}
