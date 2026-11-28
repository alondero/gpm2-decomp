#ifndef GPM2_M5_SIM_H
#define GPM2_M5_SIM_H

#include <stdint.h>
#include <stddef.h>

#define GPM2_LEDGER_CATEGORIES 32
#define GPM2_COMPONENT_COUNT 19
#define GPM2_PARTS_PER_COMPONENT 16

typedef struct {
    uint32_t seed;
} gpm2_rng_t;

typedef struct {
    uint32_t bank_balance;
    int32_t current_race_ledger[GPM2_LEDGER_CATEGORIES];
    int32_t ytd_ledger[GPM2_LEDGER_CATEGORIES];
} gpm2_team_finance_t;

typedef struct {
    uint32_t original_principal;
    uint32_t total_interest;
    uint32_t reserved_f4;
    uint32_t remaining_races;
    uint32_t next_installment;
    int32_t remaining_principal;
    uint32_t annual_rate_pct;
} gpm2_team_loan_t;

typedef struct {
    int32_t cost;
    int16_t performance;
    int16_t reserved;
} gpm2_part_record_t;

typedef struct {
    int16_t hour;
    int16_t minute;
    int16_t second;
    int16_t millisecond;
} gpm2_lap_time_t;

typedef struct {
    int32_t mech_a;
    int32_t mech_b;
    int32_t design_a;
    int32_t design_b;
    int32_t eng_a;
    int32_t eng_b;
} gpm2_workforce_out_t;

typedef struct {
    uint8_t fuel_supplier;
    uint8_t fuel_length;
    uint8_t fuel_remaining;
    uint8_t tyre_supplier;
    uint8_t tyre_length;
    uint8_t tyre_remaining;
    uint8_t parts_supplier;
    uint8_t parts_length;
    uint8_t parts_remaining;
    uint8_t security_adviser;
    uint8_t security_length;
    uint8_t security_remaining;
} gpm2_supplier_contracts_t;

typedef struct {
    uint16_t progress;
    uint16_t threshold;
    uint8_t allocation;
    uint8_t stage;
    uint8_t required_stage;
} gpm2_component_dev_t;

void gpm2_msvc_srand(gpm2_rng_t *rng, uint32_t seed);
int32_t gpm2_msvc_rand(gpm2_rng_t *rng);

uint32_t gpm2_balance_adjust(uint32_t *balance, int32_t delta);
void gpm2_ledger_update(gpm2_team_finance_t *fin, int32_t type, int32_t amount);
void gpm2_finance_transaction(gpm2_team_finance_t *fin, int32_t type, int32_t amount);
void gpm2_post_race_overheads(gpm2_team_finance_t *fin, int32_t total_dept_staff, int32_t has_test_driver, const uint8_t facility_status[6]);
void gpm2_post_race_loan_step(gpm2_team_finance_t *fin, gpm2_team_loan_t *loan);

uint32_t gpm2_pct_increase(uint32_t base, int32_t pct, uint32_t round_step);
uint32_t gpm2_pct_decrease(uint32_t base, int32_t pct, uint32_t round_step);
uint32_t gpm2_pct_adjust(uint32_t base, int32_t signed_pct, uint32_t round_step);
uint32_t gpm2_security_expected_price(uint32_t base_cost, int32_t length_races);
int32_t gpm2_security_length_valid(int32_t length_races);
uint32_t gpm2_tyre_expected_price(uint32_t base_cost, int32_t length_races);
uint32_t gpm2_fuel_expected_price(uint32_t base_cost, int32_t length_races);
uint32_t gpm2_parts_expected_price(uint32_t base_cost, int32_t length_races);
int32_t gpm2_tyre_length_valid(int32_t length_races);
int32_t gpm2_fuel_length_valid(int32_t length_races);
int32_t gpm2_parts_length_valid(int32_t length_races);
uint32_t gpm2_supplier_minimum_price(uint32_t expected_price, int32_t team_negotiation_pct);

int32_t gpm2_covert_penalty_risk(uint8_t security_adviser, uint16_t attempt_count, gpm2_rng_t *rng);
int32_t gpm2_security_breach_news_roll(uint8_t security_adviser, gpm2_rng_t *rng);
int32_t gpm2_season_end_espionage_roll(uint8_t victim_adviser, gpm2_rng_t *rng);

void gpm2_init_part_costs(gpm2_part_record_t table[GPM2_COMPONENT_COUNT][GPM2_PARTS_PER_COMPONENT]);
int16_t gpm2_car_performance_score(const gpm2_part_record_t table[GPM2_COMPONENT_COUNT][GPM2_PARTS_PER_COMPONENT], const uint8_t fitted_parts[GPM2_COMPONENT_COUNT], int16_t car_bonus_word, int16_t engine_perf_word, uint16_t tech_bitmask);

gpm2_lap_time_t gpm2_qualifying_107_cutoff(int16_t pole_min, int16_t pole_sec, int16_t pole_ms);
int32_t gpm2_lap_time_less(gpm2_lap_time_t a, gpm2_lap_time_t b);

int32_t gpm2_driver_performance_base(int8_t quickness, int8_t reliability, int8_t wet_weather, int8_t stamina, int8_t intelligence, int8_t experience, int32_t wet_flag);
int32_t gpm2_driver_performance_cap(int32_t score);

int32_t gpm2_calc_insurance_premiums(const int32_t seat_salary[3], const int8_t seat_exp[3], const uint8_t seat_policy[3], const uint8_t seat_present[3], int32_t seat_premium_out[3]);
void gpm2_calc_workforce_outputs(int8_t mech_chief_ability, const int16_t mech_counts[5], int16_t mech_split_pct, const int16_t design_counts[5], int16_t design_split_pct, uint8_t fac0_status, const int16_t eng_counts[5], int16_t eng_split_pct, uint8_t fac1_status, int32_t has_test_car, gpm2_workforce_out_t *out);
void gpm2_supplier_contract_step(gpm2_supplier_contracts_t *c, uint8_t team_status, uint8_t team_quality, uint8_t engine_fuel_supplier, int32_t fuel_users, int32_t tyre_users, int32_t parts_users);
void gpm2_init_part_performance(gpm2_part_record_t table[GPM2_COMPONENT_COUNT][GPM2_PARTS_PER_COMPONENT]);
int32_t gpm2_normalize_part_row(uint8_t row[16], const gpm2_part_record_t comp_table[16], int32_t component, uint8_t max_part_plus1);
void gpm2_chassis_design_step(uint16_t *accum, uint16_t divisor, uint8_t *pct, uint16_t *next_ready_season, int32_t design_input, uint8_t fac3_status, uint8_t current_season);
int32_t gpm2_component_dev_step(gpm2_component_dev_t *dev, gpm2_part_record_t comp_table[16], uint8_t row[16], int32_t component, int32_t dev_input, uint8_t max_part_plus1, const uint8_t facility_status[6]);

#endif
