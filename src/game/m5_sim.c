#include "m5_sim.h"

#include <string.h>

void gpm2_msvc_srand(gpm2_rng_t *rng, uint32_t seed) {
    rng->seed = seed;
}

int32_t gpm2_msvc_rand(gpm2_rng_t *rng) {
    rng->seed = rng->seed * 214013u + 2531011u;
    return (int32_t)((rng->seed >> 16) & 0x7fffu);
}

uint32_t gpm2_balance_adjust(uint32_t *balance, int32_t delta) {
    if (delta > 0 && (uint32_t)(*balance + (uint32_t)delta) < *balance) {
        *balance = 0xffffffffu;
        return 2u;
    }
    if (delta < 0 && *balance < (uint32_t)(0u - (uint32_t)delta)) {
        *balance = 0u;
        return 3u;
    }
    if (delta == 0) {
        return 3u;
    }
    *balance = (uint32_t)(*balance + (uint32_t)delta);
    if (*balance == 0u) {
        return 3u;
    }
    return 0u;
}

void gpm2_ledger_update(gpm2_team_finance_t *fin, int32_t type, int32_t amount) {
    if (type <= 2) {
        if (type == 1) {
            memset(fin->ytd_ledger, 0, sizeof(fin->ytd_ledger));
        }
        memset(fin->current_race_ledger, 0, sizeof(fin->current_race_ledger));
        return;
    }
    fin->current_race_ledger[type] += amount;
    fin->ytd_ledger[type] += amount;
}

void gpm2_finance_transaction(gpm2_team_finance_t *fin, int32_t type, int32_t amount) {
    gpm2_ledger_update(fin, type, amount);
    if (type <= 9 || type == 28 || type == 30) {
        gpm2_balance_adjust(&fin->bank_balance, amount);
    } else {
        gpm2_balance_adjust(&fin->bank_balance, -amount);
    }
}

void gpm2_post_race_overheads(gpm2_team_finance_t *fin, int32_t total_dept_staff, int32_t has_test_driver, const uint8_t facility_status[6]) {
    static const int32_t facility_overhead_table[6] = {5000, 10000, 10000, 5000, 7000, 5000};
    int32_t n = total_dept_staff + 6 + (has_test_driver ? 1 : 0);
    int32_t amount = n * n * 5;
    int32_t fac_total = 0;
    int32_t i;
    gpm2_finance_transaction(fin, 27, amount);
    for (i = 0; i < 6; i++) {
        int32_t s = facility_status[i];
        if (s != 0) {
            fac_total += facility_overhead_table[s];
        }
    }
    amount += fac_total;
    gpm2_finance_transaction(fin, 27, amount);
}

static int32_t gpm2_loan_residual(const gpm2_team_loan_t *loan) {
    int32_t rem = ((int32_t)loan->total_interest + (int32_t)loan->original_principal)
        - ((int32_t)loan->original_principal - loan->remaining_principal);
    int32_t p = (int32_t)loan->original_principal;
    int32_t k;
    for (k = 0; k < 31; k++) {
        rem -= ((int32_t)loan->annual_rate_pct * p) / 1600;
        p -= p / 32;
    }
    return rem;
}

void gpm2_post_race_loan_step(gpm2_team_finance_t *fin, gpm2_team_loan_t *loan) {
    if (loan->remaining_principal == 0) {
        return;
    }
    loan->remaining_races -= 1;
    if (loan->remaining_races == 0) {
        gpm2_finance_transaction(fin, 25, gpm2_loan_residual(loan));
    } else {
        gpm2_finance_transaction(fin, 25, (int32_t)loan->next_installment);
    }
    if (loan->original_principal < 32u) {
        loan->remaining_principal = 0;
    } else {
        loan->remaining_principal -= (int32_t)(loan->original_principal >> 5);
    }
    if (loan->remaining_principal < 1) {
        loan->remaining_principal = 0;
    }
    if (loan->remaining_races == 1) {
        loan->next_installment = (uint32_t)gpm2_loan_residual(loan);
    } else {
        loan->next_installment = (uint32_t)(((int32_t)loan->annual_rate_pct * loan->remaining_principal) / 1600)
            + (loan->original_principal >> 5);
    }
    if (loan->remaining_races == 0) {
        loan->remaining_principal = 0;
        loan->next_installment = 0;
        loan->original_principal = 0;
        loan->total_interest = 0;
        loan->reserved_f4 = 0;
    }
}

static uint32_t gpm2_round_up(uint32_t value, uint32_t round_step) {
    if (round_step > 1u && (value / round_step) * round_step != value) {
        value = (value / round_step + 1u) * round_step;
    }
    return value;
}

