// MATCH: exact
// Oracle function at virtual address 0x0041e790.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "staff.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern unsigned char DAT_0053e018;
extern unsigned char DAT_0053e030;

void FUN_0041e790(unsigned int param_1, int person, int param_3)
{
    int assistant;

    for (assistant = 0; assistant < 5; assistant = assistant + 1) {
        switch(param_1) {
        case 4:
            if (param_3 == 1) {
                *(int *)(&DAT_0053e018 + assistant * 4) =
                    (int)designers[person].assistants[assistant];
                *(unsigned int *)(&DAT_0053e030 + assistant * 4) =
                    designers[person].assistant_salary[assistant];
            }
            else {
                designers[person].assistants[assistant] =
                    (short)*(unsigned int *)(&DAT_0053e018 + assistant * 4);
                designers[person].assistant_salary[assistant] =
                    *(unsigned int *)(&DAT_0053e030 + assistant * 4);
            }
            break;
        case 5:
            if (param_3 == 1) {
                *(int *)(&DAT_0053e018 + assistant * 4) =
                    (int)engineers[person].assistants[assistant];
                *(unsigned int *)(&DAT_0053e030 + assistant * 4) =
                    engineers[person].assistant_salary[assistant];
            }
            else {
                engineers[person].assistants[assistant] =
                    (short)*(unsigned int *)(&DAT_0053e018 + assistant * 4);
                engineers[person].assistant_salary[assistant] =
                    *(unsigned int *)(&DAT_0053e030 + assistant * 4);
            }
            break;
        case 6:
            if (param_3 == 1) {
                *(int *)(&DAT_0053e018 + assistant * 4) =
                    (int)mechanics[person].assistants[assistant];
                *(unsigned int *)(&DAT_0053e030 + assistant * 4) =
                    mechanics[person].assistant_salary[assistant];
            }
            else {
                mechanics[person].assistants[assistant] =
                    (short)*(unsigned int *)(&DAT_0053e018 + assistant * 4);
                mechanics[person].assistant_salary[assistant] =
                    *(unsigned int *)(&DAT_0053e030 + assistant * 4);
            }
            break;
        case 7:
            if (param_3 == 1) {
                *(int *)(&DAT_0053e018 + assistant * 4) =
                    (int)commercial_managers[person].assistants[assistant];
                *(unsigned int *)(&DAT_0053e030 + assistant * 4) =
                    commercial_managers[person].assistant_salary[assistant];
            }
            else {
                commercial_managers[person].assistants[assistant] =
                    (short)*(unsigned int *)(&DAT_0053e018 + assistant * 4);
                commercial_managers[person].assistant_salary[assistant] =
                    *(unsigned int *)(&DAT_0053e030 + assistant * 4);
            }
            break;
        }
    }
}
