// MATCH: exact
// Oracle function at virtual address 0x00535380.

extern int packet_topic;
extern int DAT_0071c7f8;
extern int dde_conversation;
int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);

void FUN_00535380(int param_1, int param_2, int param_3)
{
    if (param_2 == 0 || param_3 == 0) {
        return;
    }
    if (packet_topic != 0) {
        DdeClientTransaction(param_2, param_3, dde_conversation, packet_topic, 1, 0x4090, -1, 0);
        DAT_0071c7f8 = 1;
    }
}