uint32_t gpm2_pct_increase(uint32_t base, int32_t pct, uint32_t round_step) {
    uint32_t value = (base * (uint32_t)(pct + 100)) / 100u;
    return gpm2_round_up(value, round_step);
}

uint32_t gpm2_pct_decrease(uint32_t base, int32_t pct, uint32_t round_step) {
    uint32_t value = (base * (uint32_t)(100 - pct)) / 100u;
    return gpm2_round_up(value, round_step);
}

uint32_t gpm2_pct_adjust(uint32_t base, int32_t signed_pct, uint32_t round_step) {
    if (signed_pct < 0) {
        return gpm2_pct_decrease(base, -signed_pct, round_step);
    }
    return gpm2_pct_increase(base, signed_pct, round_step);
}

uint32_t gpm2_security_expected_price(uint32_t base_cost, int32_t length_races) {
    int32_t discount_pct = ((length_races - 8) / 4) * 2;
    return gpm2_pct_decrease(base_cost, discount_pct, 250u);
}

int32_t gpm2_security_length_valid(int32_t length_races) {
    return length_races >= 1 && length_races <= 16 ? 1 : 0;
}

uint32_t gpm2_tyre_expected_price(uint32_t base_cost, int32_t length_races) {
    int32_t discount_pct = ((length_races - 8) / 8) * 5;
    return gpm2_pct_decrease(base_cost, discount_pct, 250u);
}

uint32_t gpm2_fuel_expected_price(uint32_t base_cost, int32_t length_races) {
    int32_t discount_pct = ((length_races - 8) / 8) * 5;
    return gpm2_pct_decrease(base_cost, discount_pct, 250u);
}

uint32_t gpm2_parts_expected_price(uint32_t base_cost, int32_t length_races) {
    int32_t discount_pct = ((length_races - 4) / 4) * 2;
    return gpm2_pct_decrease(base_cost, discount_pct, 250u);
}

int32_t gpm2_tyre_length_valid(int32_t length_races) {
    return length_races >= 8 && length_races <= 48 ? 1 : 0;
}

int32_t gpm2_fuel_length_valid(int32_t length_races) {
    return length_races >= 8 && length_races <= 48 ? 1 : 0;
}

int32_t gpm2_parts_length_valid(int32_t length_races) {
    return length_races >= 16 && length_races <= 48 ? 1 : 0;
}

uint32_t gpm2_supplier_minimum_price(uint32_t expected_price, int32_t team_negotiation_pct) {
    return gpm2_pct_adjust(expected_price, team_negotiation_pct, 100u);
}

int32_t gpm2_covert_penalty_risk(uint8_t security_adviser, uint16_t attempt_count, gpm2_rng_t *rng) {
    int32_t capped;
    int32_t row;
    int32_t risk;
    if (attempt_count == 0) {
        return 0;
    }
    capped = attempt_count > 5 ? 5 : (int32_t)attempt_count;
    row = security_adviser > 5 ? 5 : (int32_t)security_adviser;
    risk = (row + capped) * 10;
    return (int32_t)((gpm2_msvc_rand(rng) * 100) / 0x7fff) < risk ? 1 : 0;
}

int32_t gpm2_security_breach_news_roll(uint8_t security_adviser, gpm2_rng_t *rng) {
    int32_t denom = ((int32_t)security_adviser >> 1) + 2;
    return (gpm2_msvc_rand(rng) * denom) / 0x7fff == 0 ? 1 : 0;
}

int32_t gpm2_season_end_espionage_roll(uint8_t victim_adviser, gpm2_rng_t *rng) {
    int32_t factor = (int32_t)victim_adviser + 1;
    return (gpm2_msvc_rand(rng) * factor) / 0x7fff > 0 ? 1 : 0;
}

