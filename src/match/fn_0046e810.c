// MATCH: exact
// Oracle function at virtual address 0x0046e810.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "part.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_0;
extern int unused_1;
extern int unused_0;
extern unsigned char newest_legal_part;

int lowest_rated_part(int team, unsigned int component)
{
    int score_2;
    int the_score;
    unsigned int part_owned_6;
    int this_part;
    int the_result;

    the_result = 0;
    the_score = 0x7fff;
    for (this_part = 0; this_part < *(char *)((int)&newest_legal_part + component); this_part = this_part + 1) {
        part_owned_6 = (unsigned int)teams[team].part_owned[component][this_part];
        score_2 = parts[component * 0x10 + part_owned_6].score;
        if (score_2 < the_score) {
            the_score = score_2;
            the_result = this_part;
        }
    }
    return the_result;
}
