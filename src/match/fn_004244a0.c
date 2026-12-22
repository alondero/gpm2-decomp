// MATCH: exact
// Oracle function at virtual address 0x004244a0.

#include "staff.h"

int rand();

void FUN_004244a0(unsigned int param_1, int param_2)
{
    switch(param_1) {
    case 4:
        if ((char)designers[param_2].team == '\r') {
            if (2 < designers[param_2].morale) {
                designers[param_2].morale = (short)((rand() * 3) / 0x7fff);
            }
            if (2 < (char)designers[param_2].ability) {
                designers[param_2].ability = (char)((rand() * 3) / 0x7fff);
            }
            designers[param_2].contract_left = 0;
            designers[param_2].contract_length = (unsigned int)designers[param_2].contract_left;
        }
        break;
    case 5:
        if ((char)engineers[param_2].team == '\r') {
            if (2 < engineers[param_2].morale) {
                engineers[param_2].morale = (short)((rand() * 3) / 0x7fff);
            }
            if (2 < (char)engineers[param_2].ability) {
                engineers[param_2].ability = (char)((rand() * 3) / 0x7fff);
            }
            engineers[param_2].contract_left = 0;
            engineers[param_2].contract_length = (unsigned int)engineers[param_2].contract_left;
        }
        break;
    case 6:
        if ((char)mechanics[param_2].team == '\r') {
            if (2 < mechanics[param_2].morale) {
                mechanics[param_2].morale = (short)((rand() * 3) / 0x7fff);
            }
            if (2 < (char)mechanics[param_2].ability) {
                mechanics[param_2].ability = (char)((rand() * 3) / 0x7fff);
            }
            mechanics[param_2].contract_left = 0;
            mechanics[param_2].contract_length = (unsigned int)mechanics[param_2].contract_left;
        }
        break;
    case 7:
        if ((char)commercial_managers[param_2].team == '\r') {
            if (2 < commercial_managers[param_2].morale) {
                commercial_managers[param_2].morale = (short)((rand() * 3) / 0x7fff);
            }
            if (2 < (char)commercial_managers[param_2].ability) {
                commercial_managers[param_2].ability = (char)((rand() * 3) / 0x7fff);
            }
            commercial_managers[param_2].contract_left = 0;
            commercial_managers[param_2].contract_length = (unsigned int)commercial_managers[param_2].contract_left;
        }
        break;
    }
}
