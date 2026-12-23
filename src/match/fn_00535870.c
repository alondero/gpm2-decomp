// MATCH: exact
// Oracle function at virtual address 0x00535870.

#include "message_type.h"

int packet_must_be_kept(int message)
{
    switch (message) {
    case MSG_ANSWER:
    case SM_MSG_LOAD_NET_FILE:
    case MSG_START_SESSION:
    case MSG_SHOW_PAGE:
    case 0x1f:
    case MSG_HOST_LOADED_GAME:
    case MSG_TEAM_FILE:
    case 0x32:
    case 0x3a:
    case MSG_WAITING_CARS:
    case MSG_TV_EVENTS:
    case 0x47:
    case 0x4d:
    case MSG_LOAD_BEFORE_RACE:
    case MSG_LOAD_AFTER_RACE:
    case MSG_READY_AFTER_RACE:
    case SM_MSG_LOAD_START_FILE:
    case SM_MSG_LOAD_FILE_PROMPT:
    case MSG_BACK_TO_RACE:
    case MSG_WANTS_TO_LEAVE:
    case MSG_PLAYER_IS_LEAVING:
    case MSG_LEFT_FOR_MENU:
    case MSG_LEFT_PROGRAM:
    case MSG_SESSION_STARTED:
    case MSG_KEPT_CAR_ACTION:
    case MSG_KEPT_CAR_PLACES:
    case MSG_TAG_INPUT:
        return 1;
    default:
        return 0;
    }
}
