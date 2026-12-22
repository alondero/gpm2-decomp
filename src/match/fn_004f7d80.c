// MATCH: exact
// Oracle function at virtual address 0x004f7d80.

extern int DAT_0058aa10;
extern unsigned char DAT_0058abc0[];
extern char DAT_0058abc8;
extern char DAT_0058abcc;
extern char DAT_0058abd8;
extern char DAT_0058abdc;
extern char DAT_0058abe0;
extern char DAT_0058abe4;
extern char DAT_0058abe8;
extern char DAT_0058abec;
extern char DAT_0058abf0;
extern char DAT_0058abf4;
extern char DAT_0058abf8;
extern char DAT_0058abfc;
extern char DAT_0058ac00;
extern char DAT_0058ac04;
extern char DAT_0058ac08;
extern char DAT_0058ac0c;
extern char DAT_0058ac10;
extern char DAT_0058ac14;
extern char DAT_0058ac18;
extern char DAT_005900ea;
extern char DAT_005900fe;
extern char DAT_00590102;
extern char DAT_00590106;
extern char DAT_0059010a;
extern int DAT_006909fc;
extern int DAT_00690a00;
extern int DAT_00690a08;
extern char DAT_00690a10;
extern char DAT_00692f30;
extern int DAT_00692f6c;
extern char DAT_00692f70;
extern int DAT_00695ef0;
extern int DAT_00695f00;
extern int DAT_00695f04;
extern int DAT_00695f08;
extern int DAT_00695f10;
extern int DAT_00695f14;
extern int DAT_00695f18;
extern int DAT_006973c0;
extern int DAT_006b741c;
extern int DAT_006b75ec;
extern int DAT_006b75f0;
extern int DAT_006be6f0;
extern int DAT_006be6f4;
extern int DAT_006be6f8;
extern int DAT_006dd4f4;
extern int DAT_006dfa20;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7380;
extern int DAT_0071760c;
extern int DAT_00717610;
int memcpy();

void FUN_004f7d80(int param_1, unsigned int param_2)
{
    if (param_1 == 0) {
        *(unsigned int *)(&DAT_0058abcc + param_1 * 0x555a) = DAT_006e932c;
        *(unsigned int *)(&DAT_00590102 + param_1 * 0x555a) = DAT_0058aa10;
        *(unsigned int *)(&DAT_0059010a + param_1 * 0x555a) = DAT_006b75ec;
        *(unsigned int *)(&DAT_00590106 + param_1 * 0x555a) = DAT_006dfa20;
    }
    else {
        *(unsigned int *)((int)&DAT_0058abcc + param_1 * 0x555a) = param_2;
        *(unsigned int *)((int)&DAT_00590106 + param_1 * 0x555a) = DAT_006f7380;
        *(unsigned int *)((int)&DAT_00590102 + param_1 * 0x555a) = DAT_006dd4f4;
        *(unsigned int *)(&DAT_0059010a + param_1 * 0x555a) = DAT_006b75f0;
    }
    *(unsigned int *)(&DAT_0058abc8 + param_1 * 0x555a) = 1;
    *(unsigned int *)(&DAT_0058abd8 + param_1 * 0x555a) = DAT_006909fc;
    *(unsigned int *)(&DAT_0058abdc + param_1 * 0x555a) = DAT_006b741c;
    *(unsigned int *)((int)&DAT_0058abe0 + param_1 * 0x555a) = DAT_00695f00;
    *(unsigned int *)(&DAT_0058abe4 + param_1 * 0x555a) = DAT_00695f04;
    *(unsigned int *)(&DAT_0058abe8 + param_1 * 0x555a) = DAT_00695f08;
    *(unsigned int *)(&DAT_0058abec + param_1 * 0x555a) = DAT_006be6f0;
    *(unsigned int *)(&DAT_0058abf0 + param_1 * 0x555a) = DAT_006be6f4;
    *(unsigned int *)(&DAT_0058abf4 + param_1 * 0x555a) = DAT_006be6f8;
    *(unsigned int *)(&DAT_0058abf8 + param_1 * 0x555a) = DAT_0071760c;
    *(unsigned int *)(&DAT_0058abfc + param_1 * 0x555a) = DAT_00695f14;
    *(unsigned int *)(&DAT_0058ac00 + param_1 * 0x555a) = DAT_00717610;
    *(unsigned int *)(&DAT_0058ac04 + param_1 * 0x555a) = DAT_00690a00;
    *(unsigned int *)(&DAT_0058ac08 + param_1 * 0x555a) = DAT_006973c0;
    *(unsigned int *)(&DAT_0058ac0c + param_1 * 0x555a) = DAT_00695f10;
    *(unsigned int *)(&DAT_0058ac10 + param_1 * 0x555a) = DAT_00695f18;
    *(unsigned int *)(&DAT_0058ac14 + param_1 * 0x555a) = DAT_00690a08;
    *(unsigned int *)(&DAT_0058ac18 + param_1 * 0x555a) = DAT_00695ef0;
    *(int *)(&DAT_005900fe + param_1 * 0x555a) = (int)DAT_006e8ef0;
    memcpy((int)(DAT_0058abc0 + param_1 * 0x555a + 0x5c), (int)&DAT_00692f70, 0x2f80);
    memcpy((int)(DAT_0058abc0 + param_1 * 0x555a + 0x2fdc), (int)&DAT_00692f30, 0x32);
    memcpy((int)(DAT_0058abc0 + param_1 * 0x555a + 0x300e), (int)&DAT_00690a10, 0x251c);
    *(unsigned int *)(&DAT_005900ea + param_1 * 0x555a) = DAT_00692f6c;
}
