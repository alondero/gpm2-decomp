// MATCH: exact
// Oracle function at virtual address 0x0049dce0.

extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern short DAT_006b1ca2;
extern char DAT_006b1ca4;
extern char DAT_006b1ca8;
extern char DAT_006b1caa;
extern short DAT_006b1cac;
extern short DAT_006b1fac;
extern char s___2d___2d___3d_0071895c[];
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004039a0();
unsigned char * FUN_004087b0(int param_1);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_004f5fd0(void);
int sprintf();

void FUN_0049dce0(void)
{
    struct {
        int loop;
        int y;
        char text[100];
        int max;
    } f;

    f.y = 0x20;
    f.max = (int)DAT_006b1fac < 8 ? (int)DAT_006b1fac : 8;
    for (f.loop = 0; (f.loop+0) < f.max; f.loop = f.loop + 1) {
        f.y = f.y + 0xf;
        FUN_00427b70(0x1e, f.y, 0x104, 0xf, 0xb);
        FUN_004037b0(f.loop + 1, 0x21, f.y, 0);
        FUN_004039a0(FUN_004087b0((int)(short)(&DAT_006b1ca2)[f.loop * 0xd]), 0x2e, f.y, 0);
        FUN_004039a0(&DAT_0069e0f0 +
            (unsigned int)(unsigned char)(&DAT_0069eb30)[*(short *)(&DAT_006b1ca4 + f.loop * 0x1a) * 0xe78] *
            0x14, 0x9f, f.y, 0);
        sprintf(f.text, s___2d___2d___3d_0071895c, (int)*(short *)(&DAT_006b1ca8 + f.loop * 0x1a),
            (int)*(short *)(&DAT_006b1caa + f.loop * 0x1a),
            (int)(short)(&DAT_006b1cac)[f.loop * 0xd]);
        FUN_004039a0(f.text, 0xd8, f.y, 0);
    }
    FUN_004f5fd0();
}
