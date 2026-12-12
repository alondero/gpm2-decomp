// MATCH: partial
// Oracle function at virtual address 0x00532960. Workflow: docs/MATCHING.md
// STUCK: only the outer gate conditional differs: the oracle jumps to the
// inner return trampoline while this shape jumps directly to the epilogue.
// Best 97.3%.

extern int DAT_0057b2ee;
extern short DAT_0066d40a;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
void FUN_005329d0();

void FUN_00532960(int param_1,int param_2,int param_3,int param_4,int param_5)
{
    if (DAT_0057b2ee != 0) {
        if (DAT_0066d40a == 0) {
            if (DAT_0066dc37 != 5) {
                return;
            }
        }
        if ((DAT_0066e508 & 8) != 0) {
            return;
        }
        FUN_005329d0(param_1,param_2,param_3,param_4,param_5);
    }
}
