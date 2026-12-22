// MATCH: exact
// Oracle function at virtual address 0x00524aa0.

#include "course.h"

int find_course_point(int x, int y)
{
    int local_1;
    int k;
    short *local_c;
    int m;
    int n;

    local_1 = (int)course.point_count;
    local_c = (course.points);
    for (m = 0; (local_1 + 0) > m; m = m + 1) {
        if ((*local_c == x) && (local_c[1] == y)) {
            return m;
        }
        local_c = local_c + 7;
    }
    local_c = (course.points);
    for (m = 0; (local_1 + 0) > m; m = m + 1) {
        for (n = -1; n < 2; n = n + 1) {
            for (k = -1; k < 2; k = k + 1) {
                if ((((int)*local_c+0x40000000-0x40000000) == n + x) && ((int)local_c[1] == k + y)) {
                    return m;
                }
            }
        }
        local_c = local_c + 7;
    }
    local_c = (course.points);
    for (m = 0; (local_1 + 0) > m; m = m + 1) {
        for (n = -4; n < 6; n = n + 1) {
            for (k = -4; k < 6; k = k + 1) {
                if ((((int)*local_c+0x40000000-0x40000000) == n + x) && ((int)local_c[1] == k + y)) {
                    return m;
                }
            }
        }
        local_c = local_c + 7;
    }
    local_c = (course.points);
    for (m = 0; (local_1 + 0) > m; m = m + 1) {
        for (n = -0xe; n < 0x10; n = n + 1) {
            for (k = -0xe; k < 0x10; k = k + 1) {
                if ((((int)*local_c+0x40000000-0x40000000) == n + x) && ((int)local_c[1] == k + y)) {
                    return m;
                }
            }
        }
        local_c = local_c + 7;
    }
    return -1;
}