void gpm2_init_part_costs(gpm2_part_record_t table[GPM2_COMPONENT_COUNT][GPM2_PARTS_PER_COMPONENT]) {
    static const int32_t params[GPM2_COMPONENT_COUNT][5] = {
        {500, 200, 4, 1000, 2},
        {250, 50, 2, 50, 2},
        {5000, 1000, 3, 1000, 2},
        {1000, 500, 3, 250, 2},
        {500, 150, 3, 100, 2},
        {1000, 2500, 4, 2000, 2},
        {750, 100, 4, 100, 2},
        {500, 100, 3, 1000, 2},
        {250, 100, 4, 250, 2},
        {500, 250, 3, 200, 2},
        {3000, -100, 3, 0, 2},
        {500, 160, 3, 0, 2},
        {250, 50, 3, 100, 2},
        {5500, 2000, 3, 0, 1},
        {5500, 2000, 3, 0, 1},
        {250, 250, 3, 0, 1},
        {0, 20000, 3, 0, 1},
        {0, 1500, 3, 0, 1},
        {5000, 500, 3, 0, 1}
    };
    int32_t c;
    int32_t p;
    for (c = 0; c < GPM2_COMPONENT_COUNT; c++) {
        int32_t initial = params[c][0];
        int32_t increment = params[c][1];
        int32_t interval = params[c][2];
        int32_t step_bonus = params[c][3];
        int32_t final_multiplier = params[c][4];
        table[c][0].cost = initial;
        for (p = 1; p < 15; p++) {
            table[c][p].cost = table[c][p - 1].cost + increment;
            if (p % interval == 0) {
                table[c][p].cost += step_bonus;
            }
        }
        table[c][15].cost = table[c][14].cost * final_multiplier;
    }
}

int16_t gpm2_car_performance_score(const gpm2_part_record_t table[GPM2_COMPONENT_COUNT][GPM2_PARTS_PER_COMPONENT], const uint8_t fitted_parts[GPM2_COMPONENT_COUNT], int16_t car_bonus_word, int16_t engine_perf_word, uint16_t tech_bitmask) {
    static const int16_t bitmask_bonus[9] = {8, 3, 5, 2, 2, 5, 7, 3, 8};
    int32_t score = 0;
    int32_t c;
    int32_t b;
    for (c = 0; c < GPM2_COMPONENT_COUNT; c++) {
        score += table[c][fitted_parts[c]].performance;
    }
    score += car_bonus_word;
    score += engine_perf_word;
    for (b = 0; b < 9; b++) {
        if (tech_bitmask & (uint16_t)(1u << b)) {
            score += bitmask_bonus[b];
        }
    }
    score += 232;
    return (int16_t)score;
}

gpm2_lap_time_t gpm2_qualifying_107_cutoff(int16_t pole_min, int16_t pole_sec, int16_t pole_ms) {
    uint32_t total_ms = (uint32_t)((pole_min * 60 + pole_sec) * 1000 + pole_ms);
    uint32_t cutoff = (total_ms * 107u) / 100u;
    gpm2_lap_time_t result;
    result.hour = 0;
    result.minute = (int16_t)(cutoff / 60000u);
    result.second = (int16_t)((cutoff / 1000u) - (uint32_t)result.minute * 60u);
    result.millisecond = (int16_t)(cutoff % 1000u);
    return result;
}

int32_t gpm2_lap_time_less(gpm2_lap_time_t a, gpm2_lap_time_t b) {
    if (a.hour != b.hour) {
        return a.hour < b.hour;
    }
    if (a.minute != b.minute) {
        return a.minute < b.minute;
    }
    if (a.second != b.second) {
        return a.second < b.second;
    }
    return a.millisecond < b.millisecond;
}

int32_t gpm2_driver_performance_base(int8_t quickness, int8_t reliability, int8_t wet_weather, int8_t stamina, int8_t intelligence, int8_t experience, int32_t wet_flag) {
    int32_t score = 2 * (int32_t)quickness + (int32_t)experience + ((int32_t)stamina - 2)
        + ((int32_t)intelligence / 2) + ((int32_t)reliability / 2);
    if (wet_flag >= 2) {
        score += 2 * (int32_t)wet_weather;
    }
    return score;
}

int32_t gpm2_driver_performance_cap(int32_t score) {
    return score > 55 ? 50 : score;
}

int32_t gpm2_calc_insurance_premiums(const int32_t seat_salary[3], const int8_t seat_exp[3], const uint8_t seat_policy[3], const uint8_t seat_present[3], int32_t seat_premium_out[3]) {
    int32_t seat;
    int32_t total = 0;
    for (seat = 0; seat < 3; seat++) {
        int32_t premium = 0;
        if (seat_present[seat]) {
            if ((seat_policy[seat] & 4u) != 0u) {
                int32_t term = (seat_salary[seat] * (27 - 2 * (int32_t)seat_exp[seat])) / 100;
                term /= 16;
                if (term < 10000) {
                    term = 10000;
                }
                premium += term;
            }
            if ((seat_policy[seat] & 2u) != 0u) {
                int32_t term = (seat_salary[seat] * (7 - (int32_t)seat_exp[seat])) / 100;
                term /= 16;
                if (term < 5000) {
                    term = 5000;
                }
                premium += term;
            }
        }
        seat_premium_out[seat] = premium;
        total += premium;
    }
    return total + 15625;
}

