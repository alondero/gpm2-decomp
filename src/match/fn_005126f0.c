// MATCH: exact
// Oracle function at virtual address 0x005126f0.

#include "car.h"
#include "team.h"

extern char car_incident[];
extern char car_incident_was_reported[];
extern short race_view_on;
extern unsigned char session_type;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern char component_names[];
extern int driver_name();
extern int add_race_message();
extern int last_name();
extern int retirement_reason();
extern int car_number();
extern int show_network_message();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strchr();

void report_car_incident(int car, int other_car, int incident, int component)
{
    int format_b;
    int format_2;
    int format_a;
    int format_j;
    int format_i;
    int format_9;
    int this_format;
    int format_8;
    int format_g;
    int format_7;
    int format_6;
    int format_12;
    int format;
    int format_e;
    int format_5;
    int the_format;
    int format_d;
    int format_4;
    int format_c;
    int text_i;
    int format_3;
    int name_9;
    int incident_4;
    int number_p;
    char text_9[152];

    incident_4 = incident;
    number_p = car_number(car);
    name_9 = last_name(driver_name(cars[car].driver));
    switch (incident) {
    case 0x67:
    case 0x69:
    case 0x6a:
    case 0x71:
        if (session_type != 5 && teams[cars[car].team].control == 1 && *(unsigned char *)(car_incident_was_reported + car) == 0) {
            LoadStringA(app_instance, 0x242d, (int)text_buffer, 0xff);
            format_3 = (int)text_buffer;
            sprintf((int)text_9, format_3, name_9);
            if (*(char *)(car_incident + car) == 0) {
                *(char *)(car_incident + car) = 1;
                retirement_reason(*(char *)(car_incident + car), strchr((int)text_9, 0));
            }
            else {
                retirement_reason(*(char *)(car_incident + car), strchr((int)text_9, 0));
            }
            if (session_type == 2 && race_view_on == 0 && *(char *)(car_incident + car) == 2) {
            }
            else {
                LoadStringA(app_instance, 0x2404, (int)text_buffer, 0xff);
                text_i = (int)text_buffer;
                show_network_message(main_window, (int)text_9, text_i, 0);
            }
            *(char *)(car_incident_was_reported + car) = 1;
        }
    case 0x68:
        break;
    default:
        if (session_type != 5) {
            return;
        }
    }
    switch (incident) {
    case 0x77:
        LoadStringA(app_instance, 0x26ba, (int)text_buffer, 0xff);
        format_c = (int)text_buffer;
        sprintf((int)text_9, format_c, number_p);
        break;
    case 0x76:
        LoadStringA(app_instance, 0x26bb, (int)text_buffer, 0xff);
        format_4 = (int)text_buffer;
        sprintf((int)text_9, format_4, number_p);
        break;
    case 0x65:
        LoadStringA(app_instance, 0x230b, (int)text_buffer, 0xff);
        format_d = (int)text_buffer;
        sprintf((int)text_9, format_d, number_p);
        break;
    case 0x66:
        LoadStringA(app_instance, 0x230c, (int)text_buffer, 0xff);
        the_format = (int)text_buffer;
        sprintf((int)text_9, the_format, number_p);
        break;
    case 0x73:
        LoadStringA(app_instance, 0x230d, (int)text_buffer, 0xff);
        format_5 = (int)text_buffer;
        sprintf((int)text_9, format_5);
        break;
    case 0x67:
        LoadStringA(app_instance, 0x230e, (int)text_buffer, 0xff);
        format_e = (int)text_buffer;
        sprintf((int)text_9, format_e, name_9);
        break;
    case 0x68:
        LoadStringA(app_instance, 0x230f, (int)text_buffer, 0xff);
        format = (int)text_buffer;
        sprintf((int)text_9, format, name_9);
        break;
    case 0x69:
        LoadStringA(app_instance, 0x2310, (int)text_buffer, 0xff);
        format_12 = (int)text_buffer;
        sprintf((int)text_9, format_12, name_9);
        break;
    case 0x6a:
        LoadStringA(app_instance, 0x2311, (int)text_buffer, 0xff);
        format_6 = (int)text_buffer;
        sprintf((int)text_9, format_6, name_9);
        break;
    case 0x6b:
        LoadStringA(app_instance, 0x230f, (int)text_buffer, 0xff);
        format_7 = (int)text_buffer;
        sprintf((int)text_9, format_7, name_9);
        break;
    case 0x6c:
        LoadStringA(app_instance, 0x2313, (int)text_buffer, 0xff);
        format_g = (int)text_buffer;
        sprintf((int)text_9, format_g, name_9);
        break;
    case 0x6f:
        LoadStringA(app_instance, 0x2314, (int)text_buffer, 0xff);
        format_8 = (int)text_buffer;
        sprintf((int)text_9, format_8, name_9);
        break;
    case 0x70:
        LoadStringA(app_instance, 0x2317, (int)text_buffer, 0xff);
        this_format = (int)text_buffer;
        sprintf((int)text_9, this_format, number_p);
        break;
    case 0x71:
        LoadStringA(app_instance, 0x2318, (int)text_buffer, 0xff);
        format_9 = (int)text_buffer;
        sprintf((int)text_9, format_9, name_9);
        break;
    case 0x72:
        LoadStringA(app_instance, 0x2319, (int)text_buffer, 0xff);
        format_i = (int)text_buffer;
        sprintf((int)text_9, format_i, number_p);
        break;
    case 0x74:
        LoadStringA(app_instance, 0x231a, (int)text_buffer, 0xff);
        format_j = (int)text_buffer;
        sprintf((int)text_9, format_j, number_p, *(int *)(component_names + component * 4));
        break;
    case 0x75:
        LoadStringA(app_instance, 0x25e8, (int)text_buffer, 0xff);
        format_a = (int)text_buffer;
        sprintf((int)text_9, format_a, number_p);
        break;
    case 0x78:
        LoadStringA(app_instance, 0x2747, (int)text_buffer, 0xff);
        format_2 = (int)text_buffer;
        sprintf((int)text_9, format_2, number_p);
        break;
    case 0x79:
        LoadStringA(app_instance, 0x2748, (int)text_buffer, 0xff);
        format_b = (int)text_buffer;
        sprintf((int)text_9, format_b, number_p);
        break;
    default:
        return;
    }
    add_race_message((int)text_9);
}
