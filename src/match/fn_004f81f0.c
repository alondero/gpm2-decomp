// MATCH: exact
// Oracle function at virtual address 0x004f81f0. Workflow: docs/MATCHING.md

extern unsigned char DAT_0058abc0[];
extern int DAT_006909fc;
extern int DAT_00690a00;
extern int DAT_00690a08;
extern int DAT_00692f6c;
extern int DAT_00695ef0;
extern int DAT_00695f00;
extern int DAT_00695f04;
extern int DAT_00695f08;
extern int DAT_00695f10;
extern int DAT_00695f14;
extern int DAT_00695f18;
extern int DAT_006973c0;
extern int DAT_006b741c;
extern int DAT_006b75f0;
extern int DAT_006be6f0;
extern int DAT_006be6f4;
extern int DAT_006be6f8;
extern int DAT_006dd4f4;
extern int DAT_006f7380;
extern int DAT_00713d40;
extern int DAT_0071760c;
extern int DAT_0071b33c;
extern int DAT_00692f70;
extern int DAT_00692f30;
extern int DAT_00690a10;
void memcpy(int,int,int);

void FUN_004f81f0(int param_1)
{
    DAT_0071b33c = param_1;
    DAT_00713d40 = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0xc);
    DAT_006dd4f4 = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x5542);
    DAT_006f7380 = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x5546);
    DAT_006b75f0 = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x554a);
    DAT_006909fc = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x18);
    DAT_006b741c = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x1c);
    DAT_00695f00 = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x20);
    DAT_00695f04 = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x24);
    DAT_00695f08 = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x28);
    DAT_006be6f0 = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x2c);
    DAT_006be6f4 = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x30);
    DAT_006be6f8 = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x34);
    DAT_0071760c = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x38);
    DAT_00695f14 = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x3c);
    DAT_00690a00 = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x44);
    DAT_006973c0 = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x48);
    DAT_00695f10 = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x4c);
    DAT_00695f18 = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x50);
    DAT_00690a08 = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x54);
    DAT_00695ef0 = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x58);
    memcpy((int)&DAT_00692f70,(int)(DAT_0058abc0 + param_1 * 0x555a + 0x5c),0x2f80);
    memcpy((int)&DAT_00692f30,(int)(DAT_0058abc0 + param_1 * 0x555a + 0x2fdc),0x32);
    memcpy((int)&DAT_00690a10,(int)(DAT_0058abc0 + param_1 * 0x555a + 0x300e),0x251c);
    DAT_00692f6c = *(int *)(DAT_0058abc0 + param_1 * 0x555a + 0x552a);
}
