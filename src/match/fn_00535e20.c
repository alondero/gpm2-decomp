// MATCH: exact
// Oracle function at virtual address 0x00535e20.

extern int DAT_0054cc14;
extern int DAT_0054b950;
extern int DAT_0054a890;
extern int teams_topic;
extern int packet_topic;
extern int DAT_005498e4;
extern int DAT_0054cc10;
extern int DAT_0054ce7c;
extern int DAT_0054df30;
extern int DAT_0054cca8;
extern int DAT_005498dc;
extern int DAT_005498d0;
int __stdcall DdeFreeStringHandle(int, int);

void FUN_00535e20(int instance)
{
    DdeFreeStringHandle(instance, DAT_0054cc14);
    DdeFreeStringHandle(instance, DAT_0054b950);
    DdeFreeStringHandle(instance, DAT_0054a890);
    DdeFreeStringHandle(instance, teams_topic);
    DdeFreeStringHandle(instance, packet_topic);
    DdeFreeStringHandle(instance, DAT_005498e4);
    DdeFreeStringHandle(instance, DAT_0054cc10);
    DdeFreeStringHandle(instance, DAT_0054ce7c);
    DdeFreeStringHandle(instance, DAT_0054df30);
    DdeFreeStringHandle(instance, DAT_0054cca8);
    DdeFreeStringHandle(instance, DAT_005498dc);
    DdeFreeStringHandle(instance, DAT_005498d0);
}