static int32_t gpm2_workforce_split(int32_t total, int32_t pct) {
    return (pct * total) / 100;
}

void gpm2_calc_workforce_outputs(int8_t mech_chief_ability, const int16_t mech_counts[5], int16_t mech_split_pct, const int16_t design_counts[5], int16_t design_split_pct, uint8_t fac0_status, const int16_t eng_counts[5], int16_t eng_split_pct, uint8_t fac1_status, int32_t has_test_car, gpm2_workforce_out_t *out) {
    int32_t total;
    int32_t k;
    total = (int32_t)mech_chief_ability * 50;
    for (k = 0; k < 5; k++) {
        total += (int32_t)mech_counts[k] * (k + 1) * 20;
    }
    out->mech_a = gpm2_workforce_split(total, mech_split_pct);
    out->mech_b = gpm2_workforce_split(total, 100 - (int32_t)mech_split_pct);
    total = 0;
    for (k = 0; k < 5; k++) {
        total += (int32_t)design_counts[k] * (k + 1) * 20;
    }
    if (fac0_status == 2u) {
        total = total * 3 >> 1;
    }
    out->design_a = gpm2_workforce_split(total, design_split_pct);
    out->design_b = gpm2_workforce_split(total, 100 - (int32_t)design_split_pct);
    total = 0;
    for (k = 0; k < 5; k++) {
        total += (int32_t)eng_counts[k] * (k + 1) * 20;
    }
    if (fac1_status == 2u) {
        total = total * 3 >> 1;
    }
    if (has_test_car != 0) {
        total = (total * 110) / 100;
    }
    out->eng_a = gpm2_workforce_split(total, eng_split_pct);
    out->eng_b = gpm2_workforce_split(total, 100 - (int32_t)eng_split_pct);
}

void gpm2_supplier_contract_step(gpm2_supplier_contracts_t *c, uint8_t team_status, uint8_t team_quality, uint8_t engine_fuel_supplier, int32_t fuel_users, int32_t tyre_users, int32_t parts_users) {
    c->fuel_remaining = (uint8_t)(c->fuel_remaining - 1u);
    if (c->fuel_remaining == 0u) {
        if (team_status == 1u) {
            c->fuel_supplier = 5u;
        } else if (team_status == 0u) {
            c->fuel_supplier = engine_fuel_supplier;
            c->fuel_length = (uint8_t)(16 + (4 - fuel_users) * 2);
            c->fuel_remaining = c->fuel_length;
        }
    }
    c->tyre_remaining = (uint8_t)(c->tyre_remaining - 1u);
    if (c->tyre_remaining == 0u) {
        if (team_status == 1u) {
            c->tyre_supplier = 5u;
        } else if (team_status == 0u) {
            int32_t n = team_quality >> 1;
            c->tyre_supplier = (uint8_t)n;
            c->tyre_length = (uint8_t)(tyre_users >= 5 ? 16 : 16 + (5 - tyre_users) * 2);
            c->tyre_remaining = c->tyre_length;
        }
    }
    c->parts_remaining = (uint8_t)(c->parts_remaining - 1u);
    if (c->parts_remaining == 0u) {
        if (team_status == 1u) {
            c->parts_supplier = 5u;
        } else if (team_status == 0u) {
            int32_t n = team_quality >> 1;
            c->parts_supplier = (uint8_t)n;
            c->parts_length = (uint8_t)(parts_users >= 5 ? 16 : 16 + (5 - parts_users) * 2);
            c->parts_remaining = c->parts_length;
        }
    }
    c->security_remaining = (uint8_t)(c->security_remaining - 1u);
    if (c->security_remaining == 0u) {
        if (team_status == 1u) {
            c->security_adviser = 5u;
        } else if (team_status == 0u) {
            c->security_adviser = (uint8_t)(team_quality >> 1);
            c->security_length = 16u;
            c->security_remaining = c->security_length;
        }
    }
}

