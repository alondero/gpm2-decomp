// MATCH: exact
// Oracle function at virtual address 0x00519760.

extern int network_mode;
extern unsigned char session_type;
extern char DAT_0067db2b;
extern unsigned char DAT_00715080;
void FUN_00480420();
void resume_race_clock();

void FUN_00519760()
{
    if (network_mode != 0) {
        DAT_00715080 = 0xff;
    }
    FUN_00480420();
    if (session_type == 5 && DAT_0067db2b == 0) {
    } else {
        resume_race_clock();
    }
}
