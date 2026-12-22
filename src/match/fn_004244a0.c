// MATCH: exact
// Oracle function at virtual address 0x004244a0.

extern char DAT_0069d241;
extern char DAT_0069d248;
extern char DAT_0069d24c;
extern char DAT_0069d250;
extern char DAT_0069d252;
extern char DAT_006ac4e1;
extern char DAT_006ac4e8;
extern char DAT_006ac4ec;
extern char DAT_006ac4f0;
extern char DAT_006ac4f2;
extern char DAT_006ad151;
extern char DAT_006ad158;
extern char DAT_006ad15c;
extern char DAT_006ad160;
extern char DAT_006ad162;
extern char DAT_006b3d31;
extern char DAT_006b3d38;
extern char DAT_006b3d3c;
extern char DAT_006b3d40;
extern char DAT_006b3d42;
int rand();

void FUN_004244a0(unsigned int param_1, int param_2)
{
    switch(param_1) {
    case 4:
        if ((&DAT_006b3d31)[param_2 * 0x4c] == '\r') {
            if (2 < *(short *)(&DAT_006b3d42 + param_2 * 0x4c)) {
                *(short *)(&DAT_006b3d42 + param_2 * 0x4c) = (short)((rand() * 3) / 0x7fff);
            }
            if (2 < (char)(&DAT_006b3d40)[param_2 * 0x4c]) {
                (&DAT_006b3d40)[param_2 * 0x4c] = (char)((rand() * 3) / 0x7fff);
            }
            (&DAT_006b3d3c)[param_2 * 0x4c] = 0;
            *(unsigned int *)(&DAT_006b3d38 + param_2 * 0x4c) = (unsigned int)(unsigned char)(&DAT_006b3d3c)[param_2 * 0x4c];
        }
        break;
    case 5:
        if ((&DAT_006ac4e1)[param_2 * 0x4c] == '\r') {
            if (2 < *(short *)(&DAT_006ac4f2 + param_2 * 0x4c)) {
                *(short *)(&DAT_006ac4f2 + param_2 * 0x4c) = (short)((rand() * 3) / 0x7fff);
            }
            if (2 < (char)(&DAT_006ac4f0)[param_2 * 0x4c]) {
                (&DAT_006ac4f0)[param_2 * 0x4c] = (char)((rand() * 3) / 0x7fff);
            }
            (&DAT_006ac4ec)[param_2 * 0x4c] = 0;
            *(unsigned int *)(&DAT_006ac4e8 + param_2 * 0x4c) = (unsigned int)(unsigned char)(&DAT_006ac4ec)[param_2 * 0x4c];
        }
        break;
    case 6:
        if ((&DAT_006ad151)[param_2 * 0x4c] == '\r') {
            if (2 < *(short *)(&DAT_006ad162 + param_2 * 0x4c)) {
                *(short *)(&DAT_006ad162 + param_2 * 0x4c) = (short)((rand() * 3) / 0x7fff);
            }
            if (2 < (char)(&DAT_006ad160)[param_2 * 0x4c]) {
                (&DAT_006ad160)[param_2 * 0x4c] = (char)((rand() * 3) / 0x7fff);
            }
            (&DAT_006ad15c)[param_2 * 0x4c] = 0;
            *(unsigned int *)(&DAT_006ad158 + param_2 * 0x4c) = (unsigned int)(unsigned char)(&DAT_006ad15c)[param_2 * 0x4c];
        }
        break;
    case 7:
        if ((&DAT_0069d241)[param_2 * 0x4e] == '\r') {
            if (2 < *(short *)(&DAT_0069d252 + param_2 * 0x4e)) {
                *(short *)(&DAT_0069d252 + param_2 * 0x4e) = (short)((rand() * 3) / 0x7fff);
            }
            if (2 < (char)(&DAT_0069d250)[param_2 * 0x4e]) {
                (&DAT_0069d250)[param_2 * 0x4e] = (char)((rand() * 3) / 0x7fff);
            }
            (&DAT_0069d24c)[param_2 * 0x4e] = 0;
            *(unsigned int *)(&DAT_0069d248 + param_2 * 0x4e) = (unsigned int)(unsigned char)(&DAT_0069d24c)[param_2 * 0x4e];
        }
        break;
    }
}
