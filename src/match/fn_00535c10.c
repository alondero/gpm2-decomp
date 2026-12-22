// MATCH: exact
// Oracle function at virtual address 0x00535c10.

extern int DAT_005498d0;
extern int DAT_005498dc;
extern int dde_topic;
extern int DAT_0054a890;
extern int DAT_0054b950;
extern int teams_topic;
extern int DAT_0054ba60;
extern int DAT_0054cc10;
extern int DAT_0054cc14;
extern int packet_topic;
extern int DAT_0054cca8;
extern int DAT_0054ce7c;
extern int DAT_0054ce80;
extern int here_we_go_topic;
int __stdcall DdeCreateStringHandleA(int, int, int);

int FUN_00535c10(int instance)
{
    DAT_0054cc14 = DdeCreateStringHandleA(instance, "GPM_JOINER", 0);
    if (DAT_0054cc14 == 0) {
        return 0;
    }
    DAT_0054b950 = DdeCreateStringHandleA(instance, "GPM_TEAM_NAME", 0);
    if (DAT_0054b950 == 0) {
        return 0;
    }
    DAT_0054a890 = DdeCreateStringHandleA(instance, "TEAM_NAMES_USED", 0);
    if (DAT_0054a890 == 0) {
        return 0;
    }
    teams_topic = DdeCreateStringHandleA(instance, "AVAILABLE_TEAMS", 0);
    if (teams_topic == 0) {
        return 0;
    }
    packet_topic = DdeCreateStringHandleA(instance, (int)&DAT_0054ba60, 0);
    if (packet_topic == 0) {
        return 0;
    }
    dde_topic = DdeCreateStringHandleA(instance, (int)&DAT_0054ce80, 0);
    if (dde_topic == 0) {
        return 0;
    }
    DAT_0054cc10 = DdeCreateStringHandleA(instance, "PLAYER_READY", 0);
    if (DAT_0054cc10 == 0) {
        return 0;
    }
    DAT_0054ce7c = DdeCreateStringHandleA(instance, "GPM_TEST_CONNECTION", 0);
    if (DAT_0054ce7c == 0) {
        return 0;
    }
    here_we_go_topic = DdeCreateStringHandleA(instance, "GPM_HERE_WE_GO", 0);
    if (here_we_go_topic == 0) {
        return 0;
    }
    DAT_0054cca8 = DdeCreateStringHandleA(instance, "GPM_SERVER_YOU_CAN_SEND", 0);
    if (DAT_0054cca8 == 0) {
        return 0;
    }
    DAT_005498dc = DdeCreateStringHandleA(instance, "GPM_SLAVE_LEAVING", 0);
    if (DAT_005498dc == 0) {
        return 0;
    }
    DAT_005498d0 = DdeCreateStringHandleA(instance, "GPM_DIFFICULTY", 0);
    if (DAT_005498d0 == 0) {
        return 0;
    }
    return 1;
}
