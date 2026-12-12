// MATCH: partial
// STUCK: oracle uses a direct positive je to the shared return-one tail; written positive goto emits jne plus a separate jmp. Best 92.8%.
// Oracle function at virtual address 0x005134f0. Workflow: docs/MATCHING.md

extern unsigned char DAT_0054e124[];
extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern unsigned char *DAT_00638ba8;
extern unsigned char DAT_0066dc37;
extern char DAT_0067db2b;
int FUN_0050bb50();

int FUN_005134f0(int player,int slot)
{
    int pp;
    int mm;

    mm = player * 3 + slot;
    pp = FUN_0050bb50(player,slot);
    if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
        return DAT_0054e124[slot];
        goto ret1;
    }
    if (DAT_0067db2b == 0) {
        if (DAT_0066dc37 == 5) {
            goto ret1;
        }
    }
    if (DAT_0066dc37 < 5) {
        if (pp + 0 != slot) {
            if (*(short *)(DAT_00638ba8 + (player * 3 + pp) * 0x606 + 6) == 0x8d) {
                goto ret1;
            }
        }
    }
    return 0;
ret1:
    return 1;

}
