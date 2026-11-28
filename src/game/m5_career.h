#ifndef M5_CAREER_H
#define M5_CAREER_H

#include <stdint.h>
#include "m5_sim.h"

enum {
    GPM2_ATTR_CHARACTER = 0,
    GPM2_ATTR_QUICKNESS = 1,
    GPM2_ATTR_RELIABILITY = 2,
    GPM2_ATTR_WET_WEATHER = 3,
    GPM2_ATTR_STAMINA = 4,
    GPM2_ATTR_LUCK = 7,
    GPM2_ATTR_LEADERSHIP = 8,
    GPM2_ATTR_EXPERIENCE = 9
};

typedef struct {
    uint8_t offer_team;
    int32_t offered_salary;
    int32_t length;
    int32_t param5;
    int32_t param6;
    int32_t seat_role;
    uint8_t current_team;
    uint8_t seat;
    int32_t current_salary;
    uint8_t current_remaining;
    int8_t character;
    int8_t ambition;
    int32_t min_salary;
    int32_t min_bonus;
    uint8_t pay_flag;
    int32_t backing;
    uint8_t min_length;
    uint8_t morale;
    uint8_t curr_pos;
    uint8_t prev_pos;
    uint8_t offer_pos;
    uint8_t offer_team_nat;
    uint16_t offer_engine_mfr;
    uint8_t nationality;
    uint8_t offer_rejections;
    uint8_t curr_team_status;
    int32_t avail_ok;
    int32_t max_length;
} gpm2_driver_offer_ctx_t;

typedef struct {
    uint8_t team;
    uint8_t seat;
    uint8_t age;
    int8_t attr[12];
    uint16_t season_points;
    uint8_t season_races;
    uint8_t field37;
    uint8_t field38;
    uint8_t field53;
    uint8_t field60;
    uint16_t field62;
} gpm2_driver_t;

typedef struct {
    uint8_t type;
    uint8_t team;
    uint8_t mode;
    uint8_t pad;
    int32_t args[10];
} gpm2_calendar_record_t;

typedef struct {
    gpm2_calendar_record_t records[80];
    uint8_t final_count;
    uint8_t cursor;
    uint32_t build_count;
} gpm2_calendar_queue_t;

typedef struct {
    uint8_t active;
    uint8_t kind;
    uint8_t races;
    int32_t total;
} gpm2_sponsor_slot_t;

typedef struct {
    uint8_t kind;
    int32_t amount;
} gpm2_merch_slot_t;

typedef struct {
    int16_t contracted_team;
    uint8_t contracted_team_status;
    uint8_t team_slots[22];
    int16_t category;
    uint8_t team_position;
    uint16_t relationship;
    uint32_t initial_budget;
    uint32_t remaining_budget;
    uint8_t game_mode;
} gpm2_sponsor_negotiation_ctx_t;

typedef struct {
    uint8_t length;
    uint32_t total;
    int32_t valid;
} gpm2_sponsor_offer_term_t;

uint32_t gpm2_sponsor_zone_value(const gpm2_sponsor_negotiation_ctx_t *ctx, int32_t sponsor_index, int32_t zone);
int32_t gpm2_sponsor_available(const gpm2_sponsor_negotiation_ctx_t *ctx, int32_t team, int32_t sponsor_index);
gpm2_sponsor_offer_term_t gpm2_make_sponsor_offer_term(const gpm2_sponsor_negotiation_ctx_t *ctx, uint32_t zone_value);
int32_t gpm2_evaluate_sponsor_offer(const gpm2_sponsor_negotiation_ctx_t *ctx, int32_t team, int32_t sponsor_index, int32_t zone, int32_t money, int32_t races, uint8_t *attempt_count);

typedef struct {
    gpm2_team_finance_t fin;
    gpm2_team_loan_t loan;
    gpm2_supplier_contracts_t suppliers;
    uint8_t status;
    uint8_t prev_pos;
    uint8_t penalty_countdown;
    uint8_t team_quality;
    uint8_t engine_fuel_supplier;
    uint16_t current_points;
    uint32_t saved_prev_balance;
    uint32_t eos_balance;
    int32_t seat_salary[3];
    int8_t seat_exp[3];
    uint8_t seat_policy[3];
    uint8_t seat_present[3];
    int32_t insurance_premium;
    gpm2_sponsor_slot_t sponsors[30];
    int32_t commercial_commission_pct;
    gpm2_merch_slot_t merchandising[20];
    int32_t parts_cost;
    int32_t fuel_cost;
    int32_t security_cost;
    int32_t tyres_cost;
    int32_t design_payroll;
    int32_t eng_payroll;
    int32_t mech_payroll;
    int32_t comm_payroll;
    int32_t drivers_payroll;
    uint8_t races_in_season;
    uint32_t transport_cost;
    int32_t total_dept_staff;
    int32_t has_test_driver;
    uint8_t facility_status[6];
    int32_t fuel_users;
    int32_t tyre_users;
    int32_t parts_users;
    int32_t is_final_race;
} gpm2_team_economy_t;

int32_t gpm2_evaluate_driver_offer(const gpm2_driver_offer_ctx_t *ctx, uint8_t *attempts);

/* FUN_00423180 staff contract offer evaluation.
 * staff_type is 4..7 (design/eng/mech/comm staff tables), offer_team is the
 * offering team index (player team is 0xd), rounds is the record's
 * negotiation-rounds word, quality_a/quality_b are the per-team bytes at
 * 0x69f2a6/0x69f2a8 for the staff member's current team and the offering
 * team, team_invested is the per-team dword at 0x69ed00 for the staff
 * member's current team, fin_b0/fin_a8/fin_b8/fin_d0 mirror the globals at
 * 0x6b74b0/0x6b74a8/0x6b74b8/0x6b74d0, player_team_byte2 is the byte at
 * 0x69f2a2 for team 0x6dc7e0. */
typedef struct {
    int32_t offer_team;
    int32_t staff_type;
    int32_t offered_salary;
    int32_t length;
    int32_t param6;
    int32_t param7;
    int32_t current_team;
    int32_t current_salary;
    int32_t flag8;
    int32_t personality;
    int32_t age;
    int32_t rounds;
    int32_t min_param1;
    int32_t min_param2;
    int32_t quality_a_staff;
    int32_t quality_a_offer;
    int32_t quality_b_staff;
    int32_t team_invested;
    int32_t fin_b0;
    int32_t fin_a8;
    int32_t fin_b8;
    int32_t fin_d0;
    int32_t player_team_byte2;
} gpm2_staff_offer_ctx_t;

int32_t gpm2_evaluate_staff_offer(const gpm2_staff_offer_ctx_t *ctx, uint8_t *attempts);

int32_t gpm2_season_end_driver_step(gpm2_driver_t *d, gpm2_driver_t *seat1_teammate, gpm2_rng_t *rng);
void gpm2_season_end_team_status_check(uint8_t *status, uint32_t balance, uint8_t season, uint8_t special_flag);
void gpm2_season_end_leadership_mentoring(int8_t leader_attr, gpm2_driver_t *seat1, gpm2_driver_t *seat2, gpm2_rng_t *rng);

void gpm2_calendar_reset(gpm2_calendar_queue_t *q);
void gpm2_calendar_append(gpm2_calendar_queue_t *q, uint8_t team_status, const gpm2_calendar_record_t *rec);
void gpm2_calendar_append_raw(gpm2_calendar_queue_t *q, const gpm2_calendar_record_t *rec);
void gpm2_calendar_finalize(gpm2_calendar_queue_t *q);

void gpm2_post_race_team_economy_step(gpm2_team_economy_t *econ, int32_t team_index);

#endif
