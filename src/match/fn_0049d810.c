// MATCH: exact
// Oracle function at virtual address 0x0049d810. Workflow: docs/MATCHING.md
// STUCK: oracle loads the offset local before the framebuffer local in the
// byte-read addressing; VC2 canonicalizes the commutative sum the other way
// regardless of written operand order or index syntax. Best 92.3%.

extern int DAT_006b75f0;
extern int DAT_006dd4f4;

void FUN_0049d810(int param_1, int param_2)
{
    int jj;
    int mm;
    int pp;

    pp = DAT_006b75f0;
    mm = DAT_006dd4f4;
    jj = param_2 * 640 + param_1;
    *(char *)(jj + mm) = *(char *)((&jj)[0] + pp);
}
