// MATCH: exact
// Oracle function at virtual address 0x00535c10. Workflow: docs/MATCHING.md

extern int DAT_005498d0;
extern int DAT_005498dc;
extern int DAT_005498e4;
extern int DAT_0054a890;
extern int DAT_0054b950;
extern int DAT_0054ba50;
extern int DAT_0054ba60;
extern int DAT_0054cc10;
extern int DAT_0054cc14;
extern int DAT_0054cca4;
extern int DAT_0054cca8;
extern int DAT_0054ce7c;
extern int DAT_0054ce80;
extern int DAT_0054df30;
int __stdcall DdeCreateStringHandleA(int,int,int);

int FUN_00535c10(int instance)
{
    DAT_0054cc14 = DdeCreateStringHandleA(instance,"GPM_JOINER",0);
    if (DAT_0054cc14 == 0) {
        return 0;
    }
    DAT_0054b950 = DdeCreateStringHandleA(instance,"GPM_TEAM_NAME",0);
    if (DAT_0054b950 == 0) {
        return 0;
    }
    DAT_0054a890 = DdeCreateStringHandleA(instance,"TEAM_NAMES_USED",0);
    if (DAT_0054a890 == 0) {
        return 0;
    }
    DAT_0054ba50 = DdeCreateStringHandleA(instance,"AVAILABLE_TEAMS",0);
    if (DAT_0054ba50 == 0) {
        return 0;
    }
    DAT_0054cca4 = DdeCreateStringHandleA(instance,(int)&DAT_0054ba60,0);
    if (DAT_0054cca4 == 0) {
        return 0;
    }
    DAT_005498e4 = DdeCreateStringHandleA(instance,(int)&DAT_0054ce80,0);
    if (DAT_005498e4 == 0) {
        return 0;
    }
    DAT_0054cc10 = DdeCreateStringHandleA(instance,"PLAYER_READY",0);
    if (DAT_0054cc10 == 0) {
        return 0;
    }
    DAT_0054ce7c = DdeCreateStringHandleA(instance,"GPM_TEST_CONNECTION",0);
    if (DAT_0054ce7c == 0) {
        return 0;
    }
    DAT_0054df30 = DdeCreateStringHandleA(instance,"GPM_HERE_WE_GO",0);
    if (DAT_0054df30 == 0) {
        return 0;
    }
    DAT_0054cca8 = DdeCreateStringHandleA(instance,"GPM_SERVER_YOU_CAN_SEND",0);
    if (DAT_0054cca8 == 0) {
        return 0;
    }
    DAT_005498dc = DdeCreateStringHandleA(instance,"GPM_SLAVE_LEAVING",0);
    if (DAT_005498dc == 0) {
        return 0;
    }
    DAT_005498d0 = DdeCreateStringHandleA(instance,"GPM_DIFFICULTY",0);
    if (DAT_005498d0 == 0) {
        return 0;
    }
    return 1;
}
