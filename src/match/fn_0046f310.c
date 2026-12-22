// MATCH: exact
// Oracle function at virtual address 0x0046f310.

#include "control.h"

extern unsigned int DAT_006803a0;
extern unsigned int DAT_006803a4;
extern unsigned int DAT_006803a8;
extern unsigned int DAT_006803ac;
extern unsigned int DAT_006803b0;
extern unsigned int DAT_006803b4;
extern unsigned int DAT_006803bc;
extern unsigned char DAT_006803c8;
int FUN_00470430(char *text, unsigned int param_2);

void FUN_0046f310(int control, unsigned int text_x, unsigned int text, unsigned int param_4)
{
    DAT_006803a0 = panel_controls[control].left;
    DAT_006803a4 = panel_controls[control].top;
    DAT_006803a8 = panel_controls[control].right;
    DAT_006803ac = panel_controls[control].bottom;
    DAT_006803b0 = DAT_006803a0 + 5;
    DAT_006803b4 = panel_controls[control].picture;
    DAT_006803bc = text_x;
    DAT_006803c8 = 0;
    FUN_00470430(text, param_4);
}
