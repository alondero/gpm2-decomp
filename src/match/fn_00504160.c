// MATCH: exact
// Oracle function at virtual address 0x00504160.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "staff.h"
#include "transport.h"
#include "chassis.h"
#include "team.h"

extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006b3d4c;
extern unsigned char game_folder;
int find_department_head(unsigned int kind, unsigned int team);
int send_file(unsigned int target, LPCSTR name, unsigned char kind);
int sprintf();

void send_team_file(unsigned int target, int team, unsigned int kind)
{
    struct {
        HFILE file;
        CHAR *cursor;
        char path[100];
        int inner;
    } packet_2;
    int the_outer;
    int the_result;
    CHAR the_output[24];

    sprintf(packet_2.path, "%s\\DataFile.tmp", &game_folder);
    packet_2.file = _lcreat(packet_2.path, 0);
    _lwrite(packet_2.file, (LPCCH)&team, 4);
    _lwrite(packet_2.file, &teams[team], 0xe78);
    _lwrite(packet_2.file, team_transport[team].taken, 0x62);
    _lwrite(packet_2.file, chassis[team], 0x90);
    _lwrite(packet_2.file, chassis[team][1].part, 0x90);
    _lwrite(packet_2.file, chassis[team][2].part, 0x90);
    packet_2.cursor = the_output;
    for (the_outer = 0; the_outer < 4; the_outer = the_outer + 1) {
        the_result = find_department_head(the_outer + 4, team);
        *packet_2.cursor = (CHAR)the_result;
        packet_2.cursor = packet_2.cursor + 1;
        switch(the_outer) {
        case 0:
            for (packet_2.inner = 0; packet_2.inner < 5; packet_2.inner = packet_2.inner + 1) {
                *packet_2.cursor = (&DAT_006b3d4c)[the_result * 0x13 * 4 + packet_2.inner * 2];
                packet_2.cursor = packet_2.cursor + 1;
            }
            break;
        case 1:
            for (packet_2.inner = 0; packet_2.inner < 5; packet_2.inner = packet_2.inner + 1) {
                *packet_2.cursor = (&DAT_006ac4fc)[the_result * 0x13 * 4 + packet_2.inner * 2];
                packet_2.cursor = packet_2.cursor + 1;
            }
            break;
        case 2:
            for (packet_2.inner = 0; packet_2.inner < 5; packet_2.inner = packet_2.inner + 1) {
                *packet_2.cursor = (&DAT_006ad16c)[the_result * 0x13 * 4 + packet_2.inner * 2];
                packet_2.cursor = packet_2.cursor + 1;
            }
            break;
        case 3:
            for (packet_2.inner = 0; packet_2.inner < 5; packet_2.inner = packet_2.inner + 1) {
                *packet_2.cursor = commercial_managers[the_result].assistants[packet_2.inner];
                packet_2.cursor = packet_2.cursor + 1;
            }
        default:
            break;
        }
    }
    _lwrite(packet_2.file, the_output, 0x18);
    _lclose(packet_2.file);
    send_file(target, packet_2.path, kind);
}
