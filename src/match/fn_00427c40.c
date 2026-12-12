// MATCH: exact
// STUCK: oracle loads the global into eax before adding the parameter in the
// third argument addition; VC2 canonicalizes the sum parameter-first
// regardless of written order or the composite-operand trick. Best 88.9%.
// Oracle function at virtual address 0x00427c40. Workflow: docs/MATCHING.md

extern char DAT_006dd4f8;
extern int DAT_006be744[];
extern int DAT_006e8eec;
void FUN_00427c90();

void FUN_00427c40(int param_1, int param_2, int param_3, char param_4)
{
    int pp;

    pp = DAT_006dd4f8;
    DAT_006dd4f8 = param_4;
    FUN_00427c90(param_1, param_2 + DAT_006e8eec, DAT_006be744[0] + param_3);
    DAT_006dd4f8 = pp;
}
