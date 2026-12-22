// MATCH: exact
// Oracle function at virtual address 0x0046e810.

#include "part.h"
#include "team.h"

extern unsigned char newest_legal_part;

int lowest_rated_part(int team, unsigned int component)
{
    int the_result;
    int the_score;
    int this_part;
    int score_2;
    unsigned int part_owned_6;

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
