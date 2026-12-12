// MATCH: exact
// Oracle function at virtual address 0x00503f90. Workflow: docs/MATCHING.md

#include <windows.h>

int sprintf();

typedef struct {
    int type;
    int com;
    int baud;
    char padding1[0x14];
    char phone[0x14];
    char path[0xc8];
    char master[1];
} Record;

void FUN_00503f90(Record *record)
{
    char buf[200];

    WritePrivateProfileStringA("NETWORK", "PHONE", record->phone, "GPM2MICP.INI");
    sprintf(buf, "%ld", record->baud);
    WritePrivateProfileStringA("NETWORK", "BAUD", buf, "GPM2MICP.INI");
    sprintf(buf, "%d", record->com);
    WritePrivateProfileStringA("NETWORK", "COM", buf, "GPM2MICP.INI");
    sprintf(buf, "%d", record->type);
    WritePrivateProfileStringA("NETWORK", "TYPE", buf, "GPM2MICP.INI");
    WritePrivateProfileStringA("NETWORK", "PATH", record->path, "GPM2MICP.INI");
    WritePrivateProfileStringA("NETWORK", "MASTER", record->master, "GPM2MICP.INI");
}