void gpm2_init_part_performance(gpm2_part_record_t table[GPM2_COMPONENT_COUNT][GPM2_PARTS_PER_COMPONENT]) {
    static const int16_t values[GPM2_COMPONENT_COUNT][GPM2_PARTS_PER_COMPONENT] = {
        {15, 15, 15, 16, 16, 17, 16, 16, 15, 15, 14, 14, 13, 12, 10, 8},
        {17, 18, 18, 19, 20, 21, 20, 19, 18, 18, 17, 17, 15, 13, 12, 11},
        {35, 38, 41, 43, 42, 40, 42, 40, 39, 37, 35, 31, 27, 26, 23, 21},
        {23, 25, 25, 27, 28, 28, 28, 27, 25, 24, 23, 21, 20, 19, 17, 15},
        {11, 10, 10, 9, 9, 10, 11, 12, 13, 15, 13, 12, 11, 10, 9, 8},
        {12, 13, 15, 15, 16, 14, 13, 13, 12, 12, 12, 11, 11, 11, 10, 9},
        {5, 5, 5, 5, 5, 4, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3},
        {5, 6, 7, 7, 8, 7, 6, 5, 5, 5, 4, 4, 3, 3, 3, 2},
        {10, 10, 11, 12, 13, 13, 12, 12, 11, 10, 9, 8, 7, 6, 6, 5},
        {10, 10, 10, 12, 13, 14, 12, 12, 11, 9, 8, 7, 6, 4, 3, 3},
        {10, 9, 8, 7, 6, 5, 4, -1, -1, -1, -1, -1, -1, -1, -1, -1},
        {40, 41, 42, 41, 40, 39, 38, 37, 36, 35, 34, 33, 32, 31, 30, 29},
        {12, 13, 13, 14, 14, 13, 14, 13, 12, 12, 13, 12, 11, 11, 11, 11},
        {10, 12, 13, 13, 15, 17, 18, -1, -1, -1, -1, -1, -1, -1, -1, -1},
        {23, 25, 27, 28, 29, 31, 31, -1, -1, -1, -1, -1, -1, -1, -1, -1},
        {8, 7, 6, 5, 4, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
        {0, 7, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
        {0, 11, 13, 14, 15, 17, 17, -1, -1, -1, -1, -1, -1, -1, -1, -1},
        {20, 19, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}
    };
    int32_t c;
    int32_t p;
    for (c = 0; c < GPM2_COMPONENT_COUNT; c++) {
        for (p = 0; p < GPM2_PARTS_PER_COMPONENT; p++) {
            table[c][p].performance = values[c][p];
        }
    }
}

int32_t gpm2_normalize_part_row(uint8_t row[16], const gpm2_part_record_t comp_table[16], int32_t component, uint8_t max_part_plus1) {
    int32_t s;
    if (component == 10 || component == 18) {
        return 0;
    }
    for (s = 0; s < 16; s++) {
        if (comp_table[s].cost >= 0 && row[s] == (uint8_t)(max_part_plus1 - 1u) && s != (int32_t)(max_part_plus1 - 1u)) {
            row[s] = (uint8_t)s;
            return 1;
        }
    }
    return 0;
}

void gpm2_chassis_design_step(uint16_t *accum, uint16_t divisor, uint8_t *pct, uint16_t *next_ready_season, int32_t design_input, uint8_t fac3_status, uint8_t current_season) {
    if (*pct < 100u) {
        uint8_t previous = *pct;
        int32_t input = design_input;
        if (fac3_status == 2u) {
            input = (input * 6) / 5;
        }
        *accum = (uint16_t)(*accum + (uint16_t)(int16_t)input);
        *pct = (uint8_t)(*pct + (uint8_t)((uint8_t)(*accum / divisor) / 10u));
        if (*pct != previous) {
            *accum = 0;
        }
        if (*pct >= 100u) {
            *next_ready_season = (uint16_t)(current_season + 1u);
        }
    }
}

int32_t gpm2_component_dev_step(gpm2_component_dev_t *dev, gpm2_part_record_t comp_table[16], uint8_t row[16], int32_t component, int32_t dev_input, uint8_t max_part_plus1, const uint8_t facility_status[6]) {
    int32_t facility;
    int32_t s;
    dev->progress = (uint16_t)(dev->progress + (uint16_t)((dev->allocation * dev_input) / 100));
    if (dev->progress <= dev->threshold) {
        return 0;
    }
    facility = component < 11 ? 4 : 2;
    if ((dev->stage == 2u || dev->stage == 5u) && facility_status[facility] == 2u) {
        dev->stage = (uint8_t)(dev->stage + 1u);
    }
    dev->stage = (uint8_t)(dev->stage + 1u);
    if (dev->stage < dev->required_stage) {
        dev->progress = 0;
        return 0;
    }
    gpm2_normalize_part_row(row, comp_table, component, max_part_plus1);
    for (s = 0; s < 16; s++) {
        if (comp_table[s].cost >= 0 && row[s] == 0x10u) {
            row[s] = (uint8_t)(max_part_plus1 - 1u);
            comp_table[max_part_plus1 - 1u].performance = comp_table[s].performance;
            break;
        }
    }
    dev->progress = 0;
    dev->allocation = 0;
    dev->threshold = (uint16_t)(dev->threshold + 200u);
    return 1;
}
