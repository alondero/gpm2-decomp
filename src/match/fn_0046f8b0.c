// MATCH: exact
// Oracle function at virtual address 0x0046f8b0.

extern int DAT_006803a0;
extern int DAT_006803a4;
extern int DAT_006803a8;
extern int DAT_006803ac;
extern int DAT_006803b0;
extern int DAT_006803b4;
extern int DAT_006803b8;
extern int DAT_006803bc;
extern int DAT_006803c4;
extern unsigned char DAT_006803c8;
extern unsigned char DAT_006803c9;
extern unsigned char DAT_006803d0;
extern int mouse_x;
extern unsigned char DAT_006e89ef;
extern unsigned char ui_mode;
int FUN_00470100(void);
int strcpy();

void FUN_0046f8b0(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom, unsigned int picture, unsigned int text_x, char *text, unsigned int param_8)
{
    DAT_006803a0 = left;
    DAT_006803a4 = top;
    DAT_006803a8 = right;
    DAT_006803ac = bottom;
    DAT_006803b0 = DAT_006803a0 + 5;
    DAT_006803b4 = picture;
    DAT_006803bc = text_x;
    DAT_006803c8 = 0;
    DAT_006e89ef = ui_mode;
    ui_mode = 0xc;
    strcpy(&DAT_006803d0, text);
    DAT_006803b8 = text;
    DAT_006803c4 = param_8 | 0x10;
    DAT_006803c8 = 1;
    mouse_x = DAT_006803a8;
    FUN_00470100();
    DAT_006803c9 = 1;
}
