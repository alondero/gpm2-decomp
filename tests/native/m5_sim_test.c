#include <stdio.h>
#include <string.h>

#include "m5_sim.h"
#include "m5_career.h"
#include "m5_race.h"
#include "m5_track.h"
#include "m5_pcx.h"
#include "m5_ui.h"

static int16_t test_s16_at(const uint8_t *bytes, int32_t offset);
static void test_put_s16(uint8_t *bytes, int32_t offset, int16_t value);
static uint32_t test_u32_at(const uint8_t *bytes, int32_t offset);
static void test_put_u32(uint8_t *bytes, int32_t offset, uint32_t value);


static int failures = 0;

#define CHECK(cond) do { \
    if (!(cond)) { \
        failures++; \
        printf("fail %d: %s\n", __LINE__, #cond); \
    } \
} while (0)

static gpm2_team_finance_t make_finance(uint32_t balance) {
    gpm2_team_finance_t fin;
    memset(&fin, 0, sizeof(fin));
    fin.bank_balance = balance;
    return fin;
}

static void test_rng(void) {
    static const int32_t expected[] = {41, 18467, 6334, 26500, 19169, 15724};
    gpm2_rng_t rng;
    int32_t i;
    gpm2_msvc_srand(&rng, 1u);
    for (i = 0; i < 6; i++) {
        CHECK(gpm2_msvc_rand(&rng) == expected[i]);
    }
    gpm2_msvc_srand(&rng, 1u);
    CHECK(gpm2_msvc_rand(&rng) == 41);
}

static void test_balance_adjust(void) {
    uint32_t balance;
    balance = 0xfffffff0u;
    CHECK(gpm2_balance_adjust(&balance, 100) == 2u && balance == 0xffffffffu);
    balance = 50u;
    CHECK(gpm2_balance_adjust(&balance, -100) == 3u && balance == 0u);
    balance = 50u;
    CHECK(gpm2_balance_adjust(&balance, 0) == 3u && balance == 50u);
    balance = 50u;
    CHECK(gpm2_balance_adjust(&balance, -50) == 3u && balance == 0u);
    balance = 50u;
    CHECK(gpm2_balance_adjust(&balance, -30) == 0u && balance == 20u);
    balance = 50u;
    CHECK(gpm2_balance_adjust(&balance, 30) == 0u && balance == 80u);
    balance = 0xffffffffu;
    CHECK(gpm2_balance_adjust(&balance, 1) == 2u && balance == 0xffffffffu);
}

static void test_ledger_and_transaction(void) {
    gpm2_team_finance_t fin = make_finance(1000u);
    fin.current_race_ledger[8] = 777;
    fin.ytd_ledger[8] = 888;
    gpm2_ledger_update(&fin, 1, 1234);
    CHECK(fin.current_race_ledger[8] == 0 && fin.ytd_ledger[8] == 0);

    fin = make_finance(1000u);
    fin.current_race_ledger[8] = 777;
    fin.ytd_ledger[8] = 888;
    gpm2_ledger_update(&fin, 2, 999);
    CHECK(fin.current_race_ledger[8] == 0 && fin.ytd_ledger[8] == 888);
    gpm2_ledger_update(&fin, 0, 999);
    CHECK(fin.current_race_ledger[8] == 0 && fin.ytd_ledger[8] == 888);

    fin = make_finance(1000u);
    gpm2_finance_transaction(&fin, 3, 200);
    CHECK(fin.current_race_ledger[3] == 200 && fin.ytd_ledger[3] == 200 && fin.bank_balance == 1200u);
    gpm2_finance_transaction(&fin, 28, 50);
    CHECK(fin.bank_balance == 1250u && fin.ytd_ledger[28] == 50);
    gpm2_finance_transaction(&fin, 29, 300);
    CHECK(fin.bank_balance == 950u && fin.ytd_ledger[29] == 300);
    gpm2_finance_transaction(&fin, 30, 40);
    CHECK(fin.bank_balance == 990u && fin.ytd_ledger[30] == 40);
    gpm2_finance_transaction(&fin, 22, 100);
    CHECK(fin.bank_balance == 890u && fin.ytd_ledger[22] == 100);
}

static void test_post_race_overheads(void) {
    uint8_t status[6] = {1, 0, 2, 0, 0, 0};
    gpm2_team_finance_t fin = make_finance(1000000u);
    int32_t staff_overhead;
    int32_t facility_total;
    int32_t expected;
    gpm2_post_race_overheads(&fin, 10, 1, status);
    staff_overhead = (10 + 6 + 1) * (10 + 6 + 1) * 5;
    facility_total = 10000 + 10000;
    expected = staff_overhead + staff_overhead + facility_total;
    CHECK(fin.ytd_ledger[27] == expected);
    CHECK(fin.current_race_ledger[27] == expected);
    CHECK(fin.bank_balance == (uint32_t)(1000000 - expected));

    {
        uint8_t none[6] = {0, 0, 0, 0, 0, 0};
        fin = make_finance(10000u);
        gpm2_post_race_overheads(&fin, 0, 0, none);
        CHECK(fin.ytd_ledger[27] == 36 * 5 * 2);
        CHECK(fin.bank_balance == 10000u - 36u * 5u * 2u);
    }
}

static void test_loan_step(void) {
    gpm2_team_finance_t fin = make_finance(0u);
    gpm2_team_loan_t loan;
    int32_t races;
    int64_t paid;
    memset(&loan, 0, sizeof(loan));
    loan.original_principal = 3200u;
    loan.total_interest = 200u;
    loan.remaining_races = 32u;
    loan.remaining_principal = 3200;
    loan.next_installment = (8u * 3200u) / 1600u + (3200u >> 5);
    loan.annual_rate_pct = 8u;
    paid = 0;
    for (races = 0; races < 32 && loan.remaining_principal != 0; races++) {
        int32_t before = fin.ytd_ledger[25];
        gpm2_post_race_loan_step(&fin, &loan);
        paid += (int64_t)fin.ytd_ledger[25] - (int64_t)before;
    }
    CHECK(loan.remaining_principal == 0);
    CHECK(loan.next_installment == 0u);
    CHECK(loan.original_principal == 0u);
    CHECK(loan.total_interest == 0u);
    CHECK(loan.reserved_f4 == 0u);
    CHECK(paid > 3200);

    memset(&loan, 0, sizeof(loan));
    loan.original_principal = 20u;
    loan.remaining_races = 32u;
    loan.remaining_principal = 20;
    loan.next_installment = 5u;
    loan.annual_rate_pct = 8u;
    fin = make_finance(0u);
    gpm2_post_race_loan_step(&fin, &loan);
    CHECK(loan.remaining_principal == 0);

    memset(&loan, 0, sizeof(loan));
    loan.remaining_principal = 0;
    fin = make_finance(0u);
    gpm2_post_race_loan_step(&fin, &loan);
    CHECK(fin.ytd_ledger[25] == 0);
}

static void test_pct_and_security_helpers(void) {
    CHECK(gpm2_pct_increase(10000u, 10, 250u) == 11000u);
    CHECK(gpm2_pct_increase(10000u, 3, 250u) == 10500u);
    CHECK(gpm2_pct_decrease(10000u, 10, 250u) == 9000u);
    CHECK(gpm2_pct_increase(10000u, 3, 1u) == 10300u);
    CHECK(gpm2_pct_adjust(10000u, 10, 250u) == 11000u);
    CHECK(gpm2_pct_adjust(10000u, -10, 250u) == 9000u);
    CHECK(gpm2_security_expected_price(10000u, 1) == 10250u);
    CHECK(gpm2_security_expected_price(10000u, 4) == 10250u);
    CHECK(gpm2_security_expected_price(10000u, 8) == 10000u);
    CHECK(gpm2_security_expected_price(10000u, 12) == 10000u);
    CHECK(gpm2_security_expected_price(10000u, 16) == 9750u);
    CHECK(gpm2_security_length_valid(1) == 1);
    CHECK(gpm2_security_length_valid(16) == 1);
    CHECK(gpm2_security_length_valid(0) == 0);
    CHECK(gpm2_security_length_valid(17) == 0);
    CHECK(gpm2_security_length_valid(-3) == 0);

    CHECK(gpm2_tyre_expected_price(10000u, 8) == 10000u);
    CHECK(gpm2_tyre_expected_price(10000u, 15) == 10000u);
    CHECK(gpm2_tyre_expected_price(10000u, 16) == 9500u);
    CHECK(gpm2_tyre_expected_price(10000u, 24) == 9000u);
    CHECK(gpm2_fuel_expected_price(10000u, 8) == 10000u);
    CHECK(gpm2_fuel_expected_price(10000u, 15) == 10000u);
    CHECK(gpm2_fuel_expected_price(10000u, 16) == 9500u);
    CHECK(gpm2_fuel_expected_price(10000u, 24) == 9000u);
    CHECK(gpm2_parts_expected_price(10000u, 16) == 9500u);
    CHECK(gpm2_parts_expected_price(10000u, 20) == 9250u);
    CHECK(gpm2_parts_expected_price(10000u, 4) == 10000u);
    CHECK(gpm2_tyre_length_valid(7) == 0);
    CHECK(gpm2_tyre_length_valid(8) == 1);
    CHECK(gpm2_tyre_length_valid(48) == 1);
    CHECK(gpm2_tyre_length_valid(49) == 0);
    CHECK(gpm2_fuel_length_valid(8) == 1);
    CHECK(gpm2_fuel_length_valid(48) == 1);
    CHECK(gpm2_parts_length_valid(15) == 0);
    CHECK(gpm2_parts_length_valid(16) == 1);
    CHECK(gpm2_parts_length_valid(48) == 1);
    CHECK(gpm2_parts_length_valid(49) == 0);
    CHECK(gpm2_supplier_minimum_price(9500u, 3) == 9800u);
    CHECK(gpm2_supplier_minimum_price(9500u, -5) == 9100u);
}

static void test_security_rolls(void) {
    gpm2_rng_t rng;
    int32_t i;
    int32_t breach_a1 = 0;
    int32_t breach_none = 0;
    int32_t spy_a1 = 0;
    int32_t spy_none = 0;
    int32_t covert_zero;

    gpm2_msvc_srand(&rng, 12345u);
    for (i = 0; i < 10000; i++) {
        breach_a1 += gpm2_security_breach_news_roll(0, &rng);
    }
    gpm2_msvc_srand(&rng, 12345u);
    for (i = 0; i < 10000; i++) {
        breach_none += gpm2_security_breach_news_roll(5, &rng);
    }
    CHECK(breach_a1 > breach_none);
    CHECK(breach_a1 > 4000 && breach_a1 < 6000);
    CHECK(breach_none > 1500 && breach_none < 3500);

    gpm2_msvc_srand(&rng, 12345u);
    for (i = 0; i < 10000; i++) {
        spy_a1 += gpm2_season_end_espionage_roll(0, &rng);
    }
    gpm2_msvc_srand(&rng, 12345u);
    for (i = 0; i < 10000; i++) {
        spy_none += gpm2_season_end_espionage_roll(5, &rng);
    }
    CHECK(spy_a1 <= 1);
    CHECK(spy_none > 7000 && spy_none < 9500);

    gpm2_msvc_srand(&rng, 7u);
    covert_zero = gpm2_covert_penalty_risk(3, 0, &rng);
    CHECK(covert_zero == 0);
    {
        int32_t risk_low = 0;
        int32_t risk_high = 0;
        gpm2_msvc_srand(&rng, 7u);
        for (i = 0; i < 10000; i++) {
            risk_low += gpm2_covert_penalty_risk(0, 1, &rng);
        }
        gpm2_msvc_srand(&rng, 7u);
        for (i = 0; i < 10000; i++) {
            risk_high += gpm2_covert_penalty_risk(5, 9, &rng);
        }
        CHECK(risk_high > risk_low);
        CHECK(risk_low > 0 && risk_high <= 10000);
        CHECK(risk_high > 9500);
    }
}

static void test_part_costs_and_score(void) {
    gpm2_part_record_t table[GPM2_COMPONENT_COUNT][GPM2_PARTS_PER_COMPONENT];
    uint8_t fitted[GPM2_COMPONENT_COUNT];
    memset(table, 0, sizeof(table));
    gpm2_init_part_costs(table);

    CHECK(table[0][0].cost == 500);
    CHECK(table[0][1].cost == 700);
    CHECK(table[0][4].cost == 2300);
    CHECK(table[0][14].cost == 6300);
    CHECK(table[0][15].cost == 12600);
    CHECK(table[10][0].cost == 3000);
    CHECK(table[10][1].cost == 2900);
    CHECK(table[10][14].cost == 1600);
    CHECK(table[10][15].cost == 3200);
    CHECK(table[16][1].cost == 20000);
    CHECK(table[16][15].cost == 280000);
    CHECK(table[13][15].cost == table[13][14].cost);

    memset(fitted, 0, sizeof(fitted));
    table[0][0].performance = 5;
    table[3][2].performance = 7;
    fitted[3] = 2;
    CHECK(gpm2_car_performance_score(table, fitted, 10, 20, 0u) == (int16_t)(5 + 7 + 10 + 20 + 232));
    CHECK(gpm2_car_performance_score(table, fitted, 10, 20, 3u) == (int16_t)(5 + 7 + 10 + 20 + 8 + 3 + 232));
    CHECK(gpm2_car_performance_score(table, fitted, 0, 0, 0x1ffu) == (int16_t)(5 + 7 + 8 + 3 + 5 + 2 + 2 + 5 + 7 + 3 + 8 + 232));
}

static void test_lap_times(void) {
    gpm2_lap_time_t cutoff = gpm2_qualifying_107_cutoff(1, 20, 0);
    gpm2_lap_time_t cutoff2;
    gpm2_lap_time_t a;
    CHECK(cutoff.hour == 0 && cutoff.minute == 1 && cutoff.second == 25 && cutoff.millisecond == 600);
    cutoff2 = gpm2_qualifying_107_cutoff(1, 30, 500);
    CHECK(cutoff2.hour == 0 && cutoff2.minute == 1 && cutoff2.second == 36 && cutoff2.millisecond == 835);
    CHECK(gpm2_lap_time_less(cutoff, cutoff2) == 1);
    CHECK(gpm2_lap_time_less(cutoff2, cutoff) == 0);
    CHECK(gpm2_lap_time_less(cutoff, cutoff) == 0);
    a = cutoff;
    a.hour = 1;
    CHECK(gpm2_lap_time_less(cutoff, a) == 1);
    a = cutoff;
    a.millisecond = 599;
    CHECK(gpm2_lap_time_less(a, cutoff) == 1);
}

static void test_driver_performance(void) {
    int32_t dry = gpm2_driver_performance_base(10, 8, 6, 10, 8, 20, 0);
    int32_t wet = gpm2_driver_performance_base(10, 8, 6, 10, 8, 20, 2);
    CHECK(dry == 2 * 10 + 20 + 8 + 4 + 4);
    CHECK(wet == dry + 12);
    CHECK(gpm2_driver_performance_cap(55) == 55);
    CHECK(gpm2_driver_performance_cap(56) == 50);
    CHECK(gpm2_driver_performance_cap(10) == 10);

    {
        gpm2_driver_performance_input_t in;
        memset(&in, 0, sizeof(in));
        in.driver_present = 1;
        in.quickness = 5;
        in.reliability = 7;
        in.wet_weather = 4;
        in.stamina = 8;
        in.intelligence = 9;
        in.experience = 10;
        in.team_quality = 6;
        in.car_build_season = 2;
        in.current_season = 2;
        in.uninitialized_min_seed = 0x7fffffff;
        CHECK(gpm2_driver_performance_full(&in) == 38);
        in.wet_flag = 2;
        CHECK(gpm2_driver_performance_full(&in) == 46);
        in.current_season = 3;
        CHECK(gpm2_driver_performance_full(&in) == -4);
        in.current_season = 2;
        in.player_controlled = 1;
        in.component_valid_mask = 0xffffffffu;
        for (int32_t ci = 0; ci < 19; ci++) {
            in.component_condition[ci] = 100;
        }
        in.component_condition[0] = 30;
        in.component_condition[8] = 1;
        CHECK(gpm2_driver_performance_full(&in) == 26);
        in.component_condition[1] = 4;
        CHECK(gpm2_driver_performance_full(&in) == 0);
        in.component_condition[1] = 80;
        in.uninitialized_min_seed = 3;
        CHECK(gpm2_driver_performance_full(&in) == 0);
        in.uninitialized_min_seed = 0x7fffffff;
        in.team_quality = 8;
        in.player_controlled = 0;
        in.wet_flag = 0;
        in.quickness = 9;
        in.experience = 23;
        CHECK(gpm2_driver_performance_full(&in) == 55);
        in.team_quality = 6;
        CHECK(gpm2_driver_performance_full(&in) == 50);
        in.driver_present = 0;
        CHECK(gpm2_driver_performance_full(&in) == 0);
        CHECK(gpm2_performance_component_candidate(8, 1) == 0);
        CHECK(gpm2_performance_component_candidate(9, 1) == 0);
        CHECK(gpm2_performance_component_candidate(10, 1) == 0);
        CHECK(gpm2_performance_component_candidate(16, 1) == 0);
        CHECK(gpm2_performance_component_candidate(0, 1) == 1);
        CHECK(gpm2_performance_component_candidate(0, 0) == 0);
    }
}

static void test_insurance_premiums(void) {
    static const int32_t salary[3] = {100000, 50000, 200000};
    static const int8_t exp[3] = {5, 10, 0};
    static const uint8_t policy[3] = {4 | 2, 2, 0};
    static const uint8_t present[3] = {1, 1, 0};
    int32_t out[3];
    int32_t total = gpm2_calc_insurance_premiums(salary, exp, policy, present, out);
    CHECK(out[0] == 10000 + 5000);
    CHECK(out[1] == 5000);
    CHECK(out[2] == 0);
    CHECK(total == 15000 + 5000 + 0 + 15625);

    {
        static const int32_t salary2[3] = {0, 0, 10000000};
        static const int8_t exp2[3] = {0, 0, 1};
        static const uint8_t policy2[3] = {0, 0, 4 | 2};
        static const uint8_t present2[3] = {0, 0, 1};
        total = gpm2_calc_insurance_premiums(salary2, exp2, policy2, present2, out);
        CHECK(out[2] == ((10000000 * 25) / 100 / 16) + ((10000000 * 6) / 100 / 16));
        CHECK(total == out[2] + 15625);
    }
}

static void test_workforce_outputs(void) {
    static const int16_t mech_counts[5] = {1, 2, 3, 4, 5};
    static const int16_t design_counts[5] = {1, 0, 0, 0, 0};
    static const int16_t eng_counts[5] = {0, 0, 0, 0, 1};
    gpm2_workforce_out_t out;
    gpm2_calc_workforce_outputs(10, mech_counts, 25, design_counts, 50, 2, eng_counts, 30, 0, 1, &out);
    CHECK(out.mech_a == 400 && out.mech_b == 1200);
    CHECK(out.design_a == 15 && out.design_b == 15);
    CHECK(out.eng_a == 33 && out.eng_b == 77);

    gpm2_calc_workforce_outputs(0, mech_counts, 100, design_counts, 0, 0, eng_counts, 50, 2, 0, &out);
    CHECK(out.mech_a == 1100 && out.mech_b == 0);
    CHECK(out.design_a == 0 && out.design_b == 20);
    CHECK(out.eng_a == 75 && out.eng_b == 75);
}

static void test_supplier_contract_step(void) {
    gpm2_supplier_contracts_t c;
    memset(&c, 0, sizeof(c));
    c.fuel_remaining = 1;
    c.tyre_remaining = 1;
    c.parts_remaining = 1;
    c.security_remaining = 1;
    gpm2_supplier_contract_step(&c, 0, 8, 2, 1, 1, 1);
    CHECK(c.fuel_supplier == 2u);
    CHECK(c.fuel_length == 22u && c.fuel_remaining == 22u);
    CHECK(c.tyre_supplier == 4u && c.tyre_length == 24u && c.tyre_remaining == 24u);
    CHECK(c.parts_supplier == 4u && c.parts_length == 24u && c.parts_remaining == 24u);
    CHECK(c.security_adviser == 4u && c.security_length == 16u && c.security_remaining == 16u);

    memset(&c, 0, sizeof(c));
    c.fuel_supplier = 2;
    c.fuel_remaining = 1;
    gpm2_supplier_contract_step(&c, 1, 8, 2, 1, 1, 1);
    CHECK(c.fuel_supplier == 5u && c.fuel_remaining == 0u);
    gpm2_supplier_contract_step(&c, 1, 8, 2, 1, 1, 1);
    CHECK(c.fuel_supplier == 5u && c.fuel_remaining == 255u);
    CHECK(c.tyre_remaining == 254u);
    CHECK(c.parts_remaining == 254u);
    CHECK(c.security_remaining == 254u);

    memset(&c, 0, sizeof(c));
    c.tyre_remaining = 1;
    gpm2_supplier_contract_step(&c, 0, 12, 0, 0, 6, 6);
    CHECK(c.tyre_supplier == 6u && c.tyre_length == 16u);
}

static void test_part_performance_init(void) {
    gpm2_part_record_t table[GPM2_COMPONENT_COUNT][GPM2_PARTS_PER_COMPONENT];
    memset(table, 0, sizeof(table));
    gpm2_init_part_performance(table);
    CHECK(table[0][0].performance == 15 && table[0][15].performance == 8);
    CHECK(table[10][6].performance == 4 && table[10][7].performance == -1);
    CHECK(table[15][4].performance == 4 && table[15][5].performance == 0 && table[15][6].performance == -1);
    CHECK(table[16][1].performance == 7 && table[16][2].performance == -1);
    CHECK(table[18][0].performance == 20 && table[18][1].performance == 19 && table[18][2].performance == -1);
    CHECK(table[11][15].performance == 29);
}

static void test_normalize_part_row(void) {
    gpm2_part_record_t comp_table[16];
    uint8_t row[16];
    int32_t i;
    for (i = 0; i < 16; i++) {
        comp_table[i].cost = i;
        comp_table[i].performance = (int16_t)i;
        comp_table[i].reserved = 0;
        row[i] = (uint8_t)i;
    }
    row[3] = 5;
    CHECK(gpm2_normalize_part_row(row, comp_table, 0, 6) == 1);
    CHECK(row[3] == 3u);
    CHECK(gpm2_normalize_part_row(row, comp_table, 0, 6) == 0);
    row[3] = 5;
    CHECK(gpm2_normalize_part_row(row, comp_table, 10, 6) == 0);
    CHECK(gpm2_normalize_part_row(row, comp_table, 18, 6) == 0);
    CHECK(row[3] == 5u);
}

static void test_chassis_design_step(void) {
    uint16_t accum = 0;
    uint8_t pct = 90;
    uint16_t ready = 0;
    gpm2_chassis_design_step(&accum, 50, &pct, &ready, 1000, 0, 5);
    CHECK(pct == 92u && accum == 0u && ready == 0u);

    accum = 0;
    pct = 90;
    gpm2_chassis_design_step(&accum, 50, &pct, &ready, 500, 2, 5);
    CHECK(pct == 91u && accum == 0u);

    accum = 0;
    pct = 99;
    gpm2_chassis_design_step(&accum, 50, &pct, &ready, 25000, 0, 5);
    CHECK(pct >= 100u && ready == 6u && accum == 0u);

    accum = 300;
    pct = 100;
    ready = 0;
    gpm2_chassis_design_step(&accum, 50, &pct, &ready, 1000, 2, 5);
    CHECK(accum == 300u && pct == 100u && ready == 0u);
}

static void test_component_dev_step(void) {
    gpm2_component_dev_t dev;
    gpm2_part_record_t comp_table[16];
    uint8_t row[16];
    uint8_t facility[6] = {0, 0, 0, 0, 2, 0};
    int32_t i;
    for (i = 0; i < 16; i++) {
        comp_table[i].cost = i;
        comp_table[i].performance = (int16_t)(i + 1);
        comp_table[i].reserved = 0;
        row[i] = 0x10u;
    }
    memset(&dev, 0, sizeof(dev));
    dev.threshold = 100;
    dev.allocation = 50;
    dev.stage = 1;
    dev.required_stage = 3;
    CHECK(gpm2_component_dev_step(&dev, comp_table, row, 0, 100, 6, facility) == 0);
    CHECK(dev.progress == 50u && dev.stage == 1u);

    dev.allocation = 60;
    CHECK(gpm2_component_dev_step(&dev, comp_table, row, 0, 100, 6, facility) == 0);
    CHECK(dev.progress == 0u && dev.stage == 2u);

    dev.allocation = 200;
    CHECK(gpm2_component_dev_step(&dev, comp_table, row, 0, 100, 6, facility) == 1);
    CHECK(dev.stage == 4u && dev.progress == 0u && dev.allocation == 0u && dev.threshold == 300u);
    CHECK(row[0] == 5u);
    CHECK(comp_table[5].performance == 1);

    memset(&dev, 0, sizeof(dev));
    dev.threshold = 10;
    dev.allocation = 100;
    dev.stage = 2;
    dev.required_stage = 3;
    for (i = 0; i < 16; i++) {
        comp_table[i].cost = -1;
        row[i] = 0x10u;
    }
    facility[2] = 2;
    CHECK(gpm2_component_dev_step(&dev, comp_table, row, 12, 100, 6, facility) == 1);
    CHECK(dev.stage == 4u);
    for (i = 0; i < 16; i++) {
        CHECK(row[i] == 0x10u);
    }
}



static void test_wave10_race_states(void) {
    int16_t w4e2 = 0;
    int16_t w4e4 = 0;
    int16_t w4e6 = 0;
    int16_t phase;
    uint8_t ticks;
    int32_t i;

    /* alternate cascade: plain increment, rollover at 0x3c */
    gpm2_race_alt_clock_step(&w4e2, &w4e4, &w4e6);
    CHECK(w4e6 == 1 && w4e4 == 0 && w4e2 == 0);
    w4e6 = 0x3b;
    gpm2_race_alt_clock_step(&w4e2, &w4e4, &w4e6);
    CHECK(w4e6 == 0 && w4e4 == 1 && w4e2 == 0);
    w4e6 = 0x3b;
    w4e4 = 0x3b;
    gpm2_race_alt_clock_step(&w4e2, &w4e4, &w4e6);
    CHECK(w4e6 == 0 && w4e4 == 0 && w4e2 == 1);

    /* recovery counters: phase wraps at 0x10, ticks count unbounded */
    phase = 0;
    ticks = 0;
    for (i = 0; i < 0x10; i++) {
        gpm2_race_recovery_counters(&phase, &ticks);
    }
    CHECK(phase == 0);
    CHECK(ticks == 0x10u);
    gpm2_race_recovery_counters(&phase, &ticks);
    CHECK(phase == 1);
    CHECK(ticks == 0x11u);

    /* slow-lap retirement gate and severity increment */
    CHECK(gpm2_race_slow_lap_retirement(4) == 0);
    CHECK(gpm2_race_slow_lap_retirement(5) != 0);
    CHECK(gpm2_race_retirement_severity_add(0) == 0x14u);
    CHECK(gpm2_race_retirement_severity_add(0xf8u) == 0x0cu);
}

static void test_staff_negotiation(void) {
    gpm2_staff_offer_ctx_t ctx;
    uint8_t attempts;

    memset(&ctx, 0, sizeof(ctx));
    ctx.offer_team = 0xd;
    ctx.staff_type = 4;
    ctx.current_team = 2;
    ctx.current_salary = 50000;
    ctx.offered_salary = 60000;
    ctx.length = 3;
    ctx.param6 = 5000;
    ctx.param7 = 5000;
    ctx.personality = 2;
    ctx.age = 40;
    ctx.rounds = 0;
    ctx.min_param1 = 1000;
    ctx.min_param2 = 1000;
    ctx.quality_a_staff = 10;
    ctx.quality_a_offer = 8;
    ctx.quality_b_staff = 6;
    ctx.team_invested = 100000;
    ctx.fin_b0 = 400;
    ctx.fin_a8 = 0;
    ctx.fin_b8 = 1000;
    ctx.fin_d0 = 1000;
    ctx.player_team_byte2 = 3;

    /* base poaching offer: personality override 2*20+20=60, quality diff
     * +20 -> percent 80, counter 40000 < 60000 -> accept */
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 0);
    CHECK(attempts == 1u);

    /* length above 5 rejected */
    ctx.length = 6;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 0xe);
    ctx.length = 3;

    /* exhausted negotiation specials */
    attempts = 3;
    ctx.current_team = 0xd;
    ctx.flag8 = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 0x47);
    ctx.current_team = 2;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == -1);
    ctx.flag8 = 1;
    ctx.current_team = 0xd;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == -1);
    ctx.current_team = 2;
    ctx.flag8 = 0;

    /* lowball tiers while poaching: offered < current */
    ctx.offered_salary = 46000;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 7);
    ctx.offered_salary = 40000;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 8);
    ctx.offered_salary = 30000;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 9);
    ctx.rounds = 2;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 1);
    ctx.rounds = 0;
    ctx.offered_salary = 60000;

    /* renegotiation with own staff: no raise -> 7 */
    ctx.current_team = 0xd;
    ctx.offered_salary = 50000;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 7);
    /* raise but below counter-offer demand -> counter (1) */
    ctx.offered_salary = 60000;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 1);
    /* meeting the counter exactly -> accept */
    ctx.offered_salary = 62500;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 0);
    /* renegotiation salary threshold: fin_b0 400>>2=100 times
     * quality 10>>2=2 -> 200, /32 -> 6, + fin_a8 0; offer below -> 7 */
    ctx.fin_a8 = 70000;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 7);
    ctx.fin_a8 = 0;
    ctx.current_team = 2;
    ctx.offered_salary = 60000;

    /* quality drop larger than 5 -> 4 */
    ctx.quality_a_offer = 20;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 4);
    ctx.quality_a_offer = 8;

    /* later rounds demand a longer contract: rounds 3, length 1 -> 3 */
    ctx.offer_team = 5;
    ctx.rounds = 3;
    ctx.length = 1;
    ctx.offered_salary = 70000;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 3);
    /* length 2 satisfies minimum when not moving up */
    ctx.length = 2;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 0);
    /* moving up requires length 3 */
    ctx.quality_a_offer = 12;
    ctx.length = 2;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 3);
    ctx.length = 3;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 0);
    ctx.quality_a_offer = 8;
    /* counter demand met exactly on rounds 3 -> 8 */
    ctx.offered_salary = 60000;
    ctx.length = 3;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 8);
    ctx.rounds = 0;
    ctx.offered_salary = 70000;
    ctx.offer_team = 0xd;

    /* weak department triggers the budget-proportional demands */
    ctx.quality_a_staff = 2;
    ctx.quality_a_offer = 5;
    ctx.fin_b8 = 100000;
    ctx.fin_d0 = 100000;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 5);
    ctx.param6 = 80000;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 5);
    ctx.param7 = 80000;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 0);
    /* type 7 uses the invested-scaled comparison instead */
    ctx.staff_type = 7;
    ctx.param6 = 9;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 5);
    ctx.param6 = 10;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 0);
    ctx.staff_type = 4;
    ctx.quality_a_staff = 10;
    ctx.quality_a_offer = 8;
    ctx.fin_b8 = 1000;
    ctx.fin_d0 = 1000;
    ctx.param6 = 5000;
    ctx.param7 = 5000;

    /* facility byte above 5 -> 0xc, age 65+ -> 0xd */
    ctx.player_team_byte2 = 6;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 0xc);
    ctx.player_team_byte2 = 3;
    ctx.age = 65;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 0xd);
    ctx.age = 64;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 0);

    /* length zero rejected in poaching */
    ctx.length = 0;
    attempts = 0;
    CHECK(gpm2_evaluate_staff_offer(&ctx, &attempts) == 2);
    ctx.length = 3;
}

static void test_driver_negotiation(void) {
    gpm2_driver_offer_ctx_t ctx;
    uint8_t attempts;

    memset(&ctx, 0, sizeof(ctx));
    ctx.avail_ok = 1;
    ctx.max_length = 48;
    ctx.offer_team = 1;
    ctx.current_team = 1;
    ctx.offered_salary = 60000;
    ctx.length = 20;
    ctx.param5 = 100000;
    ctx.param6 = 100000;
    ctx.seat_role = 1;
    ctx.seat = 1;
    ctx.current_salary = 50000;
    ctx.current_remaining = 10;
    ctx.character = 5;
    ctx.ambition = 0;
    ctx.min_salary = 1000;
    ctx.min_bonus = 1000;
    ctx.min_length = 8;
    ctx.morale = 1;
    ctx.curr_pos = 5;
    ctx.prev_pos = 3;
    ctx.offer_pos = 2;
    ctx.nationality = 1;
    ctx.offer_team_nat = 2;
    ctx.offer_engine_mfr = 3;

    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 0);
    CHECK(attempts == 1u);

    ctx.avail_ok = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 0x4b);
    ctx.avail_ok = 1;
    ctx.max_length = 10;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 0x4b);
    ctx.max_length = 48;

    attempts = 5;
    ctx.current_remaining = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 0x47);
    ctx.current_team = 2;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == -1);
    ctx.current_team = 1;
    ctx.current_remaining = 10;
    attempts = 0;

    ctx.pay_flag = 1;
    ctx.backing = 100000;
    ctx.offered_salary = 110000;
    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 0);
    ctx.offered_salary = 110001;
    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 0x12);
    ctx.pay_flag = 0;
    ctx.offered_salary = 60000;

    ctx.max_length = 64;
    ctx.length = 49;
    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 0x10);
    ctx.length = 20;
    ctx.max_length = 48;

    ctx.current_remaining = 30;
    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 0xd);
    ctx.current_remaining = 10;

    ctx.offered_salary = 46000;
    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 9);
    ctx.offered_salary = 40000;
    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 10);
    ctx.offered_salary = 30000;
    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 0xb);
    ctx.offered_salary = 50000;
    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 0xe);
    ctx.offered_salary = 60000;

    ctx.current_team = 2;
    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 0);
    ctx.offered_salary = 10000;
    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 1);
    ctx.offered_salary = 70000;

    ctx.offer_pos = 15;
    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 0x11);
    ctx.offer_pos = 8;
    ctx.seat = 0;
    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 8);
    ctx.seat_role = 2;
    ctx.curr_team_status = 1;
    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 7);
    ctx.seat_role = 1;
    ctx.offer_pos = 2;
    ctx.offer_rejections = 6;
    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 0xf);
    ctx.offer_rejections = 0;

    ctx.length = 8;
    ctx.min_length = 20;
    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 5);
    ctx.length = 20;
    ctx.min_length = 8;

    ctx.character = 0;
    ctx.ambition = 0;
    ctx.morale = 3;
    ctx.offer_pos = 2;
    ctx.offered_salary = 52000;
    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 9);
    ctx.morale = 1;
    ctx.offer_pos = 8;
    ctx.offered_salary = 55000;
    attempts = 0;
    CHECK(gpm2_evaluate_driver_offer(&ctx, &attempts) == 3);
    ctx.offered_salary = 70000;
}

static void test_season_end_drivers(void) {
    gpm2_driver_t d;
    gpm2_driver_t mate;
    gpm2_rng_t rng;
    uint8_t status;

    memset(&d, 0, sizeof(d));
    memset(&mate, 0, sizeof(mate));
    d.seat = 0;
    d.age = 20;
    d.attr[GPM2_ATTR_QUICKNESS] = 2;
    d.attr[GPM2_ATTR_STAMINA] = 4;
    d.attr[GPM2_ATTR_EXPERIENCE] = 1;
    d.season_points = 5;
    d.season_races = 13;
    d.field38 = 9;
    mate.attr[GPM2_ATTR_QUICKNESS] = 1;
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_season_end_driver_step(&d, &mate, &rng) == 0);
    CHECK(d.attr[GPM2_ATTR_QUICKNESS] == 3);
    CHECK(mate.attr[GPM2_ATTR_QUICKNESS] == 2);
    CHECK(d.attr[GPM2_ATTR_EXPERIENCE] == 2);
    CHECK(d.age == 21u && d.season_points == 0u && d.field62 == 5u && d.field60 == 9u);
    CHECK(d.field37 == 0u && d.field38 == 0u && d.field53 == 0u);

    memset(&d, 0, sizeof(d));
    d.seat = 2;
    d.age = 40;
    d.attr[GPM2_ATTR_QUICKNESS] = 4;
    d.attr[GPM2_ATTR_RELIABILITY] = 2;
    d.attr[GPM2_ATTR_WET_WEATHER] = 0;
    d.attr[GPM2_ATTR_LUCK] = 1;
    d.attr[GPM2_ATTR_STAMINA] = 4;
    d.attr[GPM2_ATTR_EXPERIENCE] = 4;
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_season_end_driver_step(&d, NULL, &rng) == 0);
    CHECK(d.attr[GPM2_ATTR_QUICKNESS] == 3);
    CHECK(d.attr[GPM2_ATTR_RELIABILITY] == 1);
    CHECK(d.attr[GPM2_ATTR_LUCK] == 0);
    CHECK(d.attr[GPM2_ATTR_STAMINA] == 3);

    memset(&d, 0, sizeof(d));
    d.age = 40;
    d.attr[GPM2_ATTR_QUICKNESS] = 0;
    d.attr[GPM2_ATTR_STAMINA] = 4;
    d.attr[GPM2_ATTR_EXPERIENCE] = 4;
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_season_end_driver_step(&d, NULL, &rng) == 1);
    CHECK(d.age == 41u);

    status = 1;
    gpm2_season_end_team_status_check(&status, 0, 3, 0);
    CHECK(status == 5u);
    status = 1;
    gpm2_season_end_team_status_check(&status, 100, 10, 0);
    CHECK(status == 5u);
    status = 1;
    gpm2_season_end_team_status_check(&status, 100, 2, 1);
    CHECK(status == 5u);
    status = 1;
    gpm2_season_end_team_status_check(&status, 100, 3, 1);
    CHECK(status == 1u);
    status = 0;
    gpm2_season_end_team_status_check(&status, 0, 10, 1);
    CHECK(status == 0u);

    memset(&d, 0, sizeof(d));
    memset(&mate, 0, sizeof(mate));
    gpm2_msvc_srand(&rng, 1);
    gpm2_season_end_leadership_mentoring(3, &d, &mate, &rng);
    CHECK(d.attr[0] == 1 && d.attr[6] == 1 && d.attr[2] == 1);
    CHECK(mate.attr[9] == 1 && mate.attr[7] == 1 && mate.attr[5] == 1);
    gpm2_season_end_leadership_mentoring(0, &d, &mate, &rng);
}

static void test_calendar_queue(void) {
    gpm2_calendar_queue_t q;
    gpm2_calendar_record_t rec;
    int32_t i;
    memset(&rec, 0, sizeof(rec));
    rec.type = 0x26;
    rec.team = 3;
    rec.mode = 1;
    rec.args[0] = 7;
    rec.args[1] = -1;
    gpm2_calendar_reset(&q);
    gpm2_calendar_append(&q, 0, &rec);
    CHECK(q.build_count == 0u);
    gpm2_calendar_append(&q, 1, &rec);
    CHECK(q.build_count == 1u && q.records[0].type == 0x26u && q.records[0].args[0] == 7);
    gpm2_calendar_append_raw(&q, &rec);
    CHECK(q.build_count == 2u);
    gpm2_calendar_finalize(&q);
    CHECK(q.final_count == 2u && q.build_count == 0u && q.cursor == 0xffu);
    for (i = 0; i < 100; i++) {
        gpm2_calendar_append_raw(&q, &rec);
    }
    gpm2_calendar_finalize(&q);
    CHECK(q.final_count == 100u);
    CHECK(q.records[79].type == 0x26u);
}

static void test_post_race_team_economy(void) {
    gpm2_team_economy_t econ;
    memset(&econ, 0, sizeof(econ));
    econ.status = 1;
    econ.fin.bank_balance = 1000000;
    econ.prev_pos = 3;
    econ.seat_salary[0] = 100000;
    econ.seat_salary[1] = 50000;
    econ.seat_exp[0] = 5;
    econ.seat_exp[1] = 10;
    econ.seat_policy[0] = 6;
    econ.seat_policy[1] = 2;
    econ.seat_present[0] = 1;
    econ.seat_present[1] = 1;
    econ.sponsors[0].active = 1;
    econ.sponsors[0].kind = 3;
    econ.sponsors[0].total = 160000;
    econ.sponsors[0].races = 8;
    econ.commercial_commission_pct = 10;
    econ.merchandising[0].kind = 0;
    econ.merchandising[0].amount = 5000;
    econ.merchandising[1].kind = 0x1a;
    econ.merchandising[1].amount = 3000;
    econ.suppliers.fuel_remaining = 5;
    econ.parts_cost = 1000;
    econ.fuel_cost = 2000;
    econ.security_cost = 500;
    econ.tyres_cost = 800;
    econ.design_payroll = 160000;
    econ.eng_payroll = 32000;
    econ.mech_payroll = 48000;
    econ.comm_payroll = 16000;
    econ.drivers_payroll = 800000;
    econ.races_in_season = 16;
    econ.transport_cost = 40000;
    econ.total_dept_staff = 10;
    econ.has_test_driver = 1;
    gpm2_post_race_team_economy_step(&econ, 0);
    CHECK(econ.insurance_premium == 35625);
    CHECK(econ.fin.current_race_ledger[26] == 35625);
    CHECK(econ.fin.current_race_ledger[8] == 50000);
    CHECK(econ.fin.current_race_ledger[3] == 20000);
    CHECK(econ.fin.current_race_ledger[10] == 2000 + 1000);
    CHECK(econ.fin.current_race_ledger[5] == 5000);
    CHECK(econ.fin.current_race_ledger[29] == 3000);
    CHECK(econ.fin.current_race_ledger[14] == 50000);
    CHECK(econ.fin.current_race_ledger[20] == 40000);
    CHECK(econ.fin.current_race_ledger[9] == 4000);
    CHECK(econ.fin.current_race_ledger[27] == 2890);
    CHECK(econ.suppliers.fuel_remaining == 4u);
    CHECK(econ.fin.bank_balance == 925185u);
    CHECK(econ.saved_prev_balance == 925185u);
    CHECK(econ.eos_balance == 0u);

    memset(&econ, 0, sizeof(econ));
    econ.status = 0;
    econ.fin.bank_balance = 12345;
    econ.saved_prev_balance = 777777;
    econ.races_in_season = 16;
    econ.is_final_race = 1;
    gpm2_post_race_team_economy_step(&econ, 1);
    CHECK(econ.fin.bank_balance == 777777u);
    CHECK(econ.saved_prev_balance == 777777u);
    CHECK(econ.eos_balance == 777777u);
}

static void test_timing_table_insertion(void) {
    gpm2_timing_table_t table;
    gpm2_timing_record_t a;
    gpm2_timing_record_t b;
    gpm2_timing_record_t c;
    memset(&a, 0, sizeof(a));
    a.car_index = 1;
    a.driver_id = 11;
    a.team_index = 2;
    a.selector = 0;
    a.minute = 1;
    a.second = 20;
    a.millisecond = 500;
    b = a;
    b.car_index = 2;
    b.driver_id = 12;
    b.millisecond = 400;
    c = a;
    c.car_index = 3;
    c.driver_id = 11;
    c.millisecond = 300;

    gpm2_timing_table_reset(&table);
    CHECK(gpm2_timing_table_insert(&table, &a, GPM2_TIMING_MODE_QUALIFYING) == 1);
    CHECK(table.count == 1 && table.records[0].driver_id == 11);
    CHECK(gpm2_timing_table_insert(&table, &b, GPM2_TIMING_MODE_QUALIFYING) == 1);
    CHECK(table.count == 2);
    CHECK(table.records[0].driver_id == 12 && table.records[0].active_flag == 1);
    CHECK(table.records[1].driver_id == 11 && table.records[1].active_flag == 0);
    CHECK(gpm2_timing_table_insert(&table, &c, GPM2_TIMING_MODE_QUALIFYING) == 1);
    CHECK(table.count == 2);
    CHECK(table.records[0].driver_id == 11 && table.records[0].millisecond == 300);
    CHECK(table.records[0].active_flag == 1);
    CHECK(table.records[1].driver_id == 12);
    c.millisecond = 600;
    CHECK(gpm2_timing_table_insert(&table, &c, GPM2_TIMING_MODE_QUALIFYING) == 0);
    CHECK(table.count == 2);

    gpm2_timing_table_reset(&table);
    CHECK(gpm2_timing_table_append(&table, &a) == 1);
    table.count = GPM2_TIMING_TABLE_CAPACITY;
    CHECK(gpm2_timing_table_append(&table, &b) == 0);
}

static void test_race_tyres_fuel_grid(void) {
    static const uint8_t pit_laps[4] = {0xff, 20, 40, 0xff};
    gpm2_qual_entry_t entries[4];
    gpm2_qual_grid_t grid;
    int32_t i;

    CHECK(gpm2_select_tyre_compound(0, 0) == 9u);
    CHECK(gpm2_select_tyre_compound(2, 0) == 6u);
    CHECK(gpm2_select_tyre_compound(0, 5) == 6u);

    CHECK(gpm2_calc_initial_fuel_load(60, 5, pit_laps, 40) == 17);
    CHECK(gpm2_calc_initial_fuel_load(3, 5, pit_laps, 40) == 5);
    CHECK(gpm2_calc_initial_fuel_load(3, 5, pit_laps, 2) == 2);
    CHECK(gpm2_calc_initial_fuel_load(60, 21, pit_laps, 40) == 21);
    {
        static const uint8_t none[4] = {0xff, 0xff, 0xff, 0xff};
        CHECK(gpm2_calc_initial_fuel_load(0, 0, none, -5) == 0);
    }

    memset(entries, 0, sizeof(entries));
    for (i = 0; i < 4; i++) {
        entries[i].car_index = i;
        entries[i].driver_id = i + 10;
    }
    entries[0].lap.minute = 1;
    entries[0].lap.second = 20;
    entries[0].lap.millisecond = 0;
    entries[1].lap.minute = 1;
    entries[1].lap.second = 21;
    entries[1].lap.millisecond = 0;
    entries[2].lap.minute = 1;
    entries[2].lap.second = 30;
    entries[2].lap.millisecond = 0;
    entries[3].lap.minute = 9999;
    gpm2_form_qualifying_grid(entries, 4, &grid);
    CHECK(grid.order[0] == 0 && grid.order[1] == 1);
    CHECK(grid.dnq[0] == 0u && grid.dnq[1] == 0u);
    CHECK(grid.dnq[2] == 1u);
    CHECK(grid.dnq[3] == 1u);
    CHECK(grid.grid_slot[0] == 0 && grid.grid_slot[1] == 1);
    CHECK(grid.qualified_count == 2);
    CHECK(grid.cutoff.minute == 1 && grid.cutoff.second == 25 && grid.cutoff.millisecond == 600);
}

static void test_car_pace(void) {
    gpm2_car_pace_in_t in;
    gpm2_rng_t rng;
    uint8_t heat;
    memset(&in, 0, sizeof(in));
    in.session_mode = 2;
    in.pace = 6000;
    in.morale = 5;
    in.current_lap = 3;
    heat = 0;
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_calc_car_pace(&in, &heat, &rng) == 6000);

    in.pace = 2500;
    CHECK(gpm2_calc_car_pace(&in, &heat, &rng) == 4000);

    in.pace = 6000;
    in.tc_track_bit = 1;
    in.tc_tech = 3;
    CHECK(gpm2_calc_car_pace(&in, &heat, &rng) == 6800);

    in.tc_tech = 0;
    in.pace = 6000;
    in.corner_flag = 1;
    in.quickness = 0;
    CHECK(gpm2_calc_car_pace(&in, &heat, &rng) == 5500);
    in.quickness = 3;
    CHECK(gpm2_calc_car_pace(&in, &heat, &rng) == 6400);
    in.corner_flag = 0;

    in.car_state = 0x71;
    in.overtaking = 4;
    CHECK(gpm2_calc_car_pace(&in, &heat, &rng) == 6900);
    in.overtaking = 0;
    in.car_state = 0;

    in.morale = 0;
    CHECK(gpm2_calc_car_pace(&in, &heat, &rng) == 6000);
    in.current_lap = 0;
    CHECK(gpm2_calc_car_pace(&in, &heat, &rng) == 6500);
    in.current_lap = 3;
    in.morale = 5;
    in.session_mode = 5;
    in.pit_phase = 0;
    CHECK(gpm2_calc_car_pace(&in, &heat, &rng) == 5200);
    in.pit_phase = 1;
    CHECK(gpm2_calc_car_pace(&in, &heat, &rng) == 5700);
    in.pit_phase = 2;
    CHECK(gpm2_calc_car_pace(&in, &heat, &rng) == 6100);
    in.pit_phase = 3;

    in.grid_pos = 10;
    in.current_lap = 0;
    in.pace = 9000;
    CHECK(gpm2_calc_car_pace(&in, &heat, &rng) == 4000);
    in.current_lap = 1;
    in.lap_ref = 500;
    in.pace = 9000;
    CHECK(gpm2_calc_car_pace(&in, &heat, &rng) == 9000);
    in.lap_ref = 0;
    CHECK(gpm2_calc_car_pace(&in, &heat, &rng) == 9000);
}

static void test_base_tyre_wear_calculation(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_base_wear_in_t in;
    gpm2_race_base_wear_out_t out;
    gpm2_rng_t rng;
    memset(&in,0,sizeof(in)); in.wear_rate=90; in.session_mode=5;
    memset(car,0,sizeof(car)); gpm2_msvc_srand(&rng,1);
    in.tyre_type=6; in.wet_level=0; CHECK(gpm2_race_base_tyre_wear(car,&in,&rng,&out)==20);
    in.wet_level=1; CHECK(gpm2_race_base_tyre_wear(car,&in,&rng,&out)==3);
    in.wet_level=2; CHECK(gpm2_race_base_tyre_wear(car,&in,&rng,&out)==1);
    in.tyre_type=7; CHECK(gpm2_race_base_tyre_wear(car,&in,&rng,&out)==10);
    in.tyre_type=8; CHECK(gpm2_race_base_tyre_wear(car,&in,&rng,&out)==5);
    in.tyre_type=9; in.session_mode=2; CHECK(gpm2_race_base_tyre_wear(car,&in,&rng,&out)==6);
    in.session_mode=5; CHECK(gpm2_race_base_tyre_wear(car,&in,&rng,&out)==3);
    in.tyre_type=10; CHECK(gpm2_race_base_tyre_wear(car,&in,&rng,&out)==2);
    in.tyre_type=11; CHECK(gpm2_race_base_tyre_wear(car,&in,&rng,&out)==1);
    CHECK(out.rand_calls==0);

    memset(&out,0,sizeof(out)); in.tyre_type=6; in.wet_level=0; in.player_controlled=0; car[0x21]=5;
    gpm2_msvc_srand(&rng,1);
    CHECK(gpm2_race_base_tyre_wear(car,&in,&rng,&out)==20);
    CHECK(car[0x78]==1 && car[0x79]==0);

    memset(&out,0,sizeof(out)); car[0x78]=0; car[0x79]=0; in.player_controlled=1; in.correct_weather_tyre=7;
    CHECK(gpm2_race_base_tyre_wear(car,&in,&rng,&out)==20);
    CHECK(out.wrong_tyre_events==1 && car[0x78]==0 && car[0x79]==0);
}

static void test_raw_car_wear_view_roundtrip(void) {
    uint8_t raw[GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_car_wear_t view;
    memset(raw,0,sizeof(raw));
    raw[0x06]=8; raw[0x07]=0; raw[0x1a]=2; raw[0x1b]=0; raw[0x1e]=60; raw[0x1f]=0;
    raw[0x21]=3; raw[0x72]=0x30; raw[0x5a1]=90; raw[0x70]=0x17; raw[0x7e]=10;
    raw[0x511]=1; raw[0x517+3]=9; raw[0x518+3]=4; raw[0x519+3]=50;
    gpm2_race_wear_view_load(raw,&view);
    CHECK(view.state==8 && view.pit_phase==2 && view.laps_target==60 && view.current_lap==3);
    CHECK(view.stability_input==0x30 && view.stability==90 && view.fuel_mix==0x17 && view.fuel==10);
    CHECK(view.tyre_type==9 && view.tyre_age==4 && view.tyre_life==50);
    raw[0x50d]=99; raw[0x50e]=0x34; raw[0x50f]=0x12;
    gpm2_race_wear_view_load(raw,&view);
    CHECK(view.pit_desire==99 && view.pit_schedule_position==0x1234);
    raw[0x78]=0x56; raw[0x79]=0x34;
    gpm2_race_wear_view_load(raw,&view);
    CHECK(view.damage==0x3456);
    view.stability=91; view.tyre_life=45; view.fuel=9; view.state=0x82;
    gpm2_race_wear_view_store(raw,&view);
    CHECK(raw[0x5a1]==91 && raw[0x519+3]==45 && raw[0x7e]==9 && raw[0x06]==0x82 && raw[0x07]==0);

    memset(raw,0,sizeof(raw));
    raw[0x5a2]=111; raw[0x5a3]=0; raw[0x5a4]=77; raw[0x5a5]=0;
    gpm2_race_wear_view_load(raw,&view);
    CHECK(view.wear_score==77);
    view.wear_score=55;
    gpm2_race_wear_view_store(raw,&view);
    CHECK(raw[0x5a2]==55 && raw[0x5a3]==0);
    CHECK(raw[0x5a4]==77 && raw[0x5a5]==0);
}

static void test_component_wear_step(void) {
    int16_t condition[19];
    uint8_t age[19];
    uint8_t quality[19];
    gpm2_race_component_wear_in_t in;
    gpm2_race_component_wear_out_t out;
    gpm2_rng_t rng;
    int32_t i;

    memset(&in,0,sizeof(in));
    in.component_quality=quality;
    in.condition=condition;
    in.age=age;
    for (i=0; i<19; i++) { condition[i]=30; quality[i]=10; }
    gpm2_msvc_srand(&rng,1);
    gpm2_race_component_wear_step(&in,&rng,&out);
    CHECK(out.rand_calls==0 && out.components_worn==0);
    CHECK(age[0]==1 && age[18]==1 && condition[3]==30);

    memset(age,0,sizeof(age));
    in.availability_mask=1u<<12;
    condition[12]=30;
    gpm2_msvc_srand(&rng,1);
    gpm2_race_component_wear_step(&in,&rng,&out);
    CHECK(condition[12]==29 && age[12]==1);
    CHECK(out.rand_calls==1 && out.components_worn==1);

    memset(age,0,sizeof(age));
    memset(&out,0,sizeof(out));
    condition[12]=1;
    gpm2_msvc_srand(&rng,1);
    gpm2_race_component_wear_step(&in,&rng,&out);
    CHECK(condition[12]==48);
    CHECK(out.rand_calls==2 && out.component_refills==1);

    memset(age,0,sizeof(age));
    memset(&out,0,sizeof(out));
    condition[12]=1;
    in.is_player_team=1;
    gpm2_msvc_srand(&rng,1);
    gpm2_race_component_wear_step(&in,&rng,&out);
    CHECK(condition[12]==0);
    CHECK(out.rand_calls==1 && out.component_failures==1 && out.component_refills==0);

    for (i=0; i<19; i++) { condition[i]=30; quality[i]=10; }
    memset(age,0,sizeof(age));
    memset(&out,0,sizeof(out));
    in.availability_mask=1u<<3;
    condition[3]=25;
    gpm2_msvc_srand(&rng,1);
    gpm2_race_component_wear_step(&in,&rng,&out);
    CHECK(condition[3]==24);
    CHECK(out.rand_calls==2 && out.components_worn==1 && out.low_condition_warnings==1);
}

static void test_wear_service_tail(void) {
    gpm2_race_car_wear_t car;
    gpm2_race_wear_service_tail_in_t in;
    gpm2_race_wear_service_tail_out_t out;
    gpm2_rng_t rng;

    memset(&car,0,sizeof(car));
    memset(&in,0,sizeof(in));
    car.tyre_type=9; car.tyre_life=50; car.fuel=10; car.current_lap=2;
    in.weather_a=2; in.weather_b=3;
    gpm2_msvc_srand(&rng,1);
    gpm2_race_wear_service_tail(&car,&in,&rng,&out);
    CHECK(car.tyre_type==6 && car.damage==0);
    CHECK(out.rand_calls==1 && out.tyre_correction_events==1);

    memset(&car,0,sizeof(car));
    memset(&out,0,sizeof(out));
    car.tyre_type=9; car.tyre_life=50; car.fuel=10; car.current_lap=5;
    gpm2_msvc_srand(&rng,1);
    gpm2_race_wear_service_tail(&car,&in,&rng,&out);
    CHECK(car.tyre_type==9 && car.damage==1);
    CHECK(out.rand_calls==1 && out.tyre_correction_events==1 && out.damage_writes==1);

    memset(&car,0,sizeof(car));
    memset(&out,0,sizeof(out));
    car.tyre_type=6; car.tyre_life=10; car.fuel=2; car.current_lap=2;
    gpm2_msvc_srand(&rng,1);
    gpm2_race_wear_service_tail(&car,&in,&rng,&out);
    CHECK(car.damage==1);
    CHECK(out.rand_calls==1 && out.damage_writes==2);

    memset(&car,0,sizeof(car));
    memset(&out,0,sizeof(out));
    car.tyre_type=9; car.tyre_life=50; car.fuel=10; car.current_lap=2;
    in.is_player_team=1;
    gpm2_msvc_srand(&rng,1);
    gpm2_race_wear_service_tail(&car,&in,&rng,&out);
    CHECK(out.rand_calls==1 && out.spin_incidents==1 && out.spin_messages==1);

    memset(&out,0,sizeof(out));
    in.player_spin_check=1;
    gpm2_msvc_srand(&rng,1);
    gpm2_race_wear_service_tail(&car,&in,&rng,&out);
    CHECK(out.rand_calls==0 && out.spin_incidents==1);
}

static void test_reliability_assessment(void) {
    gpm2_race_car_wear_t car;
    gpm2_race_reliability_assessment_in_t in;
    gpm2_race_reliability_assessment_out_t out;
    gpm2_rng_t rng;

    memset(&car,0,sizeof(car));
    memset(&in,0,sizeof(in));
    car.fuel=1;
    in.session_kind=5;
    in.table_word_16=1;
    in.table_word_18=1;
    in.table_word_1a=50;
    in.table_word_2c=50;
    gpm2_race_reliability_assessment(&car,&in,&rng,&out);
    CHECK(out.reliability_flags==0 && out.incident_code==0 && out.incident_events==0);

    in.table_word_16=0;
    gpm2_race_reliability_assessment(&car,&in,&rng,&out);
    CHECK((out.reliability_flags&0x80u)!=0 && out.incident_code==0x11 && out.incident_events==1);

    in.table_word_16=1;
    in.table_word_1a=-91;
    gpm2_race_reliability_assessment(&car,&in,&rng,&out);
    CHECK((out.reliability_flags&8u)!=0 && out.incident_code==0x0c);

    in.table_word_1a=-1;
    gpm2_race_reliability_assessment(&car,&in,&rng,&out);
    CHECK((out.reliability_flags&4u)!=0 && out.incident_code==0x0c);

    in.table_word_1a=50;
    in.table_word_2c=81;
    gpm2_race_reliability_assessment(&car,&in,&rng,&out);
    CHECK((out.reliability_flags&2u)!=0 && out.incident_code==0x0c);

    car.fuel=0;
    gpm2_race_reliability_assessment(&car,&in,&rng,&out);
    CHECK((out.reliability_flags&0x100u)!=0 && out.incident_code==2);

    {
        gpm2_race_incident_context_t reliability_context;
        uint8_t reliability_incidents[32];
        gpm2_rng_t reliability_rng;
        memset(reliability_incidents,0,sizeof(reliability_incidents));
        memset(&reliability_context,0,sizeof(reliability_context));
        reliability_context.session_kind=5;
        reliability_context.track_length=100;
        reliability_context.car_index=7;
        reliability_context.incident_bytes=reliability_incidents;
        in.session_kind=5;
        in.table_word_16=0;
        in.table_word_1a=50;
        in.table_word_2c=50;
        in.incident_context=&reliability_context;
        car.state=8;
        car.fuel=1;
        gpm2_msvc_srand(&reliability_rng,1);
        gpm2_race_reliability_assessment(&car,&in,&reliability_rng,&out);
        CHECK(out.rand_calls==1 && out.incident_applications==1);
        CHECK(reliability_incidents[7]==0x11);
        CHECK(car.pit_desire==100 && car.pit_schedule_position==2);
        in.incident_context=0;
    }
    in.session_kind=4;
    memset(&out,0,sizeof(out));
    gpm2_race_reliability_assessment(&car,&in,&rng,&out);
    CHECK(out.incident_events==0 && out.incident_code==0);
}

static void test_component_table_view(void) {
    uint8_t raw[0x90];
    gpm2_race_component_table_view_t view;
    int32_t i;
    memset(raw,0,sizeof(raw));
    raw[1]=1; raw[2]=2; raw[0xb]=3; raw[0xc]=4; raw[0x11]=5;
    test_put_s16(raw,0x16,6); test_put_s16(raw,0x18,7); test_put_s16(raw,0x1a,-8);
    test_put_s16(raw,0x2a,9); test_put_s16(raw,0x2c,10);
    raw[0x84]=0x60; raw[0x85]=0;
    for (i=0;i<19;i++) { test_put_s16(raw,0x2e+i*2,(int16_t)(20+i)); raw[0x56+i]=(uint8_t)(40+i); }
    memset(&view,0,sizeof(view));
    gpm2_race_component_table_view_load(raw,&view);
    CHECK(view.byte_02==2 && view.word_1a==-8 && view.word_2c==10);
    CHECK(view.quality[1]==1 && view.quality[2]==2 && view.quality[18]==0);
    CHECK(view.flags_84==0x60 && view.condition[18]==38 && view.age[18]==58);
    memset(raw,0,sizeof(raw));
    gpm2_race_component_table_view_store(raw,&view);
    CHECK(raw[1]==1 && test_s16_at(raw,0x1a)==-8 && test_s16_at(raw,0x2e+18*2)==38);
    CHECK(raw[0x56+18]==58 && raw[0x84]==0x60);
}

static void test_component_quality_availability(void) {
    uint8_t raw[0x90];
    int32_t i;
    memset(raw,0,sizeof(raw));
    for (i=0;i<19;i++) raw[i]=(uint8_t)(i+1);
    CHECK(gpm2_race_component_quality_access(raw,3,0,2)==4);
    CHECK(gpm2_race_component_quality_access(raw,3,77,1)==77);
    CHECK(raw[3]==77);
    CHECK(gpm2_race_component_availability_mask(raw)==0x6f8ffu);
    for (i=0;i<19;i++) raw[i]=10;
    CHECK(gpm2_race_component_available(raw,0)==1);
    CHECK(gpm2_race_component_available(raw,8)==0);
    CHECK(gpm2_race_component_available(raw,9)==0);
    CHECK(gpm2_race_component_available(raw,10)==0);
    CHECK(gpm2_race_component_available(raw,16)==0);
    CHECK(gpm2_race_component_available(raw,15)==1);
    raw[15]=5;
    CHECK(gpm2_race_component_available(raw,15)==0);
    raw[15]=10;
    raw[17]=0;
    CHECK(gpm2_race_component_available(raw,17)==0);
    raw[17]=1;
    CHECK(gpm2_race_component_available(raw,17)==1);
    {
        gpm2_race_component_table_view_t view;
        gpm2_race_late_failure_in_t late_in;
        gpm2_race_reliability_assessment_in_t reliability_in;
        memset(&view,0,sizeof(view));
        memset(&late_in,0,sizeof(late_in));
        memset(&reliability_in,0,sizeof(reliability_in));
        view.quality[1]=1; view.quality[2]=2; view.quality[0x0b]=11;
        view.quality[0x0c]=12; view.quality[0x11]=17;
        view.word_16=-1; view.word_18=0; view.word_1a=-95; view.word_2a=6; view.word_2c=81;
        gpm2_race_component_table_fill_assessment_inputs(&view,&late_in,&reliability_in);
        CHECK(late_in.table_byte_01==1 && late_in.table_byte_02==2);
        CHECK(late_in.table_byte_0b==11 && late_in.table_byte_0c==12 && late_in.table_byte_11==17);
        CHECK(late_in.table_word_2a==6);
        CHECK(reliability_in.table_word_16==-1 && reliability_in.table_word_18==0);
        CHECK(reliability_in.table_word_1a==-95 && reliability_in.table_word_2c==81);
    }
    memset(raw,0,sizeof(raw));
    raw[1]=1; raw[2]=1; raw[0x0b]=4; raw[0x0c]=3; raw[0x11]=2;
    test_put_s16(raw,0x2a,6);
    CHECK(gpm2_race_component_failure_allowance_test(raw,695)==1);
    CHECK(gpm2_race_component_failure_allowance_test(raw,696)==0);
    CHECK(gpm2_race_component_weighted_score_test(raw,780)==1);
    CHECK(gpm2_race_component_weighted_score_test(raw,782)==0);
    {
        uint8_t team_record[0xe78];
        uint8_t threshold_table[4*32];
        memset(team_record,0,sizeof(team_record));
        memset(threshold_table,0,sizeof(threshold_table));
        team_record[0]=2;
        test_put_s16(threshold_table,2*32,777);
        CHECK(gpm2_race_team_component_threshold_word(team_record,threshold_table)==777);
    }
}

static void test_incident_apply(void) {
    gpm2_race_car_wear_t car;
    gpm2_race_incident_context_t context;
    gpm2_race_incident_out_t out;
    uint8_t incident_bytes[32];
    gpm2_rng_t rng;

    memset(&car,0,sizeof(car));
    memset(&context,0,sizeof(context));
    memset(incident_bytes,0,sizeof(incident_bytes));
    car.state=8;
    context.session_kind=5;
    context.track_length=100;
    context.car_index=7;
    context.incident_bytes=incident_bytes;
    gpm2_msvc_srand(&rng,1);
    gpm2_race_incident_apply(&car,0x11,&context,&rng,&out);
    CHECK(out.applied==1 && out.rand_calls==1 && out.message_events==1);
    CHECK(car.pit_schedule_position==2 && car.pit_desire==100);
    CHECK(incident_bytes[7]==0x11);

    car.state=0x84;
    gpm2_msvc_srand(&rng,1);
    gpm2_race_incident_apply(&car,0x11,&context,&rng,&out);
    CHECK(out.applied==0 && out.rand_calls==0 && rng.seed==1);
}

static void test_race_event_queue_push(void) {
    uint32_t queue[12];
    int32_t count;

    memset(queue,0,sizeof(queue));
    count=0;
    CHECK(gpm2_race_event_queue_push(7,5,9,1,queue,&count)==1);
    CHECK(count==1 && queue[0]==7 && queue[1]==5 && queue[2]==9);
    CHECK(gpm2_race_event_queue_push(8,6,10,0,queue,&count)==0);
    CHECK(count==1 && queue[3]==0);
    CHECK(gpm2_race_event_queue_push(9,0x1b,11,0,queue,&count)==1);
    CHECK(gpm2_race_event_queue_push(10,0x1c,12,0,queue,&count)==1);
    CHECK(count==3 && queue[3]==9 && queue[4]==0x1b && queue[5]==11);
    CHECK(queue[6]==10 && queue[7]==0x1c && queue[8]==12);
}

static void test_late_failure_rolls(void) {
    gpm2_race_car_wear_t car;
    gpm2_race_late_failure_in_t in;
    gpm2_race_late_failure_out_t out;
    gpm2_race_incident_context_t incident_context;
    uint8_t incident_bytes[32];
    gpm2_rng_t rng;

    memset(&car,0,sizeof(car));
    memset(&in,0,sizeof(in));
    car.current_lap=48;
    in.word_67d830=12;
    in.threshold_word=1000;
    in.team_control_byte=0;
    memset(incident_bytes,0,sizeof(incident_bytes));
    memset(&incident_context,0,sizeof(incident_context));
    incident_context.session_kind=5;
    incident_context.track_length=100;
    incident_context.car_index=4;
    incident_context.incident_bytes=incident_bytes;
    in.incident_context=&incident_context;
    gpm2_msvc_srand(&rng,73);
    gpm2_race_late_failure_rolls(&car,&in,&rng,&out);
    CHECK(out.rand_calls==3 && out.failure9_events==1 && out.failure47_events==0);
    CHECK(out.incident_applications==1 && incident_bytes[4]==9);
    CHECK(car.pit_desire==100 && car.pit_schedule_position==19);
    CHECK((out.reliability_flags&0x20u)!=0 && (out.reliability_flags&0x40u)==0);
    in.incident_context=0;

    memset(&out,0,sizeof(out));
    in.threshold_word=1000;
    in.table_byte_02=20;
    in.team_control_byte=1;
    gpm2_msvc_srand(&rng,1104);
    gpm2_race_late_failure_rolls(&car,&in,&rng,&out);
    CHECK(out.rand_calls==1 && out.failure9_events==0 && out.failure47_events==1);
    CHECK((out.reliability_flags&0x40u)!=0);

    memset(&car,0,sizeof(car));
    memset(&out,0,sizeof(out));
    car.current_lap=10;
    car.byte_535=7;
    in.word_67d830=15;
    in.lap_trigger_source=31;
    in.table_byte_02=0;
    in.table_word_2a=7;
    in.threshold_word=600;
    gpm2_msvc_srand(&rng,375);
    gpm2_race_late_failure_rolls(&car,&in,&rng,&out);
    CHECK(out.rand_calls==1 && car.byte_535==6);
    CHECK(out.byte535_decrements==1 && out.lap_message_events==1);
}

static void test_lap_wear_step(void) {
    gpm2_race_car_wear_t car;
    gpm2_lap_wear_events_t ev;
    gpm2_rng_t rng;

    memset(&car, 0, sizeof(car));
    car.state = 1;
    car.stability_input = 0x17;
    car.stability = 90;
    car.tyre_life = 50;
    car.fuel = 10;
    car.fuel_mix = 0x17;
    car.tyre_type = 9;
    car.wear_mask = 0;
    gpm2_msvc_srand(&rng, 1);
    gpm2_lap_wear_and_failure_step(&car, 5, 0, 1, 5, &rng, &ev);
    CHECK(car.stability == 91u);
    CHECK(ev.spin == 0u && ev.out_of_fuel == 0u);

    memset(&car, 0, sizeof(car));
    car.state = 1;
    car.stability_input = 0x30;
    car.stability = 118;
    car.tyre_life = 50;
    car.fuel = 10;
    car.fuel_mix = 0x17;
    car.tyre_type = 9;
    gpm2_msvc_srand(&rng, 1);
    gpm2_lap_wear_and_failure_step(&car, 5, 0, 1, 5, &rng, &ev);
    CHECK(car.stability > 0x77u);
    CHECK(ev.incident_stability == 1u);

    memset(&car, 0, sizeof(car));
    car.state = 1;
    car.stability_input = 0x17;
    car.stability = 70;
    car.tyre_life = 50;
    car.fuel = 10;
    car.fuel_mix = 0x17;
    car.tyre_type = 9;
    gpm2_msvc_srand(&rng, 1);
    gpm2_lap_wear_and_failure_step(&car, 5, 0, 1, 5, &rng, &ev);
    CHECK(car.stability < 0x51u);
    CHECK(ev.spin == 1u && car.state == 0xc);

    memset(&car, 0, sizeof(car));
    car.state = 1;
    car.stability_input = 0x17;
    car.stability = 100;
    car.tyre_life = 50;
    car.fuel = 1;
    car.fuel_mix = 0x17;
    car.tyre_type = 9;
    car.laps_target = 60;
    car.current_lap = 2;
    gpm2_msvc_srand(&rng, 1);
    gpm2_lap_wear_and_failure_step(&car, 5, 0, 1, 5, &rng, &ev);
    CHECK(ev.out_of_fuel == 1u && car.state == 0x82 && car.fuel == 0);

    memset(&car, 0, sizeof(car));
    car.state = 0x84;
    car.stability_input = 0x17;
    car.stability = 100;
    car.tyre_life = 50;
    car.fuel = 0;
    car.fuel_mix = 0x17;
    car.tyre_type = 9;
    car.laps_target = 60;
    car.current_lap = 2;
    gpm2_msvc_srand(&rng, 1);
    gpm2_lap_wear_and_failure_step(&car, 5, 0, 0, 5, &rng, &ev);
    CHECK(ev.out_of_fuel == 0u);

    memset(&car, 0, sizeof(car));
    car.state = 1;
    car.stability_input = 0x17;
    car.stability = 100;
    car.tyre_life = 50;
    car.fuel = 10;
    car.fuel_mix = 0x17;
    car.tyre_type = 9;
    car.wear_mask = 1u << 3;
    car.condition[3] = 1;
    car.comp_quality = 10;
    gpm2_msvc_srand(&rng, 7);
    gpm2_lap_wear_and_failure_step(&car, 5, 0, 0, 5, &rng, &ev);
    CHECK(car.condition[3] >= 0x14 && car.condition[3] <= 0x14 + 49);
    CHECK(ev.component_failures == 0u);

    memset(&car, 0, sizeof(car));
    car.state = 1;
    car.stability_input = 0x17;
    car.stability = 100;
    car.tyre_life = 50;
    car.fuel = 10;
    car.fuel_mix = 0x17;
    car.tyre_type = 9;
    car.wear_mask = 1u << 3;
    car.condition[3] = 0;
    car.comp_quality = 10;
    gpm2_msvc_srand(&rng, 7);
    gpm2_lap_wear_and_failure_step(&car, 5, 0, 1, 5, &rng, &ev);
    CHECK(car.condition[3] == 0);
    CHECK(ev.component_failures == 1u);

    memset(&car, 0, sizeof(car));
    car.state = 1;
    car.stability_input = 0x17;
    car.stability = 90;
    car.tyre_life = 4;
    car.fuel = 10;
    car.fuel_mix = 0x17;
    car.tyre_type = 9;
    car.current_lap = 2;
    car.laps_target = 60;
    car.puncture_limit = 30000;
    gpm2_msvc_srand(&rng, 1);
    gpm2_lap_wear_and_failure_step(&car, 5, 0, 1, 5, &rng, &ev);
    CHECK(car.tyre_life == 0 && ev.puncture == 1u);
    CHECK(car.pit_desire == 100u && car.pit_schedule_position == 39);
    CHECK(ev.rand_calls == 1);

    memset(&car, 0, sizeof(car)); memset(&ev,0,sizeof(ev));
    car.state = 1;
    car.pit_phase = -1;
    car.stability_input = 0x17;
    car.stability = 90;
    car.tyre_life = 50;
    car.fuel = 10;
    car.fuel_mix = 0x17;
    car.tyre_type = 9;
    gpm2_msvc_srand(&rng, 1);
    gpm2_lap_wear_and_failure_step(&car, 5, 0, 1, 5, &rng, &ev);
    CHECK(car.stability == 90u && car.tyre_life == 50 && car.fuel == 10);
    CHECK(ev.rand_calls == 0);
}

static void test_fastest_lap_persistence(void) {
    gpm2_fastest_lap_state_t st;
    gpm2_lap_time_t lap;
    memset(&st, 0, sizeof(st));
    memset(&lap, 0, sizeof(lap));
    st.car_best_lap.minute = 9999;
    st.session_fastest.minute = 9999;
    lap.minute = 1;
    lap.second = 23;
    lap.millisecond = 456;
    CHECK(gpm2_lap_complete_fastest_check(&st, 5, 1, lap, 42) == 1);
    CHECK(st.telemetry_last_lap.millisecond == 456);
    CHECK(st.car_best_lap.second == 23);
    CHECK(st.session_fastest.minute == 1 && st.session_driver == 42);
    CHECK(st.track_table_fastest.millisecond == 456 && st.track_driver == 42);
    CHECK(st.active_driver == 42);

    lap.minute = 1;
    lap.second = 30;
    lap.millisecond = 0;
    CHECK(gpm2_lap_complete_fastest_check(&st, 5, 1, lap, 43) == 0);
    CHECK(st.session_driver == 42);

    CHECK(gpm2_lap_complete_fastest_check(&st, 2, 1, lap, 43) == 0);
    lap.minute = 0;
    lap.second = 0;
    lap.millisecond = 500;
    CHECK(gpm2_lap_complete_fastest_check(&st, 5, 1, lap, 43) == 0);
    CHECK(st.car_best_lap.minute == 1);
}

static void test_race_results(void) {
    gpm2_race_results_state_t st;
    int16_t drivers[20];
    int16_t teams[20];
    uint16_t points[20] = {25, 18, 15, 12, 10, 8, 6, 4, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    int32_t i;
    memset(&st, 0, sizeof(st));
    for (i = 0; i < 20; i++) {
        drivers[i] = (int16_t)i;
        teams[i] = (int16_t)(i / 2);
        st.drivers[i].team = (uint8_t)(i / 2);
    }
    st.drivers[30].team = 13;
    st.drivers[7].team = 3;
    st.drivers[19].team = 9;
    st.drivers[40].team = 5;
    st.drivers[40].pay_flag = 1;
    st.drivers[40].salary = 160000;
    st.drivers[40].raced = 1;
    gpm2_process_race_results(drivers, teams, 30, 7, points, 1, 1, 16, &st);

    CHECK(st.drivers[0].race_pts == 25);
    CHECK(st.drivers[0].season_pts == 25);
    CHECK(st.drivers[0].career_pts == 25);
    CHECK(st.drivers[0].pts_finishes == 1);
    CHECK(st.drivers[10].race_pts == 0);
    CHECK(st.team_points[0] == 43u);
    CHECK(st.finances[0].bank_balance == 430000u);

    CHECK(st.drivers[30].season_pts == 1);
    CHECK(st.drivers[30].race_pts == 0);
    CHECK(st.drivers[19].race_pts == 1);
    CHECK(st.drivers[19].last_pts == 1u);
    CHECK(st.drivers[19].career_pts == 1);
    CHECK(st.drivers[19].season_pts == 0);
    CHECK(st.team_points[13] == 1u);
    CHECK(st.finances[13].bank_balance == 10000u);

    CHECK(st.drivers[7].season_pts == 5);
    CHECK(st.drivers[7].race_pts == 5);
    CHECK(st.drivers[7].fl_count == 1);
    CHECK(st.team_points[3] == 11u);
    CHECK(st.finances[3].bank_balance == 60000u + 40000u + 5000u);

    CHECK(st.finances[5].bank_balance == 10000u);
    CHECK(st.finances[5].current_race_ledger[30] == 10000);
}


static void test_wave8_timer_step(void) {
    gpm2_rng_t rng;
    gpm2_rng_t replay;
    gpm2_race_car_timer_t timer;
    int32_t flags;
    int32_t jitter;
    int32_t i;

    /* basic tenths increment with independent jitter replication */
    memset(&timer, 0, sizeof(timer));
    gpm2_msvc_srand(&rng, 1u);
    gpm2_msvc_srand(&replay, 1u);
    jitter = (gpm2_msvc_rand(&replay) * 0x5a) / 0x7fff;
    flags = gpm2_race_car_timer_step(&timer, &rng);
    CHECK((flags & GPM2_TIMER_SESSION_TIME_UP) == 0);
    CHECK(timer.lap_frac == 100 + jitter);
    CHECK(timer.accum_frac == 100 + jitter);
    CHECK(timer.accum_second == 0);

    /* half-second flag at tenths count 5: encoded 400+x -> 5 */
    memset(&timer, 0, sizeof(timer));
    timer.lap_frac = 400;
    timer.accum_frac = 0;
    gpm2_msvc_srand(&rng, 7u);
    flags = gpm2_race_car_timer_step(&timer, &rng);
    CHECK((flags & GPM2_TIMER_HALF_SECOND) != 0);

    /* tenths >= 10 freezes the whole update and consumes no rand */
    memset(&timer, 0, sizeof(timer));
    timer.lap_frac = 900;
    gpm2_msvc_srand(&rng, 11u);
    gpm2_msvc_srand(&replay, 11u);
    flags = gpm2_race_car_timer_step(&timer, &rng);
    CHECK(flags == 0);
    CHECK(timer.lap_frac == 900);
    CHECK(timer.accum_frac == 0);
    CHECK(gpm2_msvc_rand(&rng) == gpm2_msvc_rand(&replay));

    /* seconds rollover at accum tenths 10 */
    memset(&timer, 0, sizeof(timer));
    timer.accum_frac = 900;
    gpm2_msvc_srand(&rng, 13u);
    gpm2_msvc_srand(&replay, 13u);
    jitter = (gpm2_msvc_rand(&replay) * 0x5a) / 0x7fff;
    flags = gpm2_race_car_timer_step(&timer, &rng);
    CHECK(timer.accum_second == 1);
    CHECK(timer.accum_frac == jitter);
    CHECK((flags & GPM2_TIMER_SESSION_TIME_UP) == 0);

    /* full cascade to session time up at two hours */
    memset(&timer, 0, sizeof(timer));
    timer.accum_frac = 900;
    timer.accum_second = 59;
    timer.accum_minute = 59;
    timer.accum_hour = 1;
    gpm2_msvc_srand(&rng, 17u);
    flags = gpm2_race_car_timer_step(&timer, &rng);
    CHECK(timer.accum_second == 0);
    CHECK(timer.accum_minute == 0);
    CHECK(timer.accum_hour == 2);
    CHECK((flags & GPM2_TIMER_SESSION_TIME_UP) != 0);

    /* minute rollover without hour rollover */
    memset(&timer, 0, sizeof(timer));
    timer.accum_frac = 900;
    timer.accum_second = 59;
    timer.accum_minute = 30;
    gpm2_msvc_srand(&rng, 19u);
    gpm2_race_car_timer_step(&timer, &rng);
    CHECK(timer.accum_second == 0);
    CHECK(timer.accum_minute == 31);
    CHECK(timer.accum_hour == 0);

    /* sustained ticking: a lap of 10 tenths stops advancing after the tenth */
    memset(&timer, 0, sizeof(timer));
    gpm2_msvc_srand(&rng, 23u);
    for (i = 0; i < 9; i++) {
        gpm2_race_car_timer_step(&timer, &rng);
    }
    CHECK(timer.lap_frac / 100 == 9);
}

static void test_wave8_weather_step(void) {
    gpm2_rng_t rng;
    gpm2_rng_t replay;
    int32_t changed;
    uint8_t result;
    int32_t saw_up = 0;
    int32_t saw_down = 0;
    int32_t saw_none = 0;
    int32_t i;

    /* weather zero consumes no rand and never changes */
    gpm2_msvc_srand(&rng, 1u);
    gpm2_msvc_srand(&replay, 1u);
    result = gpm2_race_weather_step(0, &rng, &changed);
    CHECK(result == 0);
    CHECK(changed == 0);
    CHECK(gpm2_msvc_rand(&rng) == gpm2_msvc_rand(&replay));

    /* distribution over many seeds shows increase, decrease and no-change */
    for (i = 0; i < 2000; i++) {
        gpm2_msvc_srand(&rng, (uint32_t)(i * 7919 + 12345));
        result = gpm2_race_weather_step(2, &rng, &changed);
        if (changed != 0 && result == 3) {
            saw_up++;
        } else if (changed != 0 && result == 1) {
            saw_down++;
        } else {
            CHECK(result == 2);
            saw_none++;
        }
    }
    CHECK(saw_up > 100);
    CHECK(saw_down > 100);
    CHECK(saw_none > 500);

    /* upward wrap: weather 4 increase cycles to 1 */
    for (i = 0; i < 2000; i++) {
        gpm2_msvc_srand(&rng, (uint32_t)(i * 7919 + 12345));
        result = gpm2_race_weather_step(4, &rng, &changed);
        if (changed != 0) {
            if (result == 1) {
                break;
            }
            CHECK(result == 3);
        }
    }
    CHECK(result == 1);

    /* downward wrap: weather 1 decrease cycles to 4 */
    result = 0;
    for (i = 0; i < 2000; i++) {
        gpm2_msvc_srand(&rng, (uint32_t)(i * 7919 + 12345));
        result = gpm2_race_weather_step(1, &rng, &changed);
        if (changed != 0) {
            if (result == 4) {
                break;
            }
            CHECK(result == 2);
        }
    }
    CHECK(result == 4);

    /* exact rand consumption: failure of first roll consumes a second roll */
    gpm2_msvc_srand(&rng, 5u);
    gpm2_msvc_srand(&replay, 5u);
    gpm2_race_weather_step(2, &rng, &changed);
    {
        int32_t roll1 = (gpm2_msvc_rand(&replay) * 3) / 0x7fff;
        int32_t consumed = 1;
        if (roll1 != 1) {
            consumed = 2;
        }
        while (consumed-- > 0 && roll1 == 1) {
            break;
        }
        gpm2_msvc_srand(&replay, 5u);
        roll1 = (gpm2_msvc_rand(&replay) * 3) / 0x7fff;
        if (roll1 != 1) {
            gpm2_msvc_rand(&replay);
        }
        CHECK(gpm2_msvc_rand(&rng) == gpm2_msvc_rand(&replay));
    }
}

static void test_race_frame_clock_weather_tail(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    int16_t order[GPM2_RACE_GRID_SLOTS];
    uint8_t visited[GPM2_RACE_CAR_COUNT];
    gpm2_race_frame_tick_in_t in;
    gpm2_race_frame_tick_out_t out;
    gpm2_race_frame_clock_in_t clock_in;
    int16_t tick=599, minute=4, minute_reset=9;
    uint8_t weather_counter=0, volatility=1;
    uint8_t target=3, display=1, control=2;
    int32_t mirror=0;
    gpm2_rng_t rng;

    memset(cars,0,sizeof(cars));
    memset(order,0xff,sizeof(order));
    memset(visited,0,sizeof(visited));
    memset(&in,0,sizeof(in));
    memset(&clock_in,0,sizeof(clock_in));
    clock_in.tick_word=&tick;
    clock_in.minute_word=&minute;
    clock_in.minute_reset_word=&minute_reset;
    clock_in.weather_counter_byte=&weather_counter;
    clock_in.weather_volatility=volatility;
    clock_in.weather_target_byte=&target;
    clock_in.weather_display_byte=&display;
    clock_in.race_control_byte=&control;
    clock_in.network_a=1;
    clock_in.network_b=0;
    clock_in.network_mode_word=0;
    clock_in.weather_mirror_dword=&mirror;
    in.order_words=order;
    in.visited_bytes=visited;
    in.frame_clock=&clock_in;
    gpm2_msvc_srand(&rng,3334u);
    CHECK(gpm2_race_frame_tick(cars,0,1,&in,&rng,&out)==0);
    CHECK(tick==0 && minute==5 && minute_reset==0);
    CHECK(out.clock_periodic_helper_calls==1 && out.clock_backup_events==1);
    CHECK(display==2 && target==4 && weather_counter==0 && mirror==4);
    CHECK(out.clock_weather_refresh_events==2);
    CHECK(out.clock_weather_network_messages==2);
    CHECK(out.clock_weather_config_events==1);
    CHECK(out.clock_weather_commentary_events==1);
    CHECK(out.clock_weather_commentary_forms[0]==3);
    CHECK(rng.seed==0x2aae0fb1u);
}

static void test_race_frame_clock_weather_network_block(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    int16_t order[GPM2_RACE_GRID_SLOTS];
    uint8_t visited[GPM2_RACE_CAR_COUNT];
    gpm2_race_frame_tick_in_t in;
    gpm2_race_frame_tick_out_t out;
    gpm2_race_frame_clock_in_t clock_in;
    int16_t tick=599, minute=4, minute_reset=9;
    uint8_t weather_counter=0, volatility=1;
    uint8_t target=3, display=1, control=2;
    int32_t mirror=0;
    gpm2_rng_t rng;

    memset(cars,0,sizeof(cars));
    {
        int32_t car_index;
        for (car_index=0; car_index<GPM2_RACE_CAR_COUNT; car_index++) {
            test_put_s16(cars[car_index],0x06,0x87);
        }
    }
    memset(order,0xff,sizeof(order));
    memset(visited,0,sizeof(visited));
    memset(&in,0,sizeof(in));
    memset(&clock_in,0,sizeof(clock_in));
    clock_in.tick_word=&tick;
    clock_in.minute_word=&minute;
    clock_in.minute_reset_word=&minute_reset;
    clock_in.weather_counter_byte=&weather_counter;
    clock_in.weather_volatility=volatility;
    clock_in.weather_target_byte=&target;
    clock_in.weather_display_byte=&display;
    clock_in.race_control_byte=&control;
    clock_in.network_a=1;
    clock_in.network_b=1;
    clock_in.weather_mirror_dword=&mirror;
    in.order_words=order;
    in.visited_bytes=visited;
    in.frame_clock=&clock_in;
    gpm2_msvc_srand(&rng,1u);
    CHECK(gpm2_race_frame_tick(cars,0,5,&in,&rng,&out)==0);
    CHECK(tick==0 && minute==5 && minute_reset==0);
    CHECK(control==0 && out.clock_race_control_clears==1);
    CHECK(display==1 && target==3 && weather_counter==0 && mirror==0);
    CHECK(out.clock_periodic_helper_calls==1 && out.clock_backup_events==0);
    CHECK(out.clock_weather_display_steps==0 && out.clock_weather_random_rolls==0);
    CHECK(out.clock_weather_network_messages==0 && out.clock_weather_refresh_events==0);
    CHECK(rng.seed==1u);
}

static void test_race_frame_screen_count(void) {
    uint8_t count=0x93;
    CHECK(gpm2_race_frame_screen_count(&count)==0x93);
    count=0;
    CHECK(gpm2_race_frame_screen_count(&count)==0);
    CHECK(gpm2_race_frame_screen_count(0)==-1);
}

static void test_race_screen_redraw_step(void) {
    gpm2_race_screen_redraw_out_t out;
    CHECK(gpm2_race_screen_redraw_step(7,&out)==1);
    CHECK(out.downstream_events==1 && out.first_arg==1 && out.second_arg==7);
    CHECK(gpm2_race_screen_redraw_step(-3,&out)==1);
    CHECK(out.second_arg==-3);
}

static void test_race_inactive_gate_and_ui_forward(void) {
    uint32_t gate=0x89abcdefu;
    gpm2_race_ui_forward_out_t out;
    CHECK(gpm2_race_inactive_screen_gate(&gate)==(int32_t)0x89abcdefu);
    CHECK(gpm2_race_inactive_screen_gate(0)==-1);
    CHECK(gpm2_race_ui_result_forward(-17,&out)==1);
    CHECK(out.downstream_events==1 && out.forwarded_arg==-17);
}

static void test_race_player_disconnect_packet(void) {
    gpm2_race_player_disconnect_out_t out;
    CHECK(gpm2_race_player_disconnect_step(7,1,&out)==1);
    CHECK(out.network_events==1 && out.packet_dwords[0]==5 && out.packet_dwords[1]==7);
    CHECK(out.boundary_args[0]==0x1d && out.boundary_args[1]==0);
    CHECK(out.boundary_args[2]==0xfb && out.boundary_args[3]==0);
    CHECK(out.boundary_args[5]==8);
    memset(&out,0,sizeof(out));
    CHECK(gpm2_race_player_disconnect_step(7,0,&out)==1);
    CHECK(out.network_events==0);
}

static void test_race_ui_record_lookup(void) {
    static uint8_t records[7 * GPM2_UI_RECORD_STRIDE];
    memset(records,0,sizeof(records));
    test_put_u32(records,GPM2_UI_RECORD_STRIDE+0,5);
    test_put_u32(records,GPM2_UI_RECORD_STRIDE+8,1);
    CHECK(gpm2_race_ui_record_lookup(5,records)==1);
    CHECK(gpm2_race_ui_record_lookup(4,records)==-1);
    test_put_u32(records,GPM2_UI_RECORD_STRIDE+8,0);
    CHECK(gpm2_race_ui_record_lookup(5,records)==-1);
    CHECK(gpm2_race_ui_record_lookup(5,0)==-1);
}

static void test_race_ui_activate_step(void) {
    static uint8_t records[7 * GPM2_UI_RECORD_STRIDE];
    static uint32_t callbacks[7];
    static uint32_t activation_active[1], activation_records_table[1];
    static uint32_t activation_windows[1], activation_state1_table[1];
    static uint32_t activation_state2_table[1];
    static uint32_t validation_active[10], validation_records_table[10];
    static uint32_t validation_windows[10], validation_state1_table[10];
    static uint32_t validation_state2_table[10];
    uint8_t validation_count=0;
    uint32_t validation_current=9, validation_window=0x11;
    uint32_t validation_state1=0x22, validation_state2=0x33;
    uint32_t validation_state3=0x44;
    gpm2_race_ui_validation_in_t validation;
    uint8_t activation_count=1;
    uint32_t activation_current=9, activation_window=0;
    uint32_t activation_state1=0, activation_state2=0, activation_state3=0;
    gpm2_race_ui_activation_in_t activation;
    gpm2_race_ui_middle_in_t middle;
    gpm2_race_ui_activate_out_t out;
    memset(records,0,sizeof(records));
    memset(callbacks,0,sizeof(callbacks));
    memset(&middle,0,sizeof(middle));
    middle.window_handle=1;
    middle.rect_right=40;
    middle.rect_bottom=30;
    middle.record_index=2;
    middle.ui_records=records;
    middle.callback_table=callbacks;
    memset(&activation,0,sizeof(activation));
    activation_active[0]=5;
    activation_records_table[0]=1;
    activation_windows[0]=0x111;
    activation_state1_table[0]=0x222;
    activation_state2_table[0]=0x333;
    activation.count_byte=&activation_count;
    activation.current_record_dword=&activation_current;
    activation.window_dword=&activation_window;
    activation.state1_dword=&activation_state1;
    activation.state2_dword=&activation_state2;
    activation.state3_dword=&activation_state3;
    activation.active_table=activation_active;
    activation.record_table=activation_records_table;
    activation.window_table=activation_windows;
    activation.state1_table=activation_state1_table;
    activation.state2_table=activation_state2_table;
    activation.ui_records=records;
    activation.probe_result=1;
    memset(&validation,0,sizeof(validation));
    validation.count_byte=&validation_count;
    validation.current_record_dword=&validation_current;
    validation.window_dword=&validation_window;
    validation.state1_dword=&validation_state1;
    validation.state2_dword=&validation_state2;
    validation.state3_dword=&validation_state3;
    validation.active_table=validation_active;
    validation.record_table=validation_records_table;
    validation.window_table=validation_windows;
    validation.state1_table=validation_state1_table;
    validation.state2_table=validation_state2_table;
    validation.ui_records=records;
    test_put_u32(records,2*GPM2_UI_RECORD_STRIDE+8,1); test_put_u32(records,2*GPM2_UI_RECORD_STRIDE+0xc,1);
    CHECK(gpm2_race_ui_activate_step(2,records,1,&validation,&middle,&activation,&out)==1);
    CHECK(out.validation_events==1 && out.middle_events==1 && out.activation_events==1);
    CHECK(out.middle_geometry_events==1);
    CHECK(out.activation_result==1 && activation_current==1);
    CHECK(validation_count==1 && validation_current==2);
    CHECK(validation_records_table[0]==9 && validation_windows[0]==0x11);
    CHECK(gpm2_race_ui_activate_step(2,records,-1,0,0,0,&out)==1);
    CHECK(out.validation_events==1 && out.middle_events==1 && out.activation_events==0);
    CHECK(gpm2_race_ui_activate_step(-1,records,1,0,0,0,&out)==1);
    CHECK(out.validation_events==0 && out.middle_events==0);
}

static void test_race_screen_slot_remove(void) {
    uint8_t count=3,slots[8]={9,2,7,4,0,0,0,0};
    gpm2_race_screen_slot_remove_out_t out;
    CHECK(gpm2_race_screen_slot_remove(1,&count,slots,&out)==1);
    CHECK(count==2 && slots[0]==9 && slots[1]==7 && slots[2]==7);
    CHECK(out.copied_slots==2 && out.count_writes==1);
    count=0; CHECK(gpm2_race_screen_slot_remove(1,&count,slots,&out)==1);
    CHECK(count==0 && out.count_writes==0);
}

static void test_reset_byte_715084(void) {
    uint8_t value=0xa5;
    gpm2_reset_byte_715084(&value);
    CHECK(value==0);
}

static void test_empty_00407550(void) {
    gpm2_empty_00407550();
}

static void test_empty_00410f40(void) {
    gpm2_empty_00410f40();
}

static void test_empty_00409c40(void) {
    gpm2_empty_00409c40();
}

static void test_race_ui_record_action_step(void) {
    static uint8_t records[8 * GPM2_UI_RECORD_STRIDE + 0x5600];
    uint32_t clear_dword=9;
    gpm2_race_ui_record_action_in_t in;
    gpm2_race_ui_record_action_out_t out;
    int32_t base=GPM2_UI_RECORD_STRIDE;

    memset(records,0,sizeof(records));
    memset(&in,0,sizeof(in));
    in.record_index=1;
    in.ui_records=records;
    in.clear_dword=&clear_dword;
    CHECK(gpm2_race_ui_record_action_step(&in,&out)==1);
    CHECK(out.prepare_events==1 && out.prepare_arg==0);
    CHECK(out.close_events==2 && out.window_close_arg==0);
    CHECK(out.final_close_events==1 && out.final_close_arg==0);
    CHECK(out.screen_events==0 && out.special_events==0);

    memset(&out,0,sizeof(out));
    test_put_u32(records,base+0x5546,0x111);
    test_put_u32(records,base+0x554e,0x222);
    test_put_u32(records,base+0x554a,0x333);
    test_put_u32(records,base+0x0c,0x444);
    test_put_u32(records,base+0x08,0x555);
    test_put_u32(records,base+0,2);
    in.special_dword=0x481250;
    CHECK(gpm2_race_ui_record_action_step(&in,&out)==1);
    CHECK(out.prepare_arg==0x111 && out.close_args[0]==0x222);
    CHECK(out.window_close_arg==0x444);
    CHECK(test_u32_at(records,base+0x554e)==0 && test_u32_at(records,base+0x554a)==0);
    CHECK(test_u32_at(records,base+0x08)==0 && test_u32_at(records,base+0x0c)==0);
    CHECK(out.special_events==1 && out.special_args[0]==0xff && out.special_args[1]==1);

    memset(&out,0,sizeof(out));
    test_put_u32(records,base+0,1);
    CHECK(gpm2_race_ui_record_action_step(&in,&out)==1);
    CHECK(clear_dword==0 && out.clear_events==1 && out.screen_events==1);
    CHECK(out.screen_args[2]==0xe && out.screen_args[3]==4);

    memset(&out,0,sizeof(out));
    test_put_u32(records,base+0,3);
    test_put_u32(records,0,7);
    test_put_u32(records,0x08,1);
    test_put_u32(records,0x0c,2);
    CHECK(gpm2_race_ui_record_action_step(&in,&out)==1);
    CHECK(out.lookup_events==1 && out.lookup_key==7);
    CHECK(out.gate_events==1 && out.gate_index==0);
    CHECK(out.screen_args[3]==1);
}

static void test_race_ui_record_gate_step(void) {
    static uint8_t records[2 * GPM2_UI_RECORD_STRIDE];
    gpm2_race_ui_record_gate_out_t out;

    memset(records,0,sizeof(records));
    CHECK(gpm2_race_ui_record_gate_step(-1,records,0,&out)==1);
    CHECK(out.forward_events==0);
    CHECK(gpm2_race_ui_record_gate_step(1,records,0,&out)==1);
    CHECK(out.forward_events==0);
    test_put_u32(records,GPM2_UI_RECORD_STRIDE+0x08,1);
    test_put_u32(records,GPM2_UI_RECORD_STRIDE+0x0c,2);
    CHECK(gpm2_race_ui_record_gate_step(1,records,0,&out)==1);
    CHECK(out.forward_events==1 && out.forward_arg==1);
    {
        uint32_t clear_dword=1;
        gpm2_race_ui_record_action_in_t action;
        memset(&action,0,sizeof(action));
        action.record_index=1;
        action.ui_records=records;
        action.clear_dword=&clear_dword;
        memset(&out,0,sizeof(out));
        test_put_u32(records,GPM2_UI_RECORD_STRIDE+0x08,1);
        test_put_u32(records,GPM2_UI_RECORD_STRIDE+0x0c,2);
        CHECK(gpm2_race_ui_record_gate_step(1,records,&action,&out)==1);
        CHECK(out.action_events==1 && test_u32_at(records,GPM2_UI_RECORD_STRIDE+0x08)==0);
    }
}

static void test_race_ui_record_close_step(void) {
    static uint8_t records[2 * GPM2_UI_RECORD_STRIDE];
    uint32_t transient=0;
    gpm2_race_ui_record_close_in_t in;
    gpm2_race_ui_record_close_out_t out;

    memset(records,0,sizeof(records));
    memset(&in,0,sizeof(in));
    in.record_index=1;
    in.ui_records=records;
    in.transient_handle=&transient;
    CHECK(gpm2_race_ui_record_close_step(&in,&out)==1);
    CHECK(out.close_events==0 && out.final_events==0);

    memset(&out,0,sizeof(out));
    test_put_u32(records,GPM2_UI_RECORD_STRIDE+0x08,0xabc);
    test_put_u32(records,GPM2_UI_RECORD_STRIDE+0x0c,0xdef);
    CHECK(gpm2_race_ui_record_close_step(&in,&out)==1);
    CHECK(out.close_events==2 && out.final_events==1 && out.final_arg==1);
    CHECK(out.close_args[0]==0xdef && out.close_args[1]==0xdef);
    CHECK(out.transient_events==0);

    memset(&out,0,sizeof(out));
    transient=0x555;
    in.transient_companion=1;
    in.transient_extra=0x777;
    CHECK(gpm2_race_ui_record_close_step(&in,&out)==1);
    CHECK(out.transient_events==2);
    CHECK(out.transient_args[0][0]==0x555 && out.transient_args[0][1]==-4);
    CHECK(out.transient_args[0][2]==0x777);
    CHECK(out.transient_args[1][0]==0x555 && out.transient_args[1][1]==0x112);
    CHECK(out.transient_args[1][2]==0xf060 && out.transient_args[1][3]==0);
    CHECK(transient==0 && out.final_events==1);
}

static void test_race_display_status_step(void) {
    static uint8_t cars[2 * 1542];
    static uint8_t splits[2 * 14];
    uint8_t mode_byte=0;
    gpm2_race_display_status_in_t in;
    gpm2_race_display_status_out_t out;

    memset(cars,0,sizeof(cars));
    memset(splits,0,sizeof(splits));
    memset(&in,0,sizeof(in));
    in.display_car=0;
    in.compare_car=0;
    in.car_records=cars;
    in.split_table=splits;
    in.window_handle=0x1234;
    in.mode_byte=&mode_byte;
    test_put_s16(cars,0x4f4,9999);
    CHECK(gpm2_race_display_status_step(&in,&out)==1);
    CHECK(out.rectangle_events==2 && out.rectangle_args[0][0]==0x1c);
    CHECK(out.rectangle_args[0][1]==0xb8 && out.rectangle_args[0][2]==0x82);
    CHECK(out.rectangle_args[0][3]==0xc && out.rectangle_args[0][4]==0x28);
    CHECK(out.rectangle_args[1][0]==0xa8 && out.rectangle_args[1][2]==0x78);
    CHECK(mode_byte==0x0a);
    CHECK(out.first_resource_id==0x1c05 && out.first_numeric_count==0);
    CHECK(out.second_resource_id==0x1c08 && out.second_numeric_count==0);
    CHECK(out.text_events==2 && out.text_args[0][1]==0xab);
    CHECK(out.text_args[0][2]==0xb7 && out.text_args[1][1]==0x1f);

    memset(&out,0,sizeof(out));
    in.compare_car=1;
    test_put_s16(cars,0x4e4,1);
    test_put_s16(cars,0x1a,0);
    CHECK(gpm2_race_display_status_step(&in,&out)==1);
    CHECK(out.first_resource_id==0x2671 && out.first_numeric_count==0);

    memset(&out,0,sizeof(out));
    test_put_s16(cars,0x1a,1);
    test_put_s16(splits,0,11);
    test_put_s16(splits,2,22);
    test_put_s16(splits,4,33);
    test_put_s16(cars,0x4f4,44);
    test_put_s16(cars,0x4f6,55);
    test_put_s16(cars,0x4f8,66);
    CHECK(gpm2_race_display_status_step(&in,&out)==1);
    CHECK(out.first_resource_id==0x1c06 && out.first_numeric_count==3);
    CHECK(out.first_numeric_values[0]==11 && out.first_numeric_values[1]==22);
    CHECK(out.first_numeric_values[2]==33);
    CHECK(out.second_resource_id==0x1c07 && out.second_numeric_count==3);
    CHECK(out.second_numeric_values[0]==44 && out.second_numeric_values[1]==55);
    CHECK(out.second_numeric_values[2]==66);
}

static void test_display_pair_helper(void) {
    gpm2_display_pair_out_t out;
    CHECK(gpm2_display_pair_helper(&out)==1);
    CHECK(out.boundary_events==2);
    CHECK(out.args[0][0]==0x1a && out.args[0][1]==6);
    CHECK(out.args[0][2]==0x82 && out.args[0][3]==0xe);
    CHECK(out.args[1][0]==0xa6 && out.args[1][1]==6);
    CHECK(out.args[1][2]==0x7f && out.args[1][3]==0xe);
}

static void test_race_ui_zero_display_step(void) {
    static uint8_t selector_table[2 * 3704];
    uint8_t mode_byte=0;
    gpm2_race_ui_zero_display_in_t in;
    gpm2_race_ui_zero_display_out_t out;

    memset(selector_table,0,sizeof(selector_table));
    memset(&in,0,sizeof(in));
    in.selector_word=1;
    in.group_word=2;
    in.mode_word=0;
    in.lookup_result=8;
    in.mode_byte=&mode_byte;
    in.selector_table=selector_table;
    CHECK(gpm2_race_ui_zero_display_step(&in,&out)==1);
    CHECK(out.lookup_events==1 && out.lookup_args[0]==1 && out.lookup_args[1]==2);
    CHECK(out.bounded_result==7 && out.rectangle_events==0);

    memset(&out,0,sizeof(out));
    in.mode_word=1;
    selector_table[3704]=2;
    CHECK(gpm2_race_ui_zero_display_step(&in,&out)==1);
    CHECK(out.rectangle_events==2);
    CHECK(out.rectangle_args[0][0]==0x1a && out.rectangle_args[0][1]==6);
    CHECK(out.rectangle_args[0][2]==0x82 && out.rectangle_args[0][3]==0xe);
    CHECK(out.rectangle_args[0][4]==0xe);
    CHECK(out.rectangle_args[1][0]==0xa6 && out.rectangle_args[1][2]==0x7f);
    CHECK(out.rectangle_args[1][4]==0xb9);
    CHECK(mode_byte==0xdc && out.format_events==1 && out.format_input==7);
    CHECK(out.text_events==2 && out.text_args[0][1]==0x1c);
    CHECK(out.text_args[0][2]==5 && out.text_args[0][3]==0);
    CHECK(out.selector_byte==2 && out.selected_string_offset==40);
    CHECK(out.text_args[1][1]==0xa8 && out.final_events==1);
}

static void test_race_ui_repaint_step(void) {
    gpm2_race_ui_repaint_in_t in;
    gpm2_race_ui_repaint_out_t out;

    memset(&in,0,sizeof(in));
    in.window_handle=0x1234;
    in.current_record=2;
    in.rect_left=10;
    in.rect_top=20;
    in.rect_right=110;
    in.rect_bottom=80;
    CHECK(gpm2_race_ui_repaint_step(&in,&out)==1);
    CHECK(out.rect_queries==1 && out.rect_args[0]==0x1234);
    CHECK(out.geometry_events==1 && out.geometry_args[0]==2);
    CHECK(out.geometry_args[1]==10 && out.geometry_args[2]==20);
    CHECK(out.geometry_args[3]==100 && out.geometry_args[4]==60);
    CHECK(out.geometry_args[5]==0);
}

static void test_race_ui_final_step(void) {
    static uint8_t records[3 * GPM2_UI_RECORD_STRIDE + 0x5600];
    static uint32_t active_table[10], record_table[10], window_table[10];
    static uint32_t state1_table[10], state2_table[10];
    uint8_t count=0;
    uint32_t current=1, window=0x11, state1=0x22, state2=0x33, state3=0x44;
    gpm2_race_ui_validation_in_t validation;
    gpm2_race_ui_activation_in_t activation;
    gpm2_race_ui_repaint_in_t repaint;
    gpm2_race_ui_zero_display_in_t zero_display;
    gpm2_race_display_status_in_t status;
    static uint8_t zero_selector_table[3704];
    static uint8_t status_cars[1542];
    static uint8_t status_splits[14];
    uint8_t zero_mode_byte=0;
    uint8_t status_mode_byte=0;
    gpm2_race_ui_final_in_t in;
    gpm2_race_ui_final_out_t out;

    memset(records,0,sizeof(records));
    memset(&validation,0,sizeof(validation));
    memset(&activation,0,sizeof(activation));
    memset(&repaint,0,sizeof(repaint));
    memset(&zero_display,0,sizeof(zero_display));
    memset(&status,0,sizeof(status));
    memset(&in,0,sizeof(in));
    status.car_records=status_cars;
    status.split_table=status_splits;
    status.mode_byte=&status_mode_byte;
    zero_display.status=&status;
    zero_display.mode_word=1;
    zero_display.lookup_result=4;
    zero_display.mode_byte=&zero_mode_byte;
    zero_display.selector_table=zero_selector_table;
    repaint.window_handle=0x1234;
    repaint.current_record=2;
    repaint.rect_right=40;
    repaint.rect_bottom=30;
    test_put_u32(records,2*GPM2_UI_RECORD_STRIDE,7);
    test_put_u32(records,2*GPM2_UI_RECORD_STRIDE+8,1);
    test_put_u32(records,2*GPM2_UI_RECORD_STRIDE+0xc,1);
    validation.count_byte=&count;
    validation.current_record_dword=&current;
    validation.window_dword=&window;
    validation.state1_dword=&state1;
    validation.state2_dword=&state2;
    validation.state3_dword=&state3;
    validation.active_table=active_table;
    validation.record_table=record_table;
    validation.window_table=window_table;
    validation.state1_table=state1_table;
    validation.state2_table=state2_table;
    validation.ui_records=records;
    activation.count_byte=&count;
    activation.current_record_dword=&current;
    activation.window_dword=&window;
    activation.state1_dword=&state1;
    activation.state2_dword=&state2;
    activation.state3_dword=&state3;
    activation.active_table=active_table;
    activation.record_table=record_table;
    activation.window_table=window_table;
    activation.state1_table=state1_table;
    activation.state2_table=state2_table;
    activation.ui_records=records;
    activation.probe_result=1;
    in.ui_records=records;
    in.current_record_dword=&current;
    in.validation=&validation;
    in.activation=&activation;
    in.repaint=&repaint;
    in.zero_display=&zero_display;
    CHECK(gpm2_race_ui_final_step(5,0,&in,&out)==1);
    CHECK(out.lookup_events==1 && out.lookup_result==2);
    CHECK(out.validation_events==1 && out.activation_events==1);
    CHECK(out.forward_events==1 && out.forward_args[0]==5);
    CHECK(out.forward_args[1]==0 && out.forward_args[2]==1);
    CHECK(out.zero_second_helper_events==2);
    CHECK(out.repaint_geometry_events==1);
    CHECK(out.zero_display_events==1 && zero_mode_byte==0xdc);
    CHECK(status_mode_byte==0x0a);
    CHECK(count==0 && current==1);

    memset(&out,0,sizeof(out));
    memset(records,0,sizeof(records));
    CHECK(gpm2_race_ui_final_step(5,1,&in,&out)==1);
    CHECK(out.lookup_events==1 && out.lookup_result==-1);
    CHECK(out.validation_events==0 && out.activation_events==0);
    CHECK(out.forward_events==0);

    memset(&out,0,sizeof(out));
    in.network_a=2;
    in.network_b=0;
    in.word_66d40a=1;
    CHECK(gpm2_race_ui_final_step(5,1,&in,&out)==1);
    CHECK(out.network_countdowns==1 && out.network_message_events==0);
}

static void test_race_ui_validation_step(void) {
    static uint8_t records[3 * GPM2_UI_RECORD_STRIDE + 0x5600];
    static uint32_t active_table[10], record_table[10], window_table[10];
    static uint32_t state1_table[10], state2_table[10];
    uint8_t count=10;
    uint32_t current=9, window=0x11, state1=0x22, state2=0x33, state3=0x44;
    gpm2_race_ui_validation_in_t in;
    gpm2_race_ui_validation_out_t out;

    memset(records,0,sizeof(records));
    memset(&in,0,sizeof(in));
    in.count_byte=&count;
    in.current_record_dword=&current;
    in.window_dword=&window;
    in.state1_dword=&state1;
    in.state2_dword=&state2;
    in.state3_dword=&state3;
    in.active_table=active_table;
    in.record_table=record_table;
    in.window_table=window_table;
    in.state1_table=state1_table;
    in.state2_table=state2_table;
    in.ui_records=records;
    CHECK(gpm2_race_ui_validation_step(2,&in,&out)==-1);
    CHECK(out.full_events==1 && out.full_import_arg==0x10);
    CHECK(out.history_writes==0);

    memset(&out,0,sizeof(out));
    count=3;
    CHECK(gpm2_race_ui_validation_step(-1,&in,&out)==-1);
    CHECK(out.full_events==0 && out.history_writes==0);

    memset(&out,0,sizeof(out));
    count=1;
    test_put_u32(records,2*GPM2_UI_RECORD_STRIDE+0x0c,0x1000);
    test_put_u32(records,2*GPM2_UI_RECORD_STRIDE+0x5546,0x2000);
    test_put_u32(records,2*GPM2_UI_RECORD_STRIDE+0x5542,0x3000);
    test_put_u32(records,2*GPM2_UI_RECORD_STRIDE+0x554a,0x4000);
    CHECK(gpm2_race_ui_validation_step(2,&in,&out)==2);
    CHECK(count==2 && out.history_writes==5);
    CHECK(window_table[1]==0x11 && state1_table[1]==0x22);
    CHECK(state2_table[1]==0x33 && active_table[1]==0x44);
    CHECK(record_table[1]==9);
    CHECK(current==2 && window==0x1000 && state1==0x2000);
    CHECK(state2==0x3000 && state3==0x4000);
    CHECK(out.final_events==1 && out.final_arg==2);
}

static void test_race_ui_activation_step(void) {
    static uint8_t records[3 * GPM2_UI_RECORD_STRIDE];
    static uint32_t active_table[4], record_table[4], window_table[4];
    static uint32_t state1_table[4], state2_table[4];
    uint8_t count=0;
    uint32_t current=9, window=0, state1=0, state2=0, state3=0;
    uint32_t close_transient=0;
    gpm2_race_ui_record_close_in_t close_in;
    gpm2_race_ui_activation_in_t in;
    gpm2_race_ui_activation_out_t out;

    memset(records,0,sizeof(records));
    memset(&close_in,0,sizeof(close_in));
    memset(&in,0,sizeof(in));
    close_in.ui_records=records;
    close_in.transient_handle=&close_transient;
    in.count_byte=&count;
    in.current_record_dword=&current;
    in.window_dword=&window;
    in.state1_dword=&state1;
    in.state2_dword=&state2;
    in.state3_dword=&state3;
    in.active_table=active_table;
    in.record_table=record_table;
    in.window_table=window_table;
    in.state1_table=state1_table;
    in.state2_table=state2_table;
    in.ui_records=records;
    CHECK(gpm2_race_ui_activation_step(&in,&out)==9);
    CHECK(out.empty_events==1 && out.empty_import_arg==0x30);

    memset(&out,0,sizeof(out));
    count=1;
    active_table[0]=0;
    record_table[0]=2;
    CHECK(gpm2_race_ui_activation_step(&in,&out)==9);
    CHECK(count==0 && out.inactive_events==1 && out.inactive_import_arg==0);

    memset(&out,0,sizeof(out));
    count=1;
    active_table[0]=77;
    record_table[0]=2;
    in.probe_result=0;
    current=9;
    test_put_u32(records,0x08,1);
    test_put_u32(records,0x0c,2);
    in.record_close=&close_in;
    CHECK(gpm2_race_ui_activation_step(&in,&out)==9);
    CHECK(out.probe_events==1 && out.invalid_events==1);
    CHECK(out.record_close_events==2);
    in.record_close=0;
    CHECK(out.invalid_arg==0 && current==9 && out.restore_events==0);

    memset(&out,0,sizeof(out));
    count=2;
    active_table[1]=77;
    record_table[1]=2;
    window_table[1]=0x1111;
    state1_table[1]=0x2222;
    state2_table[1]=0x3333;
    in.probe_result=1;
    current=9;
    test_put_u32(records,2*GPM2_UI_RECORD_STRIDE+0x0c,0x111);
    test_put_u32(records,2*GPM2_UI_RECORD_STRIDE+0xbc,0x222);
    CHECK(gpm2_race_ui_activation_step(&in,&out)==2);
    CHECK(out.probe_arg==0x111);
    CHECK(count==1 && current==2);
    CHECK(window==0x1111 && state1==0x2222 && state2==0x3333);
    CHECK(state3==77 && out.restore_events==1);
    CHECK(out.final_events==1 && out.final_arg==2);
}

static void test_race_ui_middle_step(void) {
    static uint8_t records[2 * GPM2_UI_RECORD_STRIDE];
    static uint32_t callbacks[2];
    gpm2_race_ui_middle_in_t in;
    gpm2_race_ui_middle_out_t out;

    memset(records,0,sizeof(records));
    memset(callbacks,0,sizeof(callbacks));
    memset(&in,0,sizeof(in));
    in.window_handle=0x1234;
    in.rect_left=10;
    in.rect_top=20;
    in.rect_right=110;
    in.rect_bottom=80;
    in.record_index=1;
    in.ui_records=records;
    in.callback_table=callbacks;
    CHECK(gpm2_race_ui_middle_step(&in,&out)==1);
    CHECK(out.rect_queries==1 && out.rect_args[0]==0x1234);
    CHECK(out.geometry_events==1 && out.geometry_args[0]==1);
    CHECK(out.geometry_args[1]==0 && out.geometry_args[2]==0);
    CHECK(out.geometry_args[3]==100 && out.geometry_args[4]==60);
    CHECK(out.geometry_args[5]==0);
    CHECK(out.callback_events==0 && out.menu_forward_events==0);

    memset(&out,0,sizeof(out));
    records[GPM2_UI_RECORD_STRIDE+0xc4]=0x09;
    callbacks[1]=7;
    CHECK(gpm2_race_ui_middle_step(&in,&out)==1);
    CHECK(out.callback_events==1 && out.callback_index==1);
    CHECK(out.geometry_events==1);

    memset(&out,0,sizeof(out));
    records[GPM2_UI_RECORD_STRIDE+0xc4]=0x04;
    CHECK(gpm2_race_ui_middle_step(&in,&out)==1);
    CHECK(out.menu_forward_events==1 && out.menu_forward_arg==0);
    CHECK(out.geometry_events==0 && out.callback_events==0);
}

static void test_race_network_alternate_screen(void) {
    static uint8_t teams[8 * 1542];
    int16_t display_word=0, selector_word=0, group_word=0;
    gpm2_race_network_alternate_in_t in;
    gpm2_race_network_alternate_out_t out;

    memset(teams,0,sizeof(teams));
    memset(&in,0,sizeof(in));
    in.display_value=3;
    in.display_word=&display_word;
    in.team_records=teams;
    in.selector_word=&selector_word;
    in.group_word=&group_word;
    in.window_handle=0x1234;
    test_put_s16(teams,3*1542+0x24,0x1234);
    teams[3*1542+0x26]=0x56;
    CHECK(gpm2_race_network_alternate_screen_step(&in,&out)==1);
    CHECK(display_word==3 && selector_word==0x1234 && group_word==0x56);
    CHECK(out.display_copy_events==1 && out.record_reads==2);
    CHECK(out.helper_events==1 && out.pair_events==1);
    CHECK(out.pair_args[0]==1 && out.pair_args[1]==1);
    CHECK(out.imported_events==1 && out.imported_args[0]==0x1234);
    CHECK(out.imported_args[1]==0x3b21 && out.imported_args[2]==0x6dace0);
    CHECK(out.imported_args[3]==0xff);
    CHECK(out.text_events==1 && out.text_args[0]==0x6dace0);
    CHECK(out.text_args[1]==1 && out.text_args[2]==0);
    CHECK(out.redraw_events==1);
    CHECK(out.display_events==1 && out.display_args[0]==0x37);
    CHECK(out.display_args[1]==0 && out.display_args[2]==0xfc);
    CHECK(out.display_args[3]==0 && out.display_args[4]==0x645d00);
    CHECK(out.display_args[5]==2);
}

static void test_race_bit_blocked_screen_step(void) {
    uint32_t clear_dword=9, selector_store=2;
    int16_t display_word=4;
    uint8_t network_tail_byte=0, final_a=0, final_b=0;
    gpm2_race_bit_blocked_screen_in_t in;
    gpm2_race_bit_blocked_screen_out_t out;

    memset(&in,0,sizeof(in));
    in.clear_dword=&clear_dword;
    in.network_a=1;
    in.network_b=1;
    in.network_word=12;
    in.network_tail_byte=&network_tail_byte;
    in.selector_dword=&selector_store;
    CHECK(gpm2_race_bit_blocked_screen_step(&in,&out)==1);
    CHECK(clear_dword==0 && out.initial_clears==1);
    CHECK(out.network_forward_events==1 && out.network_forward_arg==12);
    CHECK(out.network_close_events==1 && out.network_inactive_events==1);
    CHECK(out.network_alternate_events==0);

    memset(&in,0,sizeof(in));
    memset(&out,0,sizeof(out));
    clear_dword=9;
    in.clear_dword=&clear_dword;
    in.network_a=1;
    in.network_b=0;
    in.network_tail_byte=&network_tail_byte;
    in.selector_dword=&selector_store;
    CHECK(gpm2_race_bit_blocked_screen_step(&in,&out)==1);
    CHECK(out.network_forward_events==0 && out.network_close_events==1);
    CHECK(out.network_inactive_events==1);
    CHECK(network_tail_byte==0);

    memset(&in,0,sizeof(in));
    memset(&out,0,sizeof(out));
    in.clear_dword=&clear_dword;
    in.network_tail_byte=&network_tail_byte;
    in.mode_byte=5;
    in.refresh_byte=1;
    in.selector_dword=&selector_store;
    CHECK(gpm2_race_bit_blocked_screen_step(&in,&out)==1);
    CHECK(out.presenter_events==1 && out.translate_calls==0);

    memset(&in,0,sizeof(in));
    memset(&out,0,sizeof(out));
    selector_store=2;
    display_word=4;
    in.clear_dword=&clear_dword;
    in.network_tail_byte=&network_tail_byte;
    in.mode_byte=5;
    in.refresh_byte=0;
    in.selector_value=2;
    in.display_value=17;
    in.display_word=&display_word;
    in.selector_dword=&selector_store;
    in.final_byte_a=&final_a;
    in.final_byte_b=&final_b;
    in.translate_result=0;
    CHECK(gpm2_race_bit_blocked_screen_step(&in,&out)==1);
    CHECK(out.translate_calls==1 && out.display_copy_events==1);
    CHECK(display_word==17 && out.display_helper_events==1);
    CHECK(out.display_zero_events==1 && out.final_message_events==0);

    memset(&out,0,sizeof(out));
    display_word=4;
    selector_store=2;
    in.translate_result=9;
    CHECK(gpm2_race_bit_blocked_screen_step(&in,&out)==1);
    CHECK(out.translate_calls==2 && out.final_message_events==1);
    CHECK(out.final_message_args[0]==9 && out.final_message_args[1]==0);
    CHECK(out.final_message_args[2]==1);
    CHECK(final_a==1 && final_b==0 && selector_store==9);
}

static void test_callback_scheduler(void) {
    gpm2_callback_query_in_t query;
    gpm2_callback_scheduler_in_t in;
    gpm2_callback_scheduler_out_t out;

    memset(&query,0,sizeof(query));
    memset(&in,0,sizeof(in));
    query.window_handle=1;
    query.result_byte=0;
    in.query=&query;
    CHECK(gpm2_callback_scheduler_step(0x513690,1,&in,&out)==1);
    CHECK(out.pre_events==1 && out.query_events==1);
    CHECK(out.query_result==1);
    CHECK(out.deferred_events==1 && out.deferred_callback==0x513690);
    CHECK(out.direct_events==0 && out.post_events==1);

    query.result_byte=1;
    memset(&out,0,sizeof(out));
    CHECK(gpm2_callback_scheduler_step(0x513690,0,&in,&out)==1);
    CHECK(out.deferred_events==0 && out.direct_events==1);
    CHECK(out.direct_callback==0x513690 && out.post_events==0);
}

static void test_callback_query(void) {
    gpm2_callback_query_in_t in;
    gpm2_callback_query_out_t out;

    memset(&in,0,sizeof(in));
    in.window_handle=0x1234;
    in.result_byte=0;
    CHECK(gpm2_callback_query(&in,&out)==1);
    CHECK(out.imported_calls==1);
    CHECK(out.imported_args[0]==0x1234 && out.imported_args[1]==0x68);
    CHECK(out.imported_args[2]==1);
    CHECK(out.byte_reads==1);

    in.result_byte=1;
    memset(&out,0,sizeof(out));
    CHECK(gpm2_callback_query(&in,&out)==0);
    CHECK(out.imported_calls==1);

    in.window_handle=0;
    in.result_byte=0;
    memset(&out,0,sizeof(out));
    CHECK(gpm2_callback_query(&in,&out)==1);
    CHECK(out.imported_calls==0 && out.byte_reads==1);
}

static void test_race_player_message_prepare(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    static uint8_t teams[8 * 1542];
    uint32_t player_store=0, group_store=0, display_store=0;
    uint32_t mirror_player=0, mirror_second=0, mirror_third=0, team_byte=0;
    gpm2_race_player_message_prepare_in_t in;
    gpm2_race_player_message_prepare_out_t out;

    memset(cars,0,sizeof(cars));
    memset(teams,0,sizeof(teams));
    memset(&in,0,sizeof(in));
    in.group_result=2;
    in.cars_flat=&cars[0][0];
    in.current_car=3;
    in.team_records=teams;
    in.player_dword=&player_store;
    in.group_dword=&group_store;
    in.display_dword=&display_store;
    in.mirror_player_dword=&mirror_player;
    in.mirror_second_dword=&mirror_second;
    in.mirror_third_dword=&mirror_third;
    in.team_byte_dword=&team_byte;
    teams[7*1542+0x511]=0x5a;
    CHECK(gpm2_race_player_message_prepare(2,1,6,&in,&out)==1);
    CHECK(player_store==2 && group_store==2 && display_store==7);
    CHECK(out.group_queries==1 && out.group_query_args[0]==2);
    CHECK(out.group_query_args[1]==1);
    CHECK(out.display_selects==1 && out.display_select_args[0]==1);
    CHECK(out.display_select_args[1]==2 && out.selected_display==7);
    CHECK(out.activation_events==1 && out.activation_arg==7);
    CHECK(mirror_player==2 && mirror_second==1 && mirror_third==6);
    CHECK(team_byte==0x5a);
}

static void test_race_player_message_step(void) {
    uint8_t flags[8 * 87];
    static uint8_t prepare_cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    static uint8_t prepare_teams[16 * 1542];
    uint32_t control_a=7, control_b=9;
    uint32_t prepare_player=0, prepare_group=0, prepare_display=0;
    uint32_t prepare_mirror_player=0, prepare_mirror_second=0;
    uint32_t prepare_mirror_third=0, prepare_team_byte=0;
    uint8_t control_byte=3;
    gpm2_race_player_message_prepare_in_t prepare;
    gpm2_callback_query_in_t callback_query;
    gpm2_race_bit_blocked_screen_in_t bit_screen;
    uint32_t bit_clear=1;
    gpm2_race_player_message_step_in_t in;
    gpm2_race_player_message_step_out_t out;

    memset(flags,0,sizeof(flags));
    memset(prepare_cars,0,sizeof(prepare_cars));
    memset(prepare_teams,0,sizeof(prepare_teams));
    memset(&prepare,0,sizeof(prepare));
    memset(&callback_query,0,sizeof(callback_query));
    memset(&bit_screen,0,sizeof(bit_screen));
    memset(&in,0,sizeof(in));
    bit_screen.clear_dword=&bit_clear;
    callback_query.window_handle=0x1234;
    callback_query.result_byte=0;
    prepare.group_result=5;
    prepare.cars_flat=&prepare_cars[0][0];
    prepare.current_car=3;
    prepare.team_records=prepare_teams;
    prepare.player_dword=&prepare_player;
    prepare.group_dword=&prepare_group;
    prepare.display_dword=&prepare_display;
    prepare.mirror_player_dword=&prepare_mirror_player;
    prepare.mirror_second_dword=&prepare_mirror_second;
    prepare.mirror_third_dword=&prepare_mirror_third;
    prepare.team_byte_dword=&prepare_team_byte;
    prepare_teams[10*1542+0x511]=0x44;
    in.screen_word=1;
    in.mode_word=0;
    in.control_dword_a=&control_a;
    in.control_dword_b=&control_b;
    in.control_byte=&control_byte;
    in.flag_table=flags;
    in.prepare=&prepare;
    in.callback_query=&callback_query;
    in.bit_blocked_screen=&bit_screen;
    CHECK(gpm2_race_player_message_step(2,4,6,&in,&out)==1);
    CHECK(out.inactive_skips==0 && out.control_writes==3);
    CHECK(control_a==0 && control_b==0 && control_byte==0);
    CHECK(out.flag_reads==1 && out.bit_blocked_events==0);
    CHECK(out.forward_events==1 && out.forward_args[0]==2);
    CHECK(out.forward_args[1]==4 && out.forward_args[2]==6);
    CHECK(out.callback_queries==2 && out.indirect_dispatches==1);
    CHECK(out.direct_dispatches==0);
    CHECK(prepare_player==2 && prepare_group==5 && prepare_display==10);
    CHECK(prepare_mirror_player==2 && prepare_mirror_second==4);
    CHECK(prepare_mirror_third==6 && prepare_team_byte==0x44);

    test_put_s16(flags,2*87,1);
    memset(&out,0,sizeof(out));
    CHECK(gpm2_race_player_message_step(2,4,6,&in,&out)==1);
    CHECK(out.bit_blocked_events==1 && out.forward_events==0);
    CHECK(bit_clear==0);

    memset(&out,0,sizeof(out));
    in.screen_word=0;
    in.mode_word=0;
    CHECK(gpm2_race_player_message_step(2,4,6,&in,&out)==1);
    CHECK(out.inactive_skips==1 && out.control_writes==0);

    memset(&out,0,sizeof(out));
    test_put_s16(flags,2*87,0);
    in.mode_word=1;
    callback_query.result_byte=1;
    CHECK(gpm2_race_player_message_step(2,4,6,&in,&out)==1);
    CHECK(out.indirect_dispatches==0 && out.direct_dispatches==1);
}

static void test_race_inactive_screen_step(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_inactive_screen_in_t in;
    gpm2_race_inactive_screen_out_t out;
    int16_t display=9, group_word=0, selector_word=0;
    uint32_t copied=0;

    memset(cars,0,sizeof(cars));
    memset(&in,0,sizeof(in));
    in.group_value=2;
    in.selector_value=1;
    in.cars_flat=&cars[0][0];
    in.current_car=display;
    in.display_car_word=&display;
    in.group_word=&group_word;
    in.selector_word=&selector_word;
    in.copied_value=0x89abcdefu;
    in.copied_dword=&copied;
    in.mode_word=0;
    in.refresh_byte=1;
    CHECK(gpm2_race_inactive_screen_step(&in,&out)==1);
    CHECK(out.display_selects==1 && out.selected_car==5);
    CHECK(display==5 && group_word==2 && selector_word==1);
    CHECK(copied==0x89abcdefu);
    CHECK(out.first_helper_events==1 && out.second_helper_events==1);
    CHECK(out.mode_zero_events==1 && out.mode_nonzero_events==0);
    CHECK(out.final_helper_events==1);

    in.mode_word=1;
    in.refresh_byte=0;
    memset(&out,0,sizeof(out));
    CHECK(gpm2_race_inactive_screen_step(&in,&out)==1);
    CHECK(out.mode_zero_events==0 && out.mode_nonzero_events==1);
    CHECK(out.final_helper_events==0);
}

static void test_race_frame_presenter_step(void) {
    static uint8_t team_records[3 * 1542];
    static uint8_t player_flags[8 * 87];
    uint32_t player_control_a=9, player_control_b=11;
    uint8_t player_control_byte=13;
    uint8_t slot_players[4]={2,0,0,0};
    uint8_t screen_count=2;
    gpm2_race_player_message_step_in_t player_message;
    gpm2_race_frame_presenter_in_t in;
    gpm2_race_frame_presenter_out_t out;

    memset(team_records,0,sizeof(team_records));
    memset(player_flags,0,sizeof(player_flags));
    memset(&player_message,0,sizeof(player_message));
    memset(&in,0,sizeof(in));
    player_message.screen_word=1;
    player_message.control_dword_a=&player_control_a;
    player_message.control_dword_b=&player_control_b;
    player_message.control_byte=&player_control_byte;
    player_message.flag_table=player_flags;
    test_put_s16(team_records,2*1542+0x24,1);
    team_records[2*1542+0x26]=7;
    in.screen_count_byte=&screen_count;
    in.slot_player_bytes=slot_players;
    in.team_records=team_records;
    in.player_message=&player_message;
    CHECK(gpm2_race_frame_presenter_step(&in,&out)==1);
    CHECK(out.screen_gate_reads==1 && out.player_message_events==1);
    CHECK(out.player_message_args[0]==1 && out.player_message_args[1]==7);
    CHECK(out.player_message_args[2]==1);
    CHECK(out.presenter_reset_events==1 && out.inactive_events==0);
    CHECK(player_control_a==0 && player_control_b==0 && player_control_byte==0);
    CHECK(screen_count==1 && slot_players[0]==0);

    screen_count=0;
    memset(&out,0,sizeof(out));
    CHECK(gpm2_race_frame_presenter_step(&in,&out)==1);
    CHECK(out.player_message_events==0 && out.presenter_reset_events==0);
    CHECK(out.inactive_events==1);
}

static void test_race_frame_shutdown_tail(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    static uint8_t team_records[3 * 1542];
    static uint8_t ui_records[7 * GPM2_UI_RECORD_STRIDE];
    int16_t order[GPM2_RACE_GRID_SLOTS];
    uint8_t visited[GPM2_RACE_CAR_COUNT];
    uint8_t slot_players[4]={2,0,0,0};
    uint8_t screen_count=2;
    uint32_t dword66d3b8=9,dword638cf4=0,handler=0x481250,inactive_gate=0;
    uint16_t mode_word=0x0108;
    gpm2_race_shutdown_flags_in_t shutdown_in;
    gpm2_race_frame_tail_in_t tail_in;
    gpm2_race_frame_tick_in_t in;
    gpm2_race_frame_tick_out_t out;
    gpm2_rng_t rng;

    memset(cars,0,sizeof(cars));
    memset(team_records,0,sizeof(team_records));
    memset(ui_records,0,sizeof(ui_records));
    test_put_u32(ui_records,2*GPM2_UI_RECORD_STRIDE,1);
    test_put_u32(ui_records,2*GPM2_UI_RECORD_STRIDE+8,1);
    memset(order,0xff,sizeof(order));
    memset(visited,0,sizeof(visited));
    memset(&shutdown_in,0,sizeof(shutdown_in));
    memset(&tail_in,0,sizeof(tail_in));
    memset(&in,0,sizeof(in));
    test_put_s16(team_records,2*1542+0x24,1);
    team_records[2*1542+0x26]=7;
    shutdown_in.dword_66d3b8=&dword66d3b8;
    shutdown_in.dword_638cf4=&dword638cf4;
    shutdown_in.word_66e508=&mode_word;
    shutdown_in.handler_695f00=&handler;
    tail_in.screen_count_byte=&screen_count;
    tail_in.word_66d40a=1;
    tail_in.word_67d9d6=0;
    tail_in.network_a=1;
    tail_in.slot_player_bytes=slot_players;
    tail_in.team_records=team_records;
    tail_in.shutdown_flags=&shutdown_in;
    tail_in.word_66e508=&mode_word;
    tail_in.inactive_gate_dword=&inactive_gate;
    tail_in.ui_records=ui_records;
    in.order_words=order;
    in.visited_bytes=visited;
    in.frame_tail=&tail_in;
    gpm2_msvc_srand(&rng,1u);
    CHECK(gpm2_race_frame_tick(cars,0,1,&in,&rng,&out)==0);
    CHECK(out.tail_screen_gate_reads==2 && out.tail_shutdown_flag_steps==1);
    CHECK(dword66d3b8==0 && dword638cf4==1 && mode_word==8);
    CHECK(out.tail_network_player_scans==1);
    CHECK(out.tail_player_disconnect_events==1 && out.tail_player_message_events==1);
    CHECK(out.tail_checked_player_index==1 && out.tail_marked_slot_index==2);
    CHECK(out.tail_player_message_args[0]==1 && out.tail_player_message_args[1]==7);
    CHECK(out.tail_player_message_args[2]==1);
    CHECK(out.tail_presenter_events==0 && out.tail_inactive_gate_reads==0);
    CHECK(out.tail_final_ui_events==0 && out.tail_interactive_shutdown_steps==0);

    screen_count=0;
    tail_in.word_66d40a=0;
    tail_in.inactive_gate_result=0;
    mode_word=0;
    memset(&out,0,sizeof(out));
    CHECK(gpm2_race_frame_tick(cars,0,1,&in,&rng,&out)==0);
    CHECK(out.tail_screen_gate_reads==1 && out.tail_inactive_gate_reads==1);
    CHECK(out.tail_inactive_fallback_events==1 && out.tail_inactive_primary_events==0);
    CHECK(out.tail_interactive_shutdown_steps==1);
    CHECK(out.tail_interactive_close_events==1 && out.tail_interactive_menu_events==1);
    CHECK(out.tail_shutdown_flag_steps==0 && out.tail_network_player_scans==0);

    screen_count=0;
    tail_in.word_66d40a=1;
    inactive_gate=1;
    memset(&out,0,sizeof(out));
    CHECK(gpm2_race_frame_tick(cars,0,1,&in,&rng,&out)==0);
    CHECK(out.tail_inactive_primary_events==1 && out.tail_inactive_fallback_events==0);
    CHECK(out.tail_final_ui_events==3 && out.tail_interactive_shutdown_steps==0);
    CHECK(out.tail_final_ui_lookup_result==2);

    screen_count=2;
    tail_in.word_66d40a=0;
    tail_in.word_67d9d6=1;
    tail_in.network_a=0;
    dword66d3b8=9; dword638cf4=0; mode_word=0x0108;
    memset(&out,0,sizeof(out));
    CHECK(gpm2_race_frame_tick(cars,0,1,&in,&rng,&out)==0);
    CHECK(out.tail_shutdown_flag_steps==1 && out.tail_presenter_events==1);
    CHECK(out.tail_network_player_scans==0 && out.tail_inactive_gate_reads==0);
}

static void test_wave8_retirement_severity(void) {
    gpm2_rng_t rng;
    gpm2_rng_t replay;
    int32_t a = 0;
    int32_t b = 0;
    int32_t cat = 0;
    int32_t i;
    int32_t applied = 0;
    int32_t saw_cat = 0;

    /* session mode other than 5 never applies and consumes exactly one rand */
    gpm2_msvc_srand(&rng, 1u);
    gpm2_msvc_srand(&replay, 1u);
    CHECK(gpm2_race_retirement_severity(0, 1, 2, 1, &rng, &a, &b, &cat) == 0);
    gpm2_msvc_rand(&replay);
    CHECK(gpm2_msvc_rand(&rng) == gpm2_msvc_rand(&replay));

    /* car check failure consumes exactly one rand */
    gpm2_msvc_srand(&rng, 1u);
    gpm2_msvc_srand(&replay, 1u);
    CHECK(gpm2_race_retirement_severity(0, 0, 5, 1, &rng, &a, &b, &cat) == 0);
    gpm2_msvc_rand(&replay);
    CHECK(gpm2_msvc_rand(&rng) == gpm2_msvc_rand(&replay));

    /* applied cases obey severity ranges: a in 1..7, b in 2..2a+2 */
    for (i = 0; i < 4000; i++) {
        gpm2_msvc_srand(&rng, (uint32_t)(i * 7919 + 999));
        if (gpm2_race_retirement_severity(0, 1, 5, 0, &rng, &a, &b, &cat) != 0) {
            applied++;
            CHECK(a >= 1 && a <= 7);
            CHECK(b >= 2 && b <= 2 * a + 2);
            CHECK(cat == 0);
        }
    }
    CHECK(applied > 100);

    /* driver byte 5 or more makes the threshold non-positive so it never applies */
    for (i = 0; i < 200; i++) {
        gpm2_msvc_srand(&rng, (uint32_t)(i * 7919 + 999));
        CHECK(gpm2_race_retirement_severity(5, 1, 5, 0, &rng, &a, &b, &cat) == 0);
        gpm2_msvc_srand(&rng, (uint32_t)(i * 7919 + 999));
        CHECK(gpm2_race_retirement_severity(6, 1, 5, 0, &rng, &a, &b, &cat) == 0);
    }

    /* player team can hit the catastrophic both-100 outcome */
    for (i = 0; i < 20000; i++) {
        gpm2_msvc_srand(&rng, (uint32_t)(i * 7919 + 77));
        if (gpm2_race_retirement_severity(0, 1, 5, 1, &rng, &a, &b, &cat) != 0 && cat != 0) {
            CHECK(a == 100);
            CHECK(b == 100);
            saw_cat = 1;
            break;
        }
    }
    CHECK(saw_cat == 1);

    /* same seed never goes catastrophic for a non-player team */
    for (i = 0; i < 500; i++) {
        gpm2_msvc_srand(&rng, (uint32_t)(i * 7919 + 77));
        if (gpm2_race_retirement_severity(0, 1, 5, 0, &rng, &a, &b, &cat) != 0) {
            CHECK(cat == 0);
            CHECK(a <= 7);
        }
    }
}

static gpm2_sponsor_negotiation_ctx_t make_sponsor_ctx(void) {
    gpm2_sponsor_negotiation_ctx_t ctx;
    memset(&ctx, 0, sizeof(ctx));
    memset(ctx.team_slots, 0xff, sizeof(ctx.team_slots));
    ctx.contracted_team = 14;
    ctx.contracted_team_status = 0;
    ctx.category = 2;
    ctx.team_position = 7;
    ctx.relationship = 262;
    ctx.initial_budget = 6000000u;
    ctx.remaining_budget = 6000000u;
    ctx.game_mode = 0;
    return ctx;
}

static void test_wave9_sponsor_negotiation(void) {
    gpm2_sponsor_negotiation_ctx_t ctx = make_sponsor_ctx();
    gpm2_sponsor_offer_term_t term;
    uint8_t attempts;

    CHECK(gpm2_sponsor_zone_value(&ctx, 12, 0) == 1999000u);
    CHECK(gpm2_sponsor_zone_value(&ctx, 12, 7) == 223000u);
    CHECK(gpm2_sponsor_zone_value(&ctx, 12, 19) == 667000u);
    ctx.relationship = 5;
    CHECK(gpm2_sponsor_zone_value(&ctx, 12, 0) == 28000u);
    ctx.game_mode = 3;
    CHECK(gpm2_sponsor_zone_value(&ctx, 12, 0) == 271000u);
    ctx.game_mode = 0;
    ctx.relationship = 262;
    ctx.relationship = 400;
    CHECK(gpm2_sponsor_zone_value(&ctx, 12, 0) == 2701000u);
    ctx.relationship = 262;
    ctx.remaining_budget = 2000000u;
    CHECK(gpm2_sponsor_zone_value(&ctx, 12, 0) == 1000u);
    ctx.remaining_budget = 6000000u;

    CHECK(gpm2_sponsor_available(&ctx, 4, 12) == 1);
    CHECK(gpm2_sponsor_available(&ctx, 4, 9) == 1);
    ctx.contracted_team = 3;
    ctx.contracted_team_status = 0;
    CHECK(gpm2_sponsor_available(&ctx, 4, 12) == 0);
    CHECK(gpm2_sponsor_available(&ctx, 3, 12) == 1);
    ctx.contracted_team_status = 1;
    CHECK(gpm2_sponsor_available(&ctx, 4, 12) == 1);
    ctx.game_mode = 3;
    CHECK(gpm2_sponsor_available(&ctx, 4, 12) == 1);
    ctx.game_mode = 0;
    ctx.contracted_team = 14;
    ctx.contracted_team_status = 0;
    ctx.team_slots[0] = 12;
    ctx.team_slots[1] = 12;
    ctx.team_slots[2] = 12;
    ctx.team_slots[3] = 12;
    ctx.team_slots[4] = 12;
    CHECK(gpm2_sponsor_available(&ctx, 4, 12) == 0);
    memset(ctx.team_slots, 0xff, sizeof(ctx.team_slots));
    ctx.team_position = 10;
    CHECK(gpm2_sponsor_available(&ctx, 4, 12) == 0);
    ctx.team_position = 9;
    CHECK(gpm2_sponsor_available(&ctx, 4, 12) == 1);
    ctx.relationship = 175;
    CHECK(gpm2_sponsor_available(&ctx, 4, 12) == 0);
    ctx.relationship = 176;
    CHECK(gpm2_sponsor_available(&ctx, 4, 12) == 1);
    ctx.remaining_budget = 1000u;
    CHECK(gpm2_sponsor_available(&ctx, 4, 12) == 0);
    ctx.remaining_budget = 6000000u;
    ctx.relationship = 262;

    term = gpm2_make_sponsor_offer_term(&ctx, 1999000u);
    CHECK(term.length == 10);
    CHECK(term.total == 1249375u);
    CHECK(term.valid == 1);
    ctx.relationship = 350;
    term = gpm2_make_sponsor_offer_term(&ctx, 1999000u);
    CHECK(term.length == 4 && term.total == 499750u);
    ctx.relationship = 80;
    term = gpm2_make_sponsor_offer_term(&ctx, 1999000u);
    CHECK(term.length == 16 && term.total == 1999000u);
    ctx.relationship = 300;
    term = gpm2_make_sponsor_offer_term(&ctx, 1999000u);
    CHECK(term.length == 8 && term.total == 999500u);
    term = gpm2_make_sponsor_offer_term(&ctx, 1000u);
    CHECK(term.valid == 0);
    ctx.relationship = 262;

    attempts = 0;
    CHECK(gpm2_evaluate_sponsor_offer(&ctx, 4, 12, 0, 1249370, 10, &attempts) == 1);
    CHECK(attempts == 1);
    CHECK(gpm2_evaluate_sponsor_offer(&ctx, 4, 12, 0, 1249380, 10, &attempts) == 0);
    CHECK(attempts == 2);
    ctx.team_position = 10;
    CHECK(gpm2_evaluate_sponsor_offer(&ctx, 4, 12, 0, 1249370, 10, &attempts) == 0);
    CHECK(attempts == 3);
}


static void test_wave11_movement_integration(void) {
    gpm2_race_movement_step_in_t in;
    gpm2_race_movement_step_out_t out;
    int32_t x;
    int32_t y;

    /* speed delta: (pace*0x6e0)/36000 signed truncation */
    CHECK(gpm2_race_movement_speed_delta(36000) == 1760);
    CHECK(gpm2_race_movement_speed_delta(360000) == 17600);
    CHECK(gpm2_race_movement_speed_delta(100) == 4);
    CHECK(gpm2_race_movement_dead_scale(36000) == 17);

    /* accumulator: add delta, clamp negative to zero */
    CHECK(gpm2_race_movement_accumulate(36000, 0) == 1760);
    CHECK(gpm2_race_movement_accumulate(0, -5) == 0);
    CHECK(gpm2_race_movement_accumulate(36000, 100) == 1860);

    /* track row byte offset: (pos & ~1) * 7 */
    CHECK(gpm2_race_track_row_offset(0) == 0u);
    CHECK(gpm2_race_track_row_offset(2) == 14u);
    CHECK(gpm2_race_track_row_offset(3) == 14u);
    CHECK(gpm2_race_track_row_offset(10) == 70u);

    /* movement step: accumulator reduced by threshold, position advances 2,
       speed class tracked, braking flag when new speed below old */
    memset(&in, 0, sizeof(in));
    in.pos = 100;
    in.accum = 5000;
    in.threshold = 2000;
    in.track_len = 1000;
    in.sector1 = 332;
    in.sector2 = 666;
    in.speed_old = 5;
    in.speed_new = 3;
    in.lap_phase = 1;
    in.driver_byte_0xc = 1;
    gpm2_race_movement_step(&in, &out);
    CHECK(out.pos == 102);
    CHECK(out.accum == 3000);
    CHECK(out.lap_crossed == 0);
    CHECK(out.speed_class == 3);
    CHECK(out.braking == 1);
    CHECK(out.aggression_byte_valid == 0);

    /* no braking: aggression byte (4 - driverbyte) * 4 when lap phase > 0 */
    in.speed_new = 6;
    gpm2_race_movement_step(&in, &out);
    CHECK(out.braking == 0);
    CHECK(out.aggression_byte_valid == 1);
    CHECK(out.aggression_byte == (uint8_t)((4 - 1) * 4));
    in.lap_phase = 0;
    gpm2_race_movement_step(&in, &out);
    CHECK(out.aggression_byte_valid == 0);

    /* sector crossing detection */
    in.pos = 330;
    in.lap_phase = 1;
    gpm2_race_movement_step(&in, &out);
    CHECK(out.sector_crossed == 1);
    in.pos = 664;
    gpm2_race_movement_step(&in, &out);
    CHECK(out.sector_crossed == 2);
    in.pos = 100;
    gpm2_race_movement_step(&in, &out);
    CHECK(out.sector_crossed == 0);

    /* wrap: pos >= track_len wraps to pos - len + 2 */
    in.pos = 999;
    gpm2_race_movement_step(&in, &out);
    CHECK(out.lap_crossed == 1);
    CHECK(out.pos == (int16_t)(999 + 2 - 1000 + 2));
    /* speed class not updated on the wrap step */
    CHECK(out.speed_class == 5);

    /* blocked speed clamp */
    CHECK(gpm2_race_blocked_speed_clamp(5000, 2000) == (int16_t)(2000 - 0x1e));
    CHECK(gpm2_race_blocked_speed_clamp(4000, 2000) == 4000);
    CHECK(gpm2_race_blocked_speed_clamp(100, 10) == 0);

    /* collision probe: heading translation and clamps */
    gpm2_race_collision_probe(0, 100, 100, &x, &y);
    CHECK(x == 100 && y == 103);
    gpm2_race_collision_probe(2, 100, 100, &x, &y);
    CHECK(x == 97 && y == 103);
    gpm2_race_collision_probe(3, 100, 100, &x, &y);
    CHECK(x == 97 && y == 100);
    gpm2_race_collision_probe(6, 100, 100, &x, &y);
    CHECK(x == 97 && y == 97);
    gpm2_race_collision_probe(7, 100, 100, &x, &y);
    CHECK(x == 100 && y == 97);
    /* class 5 reproduces (-3,-3); the (+3,-3) probe never occurs */
    gpm2_race_collision_probe(10, 100, 100, &x, &y);
    CHECK(x == 97 && y == 97);
    gpm2_race_collision_probe(11, 100, 100, &x, &y);
    CHECK(x == 103 && y == 100);
    gpm2_race_collision_probe(13, 100, 100, &x, &y);
    CHECK(x == 103 && y == 100);
    gpm2_race_collision_probe(14, 100, 100, &x, &y);
    CHECK(x == 103 && y == 103);
    gpm2_race_collision_probe(15, 100, 100, &x, &y);
    CHECK(x == 100 && y == 103);
    gpm2_race_collision_probe(16, 100, 100, &x, &y);
    CHECK(x == 100 && y == 100);
    gpm2_race_collision_probe(-1, 100, 100, &x, &y);
    CHECK(x == 100 && y == 100);
    /* clamps */
    gpm2_race_collision_probe(6, 1, 1, &x, &y);
    CHECK(x == 0 && y == 0);
    gpm2_race_collision_probe(7, 0x27e, 0x1b7, &x, &y);
    CHECK(x == 0x27e && y == 0x1b7 - 3);

    /* collision skip states */
    CHECK(gpm2_race_collision_skip_state(0x0f) == 1);
    CHECK(gpm2_race_collision_skip_state(0x87) == 1);
    CHECK(gpm2_race_collision_skip_state(0x82) == 1);
    CHECK(gpm2_race_collision_skip_state(0x8d) == 1);
    CHECK(gpm2_race_collision_skip_state(0x85) == 1);
    CHECK(gpm2_race_collision_skip_state(0x13) == 1);
    CHECK(gpm2_race_collision_skip_state(0x8e) == 1);
    CHECK(gpm2_race_collision_skip_state(8) == 0);
    CHECK(gpm2_race_collision_skip_state(0x84) == 0);

    /* pit-lane progress: truncated product unsigned-divided by 190 */
    CHECK(gpm2_race_pitlane_progress(190, 100) == 100u);
    CHECK(gpm2_race_pitlane_progress(95, 100) == 50u);
    CHECK(gpm2_race_pitlane_progress(1, 100) == 0u);

    /* pit exit scale: (pos * 0xdc) / scalar */
    CHECK(gpm2_race_pit_exit_scale(1000, 500) == (int16_t)(1000 * 0xdc / 500));

    /* tile offline band 0x60..0x75 inclusive */
    CHECK(gpm2_race_tile_offline(0x5f) == 1);
    CHECK(gpm2_race_tile_offline(0x60) == 0);
    CHECK(gpm2_race_tile_offline(0x75) == 0);
    CHECK(gpm2_race_tile_offline(0x76) == 1);

    /* state 0x80 exit condition */
    CHECK(gpm2_race_state80_exit(100, 100, 0x65, 0x65, 0) == 0);
    CHECK(gpm2_race_state80_exit(4, 100, 0x65, 0x65, 0) == 1);
    CHECK(gpm2_race_state80_exit(0x277, 100, 0x65, 0x65, 0) == 1);
    CHECK(gpm2_race_state80_exit(100, 4, 0x65, 0x65, 0) == 1);
    CHECK(gpm2_race_state80_exit(100, 0x1c3, 0x65, 0x65, 0) == 1);
    CHECK(gpm2_race_state80_exit(100, 100, 0x5f, 0x65, 0) == 1);
    CHECK(gpm2_race_state80_exit(100, 100, 0x65, 0x76, 0) == 1);
    CHECK(gpm2_race_state80_exit(100, 100, 0x65, 0x65, 0x13) == 0);
    CHECK(gpm2_race_state80_exit(100, 100, 0x65, 0x65, 0x14) == 1);
}

static void test_wave11_overtake_and_pitdecide(void) {
    gpm2_rng_t rng;
    gpm2_race_overtake_crash_t crash;
    int32_t saw_crash = 0;
    int32_t saw_clean = 0;
    int32_t saw_both = 0;
    int32_t i;
    uint8_t desire;
    int16_t entry;
    int32_t decided = 0;

    /* overtake crash resolution consumes rand in exact order */
    for (i = 0; i < 200; i++) {
        gpm2_msvc_srand(&rng, (uint32_t)(i * 7 + 1));
        gpm2_race_overtake_crash_resolution(0, &rng, &crash);
        if (crash.crash) {
            saw_crash++;
            CHECK(crash.incident_self >= 10 && crash.incident_self <= 12);
            if (crash.both_crash) {
                saw_both++;
                CHECK(crash.incident_other >= 10 && crash.incident_other <= 12);
                CHECK(crash.incident_self_second >= 10 && crash.incident_self_second <= 12);
            } else {
                CHECK(crash.incident_other == 0);
            }
        } else {
            saw_clean++;
            CHECK(crash.incident_self == 0);
        }
    }
    CHECK(saw_crash > 0);
    CHECK(saw_clean > 0);
    CHECK(saw_both > 0);

    /* driver byte 4 or higher can never crash: 4 - byte <= 0 */
    for (i = 0; i < 50; i++) {
        gpm2_msvc_srand(&rng, (uint32_t)(i + 3));
        gpm2_race_overtake_crash_resolution(4, &rng, &crash);
        CHECK(crash.crash == 0);
    }

    /* pit decide: desire must beat the 100-scale roll, then driver byte
       gate, then the entry position is 2 + rand*(len-4)/0x7fff */
    for (i = 0; i < 300; i++) {
        gpm2_msvc_srand(&rng, (uint32_t)(i * 13 + 5));
        desire = 80;
        entry = -1;
        if (gpm2_race_pit_decide(&desire, &entry, 0, 5000, &rng)) {
            decided++;
            CHECK(desire == 100u);
            CHECK(entry >= 2);
            CHECK(entry < 5000);
        } else {
            CHECK(desire == 80u);
        }
    }
    CHECK(decided > 0);

    /* desire already 100 never re-locks through this path */
    for (i = 0; i < 30; i++) {
        gpm2_msvc_srand(&rng, (uint32_t)i);
        desire = 100;
        entry = -1;
        CHECK(gpm2_race_pit_decide(&desire, &entry, 0, 5000, &rng) == 0);
    }

    /* desire clamp raises to 4 - driver byte only upward */
    CHECK(gpm2_race_pit_desire_clamp(1, 2) == 2u);
    CHECK(gpm2_race_pit_desire_clamp(3, 2) == 3u);
    CHECK(gpm2_race_pit_desire_clamp(0, 4) == 0u);

    /* pitstop delay roll: driver byte 4 can never be delayed */
    for (i = 0; i < 30; i++) {
        gpm2_msvc_srand(&rng, (uint32_t)(i + 100));
        CHECK(gpm2_race_pitstop_delay_roll(4, &rng) == 0);
    }
}

static int16_t test_s16_at(const uint8_t *bytes, int32_t offset) {
    return (int16_t)((uint16_t)bytes[offset] | ((uint16_t)bytes[offset + 1] << 8));
}

static void test_put_s16(uint8_t *bytes, int32_t offset, int16_t value) {
    bytes[offset] = (uint8_t)((uint16_t)value & 0xffu);
    bytes[offset + 1] = (uint8_t)(((uint16_t)value >> 8) & 0xffu);
}

static uint32_t test_u32_at(const uint8_t *bytes, int32_t offset) {
    return (uint32_t)bytes[offset] |
           ((uint32_t)bytes[offset + 1] << 8) |
           ((uint32_t)bytes[offset + 2] << 16) |
           ((uint32_t)bytes[offset + 3] << 24);
}

static void test_put_u32(uint8_t *bytes, int32_t offset, uint32_t value) {
    bytes[offset] = (uint8_t)(value & 0xffu);
    bytes[offset + 1] = (uint8_t)((value >> 8) & 0xffu);
    bytes[offset + 2] = (uint8_t)((value >> 16) & 0xffu);
    bytes[offset + 3] = (uint8_t)((value >> 24) & 0xffu);
}

static int16_t wave12_packed_x(uint32_t packed) {
    return (int16_t)(packed & 0xffffu);
}

static int16_t wave12_packed_y(uint32_t packed) {
    return (int16_t)((packed >> 16) & 0xffffu);
}

static gpm2_race_collision_candidate_in_t wave12_collision_base(void) {
    gpm2_race_collision_candidate_in_t in;
    memset(&in, 0, sizeof(in));
    in.self_index = 0;
    in.other_index = 1;
    in.target_x = 100;
    in.target_y = 100;
    in.other_x = 105;
    in.other_y = 100;
    in.self_pos = 100;
    in.other_pos = 130;
    in.self_order = 4;
    in.other_order = 5;
    in.other_participation = 0;
    in.other_state = 8;
    in.other_lap_byte = 3;
    in.other_driver_byte_0x34 = 100;
    in.session_mode = 5;
    return in;
}

static void test_wave12_proximity_lateral_and_inverse(void) {
    static const int16_t expected[16][2] = {
        {93, 100}, {93, 100}, {93, 93}, {93, 93},
        {100, 93}, {100, 93}, {107, 93}, {107, 93},
        {107, 100}, {107, 100}, {107, 107}, {107, 107},
        {100, 107}, {100, 107}, {93, 107}, {93, 107}
    };
    gpm2_track_geometry_row_t rows[3];
    gpm2_track_geometry_row_t far_rows[1];
    int32_t max_delta = -1;
    uint32_t packed;
    int32_t h;

    /* inclusive Chebyshev square, with maximum delta exported even on failure */
    CHECK(gpm2_race_proximity_test(10, 10, 15, 15, 5, &max_delta) == 1);
    CHECK(max_delta == 5);
    CHECK(gpm2_race_proximity_test(10, 10, 16, 15, 5, &max_delta) == 0);
    CHECK(max_delta == 6);
    CHECK(gpm2_race_proximity_test(15, 10, 10, 16, 5, &max_delta) == 0);
    CHECK(max_delta == 6);
    CHECK(gpm2_race_proximity_test(10, 10, 10, 10, 0, &max_delta) == 1);
    CHECK(max_delta == 0);

    /* lateral mover directions: heading pairs share one of eight classes */
    for (h = 0; h < 16; h++) {
        packed = gpm2_race_lateral_move(100, 100, h, 7);
        CHECK(wave12_packed_x(packed) == expected[h][0]);
        CHECK(wave12_packed_y(packed) == expected[h][1]);
    }
    packed = gpm2_race_lateral_move(100, 100, 16, 7);
    CHECK(wave12_packed_x(packed) == 100 && wave12_packed_y(packed) == 100);
    packed = gpm2_race_lateral_move(100, 100, -1, 7);
    CHECK(wave12_packed_x(packed) == 100 && wave12_packed_y(packed) == 100);
    /* signed lower clamps, strict upper clamps and packed low-word result */
    packed = gpm2_race_lateral_move(1, 1, 2, 9);
    CHECK(wave12_packed_x(packed) == 3 && wave12_packed_y(packed) == 3);
    packed = gpm2_race_lateral_move(0x27d, 0x1b8, 16, 0);
    CHECK(wave12_packed_x(packed) == 0x27c && wave12_packed_y(packed) == 0x1b7);
    packed = gpm2_race_lateral_move(0x27c, 0x1b7, 16, 0);
    CHECK(wave12_packed_x(packed) == 0x27c && wave12_packed_y(packed) == 0x1b7);

    /* inverse mapping: exact matches anywhere beat approximate earlier rows */
    memset(rows, 0, sizeof(rows));
    rows[0].x = 10; rows[0].y = 10;
    rows[1].x = 11; rows[1].y = 11;
    rows[2].x = 30; rows[2].y = 30;
    CHECK(gpm2_track_position_from_pixel(rows, 3, 11, 11) == 1);
    rows[1].x = 20; rows[1].y = 20;
    CHECK(gpm2_track_position_from_pixel(rows, 3, 11, 11) == 0);
    /* +2 is outside [-1,1] but inside [-4,5] */
    memset(far_rows, 0, sizeof(far_rows));
    far_rows[0].x = 13; far_rows[0].y = 11;
    CHECK(gpm2_track_position_from_pixel(far_rows, 1, 11, 11) == 0);
    /* +6 is outside [-4,5] but inside [-14,15] */
    far_rows[0].x = 17;
    CHECK(gpm2_track_position_from_pixel(far_rows, 1, 11, 11) == 0);
    /* +16 is outside every fallback band */
    far_rows[0].x = 27;
    CHECK(gpm2_track_position_from_pixel(far_rows, 1, 11, 11) == -1);
    CHECK(gpm2_track_position_from_pixel(far_rows, 0, 11, 11) == -1);
}

static void test_wave12_collision_helpers(void) {
    gpm2_race_collision_candidate_in_t in;
    gpm2_race_collision_candidate_out_t out;
    gpm2_rng_t rng;
    gpm2_rng_t expected;
    int32_t lap_complete;
    int32_t forward;
    int32_t rear;
    uint32_t packed;
    int32_t delta;

    in = wave12_collision_base();
    gpm2_msvc_srand(&rng, 1u);
    gpm2_msvc_srand(&expected, 1u);
    (void)gpm2_msvc_rand(&expected);
    gpm2_race_collision_test_candidate(&in, &rng, &out);
    CHECK(out.eligible == 1 && out.proximity_hit == 1);
    CHECK(out.max_delta == 5 && out.gap == 30 && out.gap_relevant == 1);
    CHECK(out.collision == 0 && out.avoidance_roll_valid == 1);
    CHECK(rng.seed == expected.seed);

    /* mode-5 lower ordering value is an immediate collision before the rand */
    in = wave12_collision_base();
    in.other_order = 3;
    gpm2_msvc_srand(&rng, 1u);
    gpm2_msvc_srand(&expected, 1u);
    gpm2_race_collision_test_candidate(&in, &rng, &out);
    CHECK(out.collision == 1 && out.collision_reason == GPM2_COLLISION_REASON_ORDER);
    CHECK(out.avoidance_roll_valid == 0 && rng.seed == expected.seed);

    /* non-mode-5 with interaction flag zero aborts the whole scan early */
    in = wave12_collision_base();
    in.session_mode = 4;
    gpm2_msvc_srand(&rng, 1u);
    gpm2_race_collision_test_candidate(&in, &rng, &out);
    CHECK(out.scan_abort == 1 && out.collision == 0 && out.avoidance_roll_valid == 0);

    /* wrap allowance: a huge raw gap remains relevant when either pos <= 0x32 */
    in = wave12_collision_base();
    in.self_pos = 20;
    in.other_pos = 700;
    gpm2_msvc_srand(&rng, 1u);
    gpm2_race_collision_test_candidate(&in, &rng, &out);
    CHECK(out.gap == 680 && out.gap_relevant == 1 && out.avoidance_roll_valid == 1);
    in.self_pos = 100;
    in.other_pos = 701;
    gpm2_msvc_srand(&rng, 1u);
    gpm2_race_collision_test_candidate(&in, &rng, &out);
    CHECK(out.gap_relevant == 0 && out.avoidance_roll_valid == 0);

    /* negative driver byte always loses to the nonnegative x57 roll */
    in = wave12_collision_base();
    in.other_driver_byte_0x34 = -1;
    gpm2_msvc_srand(&rng, 1u);
    gpm2_race_collision_test_candidate(&in, &rng, &out);
    CHECK(out.collision == 1 && out.collision_reason == GPM2_COLLISION_REASON_AVOIDANCE);
    in.other_pos = 116; /* gap exactly 0x10 suppresses that outcome */
    gpm2_msvc_srand(&rng, 1u);
    gpm2_race_collision_test_candidate(&in, &rng, &out);
    CHECK(out.collision == 0 && out.avoidance_roll_valid == 1);

    in = wave12_collision_base();
    in.other_state = 0x87;
    gpm2_msvc_srand(&rng, 1u);
    gpm2_race_collision_test_candidate(&in, &rng, &out);
    CHECK(out.eligible == 0 && out.proximity_hit == 0);

    /* reposition: wrap lap-completion detection and doubled-scalar wrap */
    lap_complete = 0;
    CHECK(gpm2_race_collision_reposition_pos(100, 3900, 4000, 2000, &lap_complete) == 118);
    CHECK(lap_complete == 1);
    lap_complete = 9;
    CHECK(gpm2_race_collision_reposition_pos(100, 3500, 4000, 2000, &lap_complete) == 118);
    CHECK(lap_complete == 0);
    CHECK(gpm2_race_collision_reposition_pos(3990, 100, 4000, 2000, &lap_complete) == 10);

    /* evasion tile indexes and +7 before -7 selection */
    gpm2_race_evade_tile_offsets(100, 20, &forward, &rear);
    CHECK(forward == 14823 && rear == 10977);
    CHECK(gpm2_race_collision_evade_choice(100, 20, 8, 0x60, 0x75, 0x60, 0x75,
                                           &packed, &delta) == 1);
    CHECK(delta == 7 && wave12_packed_x(packed) == 107 && wave12_packed_y(packed) == 20);
    CHECK(gpm2_race_collision_evade_choice(100, 20, 8, 0x5f, 0x75, 0x60, 0x75,
                                           &packed, &delta) == 1);
    CHECK(delta == -7 && wave12_packed_x(packed) == 93 && wave12_packed_y(packed) == 20);
    CHECK(gpm2_race_collision_evade_choice(100, 20, 8, 0x5f, 0x75, 0x60, 0x76,
                                           &packed, &delta) == 0);
}

static void test_wave13_collision_scan_integration(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    static uint8_t tilemap[GPM2_RACE_TILEMAP_BYTES];
    int8_t driver_bytes[GPM2_RACE_CAR_COUNT];
    uint8_t zero_flags[GPM2_RACE_CAR_COUNT];
    gpm2_race_collision_scan_in_t in;
    gpm2_race_collision_scan_out_t out;
    gpm2_rng_t rng;
    gpm2_rng_t expected;
    int16_t last;
    gpm2_track_t track;

    memset(cars, 0, sizeof(cars));
    memset(driver_bytes, 0, sizeof(driver_bytes));
    memset(zero_flags, 0, sizeof(zero_flags));
    test_put_s16(cars[0], 0x04, 100);
    test_put_s16(cars[0], 0x0c, 4);
    test_put_s16(cars[1], 0x00, 105);
    test_put_s16(cars[1], 0x02, 100);
    test_put_s16(cars[1], 0x04, 130);
    test_put_s16(cars[1], 0x06, 8);
    test_put_s16(cars[1], 0x0c, 3);
    test_put_s16(cars[1], 0x22, 1);
    cars[1][0x21] = 3;
    driver_bytes[1] = 100;
    last = 0;
    memset(&in, 0, sizeof(in));
    in.session_mode = 5;
    in.car_count = GPM2_RACE_CAR_COUNT;
    in.driver_count = GPM2_RACE_CAR_COUNT;
    in.driver_collision_bytes = driver_bytes;
    in.zero_flags = zero_flags;
    in.track_length = 4000;
    in.wrap_scalar = 2000;
    in.last_collision_index = &last;
    gpm2_msvc_srand(&rng, 1);
    gpm2_msvc_srand(&expected, 1);
    CHECK(gpm2_race_collision_scan_positions(cars, 0, 105, 100, &in, &rng, &out) == 1);
    CHECK(out.collision_reason == GPM2_COLLISION_REASON_ORDER);
    CHECK(out.collision_index == 1 && last == 1);
    CHECK(out.avoidance_rolls == 0 && rng.seed == expected.seed);

    test_put_s16(cars[1], 0x0c, 5);
    driver_bytes[1] = -1;
    last = 0;
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_collision_scan_positions(cars, 0, 105, 100, &in, &rng, &out) == 1);
    CHECK(out.collision_reason == GPM2_COLLISION_REASON_AVOIDANCE);
    CHECK(out.avoidance_rolls == 1);

    driver_bytes[1] = 100;
    in.session_mode = 4;
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_collision_scan_positions(cars, 0, 105, 100, &in, &rng, &out) == 0);
    CHECK(out.scan_abort == 1 && out.scan_abort_index == 1);
    CHECK(out.avoidance_rolls == 0);

    in.session_mode = 5;
    cars[0][0x21] = 11;
    gpm2_msvc_srand(&rng, 1);
    gpm2_msvc_srand(&expected, 1);
    (void)gpm2_msvc_rand(&expected);
    (void)gpm2_msvc_rand(&expected);
    CHECK(gpm2_race_collision_scan_positions(cars, 0, 105, 100, &in, &rng, &out) == 0);
    CHECK(out.avoidance_rolls == 1);
    CHECK(out.contact_commentary_rolls == 1);
    CHECK(out.contact_commentary_events == 0);
    CHECK(rng.seed == expected.seed);

    memset(&track, 0, sizeof(track));
    track.trd_row_count = 100;
    track.trd_rows[59].x = 100;
    track.trd_rows[59].y = 100;
    in.track = &track;
    in.tilemap = tilemap;
    in.interaction_flag = 1;
    memset(tilemap, 0, sizeof(tilemap));
    tilemap[66030] = 0x60;
    tilemap[62184] = 0x60;
    test_put_s16(cars[1], 0x0a, 8);
    test_put_s16(cars[1], 0x6c, 0x71);
    cars[1][0x534] = 2;
    last = 0;
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_collision_scan_positions(cars, 0, 105, 100, &in, &rng, &out) == 0);
    CHECK(out.evasions == 1);
    CHECK(test_s16_at(cars[1], 0x04) == 118);
    CHECK(test_s16_at(cars[1], 0x00) == 107);
    CHECK(test_s16_at(cars[1], 0x02) == 100);
    CHECK(test_s16_at(cars[1], 0x6c) == 0x73);
    CHECK(cars[1][0x534] == 1);

    cars[1][0x16] = 1;
    test_put_s16(cars[1], 0x6c, 0x71);
    gpm2_msvc_srand(&rng, 1);
    gpm2_msvc_srand(&expected, 1);
    (void)gpm2_msvc_rand(&expected);
    (void)gpm2_msvc_rand(&expected);
    CHECK(gpm2_race_collision_scan_positions(cars, 0, 105, 100, &in, &rng, &out) == 1);
    CHECK(out.collision_reason == GPM2_COLLISION_REASON_INCIDENT);
    CHECK(out.incident_rolls == 1);
    CHECK(out.damage_events == 0);
    CHECK(rng.seed == expected.seed);
    cars[1][0x16] = 0;

    memset(tilemap, 0, sizeof(tilemap));
    test_put_s16(cars[1], 0x6c, 0x71);
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_collision_scan_positions(cars, 0, 105, 100, &in, &rng, &out) == 1);
    CHECK(out.collision_reason == GPM2_COLLISION_REASON_NO_EVASION);
}

static int32_t wave14_lap_hook_order;
static void wave14_lap_hook(uint8_t *car, int32_t stage, void *user) {
    int32_t *order = (int32_t *)user;
    (void)car;
    *order = *order * 10 + stage;
    wave14_lap_hook_order = *order;
}

static void test_post_wear_score_update(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_post_wear_score_in_t in;
    gpm2_race_post_wear_score_out_t out;

    memset(car,0,sizeof(car));
    memset(&in,0,sizeof(in));
    test_put_s16(car,0x22,0);
    test_put_s16(car,0x1a,10);
    car[0x511]=0;
    car[0x517]=8;
    car[0x519]=60;
    car[0x7e]=5;
    test_put_s16(car,0x576,100);
    in.position_reference=100;
    in.session_kind=5;
    CHECK(gpm2_race_post_wear_score_update(car,&in,&out)==1);

    CHECK(out.score==-7 && test_s16_at(car,0x532)==-7);
    CHECK(out.table_value==1 && out.remaining_margin==10);

    car[0x519]=10;
    CHECK(gpm2_race_post_wear_score_update(car,&in,&out)==1);
    CHECK(out.score==-2007 && test_s16_at(car,0x532)==-2007);

    memset(car,0,sizeof(car));
    test_put_s16(car,0x22,0);
    test_put_s16(car,0x1a,10);
    car[0x511]=0;
    car[0x517]=6;
    car[0x519]=80;
    test_put_s16(car,0x576,100);
    in.weather=2;
    in.driver_weather_byte=0;
    in.position_reference=100;
    CHECK(gpm2_race_post_wear_score_update(car,&in,&out)==1);
    CHECK(out.table_value==1);
    CHECK(out.score==-590 && test_s16_at(car,0x532)==-590);

    test_put_s16(car,0x1a,0);
    CHECK(gpm2_race_post_wear_score_update(car,&in,&out)==1);
    CHECK(out.score==-790 && test_s16_at(car,0x532)==-790);

    test_put_s16(car,0x22,-1);
    test_put_s16(car,0x532,123);
    CHECK(gpm2_race_post_wear_score_update(car,&in,&out)==0);
    CHECK(test_s16_at(car,0x532)==123);
}

static void test_best_lap_sample_update(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_best_lap_sample_in_t in;
    gpm2_race_best_lap_sample_out_t out;
    int32_t i;

    memset(car,0,sizeof(car));
    memset(&in,0,sizeof(in));
    in.session_kind=5;
    in.car_index=3;
    in.focus_car=3;
    test_put_s16(car,0x1a,3);
    test_put_s16(car,0x4e4,2);
    test_put_s16(car,0x4e6,20);
    test_put_s16(car,0x4e8,10);
    test_put_s16(car,0x4f4,3);
    test_put_s16(car,0x4f6,0);
    test_put_s16(car,0x4f8,0);
    for (i=0;i<0x118;i++) {
        car[0x82+i]=(uint8_t)(i+1);
        car[0x2b2+i]=(uint8_t)(0x80+i);
    }
    CHECK(gpm2_race_best_lap_sample_update(car,&in,&out)==1);
    CHECK(out.compare_result==1 && out.copied==1);
    CHECK(memcmp(car+0x19a,car+0x82,0x118)!=0);
    for (i=0;i<0x118;i++) {
        CHECK(car[0x19a+i]==(uint8_t)(i+1));
        CHECK(car[0x3ca+i]==(uint8_t)(0x80+i));
    }
    CHECK(car[0x82]==0 && car[0x82+0x117]==0);
    CHECK(car[0x2b2]==0 && car[0x2b2+3]==0 && car[0x2b2+4]==(uint8_t)0x84);
    CHECK(test_s16_at(car,0x80)==0);
    CHECK(out.focus_events==1);

    in.network_flags=8;
    CHECK(gpm2_race_best_lap_sample_update(car,&in,&out)==1);
    CHECK(out.network_events==1);

    memset(car,0,sizeof(car));
    test_put_s16(car,0x1a,2);
    test_put_s16(car,0x4e4,2);
    test_put_s16(car,0x4f4,3);
    in.network_flags=0;
    CHECK(gpm2_race_best_lap_sample_update(car,&in,&out)==1);
    CHECK(out.compare_result==0 && out.copied==0);
}

static void test_wave14_lap_completion_core(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    int16_t current_record[7];
    int16_t total_record[7];
    uint8_t lap_order[0x27 * 0x5a];
    uint8_t lap_current_records[0x438];
    uint8_t lap_total_records[0x438];
    gpm2_race_lap_completion_core_in_t in;
    gpm2_race_lap_completion_core_out_t out;
    int32_t order;

    memset(car, 0, sizeof(car));
    memset(current_record, 0, sizeof(current_record));
    memset(total_record, 0, sizeof(total_record));
    memset(lap_order, 0, sizeof(lap_order));
    memset(lap_current_records, 0, sizeof(lap_current_records));
    memset(lap_total_records, 0, sizeof(lap_total_records));
    memset(&in, 0, sizeof(in));
    in.session_mode = 5;
    in.current_record = current_record;
    in.total_record = total_record;
    in.lap_order_bytes = lap_order;
    in.lap_current_records = lap_current_records;
    in.lap_total_records = lap_total_records;
    in.hook = wave14_lap_hook;
    in.hook_user = &order;

    car[0x21] = 1;
    test_put_s16(car, 0x4e4, 0);
    test_put_s16(car, 0x4e6, 29);
    CHECK(gpm2_race_lap_completion_core(car, &in, &out) == 0);
    CHECK(out.accepted == 0);
    CHECK(car[0x21] == 1);

    memset(car, 0, sizeof(car));
    memset(current_record, 0, sizeof(current_record));
    memset(total_record, 0, sizeof(total_record));
    memset(lap_current_records, 0, sizeof(lap_current_records));
    memset(lap_total_records, 0, sizeof(lap_total_records));
    car[0x21] = 1;
    car[0x22] = 7;
    test_put_s16(car, 0x24, 3);
    test_put_s16(car, 0x0c, 5);
    test_put_s16(car, 0x1a, 0);
    test_put_s16(car, 0x1c, 20);
    test_put_s16(car, 0x4e2, 0);
    test_put_s16(car, 0x4e4, 1);
    test_put_s16(car, 0x4e6, 10);
    test_put_s16(car, 0x4e8, 10);
    total_record[3] = 0;
    total_record[4] = 0;
    total_record[5] = 55;
    total_record[6] = 995;
    order = 0;
    CHECK(gpm2_race_lap_completion_core(car, &in, &out) == 0);
    CHECK(out.accepted == 1);
    CHECK(car[0x21] == 2);
    CHECK(test_s16_at(car, 0x1a) == 1);
    CHECK(test_s16_at(car, 0x1c) == 19);
    CHECK(order == 12345);
    CHECK(current_record[0] == 7 && current_record[1] == 3 && current_record[2] == 2);
    CHECK(current_record[3] == 0 && current_record[4] == 1 &&
          current_record[5] == 10 && current_record[6] == 10);
    CHECK(total_record[4] == 2 && total_record[5] == 6 && total_record[6] == 5);
    CHECK(test_s16_at(car, 0x4ec) == 2);
    CHECK(test_s16_at(car, 0x4ee) == 6);
    CHECK(test_s16_at(car, 0x4f0) == 5);
    CHECK(lap_order[2] == 5);
    CHECK(test_s16_at(lap_current_records, 1 * 0xc + 4) == 1);
    CHECK(test_s16_at(lap_current_records, 1 * 0xc + 6) == 10);
    CHECK(test_s16_at(lap_current_records, 1 * 0xc + 8) == 10);
    CHECK(test_s16_at(lap_total_records, 1 * 0xc + 4) == 2);
    CHECK(test_s16_at(lap_total_records, 1 * 0xc + 6) == 6);
    CHECK(test_s16_at(lap_total_records, 1 * 0xc + 8) == 5);
    CHECK(lap_current_records[1 * 0xc + 0xb] == 1);
    CHECK(test_s16_at(car, 0x4e4) == 0 && test_s16_at(car, 0x4e6) == 0 &&
          test_s16_at(car, 0x4e8) == 0 && test_s16_at(car, 0x4e2) == 0);

    memset(car, 0, sizeof(car));
    car[0x21] = 0;
    test_put_s16(car, 0x4e4, 1);
    test_put_s16(car, 0x4e6, 10);
    test_put_s16(car, 0x4e8, 10);
    CHECK(gpm2_race_lap_completion_core(car, &in, &out) == 0);
    CHECK(out.accepted == 1);
    CHECK(car[0x21] == 1);
    CHECK(test_s16_at(car, 0x4e4) == 1 && test_s16_at(car, 0x4e6) == 10);

    {
        gpm2_race_raw_wear_in_t wear_in;
        gpm2_rng_t wear_rng;
        memset(&wear_in,0,sizeof(wear_in));
        wear_in.session_mode=5; wear_in.is_player_team=1; wear_in.base_tyre_wear=5;
        in.raw_wear=&wear_in; in.rng=&wear_rng;
        memset(car, 0, sizeof(car));
        car[0x21]=1; car[0x511]=1; car[0x517+3]=9; car[0x518+3]=4; car[0x519+3]=50;
        car[0x72]=0x17; car[0x5a1]=90; car[0x70]=0x17; car[0x7e]=10;
        test_put_s16(car,0x06,8); test_put_s16(car,0x1a,0); test_put_s16(car,0x1e,60);
        test_put_s16(car,0x4e4,1); test_put_s16(car,0x4e6,10);
        gpm2_msvc_srand(&wear_rng,1);
        order=0;
        CHECK(gpm2_race_lap_completion_core(car, &in, &out) == 0);
        CHECK(out.raw_wear_applied==1);
        CHECK(order==1345);
        CHECK(car[0x519+3]==45 && car[0x518+3]==5 && car[0x7e]==9 && car[0x5a1]==91);
        CHECK(out.raw_wear_rand_calls==0);

        {
            gpm2_race_base_wear_in_t base_in;
            memset(&base_in,0,sizeof(base_in)); base_in.tyre_type=8; base_in.wear_rate=90; base_in.session_mode=5;
            wear_in.base_input=&base_in; wear_in.base_tyre_wear=999;
            memset(car, 0, sizeof(car));
            car[0x21]=1; car[0x511]=1; car[0x519+3]=50; car[0x72]=0x17; car[0x5a1]=90; car[0x70]=0x17; car[0x7e]=10;
            test_put_s16(car,0x06,8); test_put_s16(car,0x1e,60);
            test_put_s16(car,0x4e4,1); test_put_s16(car,0x4e6,10);
            gpm2_msvc_srand(&wear_rng,1);
            CHECK(gpm2_race_lap_completion_core(car, &in, &out) == 0);
            CHECK(car[0x519+3]==45);
            wear_in.base_input=0;
        }
        in.raw_wear=0; in.rng=0;
    }
}

static void test_wave14_raw_wear_world_components(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    int16_t condition[19];
    uint8_t age[19];
    uint8_t quality[19];
    gpm2_race_lap_completion_core_in_t in;
    gpm2_race_lap_completion_core_out_t out;
    gpm2_race_raw_wear_in_t wear_in;
    gpm2_race_base_wear_in_t base_in;
    gpm2_race_reliability_assessment_in_t reliability_in;
    gpm2_race_late_failure_in_t late_in;
    uint32_t event_queue[12];
    int32_t event_queue_count;
    uint8_t component_table[0x90];
    gpm2_rng_t rng;
    int32_t order;
    int32_t i;

    memset(&in,0,sizeof(in));
    in.session_mode=5;
    in.hook=wave14_lap_hook;
    in.hook_user=&order;
    memset(&wear_in,0,sizeof(wear_in));
    wear_in.session_mode=5;
    wear_in.base_tyre_wear=5;
    memset(&base_in,0,sizeof(base_in));
    base_in.tyre_type=8;
    base_in.wear_rate=91;
    base_in.session_mode=5;

    memset(car,0,sizeof(car));
    car[0x21]=1; car[0x511]=1; car[0x517+3]=8; car[0x519+3]=50;
    car[0x72]=0x17; car[0x5a1]=90; car[0x70]=0x17; car[0x7e]=10;
    test_put_s16(car,0x5a4,100);
    test_put_s16(car,0x06,8); test_put_s16(car,0x1e,60);
    test_put_s16(car,0x4e4,1); test_put_s16(car,0x4e6,10);
    wear_in.supplemental.wear_score=-1000;
    wear_in.base_input=&base_in;
    in.raw_wear=&wear_in; in.rng=&rng;
    gpm2_msvc_srand(&rng,1);
    order=0;
    CHECK(gpm2_race_lap_completion_core(car,&in,&out)==0);
    CHECK(out.raw_wear_events.rand_calls==0);
    CHECK(out.raw_wear_rand_calls==1);
    CHECK(test_s16_at(car,0x5a2)==55);
    wear_in.base_input=0;
    wear_in.supplemental.wear_score=0;

    for (i=0; i<19; i++) { condition[i]=30; quality[i]=10; age[i]=0; }
    memset(car,0,sizeof(car));
    car[0x21]=1; car[0x511]=1; car[0x517+3]=8; car[0x519+3]=50;
    car[0x72]=0x17; car[0x5a1]=90; car[0x70]=0x17; car[0x7e]=10;
    test_put_s16(car,0x06,8); test_put_s16(car,0x1e,60);
    test_put_s16(car,0x4e4,1); test_put_s16(car,0x4e6,10);
    wear_in.supplemental.wear_mask=1u<<12;
    wear_in.supplemental.condition[12]=30;
    wear_in.supplemental.comp_quality=10;
    wear_in.components.availability_mask=1u<<12;
    wear_in.components.component_quality=quality;
    wear_in.components.condition=condition;
    wear_in.components.age=age;
    wear_in.components.is_player_team=0;
    gpm2_msvc_srand(&rng,1);
    order=0;
    CHECK(gpm2_race_lap_completion_core(car,&in,&out)==0);
    CHECK(condition[12]==29);
    CHECK(age[0]==1 && age[12]==1 && age[18]==1);
    CHECK(out.raw_wear_rand_calls==1);

    memset(car,0,sizeof(car));
    car[0x21]=1; car[0x511]=1; car[0x517+3]=8; car[0x519+3]=50;
    car[0x72]=0x17; car[0x5a1]=90; car[0x70]=0x17; car[0x7e]=10;
    test_put_s16(car,0x06,8); test_put_s16(car,0x1a,-2); test_put_s16(car,0x1e,60);
    test_put_s16(car,0x4e4,1); test_put_s16(car,0x4e6,10);
    wear_in.base_input=&base_in;
    gpm2_msvc_srand(&rng,1);
    order=0;
    CHECK(gpm2_race_lap_completion_core(car,&in,&out)==0);
    CHECK(out.raw_wear_applied==0);
    CHECK(out.raw_wear_rand_calls==0);
    CHECK(car[0x519+3]==50 && car[0x7e]==10 && car[0x5a1]==90);
    wear_in.base_input=0;

    memset(car,0,sizeof(car));
    car[0x21]=4; car[0x511]=1; car[0x517+3]=9; car[0x519+3]=50;
    car[0x72]=0x17; car[0x5a1]=90; car[0x70]=0x17; car[0x7e]=10;
    test_put_s16(car,0x06,8); test_put_s16(car,0x1e,60);
    test_put_s16(car,0x4e4,1); test_put_s16(car,0x4e6,10);
    wear_in.wet_level=2;
    wear_in.weather_b=3;
    wear_in.is_player_team=0;
    memset(&reliability_in,0,sizeof(reliability_in));
    reliability_in.session_kind=5;
    reliability_in.table_word_16=0;
    reliability_in.table_word_18=1;
    reliability_in.table_word_1a=50;
    reliability_in.table_word_2c=50;
    wear_in.reliability=&reliability_in;
    wear_in.supplemental.wear_mask=0;
    wear_in.components.availability_mask=0;
    wear_in.components.condition=0;
    gpm2_msvc_srand(&rng,1);
    order=0;
    CHECK(gpm2_race_lap_completion_core(car,&in,&out)==0);
    CHECK(test_s16_at(car,0x78)==1);
    CHECK(out.raw_wear_rand_calls==1);
    CHECK(out.raw_reliability_incident_code==0x11);
    CHECK((out.raw_reliability_flags&0x80u)!=0);
    wear_in.wet_level=0;
    wear_in.weather_b=0;
    wear_in.reliability=0;

    memset(car,0,sizeof(car));
    car[0x21]=4; car[0x511]=1; car[0x517+3]=8; car[0x519+3]=50; car[0x535]=7;
    car[0x72]=0x17; car[0x5a1]=90; car[0x70]=0x17; car[0x7e]=10;
    test_put_s16(car,0x06,8); test_put_s16(car,0x1e,60);
    test_put_s16(car,0x4e4,1); test_put_s16(car,0x4e6,10);
    memset(&late_in,0,sizeof(late_in));
    late_in.word_67d830=15;
    late_in.lap_trigger_source=26;
    late_in.table_word_2a=7;
    wear_in.late_failures=&late_in;
    gpm2_msvc_srand(&rng,375);
    order=0;
    CHECK(gpm2_race_lap_completion_core(car,&in,&out)==0);
    CHECK(car[0x535]==6);
    CHECK(out.raw_wear_rand_calls==1);
    CHECK(out.raw_late_failure_events.byte535_decrements==1);
    wear_in.late_failures=0;

    memset(car,0,sizeof(car));
    car[0x21]=47; car[0x511]=1; car[0x517+3]=8; car[0x519+3]=50;
    car[0x72]=0x17; car[0x5a1]=90; car[0x70]=0x17; car[0x7e]=10;
    test_put_s16(car,0x06,8); test_put_s16(car,0x1e,60);
    test_put_s16(car,0x4e4,1); test_put_s16(car,0x4e6,10);
    memset(&late_in,0,sizeof(late_in));
    late_in.word_67d830=12;
    late_in.threshold_word=1000;
    late_in.team_control_byte=0;
    memset(&reliability_in,0,sizeof(reliability_in));
    reliability_in.session_kind=5;
    reliability_in.table_word_16=1;
    reliability_in.table_word_18=1;
    reliability_in.table_word_1a=50;
    reliability_in.table_word_2c=50;
    wear_in.late_failures=&late_in;
    wear_in.reliability=&reliability_in;
    gpm2_msvc_srand(&rng,73);
    order=0;
    CHECK(gpm2_race_lap_completion_core(car,&in,&out)==0);
    CHECK(out.raw_wear_rand_calls==2);
    CHECK(out.raw_late_failure_events.failure9_events==1);
    CHECK((out.raw_reliability_flags&0x20u)!=0);
    CHECK(out.raw_reliability_incident_events==0);
    wear_in.late_failures=0;
    wear_in.reliability=0;

    memset(car,0,sizeof(car));
    car[0x21]=1; car[0x511]=1; car[0x517+3]=8; car[0x519+3]=50;
    car[0x72]=0x17; car[0x5a1]=90; car[0x70]=0x17; car[0x7e]=10;
    test_put_s16(car,0x06,8); test_put_s16(car,0x1e,60);
    test_put_s16(car,0x4e4,1); test_put_s16(car,0x4e6,10);
    memset(event_queue,0,sizeof(event_queue));
    event_queue_count=0;
    wear_in.is_player_team=1;
    wear_in.event_queue=event_queue;
    wear_in.event_queue_count=&event_queue_count;
    in.car_index=7;
    gpm2_msvc_srand(&rng,1);
    order=0;
    CHECK(gpm2_race_lap_completion_core(car,&in,&out)==0);
    CHECK(out.pre_service_display_events==1);
    CHECK(out.pre_service_queue_events==1);
    CHECK(event_queue_count==1 && event_queue[0]==7 && event_queue[1]==0x1c && event_queue[2]==0);
    in.car_index=0;
    wear_in.is_player_team=0;
    wear_in.event_queue=0;
    wear_in.event_queue_count=0;

    memset(car,0,sizeof(car));
    memset(component_table,0,sizeof(component_table));
    for (i=0;i<19;i++) {
        component_table[i]=10;
        test_put_s16(component_table,0x2e+i*2,30);
    }
    test_put_s16(component_table,0x16,0);
    test_put_s16(component_table,0x18,100);
    test_put_s16(component_table,0x1a,100);
    test_put_s16(component_table,0x2c,50);
    memset(&reliability_in,0,sizeof(reliability_in));
    reliability_in.session_kind=5;
    reliability_in.table_word_16=100;
    reliability_in.table_word_18=100;
    reliability_in.table_word_1a=100;
    reliability_in.table_word_2c=50;
    wear_in.reliability=&reliability_in;
    car[0x21]=1; car[0x511]=1; car[0x517+3]=8; car[0x519+3]=50;
    car[0x72]=0x17; car[0x5a1]=90; car[0x70]=0x17; car[0x7e]=10;
    test_put_s16(car,0x06,8); test_put_s16(car,0x1e,60);
    test_put_s16(car,0x4e4,1); test_put_s16(car,0x4e6,10);
    wear_in.component_table=component_table;
    gpm2_msvc_srand(&rng,1);
    order=0;
    CHECK(gpm2_race_lap_completion_core(car,&in,&out)==0);

    CHECK(test_s16_at(component_table,0x2e)==29);
    CHECK(test_s16_at(component_table,0x2e+1*2)==29);
    CHECK(test_s16_at(component_table,0x2e+12*2)==30);
    CHECK(test_s16_at(component_table,0x2e+17*2)==29);
    CHECK(component_table[0x56]==1 && component_table[0x56+12]==1 && component_table[0x56+18]==1);
    CHECK(out.raw_wear_rand_calls==17);
    CHECK((out.raw_reliability_flags&0x80u)!=0);
    CHECK(out.raw_reliability_incident_code==0x11);
    CHECK(out.raw_reliability_incident_events==1);
    wear_in.component_table=0;
    wear_in.reliability=0;

    memset(car,0,sizeof(car));
    car[0x21]=1; car[0x511]=0; car[0x517]=8; car[0x519]=60;
    car[0x72]=0x17; car[0x5a1]=90; car[0x70]=0x17; car[0x7e]=10;
    test_put_s16(car,0x22,0);
    test_put_s16(car,0x06,8); test_put_s16(car,0x1a,9); test_put_s16(car,0x1e,60);
    test_put_s16(car,0x4e4,1); test_put_s16(car,0x4e6,10);
    test_put_s16(car,0x576,100);
    {
        gpm2_race_post_wear_score_in_t score_in;
        memset(&score_in,0,sizeof(score_in));
        score_in.position_reference=100;
        score_in.session_kind=5;
        gpm2_race_best_lap_sample_in_t best_in;
        memset(&best_in,0,sizeof(best_in));
        best_in.session_kind=5;
        best_in.car_index=0;
        best_in.focus_car=0;
        wear_in.post_wear_score=&score_in;
        wear_in.best_lap_sample=&best_in;
        gpm2_msvc_srand(&rng,1);
        order=0;
        CHECK(gpm2_race_lap_completion_core(car,&in,&out)==0);
        CHECK(out.post_wear_score_calls==1);
        CHECK(out.best_lap_sample_calls==1);
        CHECK(test_s16_at(car,0x532)!=0);
        wear_in.post_wear_score=0;
        wear_in.best_lap_sample=0;
    }
}

static void test_wave14_lap_finish_check(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_lap_finish_in_t in;
    gpm2_race_lap_finish_out_t out;
    int32_t finish_count;
    int16_t first_finisher;
    uint8_t finish_zero_flags[GPM2_RACE_CAR_COUNT];
    uint32_t result_queue[4 * 4];
    int32_t result_queue_count;

    memset(cars, 0, sizeof(cars));
    memset(finish_zero_flags, 1, sizeof(finish_zero_flags));
    memset(result_queue, 0, sizeof(result_queue));
    result_queue_count = 0;
    finish_count = 0;
    first_finisher = -1;
    memset(&in, 0, sizeof(in));
    in.session_mode = 5;
    in.finish_count = &finish_count;
    in.first_finisher = &first_finisher;
    in.zero_flags = finish_zero_flags;
    in.result_queue = result_queue;
    in.result_queue_count = &result_queue_count;
    in.focus_car = 0;
    cars[0][0x21] = 21;
    test_put_s16(cars[0], 0x1e, 20);
    test_put_s16(cars[0], 0x06, 8);
    test_put_s16(cars[1], 0x06, 8);
    test_put_s16(cars[2], 0x06, 0x85);
    CHECK(gpm2_race_lap_finish_check(cars, 0, &in, &out) == 1);
    CHECK(cars[0][0x21] == 20);
    CHECK(test_s16_at(cars[0], 0x06) == 0x87);
    CHECK(finish_count == 1 && first_finisher == 0);
    CHECK(test_s16_at(cars[1], 0x08) == 8);
    CHECK(test_s16_at(cars[1], 0x06) == 0x87);
    CHECK(test_s16_at(cars[2], 0x08) == 0x85);
    CHECK(test_s16_at(cars[2], 0x06) == 0x87);
    CHECK(out.cascaded_cars == 38);
    CHECK(finish_zero_flags[1] == 0 && finish_zero_flags[2] == 0);
    CHECK(result_queue_count == 1);
    CHECK(result_queue[0] == 9 && result_queue[1] == 0 && result_queue[2] == 0xffffffffu);

    memset(cars, 0, sizeof(cars));
    finish_count = 3;
    first_finisher = 2;
    cars[0][0x21] = 20;
    test_put_s16(cars[0], 0x1e, 20);
    test_put_s16(cars[0], 0x06, 8);
    CHECK(gpm2_race_lap_finish_check(cars, 0, &in, &out) == 0);
    CHECK(cars[0][0x21] == 20 && test_s16_at(cars[0], 0x06) == 8);

    in.session_mode = 2;
    cars[0][0x21] = 20;
    CHECK(gpm2_race_lap_finish_check(cars, 0, &in, &out) == 1);
    CHECK(cars[0][0x21] == 20);
    CHECK(test_s16_at(cars[0], 0x78) == 2);
}

static int32_t wave14_compose_order;
static void wave14_compose_tail_hook(uint8_t *car, void *user) {
    int32_t *order = (int32_t *)user;
    (void)car;
    *order = *order * 10 + 9;
    wave14_compose_order = *order;
}

static void wave14_compose_pre_finish_hook(uint8_t *car, void *user) {
    int32_t *order = (int32_t *)user;
    (void)car;
    *order = *order * 10 + 8;
    wave14_compose_order = *order;
}

static int32_t wave14_wear_hook_calls;
static void wave14_wear_hook(uint8_t *car, void *user) {
    int32_t *calls = (int32_t *)user;
    (void)car;
    (*calls)++;
    wave14_wear_hook_calls = *calls;
}

static void test_wave14_fastest_lap_update(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_fastest_state_t state;
    gpm2_race_fastest_in_t in;
    gpm2_race_fastest_out_t out;
    gpm2_rng_t rng;

    memset(car, 0, sizeof(car));
    memset(&state, 0, sizeof(state));
    memset(&in, 0, sizeof(in));
    in.session_mode = 5;
    in.time_acceleration_allowed = 1;
    in.state = &state;
    state.session_fastest.minute = 9999;
    test_put_s16(car, 0x1a, 1);
    test_put_s16(car, 0x06, 8);
    test_put_s16(car, 0x4e4, 1);
    test_put_s16(car, 0x4e6, 23);
    test_put_s16(car, 0x4e8, 456);
    test_put_s16(car, 0x4f4, 9999);
    car[0x21] = 3;
    car[0x22] = 42;
    gpm2_msvc_srand(&rng, 1);
    gpm2_race_fastest_lap_update(car, &in, &rng, &out);
    CHECK(out.outer_started == 1);
    CHECK(out.personal_best_updated == 1);
    CHECK(test_s16_at(car, 0x06) == 0x8d);
    CHECK(test_s16_at(car, 0x4f4) == 1 && test_s16_at(car, 0x4f6) == 23 &&
          test_s16_at(car, 0x4f8) == 456);
    CHECK(car[0x505] == 2);
    CHECK(car[0x504] == 1);
    CHECK((test_s16_at(car, 0x74) & 0x20) != 0);
    CHECK(out.rand_calls == 2);
    CHECK(out.session_fastest_updated == 1);
    CHECK(state.session_fastest.minute == 1 && state.session_fastest.second == 23);
    CHECK(state.session_driver == 42);

    memset(car, 0, sizeof(car));
    memset(&state, 0, sizeof(state));
    memset(&out, 0, sizeof(out));
    in.session_mode = 2;
    state.track_fastest.minute = 9999;
    test_put_s16(car, 0x1a, 1);
    test_put_s16(car, 0x06, 8);
    test_put_s16(car, 0x4e4, 1);
    test_put_s16(car, 0x4e6, 20);
    test_put_s16(car, 0x4f4, 9999);
    car[0x21] = 3;
    car[0x22] = 9;
    gpm2_msvc_srand(&rng, 1);
    gpm2_race_fastest_lap_update(car, &in, &rng, &out);
    CHECK(out.personal_best_updated == 1);
    CHECK(out.rand_calls == 3);
    CHECK(out.qualifying_insert_events == 1);
    CHECK(out.track_fastest_updated == 1);
    CHECK(state.track_fastest.second == 20 && state.track_driver == 9);

    memset(car, 0, sizeof(car));
    memset(&out, 0, sizeof(out));
    in.time_acceleration_allowed = 1;
    in.network_flags = 8;
    in.accelerated_wear_count = 3;
    in.wear_hook = wave14_wear_hook;
    in.wear_hook_user = &wave14_wear_hook_calls;
    wave14_wear_hook_calls = 0;
    test_put_s16(car, 0x1a, 1);
    test_put_s16(car, 0x06, 8);
    test_put_s16(car, 0x4e4, 1);
    test_put_s16(car, 0x4f4, 1);
    car[0x511] = 1;
    car[0x519 + 3] = 4;
    car[0x7e] = 2;
    car[0x5a1] = 3;
    gpm2_msvc_srand(&rng, 1);
    gpm2_race_fastest_lap_update(car, &in, &rng, &out);
    CHECK(out.accelerated_wear_calls == 3);
    CHECK(wave14_wear_hook_calls == 3);
    CHECK(car[0x519 + 3] == 100 && car[0x7e] == 10 && car[0x5a1] == 100);
    in.network_flags = 0;
    in.wear_hook = 0;

    {
        gpm2_race_raw_wear_in_t raw_wear;
        int16_t condition[19];
        uint8_t age[19];
        uint8_t quality[19];
        int32_t component_index;
        memset(&raw_wear,0,sizeof(raw_wear));
        raw_wear.session_mode=5; raw_wear.base_tyre_wear=5;
        for (component_index=0; component_index<19; component_index++) {
            condition[component_index]=30; quality[component_index]=10; age[component_index]=0;
        }
        raw_wear.supplemental.wear_mask=1u<<12;
        raw_wear.supplemental.condition[12]=30;
        raw_wear.supplemental.comp_quality=10;
        raw_wear.components.availability_mask=1u<<12;
        raw_wear.components.component_quality=quality;
        raw_wear.components.condition=condition;
        raw_wear.components.age=age;
        in.raw_wear=&raw_wear;
        memset(car, 0, sizeof(car)); memset(&out,0,sizeof(out));
        test_put_s16(car,0x1a,1); test_put_s16(car,0x06,8); test_put_s16(car,0x1e,60);
        test_put_s16(car,0x4e4,1); test_put_s16(car,0x4f4,9999);
        car[0x511]=1; car[0x517+3]=9; car[0x519+3]=50; car[0x72]=0x17; car[0x5a1]=90;
        car[0x70]=0x17; car[0x7e]=10; car[0x21]=2;
        gpm2_msvc_srand(&rng,1);
        gpm2_race_fastest_lap_update(car,&in,&rng,&out);
        CHECK(out.accelerated_wear_calls==2);
        CHECK(out.raw_wear_rand_calls==2);
        CHECK(car[0x519+3]==40 && car[0x7e]==8 && car[0x5a1]==92);
        CHECK(condition[12]==29);
        CHECK(age[0]==2 && age[12]==2 && age[18]==2);
        in.raw_wear=0;
    }

    memset(car, 0, sizeof(car));
    memset(&out, 0, sizeof(out));
    test_put_s16(car, 0x1a, 1);
    test_put_s16(car, 0x06, 8);
    test_put_s16(car, 0x4e4, 1);
    test_put_s16(car, 0x4e6, 30);
    test_put_s16(car, 0x4f4, 1);
    test_put_s16(car, 0x4f6, 20);
    gpm2_msvc_srand(&rng, 1);
    gpm2_race_fastest_lap_update(car, &in, &rng, &out);
    CHECK(out.personal_best_updated == 0);
    CHECK(out.rand_calls == 0);
    CHECK(test_s16_at(car, 0x4f4) == 1 && test_s16_at(car, 0x4f6) == 20);
}

static void test_wave14_lap_completion_compose(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    int16_t current_record[7];
    int16_t total_record[7];
    gpm2_race_lap_completion_core_in_t core_in;
    gpm2_race_lap_finish_in_t finish_in;
    gpm2_race_fastest_state_t fastest_state;
    gpm2_race_fastest_in_t fastest_in;
    gpm2_race_post_lap_tail_in_t tail_in;
    gpm2_race_lap_completion_compose_in_t in;
    gpm2_race_lap_completion_compose_out_t out;
    int32_t finish_count;
    int16_t first_finisher;
    uint8_t zero_flags[GPM2_RACE_CAR_COUNT];
    int32_t order;
    gpm2_rng_t rng;

    memset(cars, 0, sizeof(cars));
    gpm2_msvc_srand(&rng, 1);
    memset(current_record, 0, sizeof(current_record));
    memset(total_record, 0, sizeof(total_record));
    memset(&core_in, 0, sizeof(core_in));
    core_in.session_mode = 5;
    core_in.car_index = 0;
    core_in.current_record = current_record;
    core_in.total_record = total_record;
    finish_count = 0;
    first_finisher = -1;
    memset(zero_flags, 1, sizeof(zero_flags));
    memset(&finish_in, 0, sizeof(finish_in));
    finish_in.session_mode = 5;
    finish_in.focus_car = 0;
    finish_in.finish_count = &finish_count;
    finish_in.first_finisher = &first_finisher;
    finish_in.zero_flags = zero_flags;
    memset(&fastest_state, 0, sizeof(fastest_state));
    fastest_state.session_fastest.minute = 9999;
    memset(&fastest_in, 0, sizeof(fastest_in));
    fastest_in.session_mode = 5;
    fastest_in.state = &fastest_state;
    memset(&tail_in, 0, sizeof(tail_in));
    tail_in.session_mode = 5;
    tail_in.focus_car = 1;
    memset(&in, 0, sizeof(in));
    in.core = &core_in;
    in.fastest = &fastest_in;
    in.rng = &rng;
    in.finish = &finish_in;
    in.ordinary_tail_hook = wave14_compose_tail_hook;
    in.ordinary_tail_user = &order;

    cars[0][0x21] = 2;
    cars[0][0x22] = 42;
    test_put_s16(cars[0], 0x1e, 20);
    test_put_s16(cars[0], 0x4e4, 1);
    test_put_s16(cars[0], 0x4e6, 23);
    test_put_s16(cars[0], 0x4e8, 456);
    test_put_s16(cars[0], 0x4f4, 9999);
    order = 1;
    CHECK(gpm2_race_lap_completion_compose(cars, 0, &in, &out) == 0);
    CHECK(out.core.accepted == 1);
    CHECK(out.fastest_detail.outer_started == 1);
    CHECK(out.fastest_detail.personal_best_updated == 1);
    CHECK(out.fastest_detail.session_fastest_updated == 1);
    CHECK(fastest_state.session_driver == 42);
    CHECK(test_s16_at(cars[0], 0x4f4) == 1);
    CHECK(test_s16_at(cars[0], 0x4e4) == 0);
    CHECK(out.finish_called == 1 && out.finish_result == 0);
    CHECK(order == 19);

    memset(cars, 0, sizeof(cars));
    finish_count = 0;
    first_finisher = -1;
    memset(zero_flags, 1, sizeof(zero_flags));
    cars[0][0x21] = 20;
    test_put_s16(cars[0], 0x1e, 20);
    test_put_s16(cars[0], 0x4e4, 1);
    order = 1;
    CHECK(gpm2_race_lap_completion_compose(cars, 0, &in, &out) == 1);
    CHECK(out.finish_result == 1);
    CHECK(cars[0][0x21] == 20);
    CHECK(test_s16_at(cars[0], 0x06) == 0x87);
    CHECK(order == 1);

    memset(cars, 0, sizeof(cars));
    cars[0][0x21] = 1;
    test_put_s16(cars[0], 0x4e4, 0);
    test_put_s16(cars[0], 0x4e6, 10);
    order = 1;
    CHECK(gpm2_race_lap_completion_compose(cars, 0, &in, &out) == 0);
    CHECK(out.core.fast_lap_rejected == 1);
    CHECK(out.fastest_detail.outer_started == 0 && out.finish_called == 0);
    CHECK(order == 1);

    memset(cars, 0, sizeof(cars));
    finish_count = 0;
    first_finisher = -1;
    memset(zero_flags, 1, sizeof(zero_flags));
    tail_in.network_flags = 8;
    in.post_lap_tail = &tail_in;
    cars[0][0x21] = 2;
    test_put_s16(cars[0], 0x1e, 20);
    test_put_s16(cars[0], 0x4e4, 1);
    test_put_s16(cars[0], 0x4f4, 1);
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_lap_completion_compose(cars, 0, &in, &out) == 1);
    CHECK(out.finish_result == 0);
    CHECK(out.post_tail.end_hook_events == 1);
    CHECK(out.ordinary_tail_calls == 0);
    in.post_lap_tail = 0;
    tail_in.network_flags = 0;
}

static void test_wave14_post_lap_ordinary_tail(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_post_lap_tail_in_t in;
    gpm2_race_post_lap_tail_out_t out;
    gpm2_rng_t rng;

    memset(car, 0, sizeof(car));
    memset(&in, 0, sizeof(in));
    in.session_mode = 5;
    in.focus_car = 0;
    in.race_laps_scalar = 0;
    in.driver_byte_2f = 0;
    in.driver_byte_2d = 0;
    in.track_length = 20;
    car[0x21] = 20;
    car[0x50d] = 0;
    test_put_s16(car, 0x1a, 1);
    test_put_s16(car, 0x06, 8);
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_post_lap_ordinary_tail(car, 0, &in, &rng, &out) == 0);
    CHECK(car[0x50d] == 100);
    CHECK(test_s16_at(car, 0x50e) == 5);
    CHECK(out.rand_calls == 3);
    CHECK(out.focus_events == 1);
    CHECK(out.ordering_events == 1);

    memset(car, 0, sizeof(car));
    memset(&out, 0, sizeof(out));
    in.driver_byte_2d = 6;
    in.safety_global = 15;
    in.team_quality_byte = 6;
    car[0x21] = 4;
    car[0x50d] = 50;
    test_put_s16(car, 0x0c, 8);
    test_put_s16(car, 0x1a, 1);
    gpm2_msvc_srand(&rng, 8);
    CHECK(gpm2_race_post_lap_ordinary_tail(car, 0, &in, &rng, &out) == 0);
    CHECK(out.rand_calls == 4);
    CHECK(out.safety_events == 1);
    CHECK(out.safety_period == 9);
    CHECK(car[0x50d] == 50);

    memset(car, 0, sizeof(car));
    memset(&out, 0, sizeof(out));
    in.network_flags = 8;
    car[0x21] = 4;
    car[0x50d] = 0;
    test_put_s16(car, 0x1a, 1);
    test_put_s16(car, 0x06, 0x84);
    car[0x511] = 0;
    car[0x519] = 0;
    car[0x7e] = 5;
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_post_lap_ordinary_tail(car, 0, &in, &rng, &out) == 1);
    CHECK(car[0x50d] == 0);
    CHECK(out.end_hook_events == 1);
}

static void test_wave15_pit_swerve_check(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t incident;
    gpm2_race_pit_swerve_in_t in;
    gpm2_race_pit_swerve_out_t out;

    memset(car, 0, sizeof(car));
    memset(&in, 0, sizeof(in));
    incident = 0;
    in.incident_byte = &incident;
    car[0x50d] = 100;
    test_put_s16(car, 0x50e, 12);
    test_put_s16(car, 0x04, 12);
    test_put_s16(car, 0x06, 8);
    test_put_s16(car, 0x0a, 7);
    car[0x511] = 1;
    car[0x519 + 3] = 20;
    CHECK(gpm2_race_pit_swerve_check(car, &in, &out) == 1);
    CHECK(test_s16_at(car, 0x06) == 0x80);
    CHECK(car[0x6a] == 0);
    CHECK(test_s16_at(car, 0x62) == 7);
    CHECK(incident == 0x0c);
    CHECK(out.ordering_events == 1);
    CHECK(out.service_events == 1 && out.service_reason == 2);

    memset(car, 0, sizeof(car));
    memset(&out, 0, sizeof(out));
    incident = 0x47;
    car[0x50d] = 100;
    test_put_s16(car, 0x50e, 12);
    test_put_s16(car, 0x04, 12);
    test_put_s16(car, 0x06, 8);
    car[0x511] = 0;
    car[0x519] = 0;
    in.player_team = 1;
    CHECK(gpm2_race_pit_swerve_check(car, &in, &out) == 1);
    CHECK(out.service_reason == 5);
    CHECK(out.player_team_events == 1);

    memset(car, 0, sizeof(car));
    memset(&out, 0, sizeof(out));
    car[0x50d] = 100;
    test_put_s16(car, 0x50e, 12);
    test_put_s16(car, 0x04, 11);
    test_put_s16(car, 0x06, 8);
    CHECK(gpm2_race_pit_swerve_check(car, &in, &out) == 0);
    CHECK(test_s16_at(car, 0x06) == 8);
}

static void test_wave15_pitlane_movement_prefix(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_pitlane_row_t rows[3];
    gpm2_race_pitlane_movement_in_t in;
    gpm2_race_pitlane_movement_out_t out;
    memset(car,0,sizeof(car)); memset(rows,0,sizeof(rows)); memset(&in,0,sizeof(in));
    rows[0].x=50; rows[0].y=60; rows[0].heading=7;
    rows[1].x=70; rows[1].y=80; rows[1].heading=8; rows[2].x=90; rows[2].y=100; rows[2].heading=9;
    in.rows=rows; in.row_count=3; in.pitlane_len=20;
    test_put_s16(car,0x06,0x84); test_put_s16(car,0x57a,18); test_put_s16(car,0x578,1);
    CHECK(gpm2_race_pitlane_movement_tick(car,&in,&out)==1);
    CHECK(test_s16_at(car,0x57a)==19);
    CHECK(test_s16_at(car,0x578)==(19*20)/190);
    CHECK(out.position_updated==1);
    CHECK(test_s16_at(car,0x00)==rows[(19*20)/190].x-4);
    CHECK(test_s16_at(car,0x02)==rows[(19*20)/190].y-4);
    CHECK(test_s16_at(car,0x0a)==rows[(19*20)/190].heading);

    memset(car,0,sizeof(car)); memset(&out,0,sizeof(out));
    in.multiplayer_enabled=1;
    in.collision_hit=1;
    in.blocker_index=0;
    in.self_index=1;
    in.blocker_position=30;
    test_put_s16(car,0x06,0x85); test_put_s16(car,0x04,20); test_put_s16(car,0x57a,18); test_put_s16(car,0x578,1);
    CHECK(gpm2_race_pitlane_movement_tick(car,&in,&out)==0);
    CHECK(out.blocked_by_collision==1);
    CHECK(test_s16_at(car,0x57a)==18);
    CHECK(test_s16_at(car,0x578)==1);
    in.multiplayer_enabled=0; in.collision_hit=0;

    memset(car,0,sizeof(car)); memset(&out,0,sizeof(out));
    test_put_s16(car,0x06,0x85); test_put_s16(car,0x64,1); test_put_s16(car,0x57a,4); test_put_s16(car,0x578,3);
    CHECK(gpm2_race_pitlane_movement_tick(car,&in,&out)==0);
    CHECK(out.service_wait==1);
    CHECK(test_s16_at(car,0x57a)==4 && test_s16_at(car,0x578)==3);
}

static void test_wave15_pit_service_countdown(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_pitlane_row_t rows[1];
    uint8_t team_busy;
    uint8_t incident;
    gpm2_race_pit_service_in_t in;
    gpm2_race_pit_service_out_t out;
    gpm2_rng_t rng;
    memset(rows,0,sizeof(rows)); rows[0].x=50; rows[0].y=60;
    memset(&in,0,sizeof(in)); in.rows=rows; in.row_count=1; in.driver_byte_d=0;
    in.team_busy=&team_busy; in.incident_byte=&incident; in.session_mode=5;

    memset(car,0,sizeof(car)); team_busy=1; incident=0;
    test_put_s16(car,0x06,0x85); test_put_s16(car,0x64,2); test_put_s16(car,0x78,3);
    gpm2_msvc_srand(&rng,1000);
    CHECK(gpm2_race_pit_service_countdown(car,&in,&rng,&out)==0);
    CHECK(test_s16_at(car,0x64)==1 && out.released==0 && out.rand_calls==0);

    memset(car,0,sizeof(car)); memset(&out,0,sizeof(out)); team_busy=1; incident=0;
    test_put_s16(car,0x06,0x85); test_put_s16(car,0x64,1); test_put_s16(car,0x78,3);
    test_put_s16(car,0x506,9); car[0x7e]=5; test_put_s16(car,0x578,0);
    gpm2_msvc_srand(&rng,1000);
    CHECK(gpm2_race_pit_service_countdown(car,&in,&rng,&out)==1);
    CHECK(out.released==1 && out.rand_calls==1 && out.damage_events==1);
    CHECK(test_s16_at(car,0x64)==0 && test_s16_at(car,0x506)==0 && test_s16_at(car,0x78)==0);
    CHECK(team_busy==0);
    CHECK(test_s16_at(car,0x00)==46 && test_s16_at(car,0x02)==56);
    CHECK(test_s16_at(car,0x06)==0x85);

    memset(car,0,sizeof(car)); memset(&out,0,sizeof(out)); team_busy=1; incident=0;
    test_put_s16(car,0x06,0x85); test_put_s16(car,0x64,1); car[0x7e]=0;
    car[0x514]=1; gpm2_msvc_srand(&rng,1000);
    CHECK(gpm2_race_pit_service_countdown(car,&in,&rng,&out)==1);
    CHECK(out.retired==1);
    CHECK(test_s16_at(car,0x06)==0x82 && incident==2 && car[0x514]==21);
}

static void test_wave15_player_pit_arrival_branch(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_pitlane_row_t rows[41];
    uint8_t team_control;
    gpm2_race_player_arrival_in_t in;
    gpm2_race_player_arrival_out_t out;
    memset(rows,0,sizeof(rows)); rows[40].x=50; rows[40].y=60;
    memset(&in,0,sizeof(in)); in.rows=rows; in.row_count=41; in.pitlane_len=40;
    in.network_enabled=1; in.interactive_available=1; in.team_control=&team_control;
    team_control=1;

    memset(car,0,sizeof(car));
    test_put_s16(car,0x06,0x85); test_put_s16(car,0x57a,191);
    CHECK(gpm2_race_player_pit_arrival_branch(car,&in,&out)==2);
    CHECK(out.interactive_wait==1);
    CHECK(test_s16_at(car,0x57a)==190 && test_s16_at(car,0x578)==40);
    CHECK(test_s16_at(car,0x508)==46 && test_s16_at(car,0x50a)==56);
    CHECK(test_s16_at(car,0x00)==46 && test_s16_at(car,0x02)==56);
    CHECK(team_control==0 && test_s16_at(car,0x06)==0x84 && test_s16_at(car,0x64)==0);

    memset(car,0,sizeof(car)); memset(&out,0,sizeof(out)); team_control=1;
    in.interactive_available=0; test_put_s16(car,0x06,0x85);
    CHECK(gpm2_race_player_pit_arrival_branch(car,&in,&out)==1);
    CHECK(out.noninteractive_service==1 && test_s16_at(car,0x64)==0x96);
    CHECK(team_control==1);

    memset(car,0,sizeof(car)); memset(&out,0,sizeof(out)); team_control=1;
    in.interactive_available=1; test_put_s16(car,0x78,3); test_put_s16(car,0x06,0x85);
    CHECK(gpm2_race_player_pit_arrival_branch(car,&in,&out)==0);
    CHECK(out.damage_skipped==1 && test_s16_at(car,0x64)==0);
}

static void test_wave15_ai_pit_service_setup(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_ai_service_in_t in;
    gpm2_race_ai_service_out_t out;
    memset(&in,0,sizeof(in)); in.session_mode=2; in.weather_tyre=9;
    memset(car,0,sizeof(car)); car[0x511]=1; car[0x519+3]=20; car[0x7e]=7;
    CHECK(gpm2_race_ai_pit_service_setup(car,&in,&out)==1);
    CHECK(car[0x519+3]==100 && test_s16_at(car,0x64)==0x96);
    CHECK(car[0x7e]==30 && car[0x517+3]==9);

    memset(car,0,sizeof(car)); memset(&out,0,sizeof(out));
    in.session_mode=5; in.race_fuel=40; in.stop_duration=25; in.converted_counter=88;
    car[0x511]=0; car[0x519]=20; car[0x7e]=10;
    CHECK(gpm2_race_ai_pit_service_setup(car,&in,&out)==1);
    CHECK(car[0x7e]==40 && test_s16_at(car,0x512)==25 && test_s16_at(car,0x64)==88);
    CHECK(out.service_events==6);
}

static void test_wave15_pit_service_positioning(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_pit_position_out_t out;
    memset(car,0,sizeof(car));
    test_put_s16(car,0x00,100); test_put_s16(car,0x02,100); test_put_s16(car,0x0a,6);
    CHECK(gpm2_race_pit_service_positioning(car,4,&out)==1);
    CHECK(test_s16_at(car,0x508)==test_s16_at(car,0x00));
    CHECK(test_s16_at(car,0x50a)==test_s16_at(car,0x02));
    CHECK(out.x==test_s16_at(car,0x00) && out.y==test_s16_at(car,0x02));
    CHECK(out.x!=100 || out.y!=100);
}

static void test_wave15_pit_exit_tail(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_pitlane_row_t lanes[2];
    gpm2_track_t track;
    uint8_t incident;
    gpm2_race_pit_exit_in_t in;
    gpm2_race_pit_exit_out_t out;
    gpm2_rng_t rng;
    memset(lanes,0,sizeof(lanes)); lanes[1].x=50; lanes[1].y=60;
    memset(&track,0,sizeof(track)); track.trd_row_count=5;
    track.trd_rows[3].x=50; track.trd_rows[3].y=60;
    memset(&in,0,sizeof(in)); in.rows=lanes; in.row_count=2; in.pitlane_len=2; in.track=&track;
    incident=5; in.incident_byte=&incident; in.session_mode=2; in.driver_byte_d=1; in.track_scalar=100;
    memset(car,0,sizeof(car)); test_put_s16(car,0x06,0x85); test_put_s16(car,0x578,2);
    test_put_s16(car,0x00,20); test_put_s16(car,0x02,30); car[0x21]=0; car[0x7e]=5;
    test_put_s16(car,0x4e2,1); test_put_s16(car,0x4e4,2); test_put_s16(car,0x4e6,3); test_put_s16(car,0x4e8,4);
    gpm2_msvc_srand(&rng,1000);
    CHECK(gpm2_race_pit_exit_tail(car,&in,&rng,&out)==1);
    CHECK(out.exited==1);
    CHECK(out.inverse_x==50 && out.inverse_y==60);
    CHECK(test_s16_at(car,0x06)==8 && test_s16_at(car,0x1a)==-1);
    CHECK(test_s16_at(car,0x04)==6);
    CHECK(test_s16_at(car,0x4e2)==0 && test_s16_at(car,0x4e4)==0 && test_s16_at(car,0x4e6)==0 && test_s16_at(car,0x4e8)==0);
    CHECK(test_s16_at(car,0x530)==7000);
    CHECK(car[0x536]==0x80 && car[0x537]==0x3e && car[0x538]==0 && car[0x539]==0);
    CHECK(test_s16_at(car,0x80)==(6*220)/100);
    CHECK(car[0x50d]==99 && incident==0);
    CHECK(out.rand_calls==1);

    memset(car,0,sizeof(car)); memset(&out,0,sizeof(out)); incident=5;
    test_put_s16(car,0x06,0x85); test_put_s16(car,0x578,2); car[0x7e]=0; car[0x21]=1; test_put_s16(car,0x1e,4);
    in.session_mode=5; gpm2_msvc_srand(&rng,1000);
    CHECK(gpm2_race_pit_exit_tail(car,&in,&rng,&out)==1);
    CHECK(out.retired==1 && test_s16_at(car,0x06)==0x82 && incident==2);
}

static void test_wave15_pit_arrival_check(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t team_busy;
    uint8_t incident;
    gpm2_race_pit_arrival_in_t in;
    gpm2_race_pit_arrival_out_t out;
    gpm2_rng_t rng;
    memset(&in,0,sizeof(in)); in.session_mode=5; in.pitbox_position=10;
    team_busy=0; incident=0; in.team_busy=&team_busy; in.incident_byte=&incident;

    memset(car,0,sizeof(car)); memset(&out,0,sizeof(out));
    test_put_s16(car,0x06,0x84); test_put_s16(car,0x578,10); test_put_s16(car,0x506,8);
    gpm2_msvc_srand(&rng,1000);
    CHECK(gpm2_race_pit_arrival_check(car,&in,&rng,&out)==1);
    CHECK(out.lap_events==1 && out.accepted_service==1);
    CHECK(team_busy==1 && test_s16_at(car,0x06)==0x85);
    CHECK(test_s16_at(car,0x64)==0 && out.rand_calls==1);

    {
        gpm2_race_ai_service_in_t ai;
        memset(&ai,0,sizeof(ai)); ai.session_mode=5; ai.race_fuel=40; ai.stop_duration=25; ai.converted_counter=88;
        in.ai_service=&ai; in.lateral_delta=4;
        memset(car,0,sizeof(car)); memset(&out,0,sizeof(out)); team_busy=0;
        test_put_s16(car,0x06,0x84); test_put_s16(car,0x578,10); test_put_s16(car,0x00,100); test_put_s16(car,0x02,100);
        test_put_s16(car,0x0a,6); car[0x7e]=10;
        gpm2_msvc_srand(&rng,1000);
        CHECK(gpm2_race_pit_arrival_check(car,&in,&rng,&out)==1);
        CHECK(out.positioned==1 && out.ai_service_applied==1);
        CHECK(test_s16_at(car,0x508)==test_s16_at(car,0x00));
        CHECK(test_s16_at(car,0x50a)==test_s16_at(car,0x02));
        CHECK(test_s16_at(car,0x64)==88 && car[0x7e]==40 && test_s16_at(car,0x512)==25);
        in.ai_service=0;
    }


    {
        gpm2_race_player_arrival_in_t player_branch;
        uint8_t team_control;
        memset(&player_branch,0,sizeof(player_branch)); team_control=1; player_branch.team_control=&team_control;
        in.player_controlled=1; in.player_arrival=&player_branch; in.lateral_delta=4;
        memset(car,0,sizeof(car)); memset(&out,0,sizeof(out)); team_busy=0;
        test_put_s16(car,0x06,0x84); test_put_s16(car,0x578,10);
        gpm2_msvc_srand(&rng,1000);
        CHECK(gpm2_race_pit_arrival_check(car,&in,&rng,&out)==1);
        CHECK(out.player_branch_applied==1 && out.ai_service_applied==0);
        CHECK(test_s16_at(car,0x64)==0x96 && test_s16_at(car,0x06)==0x85);
        CHECK(out.rand_calls==1);
        in.player_controlled=0; in.player_arrival=0;
    }

    memset(car,0,sizeof(car)); memset(&out,0,sizeof(out)); team_busy=1;
    test_put_s16(car,0x06,0x84); test_put_s16(car,0x578,10); test_put_s16(car,0x506,8); test_put_s16(car,0x1a,2);
    gpm2_msvc_srand(&rng,1000);
    CHECK(gpm2_race_pit_arrival_check(car,&in,&rng,&out)==2);
    CHECK(out.occupied_wait==1);
    CHECK(team_busy==0 && test_s16_at(car,0x1a)==-1 && test_s16_at(car,0x506)==0);

    memset(car,0,sizeof(car)); memset(&out,0,sizeof(out)); team_busy=0; incident=0;
    test_put_s16(car,0x06,0x84); test_put_s16(car,0x578,10); test_put_s16(car,0x78,2);
    gpm2_msvc_srand(&rng,1000);
    CHECK(gpm2_race_pit_arrival_check(car,&in,&rng,&out)==3);
    CHECK(out.retired==1);
    CHECK(test_s16_at(car,0x06)==0x82 && incident==13);

    memset(car,0,sizeof(car)); memset(&out,0,sizeof(out));
    test_put_s16(car,0x06,0x84); test_put_s16(car,0x578,9);
    CHECK(gpm2_race_pit_arrival_check(car,&in,&rng,&out)==0);

    in.session_mode=2; in.lateral_delta=0;
    memset(car,0,sizeof(car)); memset(&out,0,sizeof(out)); team_busy=0;
    test_put_s16(car,0x06,0x84); test_put_s16(car,0x578,10);
    test_put_s16(car,0x00,100); test_put_s16(car,0x02,100); test_put_s16(car,0x0a,6);
    CHECK(gpm2_race_pit_arrival_check(car,&in,&rng,&out)==4);
    CHECK(out.positioned==1);
    CHECK(test_s16_at(car,0x508)==test_s16_at(car,0x00));
    CHECK(test_s16_at(car,0x50a)==test_s16_at(car,0x02));

    {
        gpm2_race_player_arrival_in_t player_branch;
        uint8_t team_control;
        memset(&player_branch,0,sizeof(player_branch)); team_control=1; player_branch.team_control=&team_control;
        in.player_controlled=1; in.player_arrival=&player_branch;
        memset(car,0,sizeof(car)); memset(&out,0,sizeof(out)); team_busy=0;
        test_put_s16(car,0x06,0x84); test_put_s16(car,0x578,10);
        CHECK(gpm2_race_pit_arrival_check(car,&in,&rng,&out)==4);
        CHECK(out.player_branch_applied==1 && out.ai_service_applied==0);
        CHECK(test_s16_at(car,0x64)==0x96);
        in.player_controlled=0; in.player_arrival=0;
    }
}

static void test_wave15_pit_state_dispatch(void) {
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_pitlane_row_t rows[3];
    uint8_t team_busy;
    uint8_t incident;
    gpm2_race_pitlane_movement_in_t move_in;
    gpm2_race_pit_service_in_t service_in;
    gpm2_race_pit_arrival_in_t arrival_in;
    gpm2_race_pit_exit_in_t exit_in;
    gpm2_race_normal_tick_in_t normal_in;
    gpm2_track_t exit_track;
    gpm2_race_state_tick_out_t out;
    gpm2_rng_t rng;
    memset(cars,0,sizeof(cars)); memset(rows,0,sizeof(rows));
    rows[1].x=50; rows[1].y=60; rows[1].heading=7;
    memset(&exit_track,0,sizeof(exit_track));
    exit_track.trd_row_count = 5;
    exit_track.trd_rows[3].x = 50;
    exit_track.trd_rows[3].y = 60;
    memset(&exit_in,0,sizeof(exit_in)); exit_in.rows=rows; exit_in.row_count=3; exit_in.pitlane_len=2;
    exit_in.track=&exit_track; exit_in.session_mode=5; exit_in.incident_byte=&incident; exit_in.track_scalar=100;
    memset(&move_in,0,sizeof(move_in)); move_in.rows=rows; move_in.row_count=3; move_in.pitlane_len=40;
    memset(&service_in,0,sizeof(service_in)); service_in.rows=rows; service_in.row_count=3;
    team_busy=1; incident=0; service_in.team_busy=&team_busy; service_in.incident_byte=&incident; service_in.session_mode=5;
    memset(&arrival_in,0,sizeof(arrival_in)); arrival_in.session_mode=5; arrival_in.pitbox_position=1;
    arrival_in.team_busy=&team_busy; arrival_in.incident_byte=&incident;
    memset(&normal_in,0,sizeof(normal_in)); normal_in.pitlane_movement=&move_in; normal_in.pit_service=&service_in; normal_in.pit_arrival=&arrival_in; normal_in.pit_exit=&exit_in;
    test_put_s16(cars[0],0x06,0x85); test_put_s16(cars[0],0x64,1);
    cars[0][0x7e]=5;
    gpm2_msvc_srand(&rng,1000);
    memset(&out,0,sizeof(out));
    CHECK(gpm2_race_car_state_tick(cars,0,0,0,0,0,&normal_in,&rng,&out)==4);
    CHECK(out.action==GPM2_RACE_STATE_TICK_PIT);
    CHECK(out.pit_service.released==1);
    CHECK(test_s16_at(cars[0],0x64)==0);

    memset(cars,0,sizeof(cars)); memset(&out,0,sizeof(out)); team_busy=0; incident=0;
    test_put_s16(cars[0],0x06,0x84); test_put_s16(cars[0],0x57a,18);
    gpm2_msvc_srand(&rng,1000);
    CHECK(gpm2_race_car_state_tick(cars,0,0,0,0,0,&normal_in,&rng,&out)==4);
    CHECK(out.pit_arrival.accepted_service==1);
    CHECK(test_s16_at(cars[0],0x06)==0x85);

    memset(cars,0,sizeof(cars)); memset(&out,0,sizeof(out)); team_busy=0; incident=5;
    test_put_s16(cars[0],0x06,0x85); test_put_s16(cars[0],0x57a,189); cars[0][0x7e]=5; cars[0][0x21]=1;
    gpm2_msvc_srand(&rng,1000);
    CHECK(gpm2_race_car_state_tick(cars,0,0,0,0,0,&normal_in,&rng,&out)==4);
    CHECK(out.pit_exit.exited==1);
    CHECK(test_s16_at(cars[0],0x06)==8);

    memset(cars,0,sizeof(cars)); memset(&out,0,sizeof(out)); team_busy=1; incident=0;
    test_put_s16(cars[0],0x06,0x85); test_put_s16(cars[0],0x57a,189); test_put_s16(cars[0],0x578,2); test_put_s16(cars[0],0x64,2); cars[0][0x7e]=5;
    gpm2_msvc_srand(&rng,1000);
    CHECK(gpm2_race_car_state_tick(cars,0,0,0,0,0,&normal_in,&rng,&out)==4);
    CHECK(test_s16_at(cars[0],0x64)==1);
    CHECK(out.pit_exit.exited==0);
}

static void test_race_state_tick_session_jitter_after_rollover(void) {
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_normal_tick_in_t in;
    gpm2_race_state_tick_out_t out;
    gpm2_rng_t rng;

    memset(cars,0,sizeof(cars));
    memset(&in,0,sizeof(in));
    memset(&out,0,sizeof(out));
    test_put_s16(cars[0],0x06,0x83);
    test_put_s16(cars[0],0x4e8,1000);
    in.lap_clock_enabled=1;
    in.lap_clock_session_mode=4;
    gpm2_msvc_srand(&rng,100u);

    CHECK(gpm2_race_car_state_tick(cars,0,0,0,0,0,&in,&rng,&out)==2);
    CHECK(out.session_timer_applied==1 && out.session_timer.jitter==1);
    CHECK(test_s16_at(cars[0],0x4e8)==1);
    CHECK(test_s16_at(cars[0],0x4e6)==1);
    CHECK(test_s16_at(cars[0],0x4f0)==101);
}

static void test_race_state8c_timeout_step(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t teams[0xe78*2];
    uint8_t incident;
    gpm2_race_state8c_in_t in;
    gpm2_race_state8c_out_t out;
    gpm2_rng_t rng;

    gpm2_msvc_srand(&rng,1u);
    memset(car,0,sizeof(car));
    memset(teams,0,sizeof(teams));
    memset(&in,0,sizeof(in));
    incident=0;
    test_put_s16(car,0x06,0x8c);
    test_put_s16(car,0x62,9);
    test_put_s16(car,0x24,1);
    in.incident_byte=&incident;
    in.team_records=teams;
    in.car_check_result=1;
    in.car_index=3;
    in.session_mode=5;
    CHECK(gpm2_race_state8c_timeout_step(car,&in,&rng,&out)==2);
    CHECK(out.counter_before==9 && out.counter_after==10 && out.timeout==1);
    CHECK(test_s16_at(car,0x06)==0x82 && incident==0x0c);
    CHECK(teams[0xe78+0xdd]==1 && out.team_record_writes==1);
    CHECK(out.unrecovered_tail==1);

    memset(car,0,sizeof(car));
    incident=7;
    test_put_s16(car,0x06,0x8c);
    test_put_s16(car,0x62,8);
    CHECK(gpm2_race_state8c_timeout_step(car,&in,&rng,&out)==1);
    CHECK(out.timeout==0 && test_s16_at(car,0x62)==9 && test_s16_at(car,0x06)==0x8c);
    CHECK(incident==7);
}

static void test_race_mode4_predispatch_maneuver(void) {
    static uint8_t tilemap[GPM2_RACE_TILEMAP_BYTES];
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t c8,c6,c7;
    gpm2_race_mode4_predispatch_in_t in;
    gpm2_race_mode4_predispatch_out_t out;
    gpm2_rng_t rng;

    memset(tilemap,0x60,sizeof(tilemap));
    memset(car,0,sizeof(car));
    memset(&in,0,sizeof(in));
    c8=c6=c7=0;
    test_put_s16(car,0x06,8);
    test_put_s16(car,0x04,701);
    test_put_s16(car,0x1a,1);
    test_put_s16(car,0x00,100);
    test_put_s16(car,0x02,100);
    test_put_s16(car,0x0a,0);
    in.message_c8=&c8; in.message_c6=&c6; in.message_c7=&c7;
    in.tilemap=tilemap;
    gpm2_msvc_srand(&rng,920u);

    CHECK(gpm2_race_mode4_predispatch(car,&in,&rng,&out)==1);
    CHECK(out.notification_rolls==0);
    CHECK(out.maneuver_rolls==1 && out.maneuver_roll==1 && out.maneuver==1);
    CHECK(out.maneuver_delta==4);
    CHECK(test_s16_at(car,0x6c)==0x73);
    CHECK(out.commentary8_rolls==1 && out.commentary8_roll==0 && out.commentary8_events==1);
    CHECK(c6==1 && c7==0 && out.commentary10_rolls==0);
}

static void test_race_driver_name_table_select(void) {
    int32_t index,stride;
    CHECK(gpm2_race_driver_name_table_select(3,&index,&stride)==0 && index==3 && stride==21);
    CHECK(gpm2_race_driver_name_table_select((int8_t)-4,&index,&stride)==1 && index==3 && stride==20);
    CHECK(gpm2_race_driver_name_table_select(0x50,&index,&stride)==1 && index==0xaf && stride==20);
}

static void test_race_driver_name_resolve_and_message_format(void) {
    uint8_t drivers[174*3];
    uint8_t normal_names[21*8];
    uint8_t special_names[20*8];
    gpm2_race_driver_name_t name;
    char message[64];

    memset(drivers,0,sizeof(drivers));
    memset(normal_names,0,sizeof(normal_names));
    memset(special_names,0,sizeof(special_names));
    memcpy(normal_names+3*21,"Normal",7);
    memcpy(special_names+3*20,"Special",8);
    drivers[2*174]=3;
    CHECK(gpm2_race_driver_name_resolve(drivers,2,normal_names,special_names,&name)==0);
    CHECK(name.table==0 && name.index==3 && name.stride==21 && name.offset==63);
    CHECK(name.driver_record_offset==2*174 && strcmp((const char *)name.name,"Normal")==0);

    drivers[174]=(uint8_t)-4;
    CHECK(gpm2_race_driver_name_resolve(drivers,1,normal_names,special_names,&name)==1);
    CHECK(name.table==1 && name.index==3 && name.stride==20 && name.offset==60);
    CHECK(strcmp((const char *)name.name,"Special")==0);

    CHECK(gpm2_race_format_driver_message(message,sizeof(message),"%s<SUFFIX>",name.name)==15);
    CHECK(strcmp(message,"Special<SUFFIX>")==0);
}

static void test_race_radio_name_and_car_number_helpers(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t team_numbers[4]={10,11,12,13};
    char name[]="First Middle Last";
    char single[]="Single";

    CHECK(strcmp(gpm2_race_driver_surname(name),"Last")==0);
    CHECK(gpm2_race_driver_surname(single)==single);

    memset(cars,0,sizeof(cars));
    cars[5][0x26]=3;
    cars[4][0x514]=9;
    CHECK(gpm2_race_car_number(cars,5,team_numbers)==11);
    cars[4][0x514]=7;
    cars[3][0x514]=9;
    CHECK(gpm2_race_car_number(cars,5,team_numbers)==10);
    cars[3][0x514]=7;
    CHECK(gpm2_race_car_number(cars,5,team_numbers)==13);
    cars[5][0x26]=1;
    CHECK(gpm2_race_car_number(cars,5,team_numbers)==11);
}

static void test_race_ordering_message_info(void) {
    gpm2_race_ordering_message_info_t info;

    CHECK(gpm2_race_ordering_message_info(0x67,2,&info)==1);
    CHECK(info.initial_gate_passed==1 && info.prefix_candidate==1);
    CHECK(info.in_message_switch==1 && info.resource_id==0x230e);
    CHECK(info.parameter_form==GPM2_RACE_ORDERING_PARAM_SURNAME && info.appends_log==1);

    CHECK(gpm2_race_ordering_message_info(0x68,2,&info)==1);
    CHECK(info.initial_gate_passed==1 && info.prefix_candidate==0 && info.resource_id==0x230f);

    CHECK(gpm2_race_ordering_message_info(0x65,2,&info)==1);
    CHECK(info.initial_gate_passed==0 && info.resource_id==0x230b);
    CHECK(info.parameter_form==GPM2_RACE_ORDERING_PARAM_NUMBER);
    CHECK(gpm2_race_ordering_message_info(0x65,5,&info)==1);
    CHECK(info.initial_gate_passed==1);

    CHECK(gpm2_race_ordering_message_info(0x6b,2,&info)==1);
    CHECK(info.initial_gate_passed==0 && info.resource_id==0x230f);
    CHECK(gpm2_race_ordering_message_info(0x6b,5,&info)==1);
    CHECK(info.initial_gate_passed==1 && info.resource_id==0x230f);

    CHECK(gpm2_race_ordering_message_info(0x6d,5,&info)==1);
    CHECK(info.in_message_switch==1 && info.appends_log==0 && info.resource_id==0);
    CHECK(gpm2_race_ordering_message_info(0x71,5,&info)==1);
    CHECK(info.prefix_candidate==1 && info.resource_id==0x2318);
    CHECK(info.parameter_form==GPM2_RACE_ORDERING_PARAM_SURNAME);
    CHECK(gpm2_race_ordering_message_info(0x73,5,&info)==1);
    CHECK(info.resource_id==0x230d && info.parameter_form==GPM2_RACE_ORDERING_PARAM_NONE);
    CHECK(gpm2_race_ordering_message_info(0x74,5,&info)==1);
    CHECK(info.resource_id==0x231a && info.parameter_form==GPM2_RACE_ORDERING_PARAM_NUMBER_AND_TEXT);
    CHECK(gpm2_race_ordering_message_info(0x79,5,&info)==1);
    CHECK(info.resource_id==0x2748 && info.parameter_form==GPM2_RACE_ORDERING_PARAM_NUMBER);
    CHECK(gpm2_race_ordering_message_info(0x64,5,&info)==1);
    CHECK(info.in_message_switch==0 && info.appends_log==0);
    CHECK(gpm2_race_ordering_message_info(0x7a,5,&info)==1);
    CHECK(info.in_message_switch==0 && info.appends_log==0);

    {
        static const int32_t kinds[21]={
            0x65,0x66,0x67,0x68,0x69,0x6a,0x6b,0x6c,0x6d,0x6e,0x6f,
            0x70,0x71,0x72,0x73,0x74,0x75,0x76,0x77,0x78,0x79
        };
        static const int32_t resources[21]={
            0x230b,0x230c,0x230e,0x230f,0x2310,0x2311,0x230f,0x2313,0,0,0x2314,
            0x2317,0x2318,0x2319,0x230d,0x231a,0x25e8,0x26bb,0x26ba,0x2747,0x2748
        };
        static const int32_t forms[21]={
            1,1,2,2,2,2,2,2,0,0,2,
            1,2,1,0,3,1,1,1,1,1
        };
        int32_t i;
        for (i=0;i<21;i++) {
            CHECK(gpm2_race_ordering_message_info(kinds[i],5,&info)==1);
            CHECK(info.in_message_switch==1 && info.resource_id==resources[i]);
            CHECK(info.parameter_form==forms[i]);
            CHECK(info.appends_log==(kinds[i]!=0x6d && kinds[i]!=0x6e));
        }
    }
}

static void test_race_radio_trouble_prefix_step(void) {
    uint8_t reason;
    uint8_t sent;
    gpm2_race_radio_prefix_in_t in;
    gpm2_race_radio_prefix_out_t out;

    memset(&in,0,sizeof(in));
    in.session_mode=2;
    in.team_flag=1;
    in.fia_word=0;
    reason=0; sent=0;
    CHECK(gpm2_race_radio_trouble_prefix_step(&reason,&sent,&in,&out)==1);
    CHECK(out.entered==1 && out.format_events==1 && out.reason_append_events==1);
    CHECK(out.fia_popup_events==1 && out.reason_code_writes==1 && out.prefix_sent_writes==1);
    CHECK(out.reason_resource_id==0x2324);
    CHECK(reason==1 && sent==1);

    reason=2; sent=0;
    CHECK(gpm2_race_radio_trouble_prefix_step(&reason,&sent,&in,&out)==1);
    CHECK(out.entered==1 && out.fia_popup_events==0 && out.reason_code_writes==0);
    CHECK(out.reason_resource_id==0x2325);
    CHECK(reason==2 && sent==1);

    reason=0; sent=0; in.session_mode=5;
    CHECK(gpm2_race_radio_trouble_prefix_step(&reason,&sent,&in,&out)==1);
    CHECK(out.entered==0 && reason==0 && sent==0);

    in.session_mode=2; in.team_flag=0;
    CHECK(gpm2_race_radio_trouble_prefix_step(&reason,&sent,&in,&out)==1);
    CHECK(out.entered==0 && reason==0 && sent==0);
}

static void test_race_radio_reason_resource(void) {
    static const int32_t first_resources[17]={
        0x2324,0x2325,0x2328,0x2329,0x232a,0x232b,0x232c,0x232d,0x232e,
        0x2357,0x2326,0x2327,0x232f,0x2330,0x2331,0x2332,0x276e
    };
    uint8_t buffer[64];
    int32_t i;

    for (i=0;i<17;i++) {
        CHECK(gpm2_race_radio_reason_resource(i+1)==first_resources[i]);
    }
    for (i=0x12;i<=0x45;i++) {
        CHECK(gpm2_race_radio_reason_resource(i)==0x2332);
    }
    CHECK(gpm2_race_radio_reason_resource(0x46)==0x2408);
    CHECK(gpm2_race_radio_reason_resource(0)==0x2332);
    CHECK(gpm2_race_radio_reason_resource(0x47)==0x2332);
    CHECK(gpm2_race_radio_reason_resource(-1)==0x2332);

    memset(buffer,0,sizeof(buffer));
    memcpy(buffer,"Base",5);
    CHECK(gpm2_race_radio_reason_append(buffer+4,"<Reason>")==1);
    CHECK(strcmp((const char *)buffer,"Base<Reason>")==0);
}

static void test_race_ordering_message_compose(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t drivers[174*2];
    uint8_t normal_names[21*4];
    uint8_t special_names[20*4];
    uint8_t team_numbers[4]={11,12,13,14};
    uint8_t log[GPM2_RACE_RADIO_LOG_SLOT_SIZE*GPM2_RACE_RADIO_LOG_SLOTS];
    uint8_t fia_packet[64];
    uint8_t redraw_control;
    char redraw_text[96];
    int16_t position;
    uint8_t reason;
    uint8_t sent;
    gpm2_race_ordering_message_in_t in;
    gpm2_race_ordering_message_out_t out;

    memset(cars,0,sizeof(cars));
    memset(drivers,0,sizeof(drivers));
    memset(normal_names,0,sizeof(normal_names));
    memset(special_names,0,sizeof(special_names));
    memset(&in,0,sizeof(in));
    memset(log,0,sizeof(log));
    memset(fia_packet,0,sizeof(fia_packet));
    memset(redraw_text,0,sizeof(redraw_text));
    redraw_control=0;
    position=0;
    reason=0;
    sent=0;
    cars[3][0x26]=1;
    test_put_s16(cars[3],0x22,1);
    drivers[174]=2;
    memcpy(normal_names+2*21,"First Surname",14);
    in.cars_flat=(const uint8_t *)cars;
    in.team_car_numbers=team_numbers;
    in.driver_records=drivers;
    in.normal_driver_names=normal_names;
    in.special_driver_names=special_names;
    in.reason_code=&reason;
    in.prefix_sent=&sent;
    in.team_flag=1;
    in.session_mode=2;
    in.fia_word=0;
    in.prefix_format="%s<PREFIX>";
    in.reason_text="<REASON>";
    in.message_format="%s<RADIO67>";
    in.radio_log=log;
    in.radio_position_word=&position;
    in.fia_display_context=0x1234;
    in.fia_resource_2404="FIA";
    in.fia_network_state_57b2ee=1;
    in.fia_packet=fia_packet;
    in.fia_packet_capacity=sizeof(fia_packet);
    in.redraw_enabled=1;
    in.redraw.enable_word=1;
    in.redraw.control_byte=&redraw_control;
    in.redraw.network.state_57b2ee=1;
    in.redraw.text_output=(uint8_t *)redraw_text;
    in.redraw.text_output_capacity=sizeof(redraw_text);
    in.redraw.redraw.screen_pointer=0x481250;
    in.redraw.redraw.draw_mode_byte=0x0b;
    in.redraw.redraw.session_mode=2;

    CHECK(gpm2_race_ordering_message(3,0x67,0,&in,&out)==1);
    CHECK(out.initial_gate_passed==1 && out.prefix_candidate==1);
    CHECK(out.car_number==12 && out.driver_index==1);
    CHECK(out.prefix_entered==1 && out.reason_resource_id==0x2324);
    CHECK(out.fia_popup_events==1 && out.prefix_sent_writes==1);
    CHECK(out.fia_network_send_events==1 && out.fia_local_display_events==1);
    CHECK(out.fia_packet_length==30);
    CHECK(fia_packet[0]==0 && fia_packet[1]==0);
    CHECK(memcmp(fia_packet+2,"Surname<PREFIX><REASON>",24)==0);
    CHECK(memcmp(fia_packet+26,"FIA",4)==0);
    CHECK(reason==1 && sent==1);
    CHECK(out.message_format_events==1 && out.message_bytes==16);
    CHECK(out.log_append_events==1 && out.redraw_row==9 && position==9);
    CHECK(out.redraw_step_invocations==1 && out.redraw_network_send_events==1);
    CHECK(out.redraw_clear_events==1 && redraw_control==0x0b);
    CHECK(strcmp(redraw_text,"Surname<RADIO67>")==0);
    CHECK(strcmp((const char *)log+9*GPM2_RACE_RADIO_LOG_SLOT_SIZE,"Surname<RADIO67>")==0);

    memset(log,0,sizeof(log));
    position=0;
    in.session_mode=5;
    in.message_format="%s<RADIO71>";
    CHECK(gpm2_race_ordering_message(3,0x71,0,&in,&out)==1);
    CHECK(out.prefix_entered==0 && out.fia_popup_events==0);
    CHECK(out.message_format_events==1 && out.message_bytes==16);
    CHECK(strcmp((const char *)log+9*GPM2_RACE_RADIO_LOG_SLOT_SIZE,"Surname<RADIO71>")==0);

    memset(log,0,sizeof(log));
    position=0;
    in.session_mode=5;
    in.message_format="%d<NUM>";
    CHECK(gpm2_race_ordering_message(3,0x65,0,&in,&out)==1);
    CHECK(out.parameter_form==GPM2_RACE_ORDERING_PARAM_NUMBER);
    CHECK(out.message_format_events==1 && out.message_bytes==7);
    CHECK(strcmp((const char *)log+9*GPM2_RACE_RADIO_LOG_SLOT_SIZE,"12<NUM>")==0);

    memset(log,0,sizeof(log));
    position=0;
    {
        static const char *component_names[28]={0};
        component_names[2]="Part";
        in.message_format="%d|%s";
        in.component_names=component_names;
        CHECK(gpm2_race_ordering_message(3,0x74,2,&in,&out)==1);
    }
    CHECK(out.parameter_form==GPM2_RACE_ORDERING_PARAM_NUMBER_AND_TEXT);
    CHECK(out.message_format_events==1 && out.message_bytes==7);
    CHECK(strcmp((const char *)log+9*GPM2_RACE_RADIO_LOG_SLOT_SIZE,"12|Part")==0);
}

static void test_race_fia_network_packet(void) {
    uint8_t packet[64];
    gpm2_race_fia_network_in_t in;
    gpm2_race_fia_network_out_t out;

    memset(packet,0xff,sizeof(packet));
    memset(&in,0,sizeof(in));
    in.state_57b2ee=1;
    CHECK(gpm2_race_fia_network_packet(0,0xfe,"abc","de",0,
                                       packet,sizeof(packet),&in,&out)==1);
    CHECK(out.gate_passed==1 && out.send_events==1);
    CHECK(out.type_code==0xfe && out.message_code==0x34);
    CHECK(out.packet_length==9);
    CHECK(packet[0]==0 && packet[1]==0);
    CHECK(memcmp(packet+2,"abc",4)==0);
    CHECK(memcmp(packet+6,"de",3)==0);

    memset(packet,0xff,sizeof(packet));
    in.state_57b2e6=1;
    CHECK(gpm2_race_fia_network_packet(1,0xfe,"abc","de",2,
                                       packet,sizeof(packet),&in,&out)==1);
    CHECK(out.gate_passed==0 && out.send_events==0 && out.packet_length==0);
    CHECK(packet[0]==0xff);

    in.state_57b2e6=0;
    in.network_flags=8;
    CHECK(gpm2_race_fia_network_packet(1,0xfe,"abc","de",2,
                                       packet,sizeof(packet),&in,&out)==1);
    CHECK(out.gate_passed==0 && out.send_events==0);
    in.network_flags=0;
    CHECK(gpm2_race_fia_network_packet(1,0xfe,"abc","de",2,
                                       packet,8,&in,&out)==-2);
}

static void test_race_fia_message_step(void) {
    uint8_t packet[64];
    gpm2_race_fia_message_in_t in;
    gpm2_race_fia_message_out_t out;

    memset(packet,0,sizeof(packet));
    memset(&in,0,sizeof(in));
    in.network.state_57b2ee=1;
    in.packet=packet;
    in.packet_capacity=sizeof(packet);
    CHECK(gpm2_race_fia_message_step(0x1234,"prefix","reason",0x120,&in,&out)==1);
    CHECK(out.network_send_events==1 && out.local_display_events==1);
    CHECK(out.network_type_code==0xfe && out.packet_trailing_byte==0x20);
    CHECK(out.packet_length==16);
    CHECK(packet[0]==0 && packet[1]==0x20);
    CHECK(memcmp(packet+2,"prefix",7)==0);
    CHECK(memcmp(packet+9,"reason",7)==0);

    in.network.state_57b2ee=0;
    CHECK(gpm2_race_fia_message_step(0x1234,"prefix","reason",0,&in,&out)==1);
    CHECK(out.network_send_events==0 && out.local_display_events==1);
}

static void test_race_radio_redraw_text(void) {
    gpm2_race_radio_redraw_text_in_t in;
    gpm2_race_radio_redraw_text_out_t out;

    memset(&in,0,sizeof(in));
    in.screen_pointer=0x481250;
    in.draw_mode_byte=0x0b;
    in.session_mode=2;
    CHECK(gpm2_race_radio_redraw_text("text",&in,&out)==1);
    CHECK(out.gate_passed==1 && out.clear_events==1);
    CHECK(out.mode2_display_events==1 && out.text_draw_events==1 && out.final_draw_events==1);

    in.screen_pointer=0;
    CHECK(gpm2_race_radio_redraw_text("text",&in,&out)==1);
    CHECK(out.gate_passed==0 && out.clear_events==0 && out.text_draw_events==0);
}

static void test_race_radio_redraw_step(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t team_numbers[4]={12,13,14,15};
    uint8_t log[GPM2_RACE_RADIO_LOG_SLOT_SIZE*GPM2_RACE_RADIO_LOG_SLOTS];
    uint8_t control;
    char text[96];
    gpm2_race_radio_redraw_in_t in;
    gpm2_race_radio_redraw_out_t out;

    memset(cars,0,sizeof(cars));
    memset(log,0,sizeof(log));
    memset(&in,0,sizeof(in));
    memset(text,0,sizeof(text));
    control=0;
    memcpy(log+2*GPM2_RACE_RADIO_LOG_SLOT_SIZE,"Row text",9);
    in.enable_word=1;
    in.control_byte=&control;
    in.number_car_index=3;
    in.cars_flat=(const uint8_t *)cars;
    in.team_car_numbers=team_numbers;
    in.resource_text="Rain";
    in.radio_log=log;
    in.network.state_57b2ee=1;
    in.text_output=(uint8_t *)text;
    in.text_output_capacity=sizeof(text);
    in.redraw.screen_pointer=0x481250;
    in.redraw.draw_mode_byte=0x0b;
    in.redraw.session_mode=2;

    CHECK(gpm2_race_radio_redraw_step(0,2,&in,&out)==1);
    CHECK(out.active==1 && out.control_byte_writes==1 && control==0x0b);
    CHECK(out.row_copy_events==1 && out.text_bytes==8);
    CHECK(strcmp(text,"Row text")==0);
    CHECK(out.network_send_events==1 && out.network_packet_length==9);
    CHECK(out.network_message_code==0x36 && out.network_type_code==2 && out.network_subtype_code==0xfd);
    CHECK(out.redraw_invocations==1 && out.clear_events==1 && out.mode2_display_events==1);

    memset(text,0,sizeof(text));
    CHECK(gpm2_race_radio_redraw_step(1,0x230b,&in,&out)==1);
    CHECK(out.resource_format_events==1 && out.car_number==12 && out.text_bytes==8);
    CHECK(strcmp(text,"12: Rain")==0);

    in.enable_word=0;
    control=0;
    CHECK(gpm2_race_radio_redraw_step(0,2,&in,&out)==1);
    CHECK(out.active==0 && out.control_byte_writes==0 && out.redraw_invocations==0);
    CHECK(control==0);
}

static void test_race_radio_log_append(void) {
    uint8_t log[151*11];
    int16_t position;
    gpm2_race_radio_log_out_t out;
    gpm2_race_radio_redraw_in_t redraw;
    uint8_t redraw_control;
    char redraw_text[96];
    int32_t i;
    static const char rows[11][6]={
        "Row0","Row1","Row2","Row3","Row4","Row5","Row6","Row7","Row8","Row9","Row10"
    };

    memset(log,0,sizeof(log));
    for (i=0;i<11;i++) {
        memcpy(log+i*151,rows[i],strlen(rows[i])+1);
    }
    position=0;
    CHECK(gpm2_race_radio_log_append(log,"New",&position,&out,0)==1);
    CHECK(out.shifted_rows==10 && out.appended==1);
    CHECK(out.redraw_events==1 && out.redraw_row==9 && position==9);
    CHECK(strcmp((char *)log+0*151,"Row1")==0);
    CHECK(strcmp((char *)log+8*151,"Row9")==0);
    CHECK(strcmp((char *)log+9*151,"New")==0);

    memset(&redraw,0,sizeof(redraw));
    memset(redraw_text,0,sizeof(redraw_text));
    redraw_control=0;
    redraw.enable_word=1;
    redraw.control_byte=&redraw_control;
    redraw.radio_log=log;
    redraw.network.state_57b2ee=1;
    redraw.text_output=(uint8_t *)redraw_text;
    redraw.text_output_capacity=sizeof(redraw_text);
    redraw.redraw.screen_pointer=0x481250;
    redraw.redraw.draw_mode_byte=0x0b;
    redraw.redraw.session_mode=2;
    position=0;
    CHECK(gpm2_race_radio_log_append(log,"Next",&position,&out,&redraw)==1);
    CHECK(out.redraw_events==1 && out.redraw_step_invocations==1);
    CHECK(out.redraw_network_send_events==1 && out.redraw_network_packet_length==5);
    CHECK(out.redraw_clear_events==1 && out.redraw_mode2_display_events==1);
    CHECK(redraw_control==0x0b && strcmp(redraw_text,"Next")==0);
}

static void test_race_driver_value_adjustment_projection(void) {
    int16_t selectors[8];
    static uint8_t adjustments[2048];
    memset(selectors,0,sizeof(selectors));
    memset(adjustments,0,sizeof(adjustments));
    selectors[2]=3;
    adjustments[3*148]=49;
    CHECK(gpm2_race_driver_value_adjustment(selectors,2,adjustments)==49);
    CHECK(gpm2_race_scaled_skill_value(40,49)==20);
}

static void test_race_frame_pre_scan_index_writes(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    int16_t order[GPM2_RACE_GRID_SLOTS];
    uint8_t visited[GPM2_RACE_CAR_COUNT];
    gpm2_race_frame_tick_in_t in;
    gpm2_race_frame_tick_out_t out;
    gpm2_rng_t rng;
    memset(cars,0,sizeof(cars));
    memset(order,0xff,sizeof(order));
    memset(visited,0,sizeof(visited));
    memset(&in,0,sizeof(in));
    for (out.pre_scan_index_writes=0; out.pre_scan_index_writes<GPM2_RACE_CAR_COUNT; out.pre_scan_index_writes++) {
        test_put_s16(cars[out.pre_scan_index_writes],0x06,0x82);
    }
    in.order_words=order; in.visited_bytes=visited; in.pre_scan_stale_car_index=3;
    gpm2_msvc_srand(&rng,1u);
    (void)gpm2_race_frame_tick(cars,4,2,&in,&rng,&out);
    CHECK(out.pre_scan_index_writes==4 && test_s16_at(cars[3],0x0c)==3);

    {
        uint8_t stage=0;
        uint32_t clear=9;
        uint8_t drivers[40 * 174];
        int32_t safety_counter=0;
        int32_t safety_last=0;
        memset(&in,0,sizeof(in)); memset(&out,0,sizeof(out));
        memset(visited,0,sizeof(visited));
        in.order_words=order; in.visited_bytes=visited;
        in.active_car_count=6; in.safety_stage_byte=&stage; in.safety_clear_dword=&clear;
        in.safety_counter_dword=&safety_counter; in.safety_last_car_dword=&safety_last;
        memset(drivers,0,sizeof(drivers)); in.driver_records=drivers;
        gpm2_msvc_srand(&rng,18u);
        (void)gpm2_race_frame_tick(cars,4,5,&in,&rng,&out);
        CHECK(out.safety_random_rolls==1 && out.safety_stage_writes==1);
        CHECK(stage==1 && clear==0 && out.safety_helper_calls==0);
        memset(&out,0,sizeof(out)); memset(visited,0,sizeof(visited));
        (void)gpm2_race_frame_tick(cars,4,5,&in,&rng,&out);
        CHECK(out.safety_random_rolls==0 && out.safety_helper_calls==1);
        CHECK(out.safety_car_steps==1 && out.safety_car_terminal_writes==1);
        CHECK(safety_counter==3 && stage==2);
    }
}

static void test_race_replacement_seat_scan(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t replacement[4096];
    gpm2_race_replacement_scan_out_t out;
    int32_t base;
    int32_t offset;

    memset(cars,0,sizeof(cars));
    memset(replacement,0,sizeof(replacement));
    cars[3][0x514]=9;
    cars[4][0x514]=9;
    cars[5][0x514]=9;
    base=1*432;
    offset=base+1*144;
    replacement[offset]=0xff; replacement[offset+1]=0xff;
    replacement[offset+0x7a]=100; replacement[offset+0x7b]=0;
    offset=base+2*144;
    replacement[offset]=20; replacement[offset+1]=0;
    replacement[offset+0x7a]=0xff; replacement[offset+0x7b]=0xff;

    CHECK(gpm2_race_replacement_seat_scan(cars,1,replacement,&out)==1);
    CHECK(out.scanned_seats==3 && out.selected_seat==1);

    cars[5][0x514]=8;
    CHECK(gpm2_race_replacement_seat_scan(cars,1,replacement,&out)==1);
    CHECK(out.selected_seat==1);
}

static void test_race_state8c_replacement_random_gate(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t incident;
    uint8_t replacement[4096];
    gpm2_race_state8c_in_t in;
    gpm2_race_state8c_out_t out;
    gpm2_rng_t rng;
    int32_t offset;

    memset(car,0,sizeof(car));
    memset(replacement,0,sizeof(replacement));
    memset(&in,0,sizeof(in));
    incident=0;
    test_put_s16(car,0x06,0x8c);
    test_put_s16(car,0x62,9);
    test_put_s16(car,0x24,3);
    car[0x26]=2;
    in.incident_byte=&incident;
    in.driver_byte_0x12=6;
    in.car_check_result=1;
    in.car_index=3;
    in.session_mode=5;
    in.player_team=0;
    in.network_flags=0;
    in.replacement_table=replacement;
    gpm2_msvc_srand(&rng,3u);

    CHECK(gpm2_race_state8c_timeout_step(car,&in,&rng,&out)==2);
    CHECK(out.severe==0 && out.replacement_random_rolls==1 && out.replacement_roll==1);
    CHECK(out.replacement_triggered==1 && out.replacement_table_writes==1);
    offset=2*144+3*432+0x7a;
    CHECK(out.replacement_write_offset==offset);
    CHECK(replacement[offset]==0xff && replacement[offset+1]==0xff);
}

static void test_race_state8c_replacement_scan_integration(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t incident;
    uint8_t replacement[4096];
    int16_t counter_word;
    uint8_t value_lookup[256];
    uint32_t ui_queue[80];
    uint8_t ui_count;
    uint8_t drivers[174];
    uint8_t normal_names[21*4];
    uint8_t special_names[20*4];
    char driver_message[96];
    uint32_t event_queue[60];
    int32_t event_count;
    gpm2_race_state8c_in_t in;
    gpm2_race_state8c_out_t out;
    gpm2_rng_t rng;
    int32_t offset;

    memset(cars,0,sizeof(cars));
    memset(replacement,0,sizeof(replacement));
    memset(&in,0,sizeof(in));
    incident=0;
    counter_word=3;
    test_put_s16(cars[3],0x06,0x8c);
    test_put_s16(cars[3],0x62,9);
    test_put_s16(cars[3],0x24,1);
    cars[3][0x26]=0;
    cars[3][0x514]=9;
    cars[4][0x514]=9;
    cars[5][0x514]=8;
    offset=1*432+1*144;
    replacement[offset+0x7a]=100;
    in.incident_byte=&incident;
    in.driver_records=drivers;
    in.driver_byte_0x12=6;
    in.car_check_result=1;
    in.car_index=3;
    in.session_mode=2;
    in.player_team=1;
    in.network_flags=0;
    memset(value_lookup,0,sizeof(value_lookup));
    memset(ui_queue,0,sizeof(ui_queue));
    memset(drivers,0,sizeof(drivers));
    memset(normal_names,0,sizeof(normal_names));
    memset(special_names,0,sizeof(special_names));
    memset(driver_message,0,sizeof(driver_message));
    memset(event_queue,0,sizeof(event_queue));
    ui_count=0;
    event_count=0;
    drivers[0]=2;
    memcpy(normal_names+2*21,"BackupName",11);
    value_lookup[replacement[1*432+0x0a]]=40;
    in.replacement_table=replacement;
    in.driver_value_lookup=value_lookup;
    in.driver_value_adjustment=49;
    in.replacement_counter_word=&counter_word;
    in.substitution_ui_queue=ui_queue;
    in.substitution_ui_count=&ui_count;
    in.substitution_event_queue=event_queue;
    in.substitution_event_count=&event_count;
    in.substitution_team_flag=1;
    in.cars_flat=(const uint8_t *)cars;
    in.normal_driver_names=normal_names;
    in.special_driver_names=special_names;
    in.format_resource_240c="%s<BACKUP>";
    in.driver_message_buffer=driver_message;
    in.driver_message_buffer_size=sizeof(driver_message);
    gpm2_msvc_srand(&rng,3u);

    CHECK(gpm2_race_state8c_timeout_step(cars[3],&in,&rng,&out)==2);
    CHECK(out.replacement_scan_runs==1 && out.replacement_selected_seat==1);
    CHECK(out.replacement_counter_writes==1 && counter_word==2);
    CHECK(out.replacement_missing_retirements==0);
    CHECK(out.substitution_copy_events==1 && out.substitution_table_writes==1);
    CHECK(out.substitution_fuel_writes==1 && cars[3][0x7e]==0);
    CHECK(cars[3][0x7f]==20);
    CHECK(out.substitution_format_events==1 && out.substitution_ordering_events==1);
    CHECK(out.substitution_name_table==0 && out.substitution_name_index==2 && out.substitution_name_stride==21);
    CHECK(out.message_resource_id==0x240c && out.message_format_events==1);
    CHECK(out.message_name_table==0 && out.message_name_index==2 && out.message_name_offset==42);
    CHECK(out.ordering_message_kind==0x67 && strcmp(driver_message,"BackupName<BACKUP>")==0);
    CHECK(out.substitution_queue18_events==1 && out.substitution_tail_events==1);
    CHECK(event_count==1 && event_queue[0]==3 && event_queue[1]==0x18 && event_queue[2]==0);
    CHECK(ui_count==1 && ui_queue[0]==2 && ui_queue[1]==1 && ui_queue[2]==0 && ui_queue[3]==0);
    CHECK(replacement[1*432+1*144+0x7a]==0xff);
    CHECK(replacement[1*432+1*144+0x7b]==0xff);
}

static void test_race_state8c_missing_replacement_message_tail(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t incident;
    uint8_t replacement[4096];
    int16_t counter_word;
    uint32_t ui_queue[80];
    uint8_t ui_count;
    uint32_t event_queue[60];
    int32_t event_count;
    gpm2_race_state8c_in_t in;
    gpm2_race_state8c_out_t out;
    gpm2_rng_t rng;

    memset(cars,0,sizeof(cars));
    memset(replacement,0,sizeof(replacement));
    memset(&in,0,sizeof(in));
    memset(ui_queue,0,sizeof(ui_queue));
    memset(event_queue,0,sizeof(event_queue));
    incident=0;
    counter_word=3;
    ui_count=0;
    event_count=0;
    test_put_s16(cars[3],0x06,0x8c);
    test_put_s16(cars[3],0x62,9);
    test_put_s16(cars[3],0x24,1);
    cars[3][0x26]=0;
    cars[3][0x514]=3;
    cars[4][0x514]=8;
    cars[5][0x514]=8;
    in.incident_byte=&incident;
    in.driver_byte_0x12=6;
    in.car_check_result=1;
    in.car_index=3;
    in.session_mode=2;
    in.player_team=1;
    in.network_flags=0;
    in.replacement_table=replacement;
    in.replacement_counter_word=&counter_word;
    in.substitution_ui_queue=ui_queue;
    in.substitution_ui_count=&ui_count;
    in.substitution_event_queue=event_queue;
    in.substitution_event_count=&event_count;
    in.substitution_team_flag=1;
    in.cars_flat=(const uint8_t *)cars;
    gpm2_msvc_srand(&rng,3u);

    CHECK(gpm2_race_state8c_timeout_step(cars[3],&in,&rng,&out)==2);
    CHECK(out.replacement_scan_runs==1 && out.replacement_selected_seat==-1);
    CHECK(out.replacement_missing_retirements==1);
    CHECK(out.replacement_missing_ordering_events==1 && out.ordering_message_kind==0x67);
    CHECK(out.replacement_missing_queue19_events==1);
    CHECK(event_count==1 && event_queue[0]==3 && event_queue[1]==0x19 && event_queue[2]==0);
    CHECK(ui_count==1 && ui_queue[0]==2 && ui_queue[1]==1);
    CHECK(out.message_format_events==0);
    CHECK(test_s16_at(cars[3],0x06)==0x8e && cars[3][0x514]==0x17);
}

static void test_race_state8c_no_spare_message_tail(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t incident;
    uint8_t replacement[4096];
    int16_t counter_word;
    uint8_t drivers[174];
    uint8_t normal_names[21*4];
    uint8_t special_names[20*4];
    uint8_t team_numbers[4]={11,12,13,14};
    uint8_t radio_reasons[GPM2_RACE_CAR_COUNT];
    uint8_t radio_sent[GPM2_RACE_CAR_COUNT];
    uint8_t radio_log[GPM2_RACE_RADIO_LOG_SLOT_SIZE*GPM2_RACE_RADIO_LOG_SLOTS];
    uint8_t fia_packet[64];
    int16_t radio_position;
    char driver_message[96];
    uint32_t ui_queue[80];
    uint8_t ui_count;
    uint32_t event_queue[60];
    int32_t event_count;
    gpm2_race_state8c_in_t in;
    gpm2_race_state8c_out_t out;
    gpm2_rng_t rng;

    memset(cars,0,sizeof(cars));
    memset(replacement,0,sizeof(replacement));
    memset(&in,0,sizeof(in));
    memset(drivers,0,sizeof(drivers));
    memset(normal_names,0,sizeof(normal_names));
    memset(special_names,0,sizeof(special_names));
    memset(radio_reasons,0,sizeof(radio_reasons));
    memset(radio_sent,0,sizeof(radio_sent));
    memset(radio_log,0,sizeof(radio_log));
    memset(fia_packet,0,sizeof(fia_packet));
    memset(driver_message,0,sizeof(driver_message));
    memset(ui_queue,0,sizeof(ui_queue));
    memset(event_queue,0,sizeof(event_queue));
    incident=0;
    counter_word=2;
    ui_count=0;
    event_count=0;
    radio_position=0;
    test_put_s16(cars[3],0x06,0x8c);
    test_put_s16(cars[3],0x62,9);
    test_put_s16(cars[3],0x24,1);
    cars[3][0x26]=0;
    cars[3][0x514]=3;
    drivers[0]=2;
    memcpy(normal_names+2*21,"First NoSpare",14);
    in.incident_byte=&incident;
    in.driver_records=drivers;
    in.driver_byte_0x12=6;
    in.car_check_result=1;
    in.car_index=3;
    in.session_mode=2;
    in.player_team=1;
    in.network_flags=0;
    in.replacement_table=replacement;
    in.replacement_counter_word=&counter_word;
    in.substitution_ui_queue=ui_queue;
    in.substitution_ui_count=&ui_count;
    in.substitution_event_queue=event_queue;
    in.substitution_event_count=&event_count;
    in.substitution_team_flag=1;
    in.cars_flat=(const uint8_t *)cars;
    in.normal_driver_names=normal_names;
    in.special_driver_names=special_names;
    in.format_resource_2306="%s<NOSPARE>";
    in.team_car_numbers=team_numbers;
    in.radio_reason_codes=radio_reasons;
    in.radio_prefix_sent=radio_sent;
    in.radio_fia_word=0;
    in.format_resource_242d="%s<PREFIX>";
    in.format_resource_230e="%s<RADIO67>";
    in.radio_log=radio_log;
    in.radio_position_word=&radio_position;
    in.radio_reason_text="Unknown";
    in.radio_fia_display_context=0x1234;
    in.radio_fia_resource_2404="FIA";
    in.radio_fia_network_state_57b2ee=1;
    in.radio_fia_packet=fia_packet;
    in.radio_fia_packet_capacity=sizeof(fia_packet);
    in.driver_message_buffer=driver_message;
    in.driver_message_buffer_size=sizeof(driver_message);
    gpm2_msvc_srand(&rng,3u);

    CHECK(gpm2_race_state8c_timeout_step(cars[3],&in,&rng,&out)==2);
    CHECK(out.replacement_scan_runs==0 && out.replacement_no_spare_retirements==1);
    CHECK(out.replacement_no_spare_format_events==1 && out.message_resource_id==0x2306);
    CHECK(out.replacement_no_spare_ordering_events==1 && out.ordering_message_kind==0x67);
    CHECK(out.radio_dispatch_events==1 && out.radio_car_number==11);
    CHECK(out.radio_prefix_events==1 && out.radio_reason_resource_id==0x2324);
    CHECK(out.radio_fia_popup_events==1 && radio_reasons[3]==1 && radio_sent[3]==1);
    CHECK(out.radio_fia_network_send_events==1 && out.radio_fia_local_display_events==1);
    CHECK(out.radio_fia_packet_length==29);
    CHECK(fia_packet[0]==0 && fia_packet[1]==0);
    CHECK(memcmp(fia_packet+2,"NoSpare<PREFIX>Unknown",23)==0);
    CHECK(memcmp(fia_packet+25,"FIA",4)==0);
    CHECK(out.radio_message_format_events==1 && out.radio_message_bytes==16);
    CHECK(out.radio_log_append_events==1 && out.radio_redraw_row==9 && radio_position==9);
    CHECK(strcmp((const char *)radio_log+9*GPM2_RACE_RADIO_LOG_SLOT_SIZE,"NoSpare<RADIO67>")==0);
    CHECK(out.replacement_no_spare_queue10_events==1);
    CHECK(event_count==1 && event_queue[0]==3 && event_queue[1]==0x0a && event_queue[2]==0);
    CHECK(ui_count==0);
    CHECK(strcmp(driver_message,"First NoSpare<NOSPARE>")==0);
    CHECK(test_s16_at(cars[3],0x06)==0x8e && cars[3][0x514]==0x17);
}

static void test_race_state_tick_mode4_state85_skip(void) {
    static uint8_t tilemap[GPM2_RACE_TILEMAP_BYTES];
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t c8,c6,c7;
    gpm2_race_mode4_predispatch_in_t mode4;
    gpm2_race_normal_tick_in_t in;
    gpm2_race_state_tick_out_t out;
    gpm2_rng_t rng;

    memset(tilemap,0x60,sizeof(tilemap));
    memset(cars,0,sizeof(cars));
    memset(&in,0,sizeof(in));
    memset(&out,0,sizeof(out));
    memset(&mode4,0,sizeof(mode4));
    c8=c6=c7=0;
    test_put_s16(cars[0],0x06,0x85);
    mode4.message_c8=&c8; mode4.message_c6=&c6; mode4.message_c7=&c7;
    mode4.tilemap=tilemap;
    in.mode4_predispatch=&mode4;
    gpm2_msvc_srand(&rng,1u);

    CHECK(gpm2_race_car_state_tick(cars,0,0,tilemap,0,0,&in,&rng,&out)==0);
    CHECK(out.mode4_applied==1 && out.mode4.state85_exit==1);
    CHECK(out.action!=GPM2_RACE_STATE_TICK_PIT);
}

static void test_race_state8c_injury_severity(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t *car;
    uint8_t drivers[174*2];
    uint8_t normal_names[21*4];
    uint8_t special_names[20*4];
    uint8_t team_numbers[4]={11,12,13,14};
    uint8_t radio_reasons[GPM2_RACE_CAR_COUNT];
    uint8_t radio_sent[GPM2_RACE_CAR_COUNT];
    uint8_t radio_log[GPM2_RACE_RADIO_LOG_SLOT_SIZE*GPM2_RACE_RADIO_LOG_SLOTS];
    int16_t radio_position;
    char driver_message[96];
    uint32_t ui_queue[80];
    uint8_t ui_count;
    uint32_t event_queue[60];
    int32_t event_count;
    uint8_t incident;
    gpm2_race_state8c_in_t in;
    gpm2_race_state8c_out_t out;
    gpm2_rng_t rng;

    memset(cars,0,sizeof(cars));
    car=cars[3];
    memset(drivers,0,sizeof(drivers));
    memset(normal_names,0,sizeof(normal_names));
    memset(special_names,0,sizeof(special_names));
    memset(radio_reasons,0,sizeof(radio_reasons));
    memset(radio_sent,0,sizeof(radio_sent));
    memset(radio_log,0,sizeof(radio_log));
    memset(driver_message,0,sizeof(driver_message));
    memset(ui_queue,0,sizeof(ui_queue));
    memset(event_queue,0,sizeof(event_queue));
    memset(&in,0,sizeof(in));
    incident=0;
    ui_count=0;
    event_count=0;
    radio_position=0;
    test_put_s16(car,0x06,0x8c);
    test_put_s16(car,0x62,9);
    test_put_s16(car,0x22,1);
    car[0x514]=3;
    drivers[174]=2;
    memcpy(normal_names+2*21,"InjuredName",12);
    in.incident_byte=&incident;
    in.driver_records=drivers;
    in.car_check_result=1;
    in.car_index=3;
    in.session_mode=5;
    in.player_team=1;
    in.substitution_ui_queue=ui_queue;
    in.substitution_ui_count=&ui_count;
    in.substitution_event_queue=event_queue;
    in.substitution_event_count=&event_count;
    in.substitution_team_flag=1;
    in.cars_flat=(const uint8_t *)cars;
    in.normal_driver_names=normal_names;
    in.special_driver_names=special_names;
    in.format_resource_2305="%s<INJURY>";
    in.team_car_numbers=team_numbers;
    in.radio_reason_codes=radio_reasons;
    in.radio_prefix_sent=radio_sent;
    in.radio_fia_word=0;
    in.format_resource_242d="%s<PREFIX>";
    in.format_resource_2318="%s<RADIO71>";
    in.radio_log=radio_log;
    in.radio_position_word=&radio_position;
    in.driver_message_buffer=driver_message;
    in.driver_message_buffer_size=sizeof(driver_message);
    gpm2_msvc_srand(&rng,1u);

    CHECK(gpm2_race_state8c_timeout_step(car,&in,&rng,&out)==2);
    CHECK(out.severe==1 && out.severity_random_rolls==5);
    CHECK(out.severity_a==4 && out.severity_b==5 && out.catastrophic==0);
    CHECK(drivers[174+0x58]==4 && drivers[174+0x59]==5);
    CHECK(out.driver_injury_writes==2 && out.participation_retirements==1);
    CHECK(out.severe_ui_queue_events==1);
    CHECK(ui_count==1 && ui_queue[0]==1 && ui_queue[1]==1 && ui_queue[2]==4 && ui_queue[3]==4);
    CHECK(out.message_resource_id==0x2305 && out.message_format_events==1);
    CHECK(out.message_name_table==0 && out.message_name_index==2 && out.message_name_offset==42);
    CHECK(out.ordering_message_kind==0x71 && out.severe_ordering_events==1);
    CHECK(out.radio_dispatch_events==1 && out.radio_car_number==11);
    CHECK(out.radio_prefix_events==0 && out.radio_fia_popup_events==0);
    CHECK(out.radio_message_format_events==1 && out.radio_message_bytes==20);
    CHECK(out.radio_log_append_events==1 && radio_position==9);
    CHECK(radio_reasons[3]==0 && radio_sent[3]==0);
    CHECK(strcmp((const char *)radio_log+9*GPM2_RACE_RADIO_LOG_SLOT_SIZE,"InjuredName<RADIO71>")==0);
    CHECK(out.severe_queue17_events==1);
    CHECK(event_count==1 && event_queue[0]==3 && event_queue[1]==0x17 && event_queue[2]==0);
    CHECK(strcmp(driver_message,"InjuredName<INJURY>")==0);
    CHECK(car[0x514]==0x17 && test_s16_at(car,0x06)==0x82);
}

static void test_race_state_tick_state8c_dispatch(void) {
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t incident;
    gpm2_race_state8c_in_t crash;
    gpm2_race_normal_tick_in_t in;
    gpm2_race_state_tick_out_t out;
    gpm2_rng_t rng;

    memset(cars,0,sizeof(cars));
    memset(&in,0,sizeof(in));
    memset(&out,0,sizeof(out));
    memset(&crash,0,sizeof(crash));
    incident=0;
    test_put_s16(cars[0],0x06,0x8c);
    test_put_s16(cars[0],0x62,8);
    crash.incident_byte=&incident;
    in.state8c=&crash;
    gpm2_msvc_srand(&rng,1u);

    CHECK(gpm2_race_car_state_tick(cars,0,0,0,0,0,&in,&rng,&out)==6);
    CHECK(out.action==GPM2_RACE_STATE_TICK_CRASH_STATE);
    CHECK(out.state8c.counter_after==9 && out.state8c.timeout==0);
    CHECK(test_s16_at(cars[0],0x06)==0x8c && incident==0);
}

static void test_race_state_tick_pit_swerve_then_offline(void) {
    static uint8_t tilemap[GPM2_RACE_TILEMAP_BYTES];
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t incident;
    gpm2_race_pit_swerve_in_t swerve;
    gpm2_race_normal_tick_in_t in;
    gpm2_race_state_tick_out_t out;
    gpm2_rng_t rng;

    memset(tilemap,0x60,sizeof(tilemap));
    memset(cars,0,sizeof(cars));
    memset(&in,0,sizeof(in));
    memset(&out,0,sizeof(out));
    memset(&swerve,0,sizeof(swerve));
    incident=0;
    test_put_s16(cars[0],0x06,8);
    test_put_s16(cars[0],0x04,20);
    test_put_s16(cars[0],0x50e,10);
    test_put_s16(cars[0],0x0a,3);
    test_put_s16(cars[0],0x00,100);
    test_put_s16(cars[0],0x02,100);
    cars[0][0x50d]=100;
    cars[0][0x511]=0;
    cars[0][0x519]=50;
    swerve.incident_byte=&incident;
    in.pit_swerve=&swerve;
    gpm2_msvc_srand(&rng,1u);

    CHECK(gpm2_race_car_state_tick(cars,0,0,tilemap,0,0,&in,&rng,&out)==3);
    CHECK(out.pit_swerve_entered==1 && out.pit_swerve.service_events==1);
    CHECK(out.action==GPM2_RACE_STATE_TICK_OFFLINE);
    CHECK(test_s16_at(cars[0],0x06)==0x80);
    CHECK(test_s16_at(cars[0],0x62)==3 && test_s16_at(cars[0],0x0a)==4);
    CHECK(incident==0x0c && cars[0][0x6a]==1);
}

static void test_race_state_tick_session_time_up_freeze(void) {
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_normal_tick_in_t in;
    gpm2_race_state_tick_out_t out;
    gpm2_rng_t rng;

    memset(cars,0,sizeof(cars));
    memset(&in,0,sizeof(in));
    memset(&out,0,sizeof(out));
    test_put_s16(cars[0],0x06,0x83);
    test_put_s16(cars[1],0x06,8);
    test_put_s16(cars[2],0x06,0x87);
    test_put_s16(cars[0],0x4ea,1);
    test_put_s16(cars[0],0x4ec,59);
    test_put_s16(cars[0],0x4ee,59);
    test_put_s16(cars[0],0x4f0,900);
    in.lap_clock_enabled=1;
    in.lap_clock_session_mode=4;
    gpm2_msvc_srand(&rng,100u);

    CHECK(gpm2_race_car_state_tick(cars,0,0,0,0,0,&in,&rng,&out)==0);
    CHECK(out.session_timer_applied==1 && out.session_timer.session_time_up==1);
    CHECK(test_s16_at(cars[0],0x08)==0x83 && test_s16_at(cars[0],0x06)==0x87);
    CHECK(test_s16_at(cars[1],0x08)==8 && test_s16_at(cars[1],0x06)==0x87);
    CHECK(test_s16_at(cars[2],0x06)==0x87 && test_s16_at(cars[2],0x08)==0);
}

static void test_race_frame_tick(void) {
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    int16_t order[GPM2_RACE_GRID_SLOTS]={2,0,1};
    uint8_t visited[GPM2_RACE_CAR_COUNT];
    gpm2_race_frame_tick_in_t in;
    gpm2_race_frame_tick_out_t out;
    gpm2_race_driver_speed_in_t speed_in;
    gpm2_race_normal_tick_in_t normal_in;
    gpm2_race_mode4_predispatch_in_t mode4_in;
    gpm2_race_pit_swerve_in_t swerve_in;
    uint8_t mode4_c8=0, mode4_c6=0, mode4_c7=0, incident_byte=0;
    uint8_t speed_setup[1024];
    uint8_t speed_team[0xe78 + 16];
    uint8_t speed_track[256];
    uint8_t safety_index_words[128];
    uint8_t drivers[40 * 174];
    int32_t safety_counter;
    int32_t safety_last;
    gpm2_rng_t rng;

    memset(cars,0,sizeof(cars));
    memset(speed_setup,0,sizeof(speed_setup));
    memset(speed_team,0,sizeof(speed_team));
    memset(speed_track,0,sizeof(speed_track));
    memset(&speed_in,0,sizeof(speed_in));
    speed_in.setup_records=speed_setup;
    speed_in.team_records=speed_team;
    speed_in.track_rows=speed_track;
    speed_in.track_length=1000;
    test_put_s16(speed_track,8,30000);
    test_put_s16(speed_track,20*7+8,30000);
    test_put_s16(speed_track,30*7+8,30000);
    cars[0][0x535]=2; cars[1][0x535]=2;
    test_put_u32(cars[0],0x540,16000); test_put_u32(cars[1],0x540,16000);
    test_put_s16(cars[0],0x53a,100); test_put_s16(cars[1],0x53a,100);
    memset(&in,0,sizeof(in));
    memset(&normal_in,0,sizeof(normal_in));
    memset(&mode4_in,0,sizeof(mode4_in));
    memset(&swerve_in,0,sizeof(swerve_in));
    mode4_in.car_prevent_byte=1;
    mode4_in.message_c8=&mode4_c8; mode4_in.message_c6=&mode4_c6; mode4_in.message_c7=&mode4_c7;
    swerve_in.incident_byte=&incident_byte;
    normal_in.mode4_predispatch=&mode4_in;
    normal_in.pit_swerve=&swerve_in;
    in.normal_in=&normal_in;
    memset(&out,0xff,sizeof(out));
    memset(visited,0xaa,sizeof(visited));
    test_put_s16(cars[0],0x06,0x83);
    test_put_s16(cars[1],0x06,0x83);
    test_put_s16(cars[2],0x06,0x87);
    test_put_s16(cars[0],0x04,20); cars[0][0x514]=4;
    test_put_s16(cars[1],0x04,30); cars[1][0x514]=4;
    test_put_s16(cars[2],0x04,10); cars[2][0x514]=4;
    memset(safety_index_words,0,sizeof(safety_index_words));
    memset(drivers,0,sizeof(drivers));
    test_put_s16(safety_index_words,0,2);
    drivers[2*174]=0x41;
    safety_counter=0;
    safety_last=-1;
    in.order_words=order;
    in.visited_bytes=visited;
    in.driver_records=drivers;
    in.driver_speed_in=&speed_in;
    in.safety_counter_dword=&safety_counter;
    in.safety_last_car_dword=&safety_last;
    in.safety_driver_index_words=safety_index_words;
    in.frame_order_sort_enabled=1;
    gpm2_msvc_srand(&rng,1u);

    CHECK(gpm2_race_frame_tick(cars,3,4,&in,&rng,&out)==2);
    CHECK(out.scanned_slots==3 && out.selected_cars==2 && out.skipped_cars==1);
    CHECK(out.action_counts[GPM2_RACE_STATE_TICK_SPIN]==2);
    CHECK(out.select_zero_random_rolls==1 && out.driver_helper_calls==2);
    CHECK(out.driver_speed_steps==2);
    CHECK(out.frame_order_sorts==1 && out.frame_order_active_cars==3);
    CHECK(out.frame_order_swaps==1);
    CHECK(out.safety_commentary_ticks==1 && out.safety_commentary_events==1);
    CHECK(safety_counter==1);
    CHECK(out.lap_clock_steps==2 && out.session_timer_steps==2);
    CHECK(out.lap_clock_retirements==0 && out.session_time_ups==0);
    CHECK(out.mode4_predispatch_steps==2 && out.mode4_state85_exits==0);
    CHECK(out.pit_swerve_checks==2 && out.pit_swerve_entries==0);
    CHECK(test_s16_at(cars[1],0x4e8)==150 && test_s16_at(cars[0],0x4e8)==172);
    CHECK(test_s16_at(cars[1],0x4f0)==150 && test_s16_at(cars[0],0x4f0)==172);
    CHECK(order[0]==1 && order[1]==0 && order[2]==2);
    CHECK(test_s16_at(cars[0],0x530)==100 && test_s16_at(cars[1],0x530)==100);
    CHECK(visited[0]==1 && visited[1]==1 && visited[2]==1);
    CHECK(cars[1][0x6a]==1 && cars[0][0x6a]==1);
}

static void test_race_frame_prefix_not_reapplied(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    int16_t order[GPM2_RACE_GRID_SLOTS];
    uint8_t visited[GPM2_RACE_CAR_COUNT];
    uint8_t index_words[128];
    uint8_t drivers[40 * 174];
    int32_t safety_counter=0;
    int32_t safety_last=-1;
    gpm2_race_frame_tick_in_t in;
    gpm2_race_frame_tick_out_t out;
    gpm2_race_normal_tick_in_t normal_in;
    gpm2_race_mode4_predispatch_in_t mode4_in;
    uint8_t c8=0,c6=0,c7=0;
    gpm2_rng_t rng;

    memset(cars,0,sizeof(cars));
    memset(order,0xff,sizeof(order));
    memset(visited,0,sizeof(visited));
    memset(index_words,0,sizeof(index_words));
    memset(drivers,0,sizeof(drivers));
    memset(&in,0,sizeof(in));
    memset(&normal_in,0,sizeof(normal_in));
    memset(&mode4_in,0,sizeof(mode4_in));
    test_put_s16(cars[0],0x06,8);
    test_put_s16(cars[0],0x04,800);
    test_put_s16(cars[0],0x1a,1);
    cars[0][0x514]=4;
    mode4_in.car_prevent_byte=1;
    mode4_in.message_c8=&c8; mode4_in.message_c6=&c6; mode4_in.message_c7=&c7;
    normal_in.mode4_predispatch=&mode4_in;
    in.normal_in=&normal_in;
    in.order_words=order; in.visited_bytes=visited;
    in.display_blocker=1;
    in.safety_counter_dword=&safety_counter; in.safety_last_car_dword=&safety_last;
    in.safety_driver_index_words=index_words; in.driver_records=drivers;
    in.frame_order_sort_enabled=1;
    gpm2_msvc_srand(&rng,1u);
    CHECK(gpm2_race_frame_tick(cars,1,4,&in,&rng,&out)==-1);
    CHECK(out.mode4_predispatch_steps==1);
    CHECK(rng.seed==0x18be873au);
}

static void test_race_driver_speed_step(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    static uint8_t setup_records[1024];
    static uint8_t team_records[0xe78 + 16];
    static uint8_t track_rows[256];
    gpm2_race_driver_speed_in_t in;
    gpm2_race_driver_speed_out_t out;
    uint8_t *car;

    memset(&in,0,sizeof(in));
    in.setup_records=setup_records;
    in.team_records=team_records;
    in.track_rows=track_rows;
    in.track_length=1000;

#define RESET_SPEED_FIXTURE() do { \
    memset(cars,0,sizeof(cars)); \
    memset(setup_records,0,sizeof(setup_records)); \
    memset(team_records,0,sizeof(team_records)); \
    memset(track_rows,0,sizeof(track_rows)); \
    memset(&out,0,sizeof(out)); \
    in.session_kind=0; in.flag_6ac4d1=0; \
    car=cars[0]; \
    test_put_s16(track_rows,8,30000); \
    test_put_s16(track_rows,22,30000); \
    car[0x534]=0; car[0x535]=2; \
    test_put_u32(car,0x53c,0); test_put_u32(car,0x540,16000); \
    test_put_u32(car,0x544,16000); test_put_u32(car,0x548,32000); \
    test_put_u32(car,0x54c,32000); test_put_u32(car,0x550,48000); \
    } while (0)

    RESET_SPEED_FIXTURE();
    test_put_s16(car,0x53a,100);
    CHECK(gpm2_race_driver_speed_step(cars,0,&in,&out)==1);
    CHECK(out.setup_record_offset==0 && out.position_speed_limit==30000);
    CHECK(out.active_speed_limit==30000 && out.ordering_scan_calls==0);
    CHECK(out.accumulator_initial==0 && out.accumulator_after_pace==100);
    CHECK(out.accumulator_final==100 && out.interpolation_initial==100);
    CHECK(out.interpolation_final==100 && out.speed_word_writes==1);
    CHECK(test_s16_at(car,0x530)==100 && test_u32_at(car,0x536)==100);

    RESET_SPEED_FIXTURE();
    test_put_s16(car,0x7a,1);
    test_put_s16(car,0x5a2,5000);
    test_put_s16(car,0x53a,100);
    CHECK(gpm2_race_driver_speed_step(cars,0,&in,&out)==1);
    CHECK(out.position_speed_limit==30000 && out.active_speed_limit==25000);

    RESET_SPEED_FIXTURE();
    team_records[6]=1;
    test_put_s16(setup_records,0x2a,4);
    test_put_s16(car,0x53a,1600);
    CHECK(gpm2_race_driver_speed_step(cars,0,&in,&out)==1);
    CHECK(out.team_control==1 && out.setup_selector==4);
    CHECK(out.accumulator_after_pace==1600 && out.accumulator_final==300);
    CHECK(test_s16_at(car,0x530)==300);

    RESET_SPEED_FIXTURE();
    team_records[6]=1; in.flag_6ac4d1=1;
    test_put_s16(setup_records,0x2a,4);
    test_put_s16(car,0x53a,1600);
    CHECK(gpm2_race_driver_speed_step(cars,0,&in,&out)==1);
    CHECK(out.accumulator_final==700);

    RESET_SPEED_FIXTURE();
    team_records[6]=1;
    test_put_s16(setup_records,0x2a,5);
    test_put_s16(car,0x53a,1600);
    CHECK(gpm2_race_driver_speed_step(cars,0,&in,&out)==1);
    CHECK(out.accumulator_final==800);

    RESET_SPEED_FIXTURE();
    team_records[6]=1;
    test_put_s16(setup_records,0x2a,6);
    test_put_s16(car,0x53a,1600);
    CHECK(gpm2_race_driver_speed_step(cars,0,&in,&out)==1);
    CHECK(out.accumulator_final==1200);

    RESET_SPEED_FIXTURE();
    test_put_u32(car,0x536,14000);
    test_put_s16(car,0x53a,100);
    CHECK(gpm2_race_driver_speed_step(cars,0,&in,&out)==1);
    CHECK(car[0x534]==1 && out.curve_index_final==1);
    CHECK(out.accumulator_final==8000 && test_u32_at(car,0x536)==8000);
    CHECK(out.interpolation_initial==24000 && test_s16_at(car,0x530)==24000);

    RESET_SPEED_FIXTURE();
    test_put_s16(track_rows,8,18000);
    car[0x534]=1; car[0x535]=1;
    test_put_u32(car,0x536,15900);
    test_put_s16(car,0x53a,100);
    CHECK(gpm2_race_driver_speed_step(cars,0,&in,&out)==1);
    CHECK(out.curve_index_final==1 && out.accumulator_final==15300);
    CHECK(out.interpolation_initial==32000 && out.interpolation_final==31300);
    CHECK(test_s16_at(car,0x530)==31300);

    RESET_SPEED_FIXTURE();
    test_put_s16(track_rows,8,10000);
    test_put_u32(car,0x53c,0); test_put_u32(car,0x540,8000);
    test_put_u32(car,0x544,8000); test_put_u32(car,0x548,16000);
    test_put_u32(car,0x54c,16000); test_put_u32(car,0x550,24000);
    car[0x534]=2; car[0x535]=2;
    test_put_u32(car,0x536,7900);
    test_put_s16(car,0x53a,100);
    CHECK(gpm2_race_driver_speed_step(cars,0,&in,&out)==1);
    CHECK(out.curve_index_final==1 && car[0x534]==1);
    CHECK(out.accumulator_final==4000 && out.interpolation_final==10000);
    CHECK(test_s16_at(car,0x530)==10000);

    RESET_SPEED_FIXTURE();
    in.session_kind=5;
    test_put_s16(track_rows,8,22000);
    test_put_s16(track_rows,22,30000);
    test_put_s16(car,0x04,2);
    test_put_s16(car,0x0c,1);
    test_put_s16(car,0x53a,25);
    test_put_s16(cars[1],0x53a,50);
    cars[1][0x514]=5;
    CHECK(gpm2_race_driver_speed_step(cars,0,&in,&out)==1);
    CHECK(out.ordering_scan_calls==1 && out.ordering_scan_result==1);
    CHECK(out.ordering_boost==200 && out.position_speed_limit==30000);
    CHECK(out.active_speed_limit==22000 && out.accumulator_after_pace==225);
    CHECK(out.accumulator_final==225 && test_s16_at(car,0x530)==225);

#undef RESET_SPEED_FIXTURE
}

static void test_race_safety_commentary_tick(void) {
    uint8_t index_words[128];
    uint8_t drivers[40 * 174];
    gpm2_race_safety_tick_in_t in;
    gpm2_race_safety_tick_out_t out;
    gpm2_rng_t rng;
    int32_t counter;

    memset(index_words,0,sizeof(index_words));
    memset(drivers,0,sizeof(drivers));
    memset(&in,0,sizeof(in));
    counter=0;
    in.counter_dword=&counter;
    in.driver_index_words=index_words;
    in.driver_records=drivers;
    test_put_s16(index_words,0,2);
    test_put_s16(index_words,2*26,3);
    drivers[2*174]=0x41;
    drivers[3*174]=0x81;

    gpm2_msvc_srand(&rng,1u);
    in.display_blocker=1;
    CHECK(gpm2_race_safety_commentary_tick(6,&in,&rng,&out)==1);
    CHECK(out.initial_gate_passed==0 && out.random_rolls==0 && rng.seed==1u);
    in.display_blocker=0;
    counter=6;
    CHECK(gpm2_race_safety_commentary_tick(6,&in,&rng,&out)==1);
    CHECK(out.initial_gate_passed==0 && out.random_rolls==0);

    counter=0;
    gpm2_msvc_srand(&rng,4660u);
    CHECK(gpm2_race_safety_commentary_tick(6,&in,&rng,&out)==1);
    CHECK(out.initial_gate_passed==1 && out.random_rolls==1 && out.random_roll==3);
    CHECK(out.commentary_events==0 && out.counter_after==0);

    counter=0;
    gpm2_msvc_srand(&rng,1u);
    CHECK(gpm2_race_safety_commentary_tick(6,&in,&rng,&out)==1);
    CHECK(out.random_roll==0 && out.commentary_events==1);
    CHECK(out.driver_index==2 && out.personality==0x41 && out.counter_after==1);
    CHECK(out.commentary_args[0]==0x48 && out.commentary_args[1]==0);
    CHECK(out.commentary_args[2]==2 && out.commentary_args[3]==0x41);
    CHECK(out.commentary_args[4]==0 && out.commentary_args[5]==0 && out.commentary_args[6]==0);

    counter=2;
    gpm2_msvc_srand(&rng,1u);
    CHECK(gpm2_race_safety_commentary_tick(6,&in,&rng,&out)==1);
    CHECK(out.driver_index==3 && out.personality==-127 && out.counter_after==3);
    CHECK(out.commentary_args[2]==4 && out.commentary_args[3]==2);
    CHECK(out.commentary_args[4]==-127);
}

static void test_race_network_mode_signal(void) {
    gpm2_race_network_mode_signal_out_t out;
    CHECK(gpm2_race_network_mode_signal_step(2,1,1,&out)==1);
    CHECK(out.callback_mode==2 && out.listener_callback_events==1 && out.session_callback_events==0);
    CHECK(gpm2_race_network_mode_signal_step(3,1,1,&out)==1);
    CHECK(out.callback_mode==2 && out.listener_callback_events==0 && out.session_callback_events==1);
    CHECK(gpm2_race_network_mode_signal_step(0,0,1,&out)==1);
    CHECK(out.callback_mode==4 && out.listener_callback_events==0);
    CHECK(gpm2_race_network_mode_signal_step(1,1,0,&out)==1);
    CHECK(out.callback_mode==4 && out.session_callback_events==0);
    CHECK(gpm2_race_network_mode_signal_step(8,1,1,&out)==1);
    CHECK(out.listener_callback_events==0 && out.session_callback_events==0);
}

static void test_race_menu_shutdown_step(void) {
    gpm2_race_menu_shutdown_in_t in;
    gpm2_race_menu_shutdown_out_t out;
    uint32_t menu_state=8;
    memset(&in,0,sizeof(in));
    in.sound_active_690a04=1;
    in.subscreen_count_71760c=3;
    in.callback_present_6b741c=1;
    in.menu_state_717608=&menu_state;
    CHECK(gpm2_race_menu_shutdown_step(0,&in,&out)==1);
    CHECK(out.screen_handler_calls==1 && out.sound_refresh_events==1);
    CHECK(out.subscreen_close_events==3 && out.network_mode_events==1);
    CHECK(out.callback_events==1 && out.sized_menu_events==1);
    CHECK(menu_state==0 && out.menu_state_clear_writes==1);

    menu_state=8;
    in.sound_active_690a04=0;
    in.subscreen_count_71760c=0;
    in.callback_present_6b741c=0;
    CHECK(gpm2_race_menu_shutdown_step(4,&in,&out)==1);
    CHECK(out.sound_refresh_events==0 && out.subscreen_close_events==0);
    CHECK(out.callback_events==0 && out.sized_menu_events==0);
    CHECK(out.network_mode_events==1 && menu_state==0);
}

static void test_race_network_close_dispatch(void) {
    gpm2_race_network_close_in_t in;
    gpm2_race_network_close_out_t out;
    gpm2_race_menu_forward_out_t forward;
    uint32_t listener=7;
    uint32_t session_state=9;

    memset(&in,0,sizeof(in));
    in.listener_715068=&listener;
    in.network_object_6e932c=0x1234;
    in.voice_active_71b1cc=1;
    in.session_active_71506c=1;
    in.session_state_715060=&session_state;
    CHECK(gpm2_race_network_close_step(&in,&out)==1);
    CHECK(listener==0 && session_state==9);
    CHECK(out.listener_clear_writes==1 && out.imported_close_calls==1);
    CHECK(out.voice_close_events==1 && out.session_close_events==1);
    CHECK(out.session_clear_writes==0);

    in.voice_active_71b1cc=0;
    in.session_active_71506c=0;
    CHECK(gpm2_race_network_close_step(&in,&out)==1);
    CHECK(out.voice_close_events==0 && out.session_close_events==0);
    CHECK(out.session_clear_writes==1 && session_state==0);

    CHECK(gpm2_race_menu_forward_step(77,&forward)==1);
    CHECK(forward.forwarded_calls==1 && forward.forwarded_arg==77);
}

static void test_race_shutdown_dispatchers(void) {
    gpm2_race_flagged_dispatch_out_t dispatch;
    gpm2_race_shutdown_flags_in_t flags_in;
    gpm2_race_shutdown_flags_out_t flags_out;
    gpm2_race_interactive_shutdown_out_t interactive;
    uint32_t d3b8=9;
    uint32_t d638=0;
    uint32_t handler=0x481250;
    uint16_t mode_word=0x0108;

    CHECK(gpm2_race_flagged_action_dispatch(11,22,0,&dispatch)==1);
    CHECK(dispatch.selected_target==0x482880 && dispatch.dispatch_calls==1);
    CHECK(dispatch.first_arg==11 && dispatch.second_arg==22);
    CHECK(gpm2_race_flagged_action_dispatch(11,22,1,&dispatch)==1);
    CHECK(dispatch.selected_target==0x52c5d0);

    memset(&flags_in,0,sizeof(flags_in));
    flags_in.dword_66d3b8=&d3b8;
    flags_in.dword_638cf4=&d638;
    flags_in.word_66e508=&mode_word;
    flags_in.handler_695f00=&handler;
    CHECK(gpm2_race_shutdown_flag_step(&flags_in,&flags_out)==1);
    CHECK(d3b8==0 && d638==1 && mode_word==0x0008);
    CHECK(flags_out.zero_writes==1 && flags_out.shutdown_selector_writes==1);
    CHECK(flags_out.flag_clear_writes==1 && flags_out.close_events==1 && flags_out.rebind_events==1);

    handler=0;
    mode_word=0;
    CHECK(gpm2_race_shutdown_flag_step(&flags_in,&flags_out)==1);
    CHECK(d638==1 && mode_word==0 && flags_out.rebind_events==0);

    mode_word=8;
    CHECK(gpm2_race_interactive_shutdown_step(&mode_word,&interactive)==1);
    CHECK(interactive.close_events==0 && interactive.menu_events==0);
    mode_word=0;
    CHECK(gpm2_race_interactive_shutdown_step(&mode_word,&interactive)==1);
    CHECK(interactive.close_events==1 && interactive.menu_events==1);
}

static void test_race_car_reposition(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t rows[512];
    gpm2_race_car_reposition_out_t out;
    memset(car,0xff,sizeof(car));
    memset(rows,0,sizeof(rows));
    test_put_s16(rows,42*7,120);
    test_put_s16(rows,42*7+2,230);
    CHECK(gpm2_race_car_reposition(car,45,3,rows,&out)==1);
    CHECK(out.position_written==42 && out.row_offset==42*7);
    CHECK(out.x_written==116 && out.y_written==226 && out.downstream_calls==1);
    CHECK(test_s16_at(car,0x04)==42 && test_s16_at(car,0x28)==0);
    CHECK(test_s16_at(car,0x7a)==0 && test_s16_at(car,0x06)==8);
    CHECK(test_s16_at(car,0x1a)==-1 && test_s16_at(car,0x00)==116);
    CHECK(test_s16_at(car,0x02)==226);
    CHECK(gpm2_race_car_reposition(0,45,3,rows,&out)==-1);
    CHECK(gpm2_race_car_reposition(car,45,3,0,&out)==-1);
}

static void test_race_display_car_select(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    memset(cars,0,sizeof(cars));

    cars[5][0x514]=5;
    test_put_s16(cars[5],0x06,8);
    CHECK(gpm2_race_select_display_car(2,1,&cars[0][0],7)==5);

    cars[5][0x514]=8;
    test_put_s16(cars[13],0x06,0x8e);
    test_put_s16(cars[10],0x24,4);
    cars[10][0x26]=1;
    test_put_s16(cars[10],0x06,8);
    CHECK(gpm2_race_select_display_car(1,4,&cars[0][0],7)==10);

    test_put_s16(cars[10],0x06,0x8e);
    CHECK(gpm2_race_select_display_car(1,4,&cars[0][0],7)==7);
    CHECK(gpm2_race_select_display_car(1,4,0,7)==-1);
}

static void test_race_frame_preflight_resets(void) {
    uint8_t byte_value=0xaa;
    uint32_t dword_a=0x11223344;
    uint32_t dword_b=0x55667788;
    gpm2_race_reset_byte_67dbcc(&byte_value);
    gpm2_race_reset_dword_66e50c(&dword_a);
    gpm2_race_reset_dword_66d3a8(&dword_b);
    CHECK(byte_value==0 && dword_a==0 && dword_b==0);
}

static void test_race_safety_car_step(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t drivers[40 * 174];
    gpm2_race_safety_car_in_t in;
    gpm2_race_safety_car_out_t out;
    gpm2_rng_t rng;
    int32_t counter;
    int32_t last;
    uint8_t stage;

    memset(cars,0,sizeof(cars));
    memset(drivers,0,sizeof(drivers));
    memset(&in,0,sizeof(in));
    counter=1;
    last=-1;
    stage=1;
    in.counter_dword=&counter;
    in.last_car_dword=&last;
    in.stage_byte=&stage;
    in.cars_flat=&cars[0][0];
    in.driver_records=drivers;
    in.session_kind=5;
    cars[3][0x514]=5;
    test_put_s16(cars[3],0x0c,1);
    test_put_s16(cars[3],0x22,2);
    drivers[2*174]=0x41;

    in.display_blocker=1;
    gpm2_msvc_srand(&rng,1u);
    CHECK(gpm2_race_safety_car_step(6,&in,&rng,&out)==1);
    CHECK(out.initial_gate_passed==0 && out.random_rolls==0 && rng.seed==1u);
    in.display_blocker=0;

    gpm2_msvc_srand(&rng,4660u);
    CHECK(gpm2_race_safety_car_step(6,&in,&rng,&out)==1);
    CHECK(out.initial_gate_passed==1 && out.random_rolls==1 && out.random_roll==3);
    CHECK(out.ordering_scan_calls==0 && counter==1 && stage==1);

    gpm2_msvc_srand(&rng,1u);
    CHECK(gpm2_race_safety_car_step(6,&in,&rng,&out)==1);
    CHECK(out.random_roll==0 && out.ordering_scan_calls==1 && out.ordering_scan_result==3);
    CHECK(out.commentary_events==1 && out.personality==0x41 && out.counter_after==2);
    CHECK(last==3 && counter==2 && stage==1);
    CHECK(out.commentary_args[0]==0x48 && out.commentary_args[1]==0);
    CHECK(out.commentary_args[2]==4 && out.commentary_args[3]==1);
    CHECK(out.commentary_args[4]==0x41 && out.commentary_args[5]==0 && out.commentary_args[6]==0);

    test_put_s16(cars[3],0x0c,2);
    gpm2_msvc_srand(&rng,1u);
    CHECK(gpm2_race_safety_car_step(6,&in,&rng,&out)==1);
    CHECK(out.repeated_car==1 && out.commentary_events==0 && out.terminal_writes==1);
    CHECK(last==-1 && counter==6 && stage==2);

    counter=6; last=9; stage=1;
    gpm2_msvc_srand(&rng,1u);
    CHECK(gpm2_race_safety_car_step(6,&in,&rng,&out)==1);
    CHECK(out.repeated_car==0 && out.ordering_scan_calls==0 && out.terminal_writes==1);
    CHECK(last==9 && counter==6 && stage==2);
}

static void test_race_frame_order_sort(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    int16_t order[GPM2_RACE_GRID_SLOTS];
    gpm2_race_frame_order_sort_out_t out;
    int32_t i;

    memset(cars,0,sizeof(cars));
    for (i=0;i<GPM2_RACE_GRID_SLOTS;i++) order[i]=-1;
    test_put_s16(cars[0],0x04,10); cars[0][0x514]=5;
    test_put_s16(cars[1],0x04,30); cars[1][0x514]=0x19;
    test_put_s16(cars[2],0x04,20); cars[2][0x514]=5;
    CHECK(gpm2_race_frame_order_sort(&cars[0][0],5,order,&out)==1);
    CHECK(out.scanned_cars==GPM2_RACE_CAR_COUNT && out.active_cars==3);
    CHECK(out.comparisons==38*38 && out.swaps==2 && out.order_writes==GPM2_RACE_GRID_SLOTS);
    CHECK(order[0]==1 && order[1]==2 && order[2]==0 && order[3]==3);
    CHECK(order[25]==25);

    memset(cars,0,sizeof(cars));
    for (i=0;i<GPM2_RACE_GRID_SLOTS;i++) order[i]=-1;
    test_put_s16(cars[4],0x04,-5); cars[4][0x514]=5;
    CHECK(gpm2_race_frame_order_sort(&cars[0][0],5,order,&out)==1);
    CHECK(out.active_cars==1);
    CHECK(order[0]==0 && order[3]==3 && order[4]==5 && order[25]==26);
    CHECK(gpm2_race_frame_order_sort(0,5,order,&out)==-1);
}

static void test_race_order0_active_car(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    memset(cars,0,sizeof(cars));
    cars[2][0x514]=5;
    CHECK(gpm2_race_order0_active_car(&cars[0][0],0,5)==2);
    cars[1][0x514]=0x19;
    CHECK(gpm2_race_order0_active_car(&cars[0][0],0,5)==1);
    test_put_s16(cars[4],0x0c,1);
    cars[4][0x514]=5;
    CHECK(gpm2_race_order0_active_car(&cars[0][0],1,5)==4);
    CHECK(gpm2_race_order0_active_car(&cars[0][0],2,5)==0);
    CHECK(gpm2_race_order0_active_car(0,0,5)==-1);
}

static void test_race_zero_roll_helper(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    static uint8_t drivers[40 * 174];
    gpm2_race_zero_roll_in_t in;
    gpm2_race_zero_roll_out_t out;
    gpm2_rng_t rng;
    int32_t i;

    memset(cars,0,sizeof(cars));
    memset(drivers,0,sizeof(drivers));
    memset(&in,0,sizeof(in));
    in.cars_flat=&cars[0][0];
    in.driver_records=drivers;
    gpm2_msvc_srand(&rng,1u);
    CHECK(gpm2_race_zero_roll_helper(&in,&rng,&out)==1);
    CHECK(out.scanned_cars==GPM2_RACE_CAR_COUNT && out.participants==0);
    CHECK(out.retired_count==0 && out.active_count==0 && out.helper_events==0);

    cars[0][0x514]=5; test_put_s16(cars[0],0x06,0x82); test_put_s16(cars[0],0x22,2);
    cars[1][0x514]=0x19; test_put_s16(cars[1],0x06,0x82); test_put_s16(cars[1],0x22,3);
    cars[2][0x514]=5; test_put_s16(cars[2],0x06,1);
    drivers[2*174]=0x21;
    drivers[3*174]=0x81;
    memset(&out,0,sizeof(out));
    CHECK(gpm2_race_zero_roll_helper(&in,&rng,&out)==1);
    CHECK(out.participants==3 && out.retired_count==2 && out.active_count==1);
    CHECK(out.random_rolls==0 && out.helper_events==1);
    CHECK(out.helper_form==1 && out.helper_value==2);

    memset(cars,0,sizeof(cars));
    memset(drivers,0,sizeof(drivers));
    for (i=0;i<8;i++) {
        cars[i][0x514]=5;
        test_put_s16(cars[i],0x06,0x82);
        test_put_s16(cars[i],0x22,(int16_t)i);
        drivers[i*174]=(uint8_t)(0x40+i);
    }
    cars[8][0x514]=5; test_put_s16(cars[8],0x06,1);
    cars[9][0x514]=0x19; test_put_s16(cars[9],0x06,1);
    drivers[2*174]=0x81;

    gpm2_msvc_srand(&rng,4660u);
    memset(&out,0,sizeof(out));
    CHECK(gpm2_race_zero_roll_helper(&in,&rng,&out)==1);
    CHECK(out.participants==10 && out.retired_count==8 && out.active_count==2);
    CHECK(out.random_rolls==1 && out.helper_events==1);
    CHECK(out.helper_form==2 && out.helper_value==2);

    gpm2_msvc_srand(&rng,1u);
    memset(&out,0,sizeof(out));
    CHECK(gpm2_race_zero_roll_helper(&in,&rng,&out)==1);
    CHECK(out.random_rolls==2 && out.helper_events==1);
    CHECK(out.helper_form==3 && out.helper_value==1);
    CHECK(out.helper_values[0]==0x41);
    CHECK(out.helper_values[1]==-127);
    CHECK(out.helper_values[2]==0x43);
}

static void test_race_frame_select_car(void) {
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    int16_t order[3]={1,0,2};
    uint8_t visited[GPM2_RACE_CAR_COUNT];
    static uint8_t zero_drivers[40 * 174];
    static uint8_t speed_setup[1024];
    static uint8_t speed_team[0xe78 + 16];
    static uint8_t speed_track[256];
    gpm2_race_driver_speed_in_t speed_in;
    gpm2_race_frame_select_out_t out;
    gpm2_rng_t rng;

    memset(cars,0,sizeof(cars));
    memset(&speed_in,0,sizeof(speed_in));
    speed_in.setup_records=speed_setup;
    speed_in.team_records=speed_team;
    speed_in.track_rows=speed_track;
    speed_in.track_length=1000;
    test_put_s16(speed_track,8,30000);
    cars[0][0x534]=0; cars[0][0x535]=2;
    test_put_u32(cars[0],0x53c,0); test_put_u32(cars[0],0x540,16000);
    test_put_s16(cars[0],0x53a,100);
    memset(visited,0,sizeof(visited));
    test_put_s16(cars[0],0x06,8);
    test_put_s16(cars[1],0x06,8);
    test_put_s16(cars[2],0x06,0x87);
    gpm2_msvc_srand(&rng,1u);

    CHECK(gpm2_race_frame_select_car(cars,order,visited,0,3,zero_drivers,0,&rng,&out)==1);
    CHECK(out.selected==1 && out.car_index==1 && out.visited_writes==1);
    CHECK(visited[1]==1 && rng.seed==1u);

    cars[1][0x514]=5; test_put_s16(cars[1],0x06,0x82); test_put_s16(cars[1],0x22,1);
    cars[2][0x514]=5; test_put_s16(cars[2],0x06,0x82); test_put_s16(cars[2],0x22,2);
    gpm2_msvc_srand(&rng,10023u);
    CHECK(gpm2_race_frame_select_car(cars,order,visited,1,3,zero_drivers,&speed_in,&rng,&out)==1);
    CHECK(out.selected==1 && out.car_index==0 && out.zero_random_rolls==1);
    CHECK(out.zero_random_events==1 && out.driver_helper_calls==1);
    CHECK(out.zero_helper_events==1 && out.zero_helper_form==1);
    CHECK(out.zero_helper_value==2);
    CHECK(out.driver_speed_steps==1 && out.driver_speed.accumulator_final==100);
    CHECK(out.driver_speed.speed_word_writes==1 && test_s16_at(cars[0],0x530)==100);

    CHECK(gpm2_race_frame_select_car(cars,order,visited,2,3,zero_drivers,0,&rng,&out)==0);
    CHECK(out.selected==0 && out.car_index==2 && out.visited_writes==1);
    CHECK(visited[2]==1);

    visited[1]=1;
    CHECK(gpm2_race_frame_select_car(cars,order,visited,0,3,zero_drivers,0,&rng,&out)==0);
    CHECK(out.selected==0 && out.visited_writes==0);
}

static void test_race_state_tick_lap_clock_prefix(void) {
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t incidents[GPM2_RACE_CAR_COUNT];
    gpm2_race_normal_tick_in_t in;
    gpm2_race_state_tick_out_t out;
    gpm2_rng_t rng;

    memset(cars,0,sizeof(cars));
    memset(incidents,0,sizeof(incidents));
    memset(&in,0,sizeof(in));
    memset(&out,0,sizeof(out));
    gpm2_msvc_srand(&rng,1u);
    test_put_s16(cars[0],0x06,8);
    test_put_s16(cars[0],0x4e4,4);
    test_put_s16(cars[0],0x4e6,59);
    test_put_s16(cars[0],0x4e8,1000);
    cars[0][0x514]=3;
    cars[0][0x21]=1;
    in.lap_clock_enabled=1;
    in.lap_clock_session_mode=4;
    in.lap_clock_incident_bytes=incidents;
    CHECK(gpm2_race_car_state_tick(cars,0,0,0,0,0,&in,&rng,&out)==5);
    CHECK(out.action==GPM2_RACE_STATE_TICK_LAP_CLOCK_RETIRED);
    CHECK(out.lap_clock_applied==1 && out.lap_clock.retire_reason==GPM2_LAP_CLOCK_RETIRE_SLOW);
    CHECK(test_s16_at(cars[0],0x06)==0x82);
    CHECK(test_s16_at(cars[0],0x4e4)==5 && test_s16_at(cars[0],0x4e6)==0 && test_s16_at(cars[0],0x4e8)==0);
    CHECK(cars[0][0x514]==0x17 && incidents[0]==1);
    CHECK(out.lap_clock_message_events==1 && out.lap_clock_network_events==0);
}

static void test_race_state_tick_lap_clock_action_forward(void) {
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t incidents[GPM2_RACE_CAR_COUNT];
    gpm2_race_normal_tick_in_t in;
    gpm2_race_state_tick_out_t out;
    gpm2_rng_t rng;

    memset(cars,0,sizeof(cars));
    memset(incidents,0,sizeof(incidents));
    memset(&in,0,sizeof(in));
    gpm2_msvc_srand(&rng,1u);
    test_put_s16(cars[0],0x06,8);
    test_put_s16(cars[0],0x4e4,4);
    test_put_s16(cars[0],0x4e6,59);
    test_put_s16(cars[0],0x4e8,1000);
    cars[0][0x514]=3;
    cars[0][0x21]=1;
    in.lap_clock_enabled=1;
    in.lap_clock_session_mode=5;
    in.lap_clock_network_active=1;
    in.lap_clock_incident_bytes=incidents;
    in.lap_clock_action_freeze_word=0;
    in.lap_clock_action_network_flags=0;

    CHECK(gpm2_race_car_state_tick(cars,0,0,0,0,0,&in,&rng,&out)==5);
    CHECK(out.lap_clock_network_events==1);
    CHECK(out.lap_clock_action.inner_calls==1);
    CHECK(out.lap_clock_action.args[0]==1 && out.lap_clock_action.args[1]==0);
    CHECK(out.lap_clock_action.args[2]==0x70 && out.lap_clock_action.args[3]==0x82);
    CHECK(out.lap_clock_action.args[4]==0x17);

    memset(cars,0,sizeof(cars));
    memset(incidents,0,sizeof(incidents));
    test_put_s16(cars[0],0x06,8);
    test_put_s16(cars[0],0x4e4,4);
    test_put_s16(cars[0],0x4e6,59);
    test_put_s16(cars[0],0x4e8,1000);
    cars[0][0x514]=3;
    cars[0][0x21]=1;
    in.lap_clock_action_network_flags=8;
    CHECK(gpm2_race_car_state_tick(cars,0,0,0,0,0,&in,&rng,&out)==5);
    CHECK(out.lap_clock_network_events==1);
    CHECK(out.lap_clock_action.inner_calls==0);

    memset(cars,0,sizeof(cars));
    memset(incidents,0,sizeof(incidents));
    test_put_s16(cars[0],0x06,8);
    test_put_s16(cars[0],0x4e4,4);
    test_put_s16(cars[0],0x4e6,59);
    test_put_s16(cars[0],0x4e8,1000);
    cars[0][0x514]=3;
    cars[0][0x21]=1;
    in.lap_clock_session_mode=4;
    in.lap_clock_action_freeze_word=1;
    in.lap_clock_action_network_flags=0;
    CHECK(gpm2_race_car_state_tick(cars,0,0,0,0,0,&in,&rng,&out)==5);
    CHECK(out.lap_clock_action.inner_calls==1);
}

static void test_race_seed_frame_car_order(void) {
    int16_t order_words[GPM2_RACE_CAR_COUNT];
    int32_t i;
    for (i=0;i<GPM2_RACE_CAR_COUNT;i++) order_words[i]=-1;
    CHECK(gpm2_race_seed_frame_car_order(0,5,4,order_words)==0);
    CHECK(order_words[0]==-1);
    CHECK(gpm2_race_seed_frame_car_order(0,2,4,order_words)==1);
    CHECK(order_words[0]==0 && order_words[1]==1 && order_words[2]==2 && order_words[3]==3);
    CHECK(order_words[4]==-1);
    for (i=0;i<GPM2_RACE_CAR_COUNT;i++) order_words[i]=-1;
    CHECK(gpm2_race_seed_frame_car_order(8,5,2,order_words)==1);
    CHECK(order_words[0]==0 && order_words[1]==1 && order_words[2]==-1);
}

static void test_race_count_active_cars(void) {
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint16_t active_word;
    uint16_t copied_word;
    uint8_t marker_byte;
    gpm2_race_active_count_out_t out;

    memset(cars,0,sizeof(cars));
    active_word=99; copied_word=88; marker_byte=77;
    test_put_s16(cars[0],0x06,8);
    test_put_s16(cars[0],0x6c,1000);
    test_put_s16(cars[1],0x06,0x87);
    test_put_s16(cars[2],0x06,8);
    cars[2][0x514]=8;
    gpm2_race_count_active_cars(cars,3,&active_word,&copied_word,&marker_byte,&out);
    CHECK(out.active_count==1 && out.overtake_markers==1 && out.scanned_cars==3);
    CHECK(active_word==1 && copied_word==1 && marker_byte==1);

    memset(cars,0,sizeof(cars));
    test_put_s16(cars[0],0x06,0x82);
    test_put_s16(cars[1],0x06,0x8d);
    test_put_s16(cars[2],0x06,0x13);
    test_put_s16(cars[3],0x06,0x8e);
    test_put_s16(cars[4],0x06,8);
    gpm2_race_count_active_cars(cars,5,&active_word,&copied_word,&marker_byte,&out);
    CHECK(out.active_count==1 && active_word==1 && copied_word==1 && marker_byte==0);
}

static void test_wave15_state80_tick(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    static uint8_t tilemap[GPM2_RACE_TILEMAP_BYTES];
    gpm2_race_state80_out_t out;
    int32_t f,r;
    memset(car,0,sizeof(car)); memset(tilemap,0,sizeof(tilemap));
    test_put_s16(car,0x06,0x80); test_put_s16(car,0x00,100); test_put_s16(car,0x02,100);
    test_put_s16(car,0x0a,15); test_put_s16(car,0x62,6); car[0x6a]=0x13;
    gpm2_race_evade_tile_offsets(100,101,&f,&r); tilemap[f]=0x60; tilemap[r]=0x60;
    CHECK(gpm2_race_state80_tick(car,tilemap,&out)==1);
    CHECK(out.moved==1 && out.exited==1);
    CHECK(test_s16_at(car,0x0a)==0);
    CHECK(test_s16_at(car,0x00)!=100 || test_s16_at(car,0x02)!=101);
    CHECK(test_s16_at(car,0x06)==0x8c && car[0x6a]==0 && test_s16_at(car,0x62)==0);

    {
        uint8_t state_cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
        gpm2_race_state_tick_out_t state_out;
        memset(state_cars,0,sizeof(state_cars));
        test_put_s16(state_cars[0],0x06,0x80);
        test_put_s16(state_cars[0],0x00,100);
        test_put_s16(state_cars[0],0x02,100);
        test_put_s16(state_cars[0],0x62,6);
        memset(&state_out,0,sizeof(state_out));
        CHECK(gpm2_race_car_state_tick(state_cars,0,0,tilemap,0,0,0,0,&state_out)==3);
        CHECK(state_out.action==GPM2_RACE_STATE_TICK_OFFLINE);
        CHECK(state_out.offline.moved==1);
    }
}

static void test_wave15_spin_recovery_tick(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_spin_recovery_out_t out;

    memset(car, 0, sizeof(car));
    test_put_s16(car, 0x06, 0x83);
    test_put_s16(car, 0x0a, 15);
    car[0x6a] = 10;
    CHECK(gpm2_race_spin_recovery_tick(car, 0, 0, &out) == 1);
    CHECK(out.exited == 0);
    CHECK(test_s16_at(car, 0x0a) == 0);
    CHECK(car[0x6a] == 11);
    CHECK(test_s16_at(car, 0x06) == 0x83);

    CHECK(gpm2_race_spin_recovery_tick(car, 0, 0, &out) == 1);
    CHECK(out.exited == 1);
    CHECK(test_s16_at(car, 0x06) == 8);
    CHECK(test_s16_at(car, 0x62) == 0);
    CHECK(car[0x6a] == 0);

    memset(car, 0, sizeof(car));
    test_put_s16(car, 0x06, 0x83);
    test_put_s16(car, 0x0a, 15);
    car[0x6a] = 11;
    {
        gpm2_track_t track;
        memset(&track, 0, sizeof(track));
        track.trd_row_count = 3;
        track.trd_rows[2].x = 111;
        track.trd_rows[2].y = 122;
        track.trd_rows[2].heading = 9;
        memset(car, 0, sizeof(car));
        test_put_s16(car, 0x06, 0x83);
        test_put_s16(car, 0x04, 4);
        car[0x6a] = 11;
        memset(&out, 0, sizeof(out));
        CHECK(gpm2_race_spin_recovery_tick(car, &track, 0, &out) == 1);
        CHECK(out.exited == 1);
        CHECK(test_s16_at(car, 0x0a) == 9);
        CHECK(test_s16_at(car, 0x00) == 111);
        CHECK(test_s16_at(car, 0x02) == 122);
        CHECK(test_s16_at(car, 0x06) == 8);

        memset(car, 0, sizeof(car));
        test_put_s16(car, 0x06, 0x83);
        test_put_s16(car, 0x04, 4);
        car[0x6a] = 11;
        memset(&out, 0, sizeof(out));
        CHECK(gpm2_race_spin_recovery_tick(car, &track, 1, &out) == 1);
        CHECK(out.terminal_collision == 1);
        CHECK(test_s16_at(car, 0x06) == 0x8c);
    }

    {
        uint8_t state_cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
        gpm2_race_state_tick_out_t state_out;
        memset(state_cars, 0, sizeof(state_cars));
        memcpy(state_cars[0], car, sizeof(car));
        gpm2_track_t track;
        gpm2_race_normal_tick_in_t normal_in;
        memset(&track, 0, sizeof(track));
        track.trd_row_count = 3;
        track.trd_rows[2].x = 111;
        track.trd_rows[2].y = 122;
        track.trd_rows[2].heading = 9;
        memset(&normal_in, 0, sizeof(normal_in));
        normal_in.interaction_car_count = 2;
        test_put_s16(state_cars[0], 0x04, 4);
        test_put_s16(state_cars[0], 0x06, 0x83);
        state_cars[0][0x6a] = 11;
        test_put_s16(state_cars[1], 0x00, 111);
        test_put_s16(state_cars[1], 0x02, 122);
        test_put_s16(state_cars[1], 0x06, 8);
        memset(&state_out, 0, sizeof(state_out));
        CHECK(gpm2_race_car_state_tick(state_cars, 0, &track, 0, 0, 0, &normal_in, 0, &state_out) == 2);
        CHECK(state_out.action == GPM2_RACE_STATE_TICK_SPIN);
        CHECK(state_out.spin.exited == 1);
        CHECK(state_out.spin.terminal_collision == 1);
        CHECK(test_s16_at(state_cars[0], 0x06) == 0x8c);
    }
}

static void test_wave14_surface_tile_tail(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    static uint8_t tilemap[GPM2_RACE_TILEMAP_BYTES];
    gpm2_track_t track;
    gpm2_race_surface_tail_in_t in;
    gpm2_race_surface_tail_out_t out;
    int32_t index;
    int32_t center_index;

    memset(&track, 0, sizeof(track));
    memset(tilemap, 0, sizeof(tilemap));
    track.track_length = 20;
    track.trd_row_count = 10;
    track.trk_word_count = 64;
    for (index = 0; index < 10; index++) {
        track.trd_rows[index].x = 100;
        track.trd_rows[index].y = 100;
        track.trd_rows[index].heading = 8;
    }
    for (index = 0; index < 64; index += 2) {
        track.trk_words[index] = 104;
        track.trk_words[index + 1] = 104;
    }
    center_index = 100 * 640 + 100;

    memset(car, 0, sizeof(car));
    memset(&in, 0, sizeof(in));
    in.session_mode = 5;
    test_put_s16(car, 0x04, 12);
    test_put_s16(car, 0x28, 4);
    tilemap[center_index] = 0x69;
    CHECK(gpm2_race_surface_tile_tail(car, &track, tilemap, &in, &out) == 1);
    CHECK(out.tile == 0x69 && out.speed_zone == 1);
    CHECK(test_s16_at(car, 0x5a6) == 1);
    CHECK(test_s16_at(car, 0x0a) == 8);
    CHECK(test_s16_at(car, 0x28) == 0);
    CHECK(test_s16_at(car, 0x7a) == 1);

    memset(car, 0, sizeof(car));
    test_put_s16(car, 0x04, 12);
    tilemap[center_index] = 0x71;
    CHECK(gpm2_race_surface_tile_tail(car, &track, tilemap, &in, &out) == 1);
    CHECK(test_s16_at(car, 0x6c) == 0x71 && out.lane_marker_written == 1);

    memset(car, 0, sizeof(car));
    test_put_s16(car, 0x04, 12);
    test_put_s16(car, 0x00, 100);
    test_put_s16(car, 0x02, 100);
    car[0x21] = 2;
    test_put_s16(car, 0x1e, 20);
    car[0x5e] = 2;
    test_put_s16(car, 0x578, 9);
    test_put_s16(car, 0x57a, 9);
    tilemap[center_index] = 0x70;
    CHECK(gpm2_race_surface_tile_tail(car, &track, tilemap, &in, &out) == 1);
    CHECK(out.pit_entry == 1 && out.pit_slot == 0);
    CHECK(test_s16_at(car, 0x06) == 0x84);
    CHECK(test_s16_at(car, 0x578) == 0 && test_s16_at(car, 0x57a) == 0);
    CHECK(test_s16_at(car, 0x0e) == 0 && test_s16_at(car, 0x6c) == 0x73);
    CHECK(test_s16_at(car, 0x00) == 96 && test_s16_at(car, 0x02) == 96);

    memset(car, 0, sizeof(car));
    memset(&out, 0, sizeof(out));
    test_put_s16(car, 0x04, 12);
    car[0x21] = 2;
    test_put_s16(car, 0x1e, 20);
    car[0x5e] = 2;
    test_put_s16(car, 0x78, 1);
    tilemap[center_index] = 0x70;
    CHECK(gpm2_race_surface_tile_tail(car, &track, tilemap, &in, &out) == 1);
    CHECK(out.pit_notification_events == 2);

    memset(car, 0, sizeof(car));
    test_put_s16(car, 0x04, 12);
    test_put_s16(car, 0x06, 0x0f);
    test_put_s16(car, 0x6c, 0x71);
    car[0x21] = 1;
    tilemap[center_index] = 0x73;
    CHECK(gpm2_race_surface_tile_tail(car, &track, tilemap, &in, &out) == 1);
    CHECK(test_s16_at(car, 0x6c) == 0x73);
    CHECK(test_s16_at(car, 0x06) == 8 && out.state8_written == 1);
}

static void test_wave13_probe_collision_scan(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    int16_t last;

    memset(cars, 0, sizeof(cars));
    test_put_s16(cars[0], 0x06, 8);
    test_put_s16(cars[0], 0x0a, 8);
    test_put_s16(cars[1], 0x00, 100);
    test_put_s16(cars[1], 0x02, 97);
    test_put_s16(cars[1], 0x06, 8);
    test_put_s16(cars[2], 0x00, 100);
    test_put_s16(cars[2], 0x02, 97);
    test_put_s16(cars[2], 0x06, 8);
    last = 0;
    CHECK(gpm2_race_collision_scan_probe(cars, GPM2_RACE_CAR_COUNT, 0, 100, 100, &last) == 1);
    CHECK(last == 1);

    test_put_s16(cars[0], 0x06, 0x80);
    last = 0;
    CHECK(gpm2_race_collision_scan_probe(cars, GPM2_RACE_CAR_COUNT, 0, 100, 100, &last) == 0);
    CHECK(last == 0);

    test_put_s16(cars[0], 0x06, 8);
    cars[1][0x18] = 1;
    last = 0;
    CHECK(gpm2_race_collision_scan_probe(cars, GPM2_RACE_CAR_COUNT, 0, 100, 100, &last) == 1);
    CHECK(last == 2);
}

static void test_wave13_post_collision_resolution(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t zero_flags[GPM2_RACE_CAR_COUNT];
    uint8_t in_progress;
    gpm2_race_post_collision_in_t in;
    gpm2_race_post_collision_out_t out;
    gpm2_rng_t rng;

    memset(cars, 0, sizeof(cars));
    memset(zero_flags, 0, sizeof(zero_flags));
    in_progress = 0;
    test_put_s16(cars[0], 0x04, 10);
    test_put_s16(cars[0], 0x06, 8);
    test_put_s16(cars[0], 0x0c, 4);
    test_put_s16(cars[0], 0x68, 5);
    test_put_s16(cars[0], 0x00, 100);
    test_put_s16(cars[0], 0x02, 100);
    test_put_s16(cars[1], 0x04, 14);
    test_put_s16(cars[1], 0x06, 9);
    test_put_s16(cars[1], 0x0c, 5);
    test_put_s16(cars[1], 0x00, 120);
    test_put_s16(cars[1], 0x02, 110);
    cars[0][0x18] = 3;
    cars[1][0x18] = 7;
    memset(&in, 0, sizeof(in));
    in.session_mode = 5;
    in.threshold = 100;
    in.self_pace = 5000;
    in.other_pace = 4000;
    in.overtake_in_progress = &in_progress;
    in.zero_flags = zero_flags;

    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_post_collision_resolution(cars, 0, 1, 10, &in, &rng, &out) == 1);
    CHECK(out.action == GPM2_POST_COLLISION_SWAP);
    CHECK(test_s16_at(cars[0], 0x04) == 14);
    CHECK(test_s16_at(cars[1], 0x04) == 10);
    CHECK(test_s16_at(cars[0], 0x06) == 9);
    CHECK(test_s16_at(cars[1], 0x06) == 8);
    CHECK(cars[0][0x18] == 7 && cars[1][0x18] == 3);
    CHECK(test_s16_at(cars[0], 0x00) == 120);
    CHECK(test_s16_at(cars[1], 0x00) == 100);

    memset(cars, 0, sizeof(cars));
    memset(zero_flags, 0, sizeof(zero_flags));
    in_progress = 0;
    test_put_s16(cars[0], 0x04, 10);
    test_put_s16(cars[0], 0x06, 8);
    test_put_s16(cars[0], 0x0c, 4);
    test_put_s16(cars[0], 0x0a, 8);
    test_put_s16(cars[0], 0x0e, 100);
    test_put_s16(cars[0], 0x6c, 0x71);
    test_put_s16(cars[0], 0x00, 100);
    test_put_s16(cars[0], 0x02, 100);
    test_put_s16(cars[1], 0x04, 14);
    test_put_s16(cars[1], 0x0c, 3);
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_post_collision_resolution(cars, 0, 1, 10, &in, &rng, &out) == 1);
    CHECK(out.action == GPM2_POST_COLLISION_MANEUVER);
    CHECK(out.overtake_commentary_rolls == 1);
    CHECK(out.crash_resolution.crash == 0);
    CHECK(test_s16_at(cars[0], 0x00) == 109);
    CHECK(test_s16_at(cars[0], 0x02) == 100);
    CHECK(test_s16_at(cars[0], 0x6c) == 1000);
    CHECK(in_progress == 1);
    CHECK(test_s16_at(cars[0], 0x0e) == 0);
    CHECK(test_s16_at(cars[0], 0x04) == 10);

    memset(cars, 0, sizeof(cars));
    memset(zero_flags, 0, sizeof(zero_flags));
    in_progress = 0;
    test_put_s16(cars[0], 0x04, 10);
    test_put_s16(cars[0], 0x06, 8);
    test_put_s16(cars[0], 0x0c, 4);
    test_put_s16(cars[0], 0x0a, 8);
    test_put_s16(cars[0], 0x0e, 100);
    test_put_s16(cars[0], 0x6c, 0x71);
    test_put_s16(cars[0], 0x00, 100);
    test_put_s16(cars[0], 0x02, 100);
    test_put_s16(cars[1], 0x04, 14);
    test_put_s16(cars[1], 0x0c, 3);
    test_put_s16(cars[1], 0x0a, 6);
    gpm2_msvc_srand(&rng, 42);
    CHECK(gpm2_race_post_collision_resolution(cars, 0, 1, 10, &in, &rng, &out) == 1);
    CHECK(out.action == GPM2_POST_COLLISION_MANEUVER);
    CHECK(out.crash_resolution.crash == 1);
    CHECK(test_s16_at(cars[0], 0x06) == 0x80);
    CHECK(cars[0][0x6a] == 0);
    CHECK(test_s16_at(cars[0], 0x62) == 8);
    CHECK(zero_flags[0] >= 10 && zero_flags[0] <= 12);
    CHECK(test_s16_at(cars[0], 0x04) == 10);

    memset(cars, 0, sizeof(cars));
    in_progress = 0;
    test_put_s16(cars[0], 0x04, 10);
    test_put_s16(cars[0], 0x0c, 4);
    test_put_s16(cars[0], 0x0e, 100);
    test_put_s16(cars[0], 0x6c, 0x71);
    cars[0][0x16] = 6;
    test_put_s16(cars[1], 0x0c, 3);
    in.other_pace = 4000;
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_post_collision_resolution(cars, 0, 1, 10, &in, &rng, &out) == 1);
    CHECK(out.action == GPM2_POST_COLLISION_NONE);
    CHECK(test_s16_at(cars[0], 0x6c) == 0x71);
    CHECK(in_progress == 0);

    memset(cars, 0, sizeof(cars));
    in_progress = 0;
    test_put_s16(cars[0], 0x0e, 250);
    test_put_s16(cars[0], 0x6c, 0x71);
    test_put_s16(cars[1], 0x0c, 3);
    in.other_pace = 6000;
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_post_collision_resolution(cars, 0, 1, 10, &in, &rng, &out) == 1);
    CHECK(out.action == GPM2_POST_COLLISION_BLOCKED);
    CHECK(test_s16_at(cars[0], 0x0e) == 70);
}

static int32_t wave13_lap_hook_calls;
static int32_t wave13_lap_hook_seen_xy;
static int16_t wave13_lap_hook_pos;

static int32_t wave13_lap_hook(int32_t car_index, void *user) {
    uint8_t (*cars)[GPM2_RACE_CAR_RECORD_SIZE] = user;
    (void)car_index;
    wave13_lap_hook_calls++;
    wave13_lap_hook_pos = test_s16_at(cars[0], 0x04);
    wave13_lap_hook_seen_xy = test_s16_at(cars[0], 0x00) == 100 &&
                              test_s16_at(cars[0], 0x02) == 100;
    return 7;
}

static void test_wave13_normal_driving_tick_prefix(void) {
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    static uint8_t tilemap[GPM2_RACE_TILEMAP_BYTES];
    int8_t driver_bytes[GPM2_RACE_CAR_COUNT];
    uint8_t zero_flags[GPM2_RACE_CAR_COUNT];
    gpm2_track_t track;
    gpm2_race_collision_scan_in_t scan;
    gpm2_race_post_collision_in_t post;
    gpm2_race_lap_completion_core_in_t lap_core_in;
    gpm2_race_lap_finish_in_t lap_finish_in;
    gpm2_race_lap_completion_compose_in_t lap_compose_in;
    int32_t lap_finish_count;
    int16_t lap_first_finisher;
    gpm2_race_normal_tick_in_t in;
    gpm2_race_normal_tick_out_t out;
    gpm2_rng_t rng;
    uint8_t post_in_progress;
    int32_t stuck_car;
    int32_t stuck_ticks;
    int16_t last;
    int32_t index;
    int32_t forward;
    int32_t rear;

    memset(cars, 0, sizeof(cars));
    memset(driver_bytes, 0, sizeof(driver_bytes));
    memset(zero_flags, 0, sizeof(zero_flags));
    memset(&track, 0, sizeof(track));
    memset(tilemap, 0, sizeof(tilemap));
    track.track_length = 20;
    track.trd_row_count = 10;
    track.trk_word_count = 64;
    for (index = 0; index < 10; index++) {
        track.trd_rows[index].x = 100;
        track.trd_rows[index].y = 100;
        track.trd_rows[index].heading = 8;
        track.trd_rows[index].word4 = 20000;
    }
    for (index = 0; index < 64; index += 2) {
        track.trk_words[index] = 104;
        track.trk_words[index + 1] = 104;
    }
    test_put_s16(cars[0], 0x00, 100);
    test_put_s16(cars[0], 0x02, 100);
    test_put_s16(cars[0], 0x04, 10);
    test_put_s16(cars[0], 0x06, 8);
    test_put_s16(cars[0], 0x0c, 4);
    test_put_s16(cars[0], 0x0e, 100);
    test_put_s16(cars[0], 0x6c, 0x73);
    gpm2_race_evade_tile_offsets(100, 100, &forward, &rear);
    tilemap[forward] = 0x60;
    tilemap[rear] = 0x60;
    last = 0;
    memset(&scan, 0, sizeof(scan));
    scan.session_mode = 5;
    scan.car_count = GPM2_RACE_CAR_COUNT;
    scan.driver_count = GPM2_RACE_CAR_COUNT;
    scan.driver_collision_bytes = driver_bytes;
    scan.zero_flags = zero_flags;
    scan.track = &track;
    scan.tilemap = tilemap;
    scan.track_length = 20;
    scan.wrap_scalar = 10;
    scan.last_collision_index = &last;
    memset(&in, 0, sizeof(in));
    in.collision_scan = &scan;
    in.first_lap_helper_result = 0;
    in.lap_completion_hook = wave13_lap_hook;
    in.lap_completion_user = cars;
    in.movement_pace_valid = 1;
    in.movement_pace = 36000;
    gpm2_msvc_srand(&rng, 1);

    CHECK(gpm2_race_normal_driving_position_tick(cars, 0, &track, tilemap, 100, 0,
                                                 &in, &rng, &out) == 1);
    CHECK(out.movement_pace_applied == 1 && out.movement_dead_scale == 17);
    CHECK(out.movement_accum_before == 100 && out.movement_accum_after == 1760);
    CHECK(test_s16_at(cars[0], 0x0e) == 1760);
    in.movement_pace_valid = 0;
    CHECK(test_s16_at(cars[0], 0x04) == 12);
    CHECK(test_s16_at(cars[0], 0x68) == 0);
    CHECK(out.xy_applied == 1 && out.lap_completion_calls == 0);

    test_put_s16(cars[0], 0x04, 10);
    test_put_s16(cars[0], 0x0e, 100);
    test_put_s16(cars[1], 0x00, 100);
    test_put_s16(cars[1], 0x02, 100);
    test_put_s16(cars[1], 0x04, 14);
    test_put_s16(cars[1], 0x06, 8);
    test_put_s16(cars[1], 0x0c, 3);
    CHECK(gpm2_race_normal_driving_position_tick(cars, 0, &track, tilemap, 100, 0,
                                                 &in, &rng, &out) == 2);
    CHECK(out.collision_detected == 1 && out.xy_applied == 0);
    CHECK(test_s16_at(cars[0], 0x04) == 10);
    CHECK(test_s16_at(cars[0], 0x68) == 1);

    test_put_s16(cars[0], 0x04, 10);
    test_put_s16(cars[0], 0x0e, 100);
    test_put_s16(cars[0], 0x68, 0);
    test_put_s16(cars[0], 0x6c, 0x71);
    post_in_progress = 0;
    memset(&post, 0, sizeof(post));
    post.session_mode = 5;
    post.threshold = 100;
    post.self_pace = 5000;
    post.other_pace = 4000;
    post.overtake_in_progress = &post_in_progress;
    post.zero_flags = zero_flags;
    in.post_collision = &post;
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_normal_driving_position_tick(cars, 0, &track, tilemap, 100, 0,
                                                 &in, &rng, &out) == 2);
    CHECK(out.post_collision.action == GPM2_POST_COLLISION_MANEUVER);
    CHECK(test_s16_at(cars[0], 0x00) == 109);
    CHECK(test_s16_at(cars[0], 0x6c) == 1000);
    CHECK(post_in_progress == 1);
    in.post_collision = 0;

    memset(cars[1], 0, sizeof(cars[1]));
    test_put_s16(cars[0], 0x04, 18);
    test_put_s16(cars[0], 0x0e, 100);
    test_put_s16(cars[0], 0x68, 0);
    test_put_s16(cars[0], 0x6c, 0x73);
    test_put_s16(cars[0], 0x00, 100);
    test_put_s16(cars[0], 0x02, 100);
    wave13_lap_hook_calls = 0;
    wave13_lap_hook_seen_xy = 0;
    CHECK(gpm2_race_normal_driving_position_tick(cars, 0, &track, tilemap, 100, 0,
                                                 &in, &rng, &out) == 1);
    CHECK(test_s16_at(cars[0], 0x04) == 2);
    CHECK(test_s16_at(cars[0], 0x0e) == 0);
    CHECK(out.lap_completion_calls == 1 && out.lap_completion_result == 7);
    CHECK(wave13_lap_hook_calls == 1 && wave13_lap_hook_seen_xy == 1);
    CHECK(wave13_lap_hook_pos == 2);

    scan.session_mode = 4;
    test_put_s16(cars[0], 0x04, 18);
    test_put_s16(cars[0], 0x0e, 100);
    test_put_s16(cars[0], 0x1a, 0);
    wave13_lap_hook_calls = 0;
    CHECK(gpm2_race_normal_driving_position_tick(cars, 0, &track, tilemap, 100, 0,
                                                 &in, &rng, &out) == 1);
    CHECK(out.lap_completion_calls == 0);
    CHECK(wave13_lap_hook_calls == 0);
    CHECK(test_s16_at(cars[0], 0x1a) == 1);
    scan.session_mode = 5;

    memset(cars, 0, sizeof(cars));
    memset(&scan, 0, sizeof(scan));
    scan.session_mode = 5;
    scan.car_count = GPM2_RACE_CAR_COUNT;
    scan.driver_count = GPM2_RACE_CAR_COUNT;
    scan.driver_collision_bytes = driver_bytes;
    scan.zero_flags = zero_flags;
    scan.track = &track;
    scan.tilemap = tilemap;
    scan.track_length = 20;
    scan.wrap_scalar = 10;
    scan.last_collision_index = &last;
    memset(&in, 0, sizeof(in));
    in.collision_scan = &scan;
    in.interaction_flag = 1;
    in.interaction_car_count = GPM2_RACE_CAR_COUNT;
    in.stuck_car = &stuck_car;
    in.stuck_ticks = &stuck_ticks;
    stuck_car = 1;
    stuck_ticks = 0;
    test_put_s16(cars[0], 0x04, 10);
    test_put_s16(cars[0], 0x0e, 100);
    test_put_s16(cars[0], 0x0a, 8);
    test_put_s16(cars[0], 0x00, 100);
    test_put_s16(cars[0], 0x02, 100);
    test_put_s16(cars[0], 0x6c, 0x73);
    test_put_s16(cars[1], 0x00, 102);
    test_put_s16(cars[1], 0x02, 98);
    test_put_s16(cars[1], 0x06, 8);
    memset(&out, 0, sizeof(out));
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_normal_driving_position_tick(cars, 0, &track, tilemap, 100, 0,
                                                 &in, &rng, &out) == 3);
    CHECK(out.interaction_hit == 1 && out.xy_applied == 0);
    CHECK(test_s16_at(cars[0], 0x04) == 10);
    CHECK(stuck_car == 0 && stuck_ticks == 0);
    CHECK(out.interaction_spun == 1);
    CHECK(test_s16_at(cars[0], 0x06) == 0x83);
    CHECK(cars[0][0x6a] == 0);
    CHECK(test_s16_at(cars[0], 0x62) == 8);

    test_put_s16(cars[0], 0x04, 10);
    test_put_s16(cars[0], 0x0e, 100);
    test_put_s16(cars[0], 0x06, 8);
    test_put_s16(cars[1], 0x00, 102);
    test_put_s16(cars[1], 0x02, 99);
    stuck_car = 0;
    stuck_ticks = 7;
    memset(&out, 0, sizeof(out));
    CHECK(gpm2_race_normal_driving_position_tick(cars, 0, &track, tilemap, 100, 0,
                                                 &in, &rng, &out) == 3);
    CHECK(out.interaction_spun == 1 && stuck_ticks == 8);

    test_put_s16(cars[0], 0x04, 10);
    test_put_s16(cars[0], 0x0e, 100);
    test_put_s16(cars[0], 0x06, 8);
    test_put_s16(cars[1], 0x00, 200);
    test_put_s16(cars[1], 0x02, 200);
    stuck_car = 0;
    stuck_ticks = 4;
    memset(&out, 0, sizeof(out));
    CHECK(gpm2_race_normal_driving_position_tick(cars, 0, &track, tilemap, 100, 0,
                                                 &in, &rng, &out) == 1);
    CHECK(stuck_car == 99 && stuck_ticks == 0);

    memset(cars, 0, sizeof(cars));
    memset(&scan, 0, sizeof(scan));
    scan.session_mode = 5;
    scan.car_count = GPM2_RACE_CAR_COUNT;
    scan.driver_count = GPM2_RACE_CAR_COUNT;
    scan.driver_collision_bytes = driver_bytes;
    scan.zero_flags = zero_flags;
    scan.track = &track;
    scan.tilemap = tilemap;
    scan.track_length = 20;
    scan.wrap_scalar = 10;
    scan.last_collision_index = &last;
    memset(&in, 0, sizeof(in));
    in.collision_scan = &scan;
    test_put_s16(cars[0], 0x04, 10);
    test_put_s16(cars[0], 0x0e, 100);
    test_put_s16(cars[0], 0x00, 100);
    test_put_s16(cars[0], 0x02, 100);
    test_put_s16(cars[0], 0x6c, 0x73);
    memset(cars[1], 0, sizeof(cars[1]));
    test_put_s16(cars[0], 0x04, 18);
    test_put_s16(cars[0], 0x0e, 100);
    test_put_s16(cars[0], 0x6c, 0x73);
    test_put_s16(cars[0], 0x4e4, 1);
    test_put_s16(cars[0], 0x4e6, 10);
    test_put_s16(cars[0], 0x4e8, 10);
    memset(&lap_core_in, 0, sizeof(lap_core_in));
    lap_core_in.session_mode = 5;
    lap_core_in.car_index = 0;
    in.lap_completion_core = &lap_core_in;
    memset(&out, 0, sizeof(out));
    CHECK(gpm2_race_normal_driving_position_tick(cars, 0, &track, tilemap, 100, 0,
                                                 &in, &rng, &out) == 1);
    CHECK(out.lap_completion_result == 0);
    CHECK(cars[0][0x21] == 1);
    CHECK(out.lap_core.wear_hook_calls == 0);
    CHECK(test_s16_at(cars[0], 0x4e4) == 1);
    in.lap_completion_core = 0;

    memset(cars, 0, sizeof(cars));
    memset(&lap_core_in, 0, sizeof(lap_core_in));
    lap_core_in.session_mode = 5;
    lap_core_in.car_index = 0;
    lap_finish_count = 0;
    lap_first_finisher = -1;
    memset(zero_flags, 1, sizeof(zero_flags));
    memset(&lap_finish_in, 0, sizeof(lap_finish_in));
    lap_finish_in.session_mode = 5;
    lap_finish_in.focus_car = 99;
    lap_finish_in.finish_count = &lap_finish_count;
    lap_finish_in.first_finisher = &lap_first_finisher;
    lap_finish_in.zero_flags = zero_flags;
    memset(&lap_compose_in, 0, sizeof(lap_compose_in));
    lap_compose_in.core = &lap_core_in;
    lap_compose_in.finish = &lap_finish_in;
    lap_compose_in.rng = &rng;
    in.lap_completion_compose = &lap_compose_in;
    in.lap_completion_hook = 0;
    test_put_s16(cars[0], 0x04, 18);
    test_put_s16(cars[0], 0x0e, 100);
    test_put_s16(cars[0], 0x6c, 0x73);
    test_put_s16(cars[0], 0x1e, 20);
    memset(&out, 0, sizeof(out));
    CHECK(gpm2_race_normal_driving_position_tick(cars, 0, &track, tilemap, 100, 0,
                                                 &in, &rng, &out) == 1);
    CHECK(out.lap_compose.core.accepted == 1);
    CHECK(cars[0][0x21] == 1);
    CHECK(out.lap_completion_result == 0);
    in.lap_completion_compose = 0;
    test_put_s16(cars[0], 0x04, 10);
    test_put_s16(cars[0], 0x0e, 100);

    tilemap[100 * 640 + 100] = 0x71;
    memset(&out, 0, sizeof(out));
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_normal_driving_position_tick(cars, 0, &track, tilemap, 100, 0,
                                                 &in, &rng, &out) == 1);
    CHECK(out.surface_tail.tile == 0x71);
    CHECK(test_s16_at(cars[0], 0x6c) == 0x71);
    CHECK(test_s16_at(cars[0], 0x5a6) == 1);
}

static void test_wave12_lap_clock_step(void) {
    int16_t hour;
    int16_t minute;
    int16_t second;
    int16_t fraction;
    int16_t state;
    uint8_t lap;
    gpm2_race_lap_clock_out_t out;

#define W12_CLOCK_RESET() do { hour = 0; minute = 0; second = 0; fraction = 0; state = 8; lap = 1; } while (0)

    /* encoded 400 strips to 4 then increments to tenths count 5 */
    W12_CLOCK_RESET();
    fraction = 400;
    gpm2_race_lap_clock_step(&hour, &minute, &second, &fraction, &state, &lap, 5, &out);
    CHECK(fraction == 5 && out.half_second == 1 && out.fraction_rolled == 0);
    CHECK(second == 0 && state == 8);

    /* encoded 900 strips to 9 then reaches 10: reset fraction, increment seconds */
    W12_CLOCK_RESET();
    fraction = 900;
    gpm2_race_lap_clock_step(&hour, &minute, &second, &fraction, &state, &lap, 4, &out);
    CHECK(out.fraction_rolled == 1 && fraction == 0 && second == 1);
    CHECK(out.retire_reason == GPM2_LAP_CLOCK_CONTINUE);

    /* state 0x8f retires on a fraction roll when seconds are nonzero; with
       zero seconds the dead fraction<2 comparison lets the clock continue */
    W12_CLOCK_RESET();
    fraction = 900; second = 1; state = 0x8f;
    gpm2_race_lap_clock_step(&hour, &minute, &second, &fraction, &state, &lap, 5, &out);
    CHECK(state == 0x82 && second == 1 && out.retire_reason == GPM2_LAP_CLOCK_RETIRE_STATE8F);
    W12_CLOCK_RESET();
    fraction = 900; state = 0x8f;
    gpm2_race_lap_clock_step(&hour, &minute, &second, &fraction, &state, &lap, 5, &out);
    CHECK(state == 0x8f && second == 1 && out.retire_reason == 0);

    /* minute rollover is the only path reaching the mode/slow-lap checks */
    W12_CLOCK_RESET();
    fraction = 900; second = 59;
    gpm2_race_lap_clock_step(&hour, &minute, &second, &fraction, &state, &lap, 4, &out);
    CHECK(second == 0 && minute == 1 && out.second_rolled == 1 && out.retire_reason == 0);

    /* mode 5 plus lap byte zero retires when the first minute turns over */
    W12_CLOCK_RESET();
    fraction = 900; second = 59; lap = 0;
    gpm2_race_lap_clock_step(&hour, &minute, &second, &fraction, &state, &lap, 5, &out);
    CHECK(lap == 1u && state == 0x82);
    CHECK(out.retire_reason == GPM2_LAP_CLOCK_RETIRE_MODE5_FIRST_LAP);

    /* slow-lap retirement at minute 5, independent of mode once prior gates pass */
    W12_CLOCK_RESET();
    fraction = 900; second = 59; minute = 4;
    gpm2_race_lap_clock_step(&hour, &minute, &second, &fraction, &state, &lap, 4, &out);
    CHECK(minute == 5 && state == 0x82 && out.retire_reason == GPM2_LAP_CLOCK_RETIRE_SLOW);

    /* 60 minutes roll into the lap hour and reset the minute, avoiding both checks */
    W12_CLOCK_RESET();
    fraction = 900; second = 59; minute = 59; hour = 1; lap = 0;
    gpm2_race_lap_clock_step(&hour, &minute, &second, &fraction, &state, &lap, 5, &out);
    CHECK(hour == 2 && minute == 0 && out.minute_rolled == 1);
    CHECK(state == 8 && out.retire_reason == 0);

#undef W12_CLOCK_RESET
}

static void test_m6_grid_seed_positions(void) {
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    int16_t ttd[GPM2_TRACK_TTD_WORDS];
    gpm2_race_grid_seed_result_t result;
    int32_t index;
    static const int32_t zeroed_words[] = {
        0x68, 0x28, 0x1a,
        0x4e2, 0x4e4, 0x4e6, 0x4e8,
        0x4ea, 0x4ec, 0x4ee, 0x4f0
    };
    static const int32_t sentinel_words[] = {0x4f2, 0x4f4, 0x4f6, 0x4f8};

    memset(cars, 0, sizeof(cars));
    memset(ttd, 0, sizeof(ttd));
    for (index = 0; index < GPM2_RACE_CAR_COUNT; index++) {
        cars[index][0x514] = 8;
    }
    for (index = 0; index < 32; index++) {
        ttd[index * 5] = (int16_t)(1000 + index * 10);
        ttd[index * 5 + 1] = (int16_t)(10 + index);
        ttd[index * 5 + 2] = (int16_t)(20 + index);
        ttd[index * 5 + 3] = (int16_t)(index + 1);
        ttd[index * 5 + 4] = (int16_t)(index - 4);
    }

    test_put_s16(cars[5], 0x502, 0);
    test_put_s16(cars[5], 0x24, 2);
    cars[5][0x514] = 0;
    test_put_s16(cars[7], 0x502, 2);
    test_put_s16(cars[7], 0x24, 4);
    cars[7][0x514] = 0;
    test_put_s16(cars[9], 0x502, 1);
    test_put_s16(cars[9], 0x24, 3);
    cars[9][0x514] = 8;

    for (index = 0; index < (int32_t)(sizeof(zeroed_words) / sizeof(zeroed_words[0])); index++) {
        test_put_s16(cars[5], zeroed_words[index], 0x1234);
        test_put_s16(cars[7], zeroed_words[index], 0x1234);
    }
    for (index = 0; index < (int32_t)(sizeof(sentinel_words) / sizeof(sentinel_words[0])); index++) {
        test_put_s16(cars[5], sentinel_words[index], 0x1234);
        test_put_s16(cars[7], sentinel_words[index], 0x1234);
    }

    gpm2_race_seed_grid_positions(cars, ttd, 57, &result);
    CHECK(result.matched_cars == 2);
    CHECK(result.consumed_groups == 2);
    CHECK(result.team_car_counts[2] == 1);
    CHECK(result.team_car_counts[4] == 1);
    CHECK(result.team_car_counts[3] == 0);

    CHECK(test_s16_at(cars[5], 0x04) == 1000);
    CHECK(test_s16_at(cars[5], 0x00) == 10);
    CHECK(test_s16_at(cars[5], 0x02) == 20);
    CHECK(test_s16_at(cars[5], 0x0a) == 2);
    CHECK(test_s16_at(cars[5], 0x66) == -4);
    CHECK(test_s16_at(cars[5], 0x62) == -4);
    CHECK(test_s16_at(cars[5], 0x1c) == 57);
    CHECK(test_s16_at(cars[5], 0x1e) == 57);
    CHECK(test_s16_at(cars[5], 0x0c) == 0);

    CHECK(test_s16_at(cars[7], 0x04) == 1010);
    CHECK(test_s16_at(cars[7], 0x00) == 11);
    CHECK(test_s16_at(cars[7], 0x02) == 21);
    CHECK(test_s16_at(cars[7], 0x0a) == 4);
    CHECK(test_s16_at(cars[7], 0x66) == -3);
    CHECK(test_s16_at(cars[7], 0x62) == -3);
    CHECK(test_s16_at(cars[7], 0x1c) == 57);
    CHECK(test_s16_at(cars[7], 0x1e) == 57);
    CHECK(test_s16_at(cars[7], 0x0c) == 2);

    for (index = 0; index < (int32_t)(sizeof(zeroed_words) / sizeof(zeroed_words[0])); index++) {
        CHECK(test_s16_at(cars[5], zeroed_words[index]) == 0);
        CHECK(test_s16_at(cars[7], zeroed_words[index]) == 0);
    }
    for (index = 0; index < (int32_t)(sizeof(sentinel_words) / sizeof(sentinel_words[0])); index++) {
        CHECK(test_s16_at(cars[5], sentinel_words[index]) == 9999);
        CHECK(test_s16_at(cars[7], sentinel_words[index]) == 9999);
    }
    CHECK(test_s16_at(cars[9], 0x04) == 0);
}

static void test_m6_track_movement_position_step(void) {
    gpm2_track_t track;
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_grid_seed_result_t seed;
    gpm2_race_movement_step_out_t step;
    int32_t index;

    CHECK(gpm2_track_load("GPM2/TRACKS", 1, &track) ==
          (GPM2_TRACK_LOAD_TRK | GPM2_TRACK_LOAD_TTD | GPM2_TRACK_LOAD_TRD));
    memset(cars, 0, sizeof(cars));
    for (index = 0; index < GPM2_RACE_CAR_COUNT; index++) {
        cars[index][0x514] = 8;
    }
    test_put_s16(cars[0], 0x502, 0);
    test_put_s16(cars[0], 0x24, 0);
    cars[0][0x514] = 0;
    test_put_s16(cars[0], 0x6c, 0x73);
    gpm2_race_seed_grid_positions(cars, track.ttd_words, 57, &seed);
    CHECK(seed.matched_cars == 1);
    CHECK(test_s16_at(cars[0], 0x04) == 4342);

    track.trd_rows[1].heading = 9;
    test_put_s16(cars[0], 0x0e, 105);
    CHECK(gpm2_race_movement_position_step_on_track(cars[0], &track, 100, 1, &step) == 1);
    CHECK(step.lap_crossed == 1);
    CHECK(step.pos == 2);
    CHECK(step.accum == 5);
    CHECK(test_s16_at(cars[0], 0x04) == 2);
    CHECK(test_s16_at(cars[0], 0x0e) == 5);
    CHECK(test_s16_at(cars[0], 0x0a) == 9);

    track.trd_rows[1].word4 = 17000;
    track.trd_rows[2].word4 = 18000;
    test_put_s16(cars[0], 0x0e, 105);
    test_put_s16(cars[0], 0x1a, 1);
    CHECK(gpm2_race_movement_position_step_on_track(cars[0], &track, 100, 1, &step) == 1);
    CHECK(step.lap_crossed == 0);
    CHECK(step.pos == 4);
    CHECK(step.speed_class == 18000);
    CHECK(step.braking == 0);
    CHECK(test_s16_at(cars[0], 0x04) == 4);
    CHECK(test_s16_at(cars[0], 0x28) == 18000);
    CHECK(test_s16_at(cars[0], 0x7a) == 0);
    CHECK(cars[0][0x2a] == 12);

    test_put_s16(cars[0], 0x0e, 99);
    CHECK(gpm2_race_movement_position_step_on_track(cars[0], &track, 100, 1, &step) == 0);
    CHECK(test_s16_at(cars[0], 0x04) == 4);
    CHECK(test_s16_at(cars[0], 0x0e) == 99);
}

static void test_m6_pcx_rle_decoder(void) {
    uint8_t dest[640 * 3];
    uint8_t encoded_plain[] = { 1, 2, 0xc2, 9, 0xc3, 7, 3 };
    uint8_t encoded_transparent[] = { 0, 2, 0xc2, 0, 0xc2, 7, 0, 0 };
    uint8_t encoded_clipped[] = { 0xc4, 9, 0xc4, 8 };
    gpm2_pcx_clip_t clip;
    uint32_t consumed;

    memset(dest, 0xaa, sizeof(dest));
    consumed = 0;
    CHECK(gpm2_pcx_decode_rle(dest, encoded_plain, sizeof(encoded_plain), 2, 6, 2, 0, 0, &consumed) == 1);
    CHECK(consumed == sizeof(encoded_plain));
    CHECK(dest[2] == 1 && dest[3] == 2 && dest[4] == 9 && dest[5] == 9);
    CHECK(dest[642] == 7 && dest[643] == 7 && dest[644] == 7 && dest[645] == 3);
    CHECK(dest[0] == 0xaa && dest[6] == 0xaa);

    memset(dest, 0xaa, sizeof(dest));
    consumed = 0;
    CHECK(gpm2_pcx_decode_rle(dest, encoded_transparent, sizeof(encoded_transparent), 2, 6, 2, 0x20, 0, &consumed) == 1);
    CHECK(dest[2] == 0xaa && dest[3] == 2 && dest[4] == 0xaa && dest[5] == 0xaa);
    CHECK(dest[642] == 7 && dest[643] == 7 && dest[644] == 0xaa && dest[645] == 0xaa);

    memset(dest, 0xaa, sizeof(dest));
    clip.min_x = 3;
    clip.max_x = 4;
    clip.min_y = 0;
    clip.max_y = 0;
    consumed = 0;
    CHECK(gpm2_pcx_decode_rle(dest, encoded_clipped, sizeof(encoded_clipped), 2, 6, 2, 0x200, &clip, &consumed) == 1);
    CHECK(dest[2] == 0xaa && dest[3] == 9 && dest[4] == 9 && dest[5] == 0xaa);
    CHECK(dest[642] == 0xaa && dest[643] == 0xaa && dest[644] == 0xaa && dest[645] == 0xaa);

    CHECK(gpm2_pcx_decode_rle(dest, encoded_plain, 2, 2, 6, 2, 0, 0, &consumed) == 0);
}

static void test_m6_pcx_loads_real_track_image(void) {
    gpm2_pcx_image_t image;

    memset(&image, 0, sizeof(image));
    CHECK(gpm2_pcx_load_file("GPM2/TRACKS/TRACK1.PCX", 0x14, &image) == 1);
    CHECK(image.rows == 459);
    CHECK(image.width == 640);
    CHECK(image.compressed_bytes_consumed == 176094);
    CHECK(image.pixels[0] == 0x44);
    CHECK(image.pixels[147 * 640 + 121] == 0x60);
    CHECK(image.pixels[152 * 640 + 126] == 0x6f);
    CHECK(image.pixels[151 * 640 + 131] == 0x6f);
    CHECK(image.pixels[148 * 640 + 120] == 0x60);
    CHECK(image.pixels[143 * 640 + 117] == 0x6f);
    CHECK(image.pixels[458 * 640] == 0x10);
    CHECK(image.pixels[458 * 640 + 639] == 0x10);
    {
        uint8_t tilemap[GPM2_RACE_TILEMAP_BYTES];
        memset(tilemap, 0, sizeof(tilemap));
        gpm2_race_tilemap_copy_from_frame(tilemap, image.pixels);
        CHECK(tilemap[147 * 640 + 121] == 0x60);
        CHECK(tilemap[(152 + 3) * 640 + 126 + 3] == 0x6f);
        CHECK(tilemap[(152 - 3) * 640 + 126 - 3] == 0x6f);
    }
}

static void test_m6_track_graphics_load_real_assets(void) {
    static gpm2_race_track_graphics_t graphics;

    memset(&graphics, 0, sizeof(graphics));
    CHECK(gpm2_race_load_track_graphics("GPM2/TRACKS", 1, &graphics) == 1);
    CHECK(graphics.loaded_mask == (GPM2_RACE_TRACK_GRAPHICS_TILE |
                                   GPM2_RACE_TRACK_GRAPHICS_ART |
                                   GPM2_RACE_TRACK_GRAPHICS_BASE));
    CHECK(graphics.tile_rows == 459 && graphics.tile_width == 640);
    CHECK(graphics.art_rows == 459 && graphics.art_width == 640);
    CHECK(graphics.base_rows == 459 && graphics.base_width == 640);
    CHECK(graphics.tilemap[147 * 640 + 121] == 0x60);
    CHECK(graphics.tilemap[143 * 640 + 117] == 0x6f);
    CHECK(graphics.background[0] == 0x44);
    CHECK(graphics.background[147 * 640 + 121] == 0x64);
    CHECK(graphics.background[100 * 640 + 100] == 0x8b);
    CHECK(graphics.background[430 * 640 + 10] == 0x43);
    CHECK(graphics.background[430 * 640 + 320] == 0x45);
    CHECK(graphics.background[458 * 640 + 639] == 0x42);
}

static void test_m6_initial_tyre_set_write(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];

    memset(car, 0xff, sizeof(car));
    gpm2_race_initialize_first_tyre_set(car, 0, 0);
    CHECK(car[0x517] == 9);
    CHECK(car[0x518] == 0);
    CHECK(car[0x519] == 100);
    CHECK(car[0x511] == 0);

    memset(car, 0xff, sizeof(car));
    gpm2_race_initialize_first_tyre_set(car, 2, 0);
    CHECK(car[0x517] == 6);
    CHECK(car[0x518] == 0);
    CHECK(car[0x519] == 100);
    CHECK(car[0x511] == 0);
}

static void test_m6_grid_level_initialization_order(void) {
    gpm2_track_t track;
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t controls[GPM2_RACE_TEAM_COUNT] = {0};
    gpm2_race_grid_seed_result_t result;
    gpm2_rng_t rng;
    int32_t index;

    CHECK(gpm2_track_load("GPM2/TRACKS", 1, &track) != 0);
    memset(cars, 0, sizeof(cars));
    for (index = 0; index < GPM2_RACE_CAR_COUNT; index++) {
        cars[index][0x514] = 8;
    }
    test_put_s16(cars[3], 0x502, 0);
    test_put_s16(cars[3], 0x24, 0);
    cars[3][0x514] = 0;
    cars[3][0x7f] = 40;
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_seed_grid_and_initialize_cars(cars, track.ttd_words, 57, controls,
                                                  0, 0, 0, 0, &rng, &result) == 1);
    CHECK(result.matched_cars == 1);
    CHECK(test_s16_at(cars[3], 0x04) == track.ttd_words[0]);
    CHECK(cars[3][0x517] == 9);
    CHECK(cars[3][0x5e] == 13 && cars[3][0x5f] == 28 && cars[3][0x60] == 40);
    CHECK(cars[3][0x7e] == 15);
}

static void test_m6_grid_car_initialization_tail_order(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_rng_t rng;
    gpm2_race_pit_seed_out_t out;

    memset(car, 0xff, sizeof(car));
    memset(car + 0x5e, 0xaa, 4);
    test_put_s16(car, 0x1c, 57);
    test_put_s16(car, 0x1e, 57);
    car[0x21] = 0;
    car[0x7f] = 40;
    car[0x7e] = 5;
    car[0x26] = 0;
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_initialize_grid_car_tail(car, 0, 1, 1, 0, 0, 57, &rng, &out) == 1);
    CHECK(car[0x517] == 9);
    CHECK(car[0x519] == 100);
    CHECK(car[0x518] == 0);
    CHECK(car[0x511] == 0);
    CHECK(car[0x5e] == 13 && car[0x5f] == 28 && car[0x60] == 40 && car[0x61] == 0xff);
    CHECK(car[0x7e] == 15);
    CHECK(out.rand_calls == 4);

    memset(car, 0xff, sizeof(car));
    test_put_s16(car, 0x1c, 57);
    test_put_s16(car, 0x1e, 57);
    car[0x7f] = 40;
    car[0x7e] = 5;
    car[0x21] = 0;
    gpm2_msvc_srand(&rng, 3334);
    CHECK(gpm2_race_initialize_grid_car_tail(car, 1, 0, 0, 2, 0, 57, &rng, &out) == 1);
    CHECK(car[0x517] == 0xff);
    CHECK(car[0x510] == 0 && car[0x511] == 0);
    CHECK(test_s16_at(car, 0x80) == 0 && test_s16_at(car, 0x512) == 0);
    CHECK(car[0x5e] == 19 && car[0x5f] == 36);
    CHECK(car[0x7e] == 21);
}

static void test_m6_pit_schedule_and_fuel_seed(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_rng_t rng;
    gpm2_race_pit_seed_out_t out;

    memset(car, 0, sizeof(car));
    test_put_s16(car, 0x1c, 57);
    test_put_s16(car, 0x1e, 57);
    car[0x21] = 0;
    car[0x7f] = 40;
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_seed_pit_schedule_and_fuel(car, 57, 0, 0, 57, &rng, &out) == 1);
    CHECK(out.three_stop_branch == 1);
    CHECK(out.rand_calls == 4);
    CHECK(car[0x5e] == 13 && car[0x5f] == 28 && car[0x60] == 40 && car[0x61] == 0xff);
    CHECK(out.fuel_load == 15);
    CHECK(car[0x7e] == 15);

    memset(car, 0, sizeof(car));
    test_put_s16(car, 0x1c, 57);
    test_put_s16(car, 0x1e, 57);
    car[0x7f] = 40;
    car[0x26] = 1;
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_seed_pit_schedule_and_fuel(car, 57, 0, 0, 57, &rng, &out) == 1);
    CHECK(car[0x5e] == 10 && car[0x5f] == 25 && car[0x60] == 37 && car[0x61] == 0xff);
    CHECK(out.fuel_load == 12);
    CHECK(car[0x7e] == 12);

    memset(car, 0, sizeof(car));
    test_put_s16(car, 0x1c, 57);
    test_put_s16(car, 0x1e, 57);
    car[0x7f] = 40;
    gpm2_msvc_srand(&rng, 3334);
    CHECK(gpm2_race_seed_pit_schedule_and_fuel(car, 57, 0, 0, 57, &rng, &out) == 1);
    CHECK(out.three_stop_branch == 0);
    CHECK(out.rand_calls == 2);
    CHECK(car[0x5e] == 19 && car[0x5f] == 36 && car[0x60] == 0xff && car[0x61] == 0xff);
    CHECK(out.fuel_load == 21);
    CHECK(car[0x7e] == 21);

    memset(car, 0, sizeof(car));
    car[0x7e] = 77;
    gpm2_msvc_srand(&rng, 1);
    CHECK(gpm2_race_seed_pit_schedule_and_fuel(car, 57, 1, 0, 57, &rng, &out) == 0);
    CHECK(out.rand_calls == 0);
    CHECK(car[0x5e] == 0 && car[0x7e] == 77);
    CHECK(rng.seed == 1);
}

static void test_m6_track_init_scan_real_assets(void) {
    gpm2_track_t track;
    static gpm2_race_track_graphics_t graphics;
    static gpm2_race_track_init_scan_t scan;
    int32_t index;
    int32_t nonzero_pairs;
    int32_t odd_nonzero;

    CHECK(gpm2_track_load("GPM2/TRACKS", 1, &track) ==
          (GPM2_TRACK_LOAD_TRK | GPM2_TRACK_LOAD_TTD | GPM2_TRACK_LOAD_TRD));
    CHECK(gpm2_race_load_track_graphics("GPM2/TRACKS", 1, &graphics) == 1);
    memset(&scan, 0, sizeof(scan));
    CHECK(gpm2_race_build_track_init_scan(&track, graphics.tilemap, &scan) == 1);
    CHECK(scan.sample_interval == 9);
    CHECK(scan.positions_scanned == 2171);
    CHECK(scan.samples_written == 241);
    CHECK(scan.speed_samples[0] == 191);
    CHECK(scan.speed_samples[9] == 184);
    CHECK(scan.speed_samples[10] == 180);
    CHECK(scan.speed_samples[22] == 187);
    CHECK(scan.speed_samples[26] == 191);
    CHECK(scan.paired_values[0] == 3);
    CHECK(scan.paired_values[168] == 2);
    CHECK(scan.paired_values[176] == 1);
    CHECK(scan.paired_values[3824] == 3);
    nonzero_pairs = 0;
    odd_nonzero = 0;
    for (index = 0; index < GPM2_RACE_TRACK_PAIR_DWORDS; index++) {
        if (scan.paired_values[index] != 0) {
            nonzero_pairs++;
            if ((index & 1) != 0) {
                odd_nonzero++;
            }
        }
    }
    CHECK(nonzero_pairs == 20);
    CHECK(odd_nonzero == 0);
}

static void test_m6_movement_xy_step(void) {
    gpm2_track_t track;
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_race_grid_seed_result_t seed;
    gpm2_race_movement_step_out_t step;
    gpm2_race_movement_xy_out_t xy;
    static gpm2_race_track_graphics_t graphics;
    int16_t old_pos;
    int32_t index;

    CHECK(gpm2_track_load("GPM2/TRACKS", 1, &track) ==
          (GPM2_TRACK_LOAD_TRK | GPM2_TRACK_LOAD_TTD | GPM2_TRACK_LOAD_TRD));
    memset(cars, 0, sizeof(cars));
    for (index = 0; index < GPM2_RACE_CAR_COUNT; index++) {
        cars[index][0x514] = 8;
    }
    test_put_s16(cars[0], 0x502, 0);
    test_put_s16(cars[0], 0x24, 0);
    cars[0][0x514] = 0;
    gpm2_race_seed_grid_positions(cars, track.ttd_words, 57, &seed);
    CHECK(seed.matched_cars == 1);
    CHECK(test_s16_at(cars[0], 0x00) == 131);
    CHECK(test_s16_at(cars[0], 0x02) == 151);

    old_pos = test_s16_at(cars[0], 0x04);
    test_put_s16(cars[0], 0x06, 8);
    test_put_s16(cars[0], 0x6c, 0x71);
    cars[0][0x21] = 0;
    test_put_s16(cars[0], 0x0e, 105);
    CHECK(gpm2_race_movement_position_step_on_track(cars[0], &track, 100, 1, &step) == 1);
    CHECK(gpm2_race_load_track_graphics("GPM2/TRACKS", 1, &graphics) == 1);
    CHECK(graphics.tilemap[99329] == 0x6f);
    CHECK(graphics.tilemap[95483] == 0x6f);
    CHECK(gpm2_race_movement_xy_step(cars[0], &track, old_pos, 4, 1,
                                     graphics.tilemap[99329], graphics.tilemap[95483], &xy) == 1);
    CHECK(xy.shrink_applied == 1);
    CHECK(xy.negative_coordinate_fallback == 0);
    CHECK(xy.on_tile_surface == 1);
    CHECK(xy.x == 126);
    CHECK(xy.y == 152);
    CHECK(xy.positive_probe_index == 99329);
    CHECK(xy.negative_probe_index == 95483);
    CHECK(test_s16_at(cars[0], 0x00) == 126);
    CHECK(test_s16_at(cars[0], 0x02) == 152);
    CHECK(test_s16_at(cars[0], 0x6c) == 0x71);

    test_put_s16(cars[0], 0x06, 0x0f);
    CHECK(gpm2_race_movement_xy_step(cars[0], &track, old_pos, 4, 1, 0x5f, 0x75, &xy) == 1);
    CHECK(xy.shrink_applied == 0);
    CHECK(xy.on_tile_surface == 0);
    CHECK(test_s16_at(cars[0], 0x06) == 8);
    CHECK(test_s16_at(cars[0], 0x6c) == 0x73);
}

static void test_m6_track_loads_real_assets(void) {
    gpm2_track_t track;
    uint32_t loaded;
    int16_t pixel_x;
    int16_t pixel_y;

    loaded = gpm2_track_load("GPM2/TRACKS", 1, &track);
    CHECK(loaded == (GPM2_TRACK_LOAD_TRK | GPM2_TRACK_LOAD_TTD | GPM2_TRACK_LOAD_TRD));
    CHECK(track.logical_length == 2172);
    CHECK(track.track_length == 4344);
    CHECK(track.sector1_position == 1448);
    CHECK(track.sector2_position == 2896);
    CHECK(track.point_count == 2175);
    CHECK(track.points[0].x == 121 && track.points[0].y == 147);
    CHECK(track.points[2171].x == 124 && track.points[2171].y == 145);
    CHECK(track.points[2174].x == 121 && track.points[2174].y == 147);
    CHECK(track.ttd_words[0] == 4342);
    CHECK(track.ttd_words[1] == 131);
    CHECK(track.ttd_words[2] == 151);
    CHECK(track.ttd_words[3] == 1);
    CHECK(track.ttd_words[4] == -6);
    CHECK(track.trd_row_count == 2175);
    CHECK(track.trd_rows[0].x == 121 && track.trd_rows[0].y == 147);
    CHECK(track.trd_rows[2171].x == 124 && track.trd_rows[2171].y == 145);
    CHECK(track.trd_rows[2174].word4 == 22000);
    CHECK(gpm2_track_position_pixel(&track, 2, &pixel_x, &pixel_y) == 1);
    CHECK(pixel_x == 117 && pixel_y == 143);
    CHECK(gpm2_track_position_pixel(&track, 4342, &pixel_x, &pixel_y) == 1);
    CHECK(pixel_x == 121 && pixel_y == 141);
    CHECK(gpm2_track_position_pixel(&track, 4332, &pixel_x, &pixel_y) == 1);
    CHECK(pixel_x == 126 && pixel_y == 138);
}

static void test_wave16_focus_marker_update(void) {
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    gpm2_track_geometry_row_t track_rows[20];
    gpm2_track_geometry_row_t pit_rows[4];
    gpm2_race_focus_marker_state_t marker;
    gpm2_race_focus_marker_in_t in;
    gpm2_race_focus_marker_out_t out;
    int32_t index;
    size_t geometry_row_size = sizeof(gpm2_track_geometry_row_t);

    CHECK(geometry_row_size == 14);
    memset(car, 0, sizeof(car));
    memset(track_rows, 0, sizeof(track_rows));
    memset(pit_rows, 0, sizeof(pit_rows));
    for (index = 0; index < 20; index++) {
        track_rows[index].x = (int16_t)(100 + index);
        track_rows[index].y = (int16_t)(200 + index);
    }
    track_rows[0].x = 200;
    track_rows[0].y = 100;
    track_rows[6].x = 200;
    track_rows[6].y = 100;
    pit_rows[2].x = 320;
    pit_rows[2].y = 230;
    memset(&marker, 0, sizeof(marker));
    memset(&in, 0, sizeof(in));
    in.track_rows = track_rows;
    in.track_row_count = 20;
    in.pit_rows = pit_rows;
    in.pit_row_count = 4;

    test_put_s16(car, 0x06, 8);
    test_put_s16(car, 0x04, 12);
    CHECK(gpm2_race_focus_marker_update(car, 0, &marker, &in, &out) == 1);
    CHECK(out.used_pit_row == 0);
    CHECK(out.used_track_row == 6);
    CHECK(out.fallback_row == 0);
    CHECK(out.source_x == 200 && out.source_y == 100);
    CHECK(out.screen_x == 107 && out.screen_y == 66);
    CHECK(out.erase_calls == 0);
    CHECK(out.line_calls == 4);
    CHECK(out.lines[0][0] == 103 && out.lines[0][1] == 62);
    CHECK(out.lines[0][2] == 111 && out.lines[0][3] == 70 && out.lines[0][4] == 220);
    CHECK(out.lines[1][0] == 111 && out.lines[1][1] == 62);
    CHECK(out.lines[1][2] == 103 && out.lines[1][3] == 70 && out.lines[1][4] == 220);
    CHECK(out.lines[2][0] == 102 && out.lines[2][1] == 62);
    CHECK(out.lines[2][2] == 110 && out.lines[2][3] == 70 && out.lines[2][4] == 220);
    CHECK(out.lines[3][0] == 110 && out.lines[3][1] == 62);
    CHECK(out.lines[3][2] == 102 && out.lines[3][3] == 70 && out.lines[3][4] == 220);
    CHECK(marker.valid == 1 && marker.x == 106 && marker.y == 66);
    CHECK(marker.color == 220);

    marker.x = 130;
    marker.y = 120;
    marker.valid = 1;
    CHECK(gpm2_race_focus_marker_update(car, 1, &marker, &in, &out) == 1);
    CHECK(out.erase_calls == 1);
    CHECK(out.erase_x == 116 && out.erase_y == 106);
    CHECK(out.erase_width == 0x1c && out.erase_height == 0x1c);
    CHECK(out.line_calls == 0);
    CHECK(marker.valid == 1 && marker.x == 130 && marker.y == 120);
    CHECK(marker.color == 220);

    test_put_s16(car, 0x04, 13);
    CHECK(gpm2_race_focus_marker_update(car, 0, &marker, &in, &out) == 1);
    CHECK(out.used_track_row == 6);
    test_put_s16(car, 0x04, 10);
    CHECK(gpm2_race_focus_marker_update(car, 0, &marker, &in, &out) == 1);
    CHECK(out.used_track_row == 0 && out.fallback_row == 1);
    test_put_s16(car, 0x04, 16);
    CHECK(gpm2_race_focus_marker_update(car, 0, &marker, &in, &out) == 1);
    CHECK(out.used_track_row == 0 && out.fallback_row == 1);

    test_put_s16(car, 0x06, 0x84);
    test_put_s16(car, 0x578, 2);
    marker.valid = 0;
    CHECK(gpm2_race_focus_marker_update(car, 0, &marker, &in, &out) == 1);
    CHECK(out.used_pit_row == 1);
    CHECK(out.source_x == 320 && out.source_y == 230);
    CHECK(out.screen_x == 157 && out.screen_y == 108);
    CHECK(marker.x == 156 && marker.y == 108);

    test_put_s16(car, 0x06, 0x82);
    marker.valid = 1;
    marker.x = 50;
    marker.y = 60;
    CHECK(gpm2_race_focus_marker_update(car, 0, &marker, &in, &out) == 0);
    CHECK(out.erase_calls == 0 && out.line_calls == 0);

    test_put_s16(car, 0x06, 8);
    track_rows[6].x = -100;
    track_rows[6].y = -100;
    test_put_s16(car, 0x04, 12);
    marker.valid = 0;
    CHECK(gpm2_race_focus_marker_update(car, 0, &marker, &in, &out) == 1);
    CHECK(out.screen_x == -17 && out.screen_y == 4);

    in.pit_rows = 0;
    in.pit_row_count = 0;
    CHECK(gpm2_race_focus_marker_update(car, 0, &marker, &in, &out) == 1);
    test_put_s16(car, 0x06, 0x13);
    CHECK(gpm2_race_focus_marker_update(car, 0, &marker, &in, &out) == 1);
    test_put_s16(car, 0x06, 8);
    in.pit_rows = pit_rows;
    in.pit_row_count = 4;

    test_put_s16(car, 0x06, 0x84);
    in.track_rows = 0;
    in.track_row_count = 0;
    CHECK(gpm2_race_focus_marker_update(car, 0, &marker, &in, &out) == 1);
}

static void test_wave16_focus_marker_window_wrapper(void) {
    enum { UI_RECORD_STRIDE = 21850, UI_RECORD_COUNT = 3 };
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t ui_records[UI_RECORD_STRIDE * UI_RECORD_COUNT];
    gpm2_track_geometry_row_t track_rows[20];
    gpm2_race_focus_marker_state_t marker;
    gpm2_race_focus_marker_in_t marker_in;
    gpm2_race_focus_marker_window_in_t in;
    gpm2_race_focus_marker_window_out_t out;
    uint32_t one = 1;
    int32_t index;

    memset(car, 0, sizeof(car));
    memset(ui_records, 0, sizeof(ui_records));
    memset(track_rows, 0, sizeof(track_rows));
    for (index = 0; index < 20; index++) {
        track_rows[index].x = (int16_t)(100 + index);
        track_rows[index].y = (int16_t)(200 + index);
    }
    track_rows[6].x = 200;
    track_rows[6].y = 100;
    memcpy(ui_records + UI_RECORD_STRIDE * 2, &one, sizeof(one));
    memcpy(ui_records + UI_RECORD_STRIDE * 2 + 4, &one, sizeof(one));
    test_put_s16(car, 0x06, 8);
    test_put_s16(car, 0x04, 12);

    memset(&marker, 0, sizeof(marker));
    memset(&marker_in, 0, sizeof(marker_in));
    memset(&in, 0, sizeof(in));
    marker_in.track_rows = track_rows;
    marker_in.track_row_count = 20;
    in.window_index = 5;
    in.ui_records = ui_records;
    in.ui_record_count = UI_RECORD_COUNT;
    in.ui_record_index = 2;
    in.network_mode = 2;
    in.network_secondary = 0;
    in.freeze_word = 0;
    in.session_kind = 5;
    in.marker_in = &marker_in;

    CHECK(gpm2_race_focus_marker_window_update(car, 0, &marker, &in, &out) == 1);
    CHECK(out.window_lookup_calls == 1);
    CHECK(out.window_activate_calls == 1);
    CHECK(out.record_offset == (uint32_t)(UI_RECORD_STRIDE * 2));
    CHECK(out.marker_calls == 1);
    CHECK(out.marker.line_calls == 4);
    CHECK(out.post_draw_helper_calls == 2);
    CHECK(out.window_close_calls == 1);
    CHECK(out.network_tail_gate_open == 1);
    CHECK(out.network_message_calls == 0);
    CHECK(marker.valid == 1 && marker.x == 106 && marker.y == 66);

    marker.x = 130;
    marker.y = 120;
    CHECK(gpm2_race_focus_marker_window_update(car, 1, &marker, &in, &out) == 1);
    CHECK(out.marker.erase_calls == 1);
    CHECK(out.marker.erase_x == 116 && out.marker.erase_y == 106);
    CHECK(out.marker.line_calls == 0);
    CHECK(out.post_draw_helper_calls == 0);

    memset(ui_records + UI_RECORD_STRIDE * 2 + 4, 0, sizeof(one));
    CHECK(gpm2_race_focus_marker_window_update(car, 0, &marker, &in, &out) == 0);
    CHECK(out.window_activate_calls == 1 && out.window_close_calls == 1);
    CHECK(out.marker_calls == 0 && out.post_draw_helper_calls == 0);

    memcpy(ui_records + UI_RECORD_STRIDE * 2 + 4, &one, sizeof(one));
    in.window_index = -1;
    CHECK(gpm2_race_focus_marker_window_update(car, 0, &marker, &in, &out) == 0);
    CHECK(out.window_lookup_calls == 1);
    CHECK(out.window_activate_calls == 0 && out.window_close_calls == 0);
    CHECK(out.marker_calls == 0);
    CHECK(out.network_tail_gate_open == 1);
    CHECK(out.network_message_calls == 0);

    in.window_index = 5;
    test_put_s16(car, 0x06, 0x82);
    CHECK(gpm2_race_focus_marker_window_update(car, 0, &marker, &in, &out) == 0);
    CHECK(out.marker_calls == 1);
    CHECK(out.marker.erase_calls == 0 && out.marker.line_calls == 0);
    CHECK(out.post_draw_helper_calls == 2);
}

static void test_wave46_queue_first_process(void) {
    enum { stride=1542 };
    uint8_t cars[3*stride];
    uint8_t queue[4]={2,1,0,0};
    uint8_t count=2;
    gpm2_race_queue_first_process_in_t in;
    gpm2_race_queue_first_process_out_t out;
    memset(cars,0,sizeof(cars)); memset(&in,0,sizeof(in)); memset(&out,0xff,sizeof(out));
    test_put_s16(cars+2*stride,0x24,-2);
    cars[2*stride+0x26]=0x9c;
    in.queue=queue; in.queue_capacity=4; in.count_byte=&count;
    in.cars=cars; in.car_count=3;
    CHECK(gpm2_race_car_index_queue_process_first(&in,&out)==1);
    CHECK(out.count_result==2 && out.processed_car_index==2);
    CHECK(out.helper_5131c0_calls==1);
    CHECK(out.helper_5131c0_args[0]==-2 && out.helper_5131c0_args[1]==0x9c);
    CHECK(out.helper_5131c0_args[2]==1);
    CHECK(out.remove_calls==1 && out.remove_result==1);
    CHECK(out.helper_5166c0_calls==0);
    CHECK(count==1 && queue[0]==1 && queue[1]==1);

    count=0; memset(&out,0xff,sizeof(out)); in.cars=0;
    CHECK(gpm2_race_car_index_queue_process_first(&in,&out)==1);
    CHECK(out.count_result==0 && out.helper_5166c0_calls==1);
    CHECK(out.helper_5131c0_calls==0 && out.remove_calls==0);

    count=1; queue[0]=2; memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_car_index_queue_process_first(&in,&out)==-1);
    CHECK(count==1 && queue[0]==2);
    in.cars=cars; queue[0]=3;
    CHECK(gpm2_race_car_index_queue_process_first(&in,&out)==-1);
    CHECK(count==1 && queue[0]==3);
    CHECK(gpm2_race_car_index_queue_process_first(0,&out)==-1);
}

static void test_wave51_positive_queue_branch(void) {
    enum { stride=1542 };
    uint8_t cars[9*stride];
    uint8_t queue[4]={1,0,0,0};
    uint8_t count=1;
    uint8_t slots[3]={9,8,7};
    uint16_t timer_flags=0x100;
    uint32_t field66d3b8=7,field638cf4=0;
    gpm2_race_frame_timer_stop_in_t timer_in;
    gpm2_race_player_message_notice_in_t notice_in;
    gpm2_race_player_message_in_t message_in;
    gpm2_race_positive_queue_branch_in_t in;
    gpm2_race_positive_queue_branch_out_t out;

    memset(cars,0,sizeof(cars));
    memset(&timer_in,0,sizeof(timer_in)); memset(&notice_in,0,sizeof(notice_in));
    memset(&message_in,0,sizeof(message_in)); memset(&in,0,sizeof(in)); memset(&out,0xff,sizeof(out));
    test_put_s16(cars+stride,0x24,2); cars[stride+0x26]=0x9c;
    test_put_s16(cars+6*stride,6,0x8d); cars[6*stride+0x21]=0x91;
    test_put_s16(cars+7*stride,6,0x8e); cars[7*stride+0x21]=0x92;
    test_put_s16(cars+8*stride,6,0x8f); cars[8*stride+0x21]=0x93;
    timer_in.flags_66e508=&timer_flags; timer_in.field_66d3b8=&field66d3b8;
    timer_in.field_638cf4=&field638cf4; timer_in.redraw_callback_695f00=0x1234;
    notice_in.network_mode=1;
    message_in.network_mode=1; message_in.network_secondary=1;
    message_in.network_slot_bytes=slots; message_in.network_slot_byte_count=3;
    message_in.session_kind=2; message_in.flags_66e508=0x1234;
    message_in.field_718758_initial=0x55; message_in.field_718758_before_send=0x55;
    message_in.cars=cars; message_in.car_count=9;
    in.queue=queue; in.queue_capacity=4; in.count_byte=&count;
    in.cars=cars; in.car_count=9; in.freeze_word=1; in.network_mode=1;
    in.timer_stop=&timer_in; in.notice=&notice_in; in.message=&message_in;

    CHECK(gpm2_race_positive_queue_branch(&in,&out)==1);
    CHECK(out.initial_count==1 && out.branch_entered==1 && out.timer_stop_result==1);
    CHECK(out.second_count==1 && out.player_index==2 && out.queued_car_index==1);
    CHECK(out.notice_result==1 && out.notice.payload[1]==2);
    CHECK(out.message_result==1 && out.message.message_id==2);
    CHECK(out.message.payload[6]==0x9c && out.message.payload[7]==1);
    CHECK(out.message.send_calls==1 && out.seen_write_index==1);
    CHECK(out.queue_process_calls==0 && count==1);

    in.network_mode=0; count=1; queue[0]=1; memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_positive_queue_branch(&in,&out)==1);
    CHECK(out.queue_process_calls==1 && out.queue_process_result==1);
    CHECK(out.queue_process.helper_5131c0_args[0]==2);
    CHECK(out.queue_process.helper_5131c0_args[1]==0x9c);
    CHECK(count==0 && out.notice_calls==0 && out.message_calls==0);

    in.freeze_word=0; in.field_67d9d6=0; count=1; memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_positive_queue_branch(&in,&out)==1);
    CHECK(out.branch_entered==0 && out.timer_stop_calls==0 && out.queue_process_calls==0);

    in.freeze_word=1; in.network_mode=1; count=1; queue[0]=4;
    CHECK(gpm2_race_positive_queue_branch(&in,&out)==-1);
    queue[0]=1; test_put_s16(cars+stride,0x24,4);
    CHECK(gpm2_race_positive_queue_branch(&in,&out)==-1);
    CHECK(gpm2_race_positive_queue_branch(0,&out)==-1);
}

static void test_wave50_player_message(void) {
    enum { stride=1542 };
    uint8_t cars[9*stride];
    uint8_t slots[3]={9,8,7};
    gpm2_race_player_message_in_t in;
    gpm2_race_player_message_out_t out;
    memset(cars,0,sizeof(cars)); memset(&in,0,sizeof(in)); memset(&out,0xff,sizeof(out));
    test_put_s16(cars+3*stride,6,-1);
    test_put_s16(cars+4*stride,6,0x123);
    test_put_s16(cars+5*stride,6,0x8d);
    cars[3*stride+0x21]=0x91; cars[4*stride+0x21]=0x92; cars[5*stride+0x21]=0x93;
    in.network_mode=1; in.network_secondary=1;
    in.network_slot_bytes=slots; in.network_slot_byte_count=3;
    in.field_67db2b=-3; in.session_kind=2; in.flags_66e508=0x1234;
    in.field_718758_initial=0x55; in.field_718758_before_send=0x55;
    in.field_71be78=1; in.cars=cars; in.car_count=9;
    CHECK(gpm2_race_player_message(1,0x9c,1,&in,&out)==1);
    CHECK(out.helper_531520_calls==1 && out.helper_531520_arg==1);
    CHECK(out.slot_flag_calls==3 && out.helper50bb50_calls==3);
    CHECK(out.slot_flag_slots[0]==0 && out.slot_flag_slots[1]==1 && out.slot_flag_slots[2]==2);
    CHECK(out.slot_flag_results[0]==9 && out.slot_flag_results[1]==8 && out.slot_flag_results[2]==7);
    CHECK(out.car_states[0]==-1 && out.car_states[1]==0x123 && out.car_states[2]==0x8d);
    CHECK(out.car_bytes[0]==0x91 && out.car_bytes[1]==0x92 && out.car_bytes[2]==0x93);
    CHECK(out.send_calls==1 && out.lead==0x1d && out.arg2==0);
    CHECK(out.message_id==1 && out.arg4==0 && out.payload_size==0x40);
    CHECK(out.payload[0]==2 && out.payload[1]==-3 && out.payload[2]==2);
    CHECK(out.payload[3]==9 && out.payload[4]==8 && out.payload[5]==7);
    CHECK(out.payload[6]==0x9c && out.payload[7]==1 && out.payload[8]==0x1234);
    CHECK(out.payload[9]==0x55 && out.payload[10]==-1 && out.payload[11]==0x123);
    CHECK(out.payload[12]==0x8d && out.payload[13]==0x91 && out.payload[15]==0x93);
    CHECK(out.helper5131c0_calls==0);

    in.field_718758_initial=0; in.field_718758_before_send=0; in.field_71be78=1;
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_player_message(1,0x9c,1,&in,&out)==1);
    CHECK(out.send_calls==0 && out.payload[9]==0);
    in.field_71be78=0;
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_player_message(1,0x9c,1,&in,&out)==1);
    CHECK(out.send_calls==1);

    in.network_mode=0; in.cars=0; in.car_count=0; in.network_slot_bytes=0;
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_player_message(1,0x9c,1,&in,&out)==1);
    CHECK(out.helper_531520_calls==0 && out.slot_flag_calls==0 && out.send_calls==0);
    CHECK(out.payload[0]==2 && out.payload[3]==0 && out.payload[6]==0x9c);
    CHECK(out.payload[10]==0 && out.payload[13]==0);

    in.network_mode=1;
    CHECK(gpm2_race_player_message(1,0x9c,1,&in,&out)==-1);
    CHECK(gpm2_race_player_message(1,0x9c,1,0,&out)==-1);
    CHECK(gpm2_race_player_message(1,0x9c,1,&in,0)==-1);
}

static void test_wave49_player_slot_flag(void) {
    enum { stride=1542 };
    uint8_t cars[6*stride];
    uint8_t slot_bytes[3]={9,8,7};
    gpm2_race_player_slot_flag_in_t in;
    gpm2_race_player_slot_flag_out_t out;
    memset(cars,0,sizeof(cars)); memset(&in,0,sizeof(in)); memset(&out,0xff,sizeof(out));
    in.network_mode=1; in.network_secondary=1; in.network_slot_bytes=slot_bytes;
    in.network_slot_byte_count=3; in.helper_50bb50_result=5;
    CHECK(gpm2_race_player_slot_flag(1,2,&in,&out)==7);
    CHECK(out.helper_50bb50_calls==1);
    CHECK(out.helper_50bb50_args[0]==1 && out.helper_50bb50_args[1]==2);
    CHECK(out.dead_index==5 && out.network_byte_result==7);

    memset(&out,0xff,sizeof(out));
    in.network_mode=0; in.network_secondary=0; in.session_kind=5; in.field_67db2b=0;
    CHECK(gpm2_race_player_slot_flag(1,2,&in,&out)==1);
    CHECK(out.network_byte_result==-1);

    in.field_67db2b=1;
    CHECK(gpm2_race_player_slot_flag(1,2,&in,&out)==0);

    in.field_67db2b=0; in.session_kind=4; in.helper_50bb50_result=2;
    in.cars=cars; in.car_count=6;
    test_put_s16(cars+5*stride,6,0x8d);
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_player_slot_flag(1,0,&in,&out)==1);
    CHECK(out.checked_car_index==5 && out.checked_car_state==0x8d);

    in.helper_50bb50_result=0;
    CHECK(gpm2_race_player_slot_flag(1,0,&in,&out)==0);
    in.helper_50bb50_result=2;
    test_put_s16(cars+5*stride,6,0x8c);
    CHECK(gpm2_race_player_slot_flag(1,0,&in,&out)==0);
    in.cars=0;
    CHECK(gpm2_race_player_slot_flag(1,0,&in,&out)==-1);
    CHECK(gpm2_race_player_slot_flag(1,0,0,&out)==-1);
    CHECK(gpm2_race_player_slot_flag(1,0,&in,0)==-1);
}

static void test_wave48_player_message_notice(void) {
    gpm2_race_player_message_notice_in_t in;
    gpm2_race_player_message_notice_out_t out;
    memset(&in,0,sizeof(in)); memset(&out,0xff,sizeof(out));
    in.network_mode=1;
    CHECK(gpm2_race_player_message_notice(-2,&in,&out)==1);
    CHECK(out.send_calls==1);
    CHECK(out.lead==0x1d && out.arg2==0 && out.message_id==0xfb);
    CHECK(out.arg4==0 && out.payload_size==8);
    CHECK(out.payload[0]==5 && out.payload[1]==-2);

    in.network_mode=0; memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_player_message_notice(7,&in,&out)==0);
    CHECK(out.send_calls==0);
    CHECK(gpm2_race_player_message_notice(7,&in,0)==-1);
    CHECK(gpm2_race_player_message_notice(7,0,&out)==-1);
}

static void test_wave47_frame_timer_stop(void) {
    uint16_t flags;
    uint32_t field66d3b8;
    uint32_t field638cf4;
    uint32_t deferred;
    gpm2_race_control_strip_redraw_in_t strip_in;
    gpm2_race_frame_timer_stop_in_t in;
    gpm2_race_frame_timer_stop_out_t out;
    int32_t i;

    memset(&strip_in,0,sizeof(strip_in));
    memset(&in,0,sizeof(in)); memset(&out,0xff,sizeof(out));
    strip_in.freeze_word=1;
    for (i=0; i<6; i++) strip_in.lookup_results[i]=-1;
    flags=0x300; field66d3b8=7; field638cf4=0;
    in.flags_66e508=&flags; in.field_66d3b8=&field66d3b8; in.field_638cf4=&field638cf4;
    in.redraw_callback_695f00=0x1234u;
    CHECK(gpm2_race_frame_timer_stop(&in,&out)==1);
    CHECK(field66d3b8==0 && out.field66d3b8_writes==1);
    CHECK(field638cf4==1 && out.field638cf4_write==1);
    CHECK(flags==0x200 && out.timer_stop_calls==1);
    CHECK(out.control_strip_calls==0);

    flags=0xff00; field66d3b8=8; field638cf4=9;
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_frame_timer_stop(&in,&out)==1);
    CHECK(field638cf4==9 && out.field638cf4_write==-1);
    CHECK(flags==0xfe00 && out.timer_stop_calls==1);

    flags=0x200; field638cf4=0;
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_frame_timer_stop(&in,&out)==1);
    CHECK(field638cf4==0 && out.field638cf4_write==0);
    CHECK(flags==0x200);

    deferred=0;
    in.redraw_callback_695f00=0x481250u;
    in.strip_in=&strip_in; in.strip_deferred_flag=&deferred;
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_frame_timer_stop(&in,&out)==1);
    CHECK(out.control_strip_calls==1 && out.control_strip_result==1);
    CHECK(out.control_strip_first_arg==0 && out.control_strip_repaint_arg==1);
    CHECK(out.control_strip.lookup_calls==6 && out.control_strip.draw_calls==0);

    in.strip_in=0;
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_frame_timer_stop(&in,&out)==-1);
    CHECK(gpm2_race_frame_timer_stop(0,&out)==-1);
}

static void test_wave45_car_index_queue_mutations(void) {
    uint8_t queue[4]={0,0,0,0};
    uint8_t count=77;
    CHECK(gpm2_race_car_index_queue_clear(&count)==1);
    CHECK(count==0);
    CHECK(gpm2_race_car_index_queue_clear(0)==-1);

    CHECK(gpm2_race_car_index_queue_append(5,queue,4,&count)==1);
    CHECK(count==1 && queue[0]==5);
    CHECK(gpm2_race_car_index_queue_append(7,queue,4,&count)==1);
    CHECK(gpm2_race_car_index_queue_append(9,queue,4,&count)==1);
    CHECK(count==3 && queue[1]==7 && queue[2]==9);

    CHECK(gpm2_race_car_index_queue_remove(1,queue,4,&count)==1);
    CHECK(count==2 && queue[0]==5 && queue[1]==9 && queue[2]==9);
    CHECK(gpm2_race_car_index_queue_remove(7,queue,4,&count)==1);
    CHECK(count==1 && queue[0]==5 && queue[1]==9);
    CHECK(gpm2_race_car_index_queue_remove(0,queue,4,&count)==1);
    CHECK(count==0 && queue[0]==5);
    CHECK(gpm2_race_car_index_queue_remove(0,queue,4,&count)==0);
    CHECK(count==0 && queue[0]==5);

    count=4; queue[0]=1; queue[1]=2; queue[2]=3; queue[3]=4;
    CHECK(gpm2_race_car_index_queue_append(8,queue,4,&count)==-1);
    CHECK(count==4 && queue[3]==4);
    count=5;
    CHECK(gpm2_race_car_index_queue_remove(0,queue,4,&count)==-1);
    CHECK(count==5 && queue[0]==1);
    count=0;
    CHECK(gpm2_race_car_index_queue_append(8,0,4,&count)==-1);
    CHECK(gpm2_race_car_index_queue_append(8,queue,4,0)==-1);
    CHECK(gpm2_race_car_index_queue_remove(0,0,4,&count)==-1);
}

static void test_wave44_screen_update_gate(void) {
    gpm2_ui_state_t state;
    gpm2_race_screen_update_in_t in;
    gpm2_race_screen_update_out_t out;
    memset(&state,0,sizeof(state)); memset(&in,0,sizeof(in)); memset(&out,0xff,sizeof(out));
    state.field_695f00=0x1111u; state.field_690a04=1u; state.control_count=2u;
    state.field_6b741c=0x2222u; state.field_717608=99u;
    in.flags_66e508=0; in.ui_state=&state;
    CHECK(gpm2_race_screen_update(&in,&out)==1);
    CHECK(out.helper_4877e0_calls==1);
    CHECK(out.screen_refresh.redraw_callback_calls==1u && out.screen_refresh.helper451140_calls==1u);
    CHECK(out.screen_refresh.control_redraw_calls==2u && out.screen_refresh.control_redraw_first==0);
    CHECK(out.screen_refresh.control_redraw_last==1 && out.screen_refresh.helper4079d0_calls==1u);
    CHECK(out.screen_refresh.post_callback_calls==1u && out.screen_refresh.region_helper_calls==1u);
    CHECK(out.screen_refresh.region_args[2]==640 && out.screen_refresh.region_args[3]==459);
    CHECK(state.field_717608==0u);
    memset(&out,0xff,sizeof(out)); in.flags_66e508=8; in.ui_state=0;
    CHECK(gpm2_race_screen_update(&in,&out)==0);
    CHECK(out.helper_4877e0_calls==0 && out.screen_refresh.redraw_callback_calls==0u);
    in.flags_66e508=0;
    CHECK(gpm2_race_screen_update(&in,&out)==-1);
    in.flags_66e508=0x100; in.ui_state=&state;
    CHECK(gpm2_race_screen_update(&in,&out)==1);
    CHECK(gpm2_race_screen_update(0,&out)==-1);
}

static void test_wave43_car_index_queue_count(void) {
    uint8_t count=0;
    CHECK(gpm2_race_car_index_queue_count(&count)==0);
    count=1;
    CHECK(gpm2_race_car_index_queue_count(&count)==1);
    count=255u;
    CHECK(gpm2_race_car_index_queue_count(&count)==255);
    CHECK(gpm2_race_car_index_queue_count(0)==-1);
}

static void test_wave57_zero_count_prerequisites(void) {
    int32_t count=0;
    uint32_t busy=0;
    uint32_t deferred=7;

    CHECK(gpm2_race_command_queue_count(&count)==0);
    count=3;
    CHECK(gpm2_race_command_queue_count(&count)==3);
    count=-1;
    CHECK(gpm2_race_command_queue_count(&count)==-1);
    CHECK(gpm2_race_command_queue_count(0)==-1);

    CHECK(gpm2_race_control_strip_busy_enter(&busy,&deferred)==1);
    CHECK(busy==1 && deferred==0);
    busy=9; deferred=4;
    CHECK(gpm2_race_control_strip_busy_enter(&busy,&deferred)==1);
    CHECK(busy==1 && deferred==0);
    CHECK(gpm2_race_control_strip_busy_enter(0,&deferred)==-1);
    CHECK(gpm2_race_control_strip_busy_enter(&busy,0)==-1);
}

static uint32_t test_read_le32(const uint8_t *bytes) {
    uint32_t value;
    memcpy(&value, bytes, sizeof(value));
    return value;
}

static void test_wave95_palette_entry_probe(void) {
 gpm2_ui_palette_entry_probe_in_t in;gpm2_ui_palette_entry_probe_out_t out;memset(&in,0,sizeof(in));memset(&out,0xff,sizeof(out));
 CHECK(gpm2_ui_palette_entry_probe(&in,&out)==1);CHECK(out.get_entries_calls==0&&out.result==1);
 in.palette_713cf4=0x1234;in.pe_red=1;memset(&out,0xff,sizeof(out));CHECK(gpm2_ui_palette_entry_probe(&in,&out)==0);CHECK(out.get_entries_calls==1&&out.get_entries_args[0]==0x1234&&out.get_entries_args[1]==0x68&&out.get_entries_args[2]==1);
}

static void test_wave94_blit(void) {
    static uint8_t framebuffer[640 * 460];
    static uint8_t source[16];
    gpm2_ui_blit_in_t in;
    gpm2_ui_blit_out_t out;
    memset(framebuffer, 0, sizeof(framebuffer));
    memset(source, 0, sizeof(source));
    memset(&in, 0, sizeof(in));
    source[4] = 7; source[5] = 0; source[6] = 9; source[7] = 3;
    in.framebuffer_base_6dd4f4 = framebuffer;
    in.framebuffer_size = sizeof(framebuffer);
    in.source_base = source;
    in.source_size = sizeof(source);
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_blit(1, 3, 2, 2, 2, 0x6000, &in, &out) == 1);
    CHECK(out.global_base_writes == 2 && out.clipped == 0);
    CHECK(out.first_destination_offset == 2u * 640u + 3u);
    CHECK(out.first_source_offset == 4u);
    CHECK(out.write_count == 3 && out.transparent_count == 1);
    CHECK(framebuffer[2 * 640 + 3] == 7);
    CHECK(framebuffer[2 * 640 + 4] == 0);
    CHECK(framebuffer[3 * 640 + 3] == 9);
    CHECK(framebuffer[3 * 640 + 4] == 3);
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_blit(0, 638, 0, 2, 1, 0x6000, &in, &out) == 0);
    CHECK(out.global_base_writes == 2 && out.clipped == 1);
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_blit(-1, 0, 0, 1, 1, 0x6000, &in, &out) == 0);
    CHECK(out.negative_image_exit == 1 && out.global_base_writes == 0);
}

static void test_wave93_sprite_draw(void) {
    static uint8_t screen[640 * 4];
    static uint8_t sprites[16];
    static uint8_t remap[0x1000];
    static uint8_t staging[16];
    static uint8_t blit_framebuffer[640 * 460];
    gpm2_ui_blit_in_t blit_in;
    gpm2_ui_sprite_draw_in_t in;
    gpm2_ui_sprite_draw_out_t out;

    memset(screen, 0, sizeof(screen));
    memset(sprites, 0, sizeof(sprites));
    memset(remap, 0, sizeof(remap));
    memset(staging, 0, sizeof(staging));
    memset(&in, 0, sizeof(in));
    memset(&blit_in, 0, sizeof(blit_in));
    memset(blit_framebuffer, 0, sizeof(blit_framebuffer));
    blit_in.framebuffer_base_6dd4f4 = blit_framebuffer;
    blit_in.framebuffer_size = sizeof(blit_framebuffer);
    blit_in.source_base = staging;
    blit_in.source_size = sizeof(staging);
    in.blit = &blit_in;
    screen[2 * 640 + 3] = 5;
    screen[2 * 640 + 4] = 6;
    sprites[4] = 1;
    sprites[5] = 7;
    sprites[6] = 0;
    sprites[7] = 9;
    remap[5] = 0x41;
    in.screen_base_6b75f0 = screen;
    in.screen_size = sizeof(screen);
    in.sprite_base = sprites;
    in.sprite_size = sizeof(sprites);
    in.remap_6bd6e0 = remap;
    in.remap_size = sizeof(remap);
    in.staging_6ba800 = staging;
    in.staging_size = sizeof(staging);

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_sprite_draw(1, 3, 2, 2, 2, 0x6000, &in, &out) == 1);
    CHECK(out.helper4112e0_calls == 1 && out.alternate_offsets == 0);
    CHECK(out.write_count == 4 && out.remap_write_count == 1 && out.copy_write_count == 3);
    CHECK(staging[0] == 0x41 && staging[1] == 7 && staging[2] == 0 && staging[3] == 9);
    CHECK(out.blit_calls == 1);
    CHECK(out.blit_args[0] == 0 && out.blit_args[1] == 3 && out.blit_args[2] == 2);
    CHECK(out.blit_args[3] == 2 && out.blit_args[4] == 2 && out.blit_args[5] == 0x6ba800);
    CHECK(out.blit_reconstructed == 1 && out.blit.write_count == 3);
    CHECK(blit_framebuffer[2 * 640 + 3] == 0x41);
    CHECK(blit_framebuffer[2 * 640 + 4] == 7);
    CHECK(blit_framebuffer[3 * 640 + 3] == 0);
    CHECK(blit_framebuffer[3 * 640 + 4] == 9);

    memset(staging, 0, sizeof(staging));
    remap[0x800 + 5] = 0x42;
    in.helper4112e0_result = 1;
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_sprite_draw(1, 3, 2, 2, 2, 0x6000, &in, &out) == 1);
    CHECK(out.alternate_offsets == 1 && staging[0] == 0x42);
    CHECK(gpm2_ui_sprite_draw(0, 0, 0, 1, 1, 0x6000, &in, &out) == 1);
}

static void test_wave105_border_draw(void) {
 gpm2_ui_border_draw_in_t in;gpm2_ui_border_draw_out_t out;gpm2_ui_line_draw_in_t line_in;
 memset(&in,0,sizeof(in));memset(&line_in,0,sizeof(line_in));line_in.horizontal_result=0x101;line_in.vertical_result=0x202;in.line_draw=&line_in;
 CHECK(gpm2_ui_border_draw(2,3,9,5,7,8,0,&in,&out)==1);
 CHECK(out.line_calls==4&&out.inverted_colors==0);
 CHECK(out.line_args[0][0]==2&&out.line_args[0][1]==3&&out.line_args[0][2]==9&&out.line_args[0][3]==3&&out.line_args[0][4]==8);
 CHECK(out.line_args[1][0]==9&&out.line_args[1][1]==3&&out.line_args[1][2]==9&&out.line_args[1][3]==6&&out.line_args[1][4]==7);
 CHECK(out.line_args[2][0]==9&&out.line_args[2][1]==5&&out.line_args[2][2]==2&&out.line_args[2][3]==5&&out.line_args[2][4]==7);
 CHECK(out.line_args[3][0]==2&&out.line_args[3][1]==5&&out.line_args[3][2]==2&&out.line_args[3][3]==3&&out.line_args[3][4]==8);
 CHECK(out.line_results[0]==0x101&&out.line_results[1]==0x202&&out.line_results[2]==0x101&&out.line_results[3]==0x202);
 memset(&out,0xff,sizeof(out));CHECK(gpm2_ui_border_draw(2,3,9,5,7,8,1,&in,&out)==1);
 CHECK(out.inverted_colors==1&&out.line_args[0][4]==7&&out.line_args[1][4]==8&&out.line_args[2][4]==8&&out.line_args[3][4]==7);
 memset(&out,0xff,sizeof(out));CHECK(gpm2_ui_border_draw(2,3,9,5,7,8,0x100,&in,&out)==1&&out.inverted_colors==0&&out.line_args[0][4]==8);
}

static void test_wave104_mode_activate(void) {
 int8_t mode=10;uint8_t color=0,src=7,dst=0;uint32_t a=1,b=2;gpm2_ui_mode_activate_in_t in;gpm2_ui_mode_activate_out_t out;
 memset(&in,0,sizeof(in));in.mode_6e8ef0=&mode;in.color_6dd4f8=&color;in.field_6e8eec=&a;in.field_6be744=&b;in.source_6e8b00=&src;in.dest_7153fc=&dst;
 CHECK(gpm2_ui_mode_activate(0,&in,&out)==1);CHECK(out.entered==1&&out.helper408280_calls==1&&out.helper407980_calls==1&&out.rectangle_calls==1&&mode==11&&color==10&&a==0&&b==0&&dst==7);
 mode=10;in.flags_71508c=8;CHECK(gpm2_ui_mode_activate(4,&in,&out)==1&&out.helper408280_calls==0&&out.rectangle_calls==0);
 mode=9;CHECK(gpm2_ui_mode_activate(0,&in,&out)==0&&out.entered==0);
}

static void test_wave121_commentary_dispatch_command_types(void){
 uint8_t sound[128];uint8_t overflow;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(&in,0,sizeof(in));memset(sound,0,sizeof(sound));overflow=0;in.sound_5caf70=sound;in.overflow_61b260=&overflow;
 in.variant_719388=3;CHECK(gpm2_race_commentary_dispatch(0x34,1,0,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"t9.wav!fpits3.wav!")==0);CHECK(out.variants[0]==4);
 memset(sound,0,sizeof(sound));in.variant_71938c=4;CHECK(gpm2_race_commentary_dispatch(0x35,1,0,6,8,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"t8.wav!and6.wav!ftens4.wav!")==0);CHECK(out.variants[1]==5);
 memset(sound,0,sizeof(sound));in.variant_719390=5;CHECK(gpm2_race_commentary_dispatch(0x36,1,0,1,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"fcheq5.wav!")==0);CHECK(out.variants[2]==1);
 memset(sound,0,sizeof(sound));in.variant_719394=1;CHECK(gpm2_race_commentary_dispatch(0x37,1,0,3,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d3.wav!fover1.wav!")==0);CHECK(out.variants[3]==2);
 memset(sound,0,sizeof(sound));in.variant_719398=7;CHECK(gpm2_race_commentary_dispatch(0x38,1,0,2,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d2.wav!fover7.wav!")==0);CHECK(out.variants[4]==8);
 memset(sound,0,sizeof(sound));in.variant_71939c=4;CHECK(gpm2_race_commentary_dispatch(0x39,1,0,5,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"fspin4.wav!d5.wav!fspin1.wav!")==0);CHECK(out.variants[5]==5);
 memset(sound,0,sizeof(sound));in.variant_7193a0=3;CHECK(gpm2_race_commentary_dispatch(0x3a,1,0,5,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d5.wav!fspin1.wav!fblow3.wav!")==0);CHECK(out.variants[6]==4);
 memset(sound,0,sizeof(sound));in.variant_7193a4=2;CHECK(gpm2_race_commentary_dispatch(0x3b,1,0,4,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d4.wav!fspin1.wav!ftyre2.wav!")==0);CHECK(out.variants[7]==3);
 memset(sound,0,sizeof(sound));in.variant_7193a8=1;CHECK(gpm2_race_commentary_dispatch(0x3c,1,0,7,8,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!and8.wav!ftwoc1.wav!ftwoc2.wav!")==0);CHECK(out.variants[8]==2);
 memset(sound,0,sizeof(sound));in.variant_719390=5;CHECK(gpm2_race_commentary_dispatch(0x36,1,0,-1,0,0,0,&in,&out)==1);CHECK(out.case_reached==0&&out.terminal_reached==0&&out.sound_result[0]==0);
 memset(sound,0,sizeof(sound));in.variant_719390=1;in.word_67d9d6=1;in.sound_flags_6b4754=0x100;CHECK(gpm2_race_commentary_dispatch(0x36,1,0,1,0,0,0,&in,&out)==1);CHECK(out.terminal_reached==1&&out.playback_events==1&&out.playback_args[0]==0x32&&out.sleep_events==1&&strcmp(out.sleep_label,"do speech")==0);
 memset(sound,0,sizeof(sound));in.word_67d9d6=1;in.network_mode_57b2ee=1;in.sound_flags_6b4754=0x100;CHECK(gpm2_race_commentary_dispatch(0x36,1,0,1,0,0,0,&in,&out)==1);CHECK(out.network_forward_events==1&&out.network_forward_args[0]==0x52&&out.network_forward_args[2]==0xfe&&out.network_forward_args[5]==0x1c);
 in.dword_7191ec=1;CHECK(gpm2_race_commentary_dispatch(0x36,0,0,1,0,0,0,&in,&out)==0&&out.entered==0);in.dword_7191ec=0;
}

static void test_wave122_commentary_dispatch_types_3d_to_40(void){
 uint8_t sound[128];uint8_t overflow;gpm2_rng_t rng;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(&in,0,sizeof(in));memset(sound,0,sizeof(sound));overflow=0;in.sound_5caf70=sound;in.overflow_61b260=&overflow;in.rng=&rng;
 CHECK(gpm2_race_commentary_dispatch(0x3d,1,2,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"ord2.wav!d7.wav!ord3.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x3d,1,5,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!ord5.wav!")==0);
 memset(sound,0,sizeof(sound));gpm2_msvc_srand(&rng,1);CHECK(gpm2_race_commentary_dispatch(0x3e,1,1,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!pit1.wav!")==0&&out.rand_calls==1&&out.effective_arg3==1);
 memset(sound,0,sizeof(sound));gpm2_msvc_srand(&rng,1);CHECK(gpm2_race_commentary_dispatch(0x3e,1,13,7,0,0,0,&in,&out)==1);CHECK(out.rand_calls==1&&out.effective_arg3==21&&out.sound_result[0]==0&&out.terminal_reached==1);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x3e,1,3,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"pit3.wav!")==0&&out.rand_calls==0&&out.effective_arg3==3);
 memset(sound,0,sizeof(sound));gpm2_msvc_srand(&rng,1);CHECK(gpm2_race_commentary_dispatch(0x3f,1,4,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!false5.wav!")==0&&out.rand_calls==1&&out.effective_arg3==5);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x40,1,0,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!stall1.wav!")==0);
}

static void test_wave123_commentary_dispatch_types_47_4a(void){
 uint8_t sound[128];uint8_t overflow;gpm2_rng_t rng;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(&in,0,sizeof(in));memset(sound,0,sizeof(sound));overflow=0;in.sound_5caf70=sound;in.overflow_61b260=&overflow;in.rng=&rng;
 gpm2_msvc_srand(&rng,5006);CHECK(gpm2_race_commentary_dispatch(0x47,1,5,0,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"weat6.wav!")==0&&out.rand_calls==1&&out.effective_arg3==6);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x47,1,3,0,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"weat3.wav!")==0&&out.rand_calls==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x4a,1,4,0,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"intro4.wav!")==0);
}

static void test_wave124_commentary_dispatch_type_48(void){
 uint8_t sound[128];uint8_t overflow;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(&in,0,sizeof(in));memset(sound,0,sizeof(sound));overflow=0;in.sound_5caf70=sound;in.overflow_61b260=&overflow;
 CHECK(gpm2_race_commentary_dispatch(0x48,1,1,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!form1.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x48,1,2,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"form2.wav!d7.wav!form3.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x48,1,4,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"th8.wav!d9.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x48,1,6,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"form6.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x48,1,1,-1,9,0,0,&in,&out)==1);CHECK(out.terminal_reached==0&&out.sound_result[0]==0);
}

static void test_wave125_commentary_dispatch_type_4b(void){
 uint8_t sound[128];uint8_t overflow;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(&in,0,sizeof(in));memset(sound,0,sizeof(sound));overflow=0;in.sound_5caf70=sound;in.overflow_61b260=&overflow;
 CHECK(gpm2_race_commentary_dispatch(0x4b,1,2,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"seas2a.wav!th8.wav!seas2b.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x4b,1,3,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"seas3.wav!")==0);
}

static void test_wave126_commentary_dispatch_type_4c(void){
 uint8_t sound[128];uint8_t overflow;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(&in,0,sizeof(in));memset(sound,0,sizeof(sound));overflow=0;in.sound_5caf70=sound;in.overflow_61b260=&overflow;
 CHECK(gpm2_race_commentary_dispatch(0x4c,1,1,7,0,0,0,&in,&out)==1);CHECK(out.terminal_reached==0&&out.sound_result[0]==0);
 CHECK(gpm2_race_commentary_dispatch(0x4c,1,2,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"send2a.wav!th8.wav!send2b.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x4c,1,4,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"send3b.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x4c,1,8,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"send8.wav!")==0);
}

static void test_wave127_commentary_dispatch_type_4d(void){
 uint8_t sound[128];uint8_t overflow;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(&in,0,sizeof(in));memset(sound,0,sizeof(sound));overflow=0;in.sound_5caf70=sound;in.overflow_61b260=&overflow;
 CHECK(gpm2_race_commentary_dispatch(0x4d,1,1,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"racea.wav!th8.wav!raceb.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x4d,1,2,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"race2.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x4d,1,3,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"race3.wav!g6.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x4d,1,5,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"race3.wav!g6.wav!race3c.wav!")==0);
}

static void test_wave128_commentary_dispatch_type_4e(void){
 uint8_t sound[128];uint8_t overflow;gpm2_rng_t rng;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(&in,0,sizeof(in));memset(sound,0,sizeof(sound));overflow=0;in.sound_5caf70=sound;in.overflow_61b260=&overflow;in.rng=&rng;
 CHECK(gpm2_race_commentary_dispatch(0x4e,1,1,0,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"rend1b.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x4e,1,3,0,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"rend1b.wav!rend2b.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x4e,1,6,0,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"rend1b.wav!rend4a.wav!rend5.wav!")==0);
 memset(sound,0,sizeof(sound));gpm2_msvc_srand(&rng,5006);CHECK(gpm2_race_commentary_dispatch(0x4e,1,5,0,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"rend1b.wav!rend4a.wav!rend5.wav!")==0&&out.rand_calls==1&&out.effective_arg3==6);
}

static void test_wave129_commentary_dispatch_type_44(void){
 uint8_t sound[128];uint8_t overflow;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(&in,0,sizeof(in));memset(sound,0,sizeof(sound));overflow=0;in.sound_5caf70=sound;in.overflow_61b260=&overflow;
 CHECK(gpm2_race_commentary_dispatch(0x44,1,1,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"early1.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x44,1,7,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"t7.wav!early7.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x44,1,3,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!early3.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x44,1,3,-1,0,0,0,&in,&out)==1);CHECK(out.terminal_reached==0);
}

static void test_wave130_commentary_dispatch_type_45(void){
 uint8_t sound[128];uint8_t overflow;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(&in,0,sizeof(in));memset(sound,0,sizeof(sound));overflow=0;in.sound_5caf70=sound;in.overflow_61b260=&overflow;
 CHECK(gpm2_race_commentary_dispatch(0x45,1,1,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"midd1.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x45,1,3,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!th10.wav!midd3.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x45,1,4,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"midd4a.wav!th8.wav!midd4b.wav!d9.wav!midd4c.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x45,1,2,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!midd2.wav!")==0);
}

static void test_wave131_commentary_dispatch_type_43(void){
 uint8_t sound[128];uint8_t overflow;gpm2_rng_t rng;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(&in,0,sizeof(in));memset(sound,0,sizeof(sound));overflow=0;in.sound_5caf70=sound;in.overflow_61b260=&overflow;in.rng=&rng;
 CHECK(gpm2_race_commentary_dispatch(0x43,1,3,7,9,11,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"pass3.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x43,1,4,7,9,11,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!and9.wav!pass4.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x43,1,8,7,9,11,0,&in,&out)==1);CHECK(out.sound_result[0]==0&&out.terminal_reached==1);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x43,1,12,7,9,11,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!th12.wav!pass12.wav!")==0);
 memset(sound,0,sizeof(sound));gpm2_msvc_srand(&rng,1);CHECK(gpm2_race_commentary_dispatch(0x43,1,1,7,9,11,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!pass1.wav!")==0&&out.rand_calls==1&&out.effective_arg3==1);
}

static void test_wave132_commentary_dispatch_type_42(void){
 uint8_t sound[128];uint8_t overflow;gpm2_rng_t rng;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(&in,0,sizeof(in));memset(sound,0,sizeof(sound));overflow=0;in.sound_5caf70=sound;in.overflow_61b260=&overflow;in.rng=&rng;
 CHECK(gpm2_race_commentary_dispatch(0x42,1,1,7,8,9,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"7.wav!reti1.wav!")==0);
 memset(sound,0,sizeof(sound));gpm2_msvc_srand(&rng,5006);CHECK(gpm2_race_commentary_dispatch(0x42,1,3,7,8,9,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!d8.wav!and9.wav!reti3.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x42,1,11,7,8,9,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!fspin1.wav!d8.wav!fspin1.wav!reti11.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x42,1,5,7,8,9,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!reti5.wav!")==0);
 memset(sound,0,sizeof(sound));gpm2_msvc_srand(&rng,1);CHECK(gpm2_race_commentary_dispatch(0x42,1,2,7,8,9,0,&in,&out)==1);CHECK(out.rand_calls==1&&out.effective_arg3==15&&strcmp(out.sound_result,"d7.wav!reti15.wav!")==0);
}

static void test_wave133_commentary_dispatch_type_49(void){
 uint8_t sound[128];uint8_t overflow;gpm2_rng_t rng;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(&in,0,sizeof(in));memset(sound,0,sizeof(sound));overflow=0;in.sound_5caf70=sound;in.overflow_61b260=&overflow;in.rng=&rng;gpm2_msvc_srand(&rng,1);
 CHECK(gpm2_race_commentary_dispatch(0x49,1,1,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"qual1b.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x49,1,2,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!qual2.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x49,1,3,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"qual3.wav!d7.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x49,1,17,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"7.wav!qual17.wav!")==0);
 memset(sound,0,sizeof(sound));gpm2_msvc_srand(&rng,1);CHECK(gpm2_race_commentary_dispatch(0x49,1,19,7,0,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"qual19a.wav!d7.wav!qual19b.wav!")==0);
 memset(sound,0,sizeof(sound));gpm2_msvc_srand(&rng,5006);CHECK(gpm2_race_commentary_dispatch(0x49,1,3,7,0,0,0,&in,&out)==1);CHECK(out.rand_calls==1&&out.effective_arg3==5&&strcmp(out.sound_result,"qual5.wav!d7.wav!")==0);
}

static void test_wave134_commentary_dispatch_type_41(void){
 uint8_t sound[128];uint8_t overflow;gpm2_rng_t rng;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(&in,0,sizeof(in));memset(sound,0,sizeof(sound));overflow=0;in.sound_5caf70=sound;in.overflow_61b260=&overflow;in.rng=&rng;
 CHECK(gpm2_race_commentary_dispatch(0x41,1,12,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"time12.wav!")==0);
 memset(sound,0,sizeof(sound));gpm2_msvc_srand(&rng,1);CHECK(gpm2_race_commentary_dispatch(0x41,1,13,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"7.wav!time13.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x41,1,15,7,9,0,0,&in,&out)==1);CHECK(out.terminal_reached==0&&out.sound_result[0]==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x41,1,22,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!9.wav!time22.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x41,1,24,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!th10.wav!time24.wav!")==0);
 memset(sound,0,sizeof(sound));gpm2_msvc_srand(&rng,1);CHECK(gpm2_race_commentary_dispatch(0x41,1,1,7,9,0,0,&in,&out)==1);CHECK(out.rand_calls==1&&out.effective_arg3==2&&strcmp(out.sound_result,"d7.wav!time2.wav!")==0);
}

static void test_wave135_commentary_dispatch_type_46(void){
 uint8_t sound[128];uint8_t overflow;gpm2_rng_t rng;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(&in,0,sizeof(in));memset(sound,0,sizeof(sound));overflow=0;in.sound_5caf70=sound;in.overflow_61b260=&overflow;in.rng=&rng;
 CHECK(gpm2_race_commentary_dispatch(0x46,1,1,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"t7.wav!endd1.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x46,1,3,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!th10.wav!endd3.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x46,1,7,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"t9.wav!endd7.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x46,1,9,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"endd9a.wav!c7.wav!endd9b.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x46,1,13,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!c9.wav!endd13.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x46,1,21,7,9,0,0,&in,&out)==1);CHECK(strcmp(out.sound_result,"endd21a.wav!d7.wav!endd21b.wav!9.wav!endd21c.wav!")==0);
 memset(sound,0,sizeof(sound));gpm2_msvc_srand(&rng,5006);CHECK(gpm2_race_commentary_dispatch(0x46,1,6,7,9,0,0,&in,&out)==1);CHECK(out.rand_calls==1&&out.effective_arg3==7&&strcmp(out.sound_result,"t9.wav!endd7.wav!")==0);
}

static void test_wave136_commentary_dispatch_type_33(void){
 uint8_t sound[256];uint8_t overflow;gpm2_rng_t rng;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(&in,0,sizeof(in));memset(sound,0,sizeof(sound));overflow=0;in.sound_5caf70=sound;in.overflow_61b260=&overflow;in.rng=&rng;gpm2_msvc_srand(&rng,5006);
 CHECK(gpm2_race_commentary_dispatch(0x33,1,1,7,9,11,13,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!lap1a.wav!c9.wav!lap1b.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x33,1,2,7,9,11,13,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!lap2.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x33,1,4,7,9,11,13,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!th10.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x33,1,6,7,9,11,13,&in,&out)==1);CHECK(strcmp(out.sound_result,"t7.wav!lap5.wav!t9.wav!lap6.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x33,1,7,7,9,11,13,&in,&out)==1);CHECK(strcmp(out.sound_result,"13.wav!lap7.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x33,1,9,7,9,11,13,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!th10.wav!lap9.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x33,1,14,7,9,11,13,&in,&out)==1);CHECK(strcmp(out.sound_result,"d7.wav!d9.wav!d11.wav!lap14.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x33,1,15,7,9,11,13,&in,&out)==1);CHECK(strcmp(out.sound_result,"t7.wav!t9.wav!t11.wav!lap14.wav!")==0);
 memset(sound,0,sizeof(sound));gpm2_msvc_srand(&rng,1);CHECK(gpm2_race_commentary_dispatch(0x33,1,16,7,9,11,13,&in,&out)==1);CHECK(strcmp(out.sound_result,"lap16a.wav!11.wav!d7.wav!lap16b.wav!c9.wav!lap16c.wav!")==0&&out.rand_calls==1);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x33,1,19,7,9,11,13,&in,&out)==1);CHECK(out.terminal_reached==0&&out.sound_result[0]==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x33,1,27,7,9,11,13,&in,&out)==1);CHECK(strcmp(out.sound_result,"lap27.wav!14.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x33,1,28,7,9,11,13,&in,&out)==1);CHECK(strcmp(out.sound_result,"lap28.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_dispatch(0x33,1,8,7,9,11,13,&in,&out)==1);CHECK(out.terminal_reached==1&&out.sound_result[0]==0);
 memset(sound,0,sizeof(sound));gpm2_msvc_srand(&rng,1);CHECK(gpm2_race_commentary_dispatch(0x33,1,32,7,9,11,13,&in,&out)==1);CHECK(out.rand_calls==1&&out.effective_arg3==32&&strcmp(out.sound_result,"lap32a.wav!13.wav!lap32b.wav!g8.wav!")==0);
}

static void test_wave137_play_speech_wrapper(void){
 uint32_t current,playback,counter,route,field;uint8_t sound[128],left[128],right[128],header[64];gpm2_race_play_speech_in_t in;gpm2_race_play_speech_out_t out;
 memset(&in,0,sizeof(in));strcpy_s((char *)sound,sizeof(sound),"d7.wav!");in.current_5caf60=&current;in.playback_61b258=&playback;in.sound_5caf70=sound;in.field_61b254=&counter;in.field_7191ec=&route;in.text_7192c0=left;in.text_7191f8=right;in.field_5cb114=&field;in.header_5cb0e0=header;in.window_6e932c=77;
 current=0;playback=1;counter=8;route=0;field=100;in.mode_word_6b4754=0;in.loader_result=1;CHECK(gpm2_race_play_speech(5,2,&in,&out)==1);CHECK(out.loader_events==0&&out.sleep_events==1&&playback==0&&current==0);
 playback=0;current=5;in.mode_word_6b4754=0x100;CHECK(gpm2_race_play_speech(5,-1,&in,&out)==1);CHECK(out.loader_events==0&&out.sleep_events==0&&current==5);
 playback=1;current=0;counter=8;route=0;field=100;memset(left,0,sizeof(left));memset(right,0,sizeof(right));CHECK(gpm2_race_play_speech(5,2,&in,&out)==1);CHECK(out.loader_events==1&&out.copy_events==2&&strcmp((char *)left,"d7.wav!")==0&&strcmp((char *)right,"d7.wav!")==0&&counter==0&&route==in.field_61b248&&out.sendmessage_args[1]==0x47&&out.helper38b0_events==1&&field==91&&current==5&&playback==0&&out.sleep_events==1);
 playback=1;current=0;in.loader_result=0;CHECK(gpm2_race_play_speech(6,2,&in,&out)==1);CHECK(out.loader_events==1&&out.copy_events==0&&out.helper38b0_events==0&&current==6&&out.sleep_events==1);
}

static void test_wave138_speech_device_helpers(void){
 uint16_t device;uint32_t field;gpm2_race_speech_device_in_t in;gpm2_race_speech_device_out_t out;
 device=0;field=9;in.device_7191f4=&device;in.field_61b23c=&field;CHECK(gpm2_race_speech_device_reset(&in,&out)==1);CHECK(out.device_command_events==0&&field==0&&device==0);
 device=33;field=9;CHECK(gpm2_race_speech_device_reset(&in,&out)==1);CHECK(out.device_command_events==1&&out.device_command_args[0]==33&&out.device_command_args[1]==0x808&&out.device_command_args[2]==2&&field==0&&device==33);
 device=0;field=9;CHECK(gpm2_race_speech_device_close(&in,&out)==1);CHECK(out.helper38f0_events==1&&out.device_command_events==0&&device==0);
 device=33;field=9;CHECK(gpm2_race_speech_device_close(&in,&out)==1);CHECK(out.helper38f0_events==1&&out.device_command_events==1&&out.device_command_args[0]==33&&out.device_command_args[1]==0x804&&out.device_command_args[2]==2&&device==0&&field==0);
}

static void test_wave139_speech_control_helpers(void){
 uint16_t device;uint8_t flag,text[128];uint32_t playback,current,field250,field23c;gpm2_race_speech_control_in_t in;gpm2_race_speech_control_out_t out;
 memset(&in,0,sizeof(in));device=33;flag=0;playback=5;current=6;field250=7;field23c=8;strcpy_s((char *)text,sizeof(text),"old");in.device_7191f4=&device;in.flag_5caf64=&flag;in.playback_61b258=&playback;in.current_5caf60=&current;in.field_61b250=&field250;in.field_61b23c=&field23c;in.text_7191f8=text;in.mode_word_6b4754=1;in.window_6e932c=77;
 CHECK(gpm2_race_speech_device_mode_set(&in,&out)==1);CHECK(out.device_command_events==1&&out.device_command_args[1]==0x809&&flag==1);
 CHECK(gpm2_race_speech_device_mode_clear(&in,&out)==1);CHECK(out.device_command_events==1&&out.device_command_args[1]==0x855&&flag==0);
 CHECK(gpm2_race_speech_restart(&in,&out)==1);CHECK(playback==0&&current==0&&out.helper3770_events==1&&out.helper3770_args[1]==77);
 CHECK(gpm2_race_speech_terminate(&in,&out)==1);CHECK(playback==0&&field250==0&&out.copy_events==1&&strcmp((char *)text,"none")==0&&out.reset_events==1&&out.sleep_events==1);
}

static void test_wave140_speech_play(void){
 uint16_t device;uint32_t field;gpm2_race_speech_play_in_t in;gpm2_race_speech_play_out_t out;memset(&in,0,sizeof(in));device=0;field=0;in.device_7191f4=&device;in.field_61b23c=&field;in.open_result=0;in.opened_device=44;in.play_result=0;
 CHECK(gpm2_race_speech_play(1,77,88,&in,&out)==0);CHECK(out.open_events==1&&out.play_events==1&&device==44&&field==1&&out.sleep_events==3&&out.play_args[3]==77);
 device=44;field=0;in.play_result=9;CHECK(gpm2_race_speech_play(0,77,88,&in,&out)==9);CHECK(out.open_events==0&&out.play_events==1&&field==0&&out.sleep_events==2);
}

static void test_wave141_speech_path_compose(void){
 uint8_t dest[128];gpm2_race_speech_path_in_t in;gpm2_race_speech_path_out_t out;in.destination_5cafe0=dest;in.mode_7191f0=1;
 CHECK(gpm2_race_speech_path_compose("d7.wav",&in,&out)==1);CHECK(strcmp(out.path,"spchexc\\d7.wav")==0);
 in.mode_7191f0=0;CHECK(gpm2_race_speech_path_compose("d7.wav",&in,&out)==1);CHECK(strcmp(out.path,"c:\\gpm2\\spchexc\\d7.wav")==0);
}

static void test_wave142_speech_empty(void){
 gpm2_race_speech_empty_out_t out;CHECK(gpm2_race_speech_empty(&out)==1);CHECK(out.entered==1);
}

static void test_wave143_speech_null_sound(void){
 gpm2_race_speech_null_out_t out;CHECK(gpm2_race_speech_null_sound(&out)==1);CHECK(out.forward_events==1&&strcmp(out.filename,"null.wav")==0&&out.second_arg==0);
}

static void test_wave144_wal_file_dispatch(void){
 gpm2_race_wal_file_in_t in;gpm2_race_wal_file_out_t out;in.mode_word_6b4754=1;in.direct_open_result=5;in.fallback_open_result=6;
 CHECK(gpm2_race_wal_file_dispatch("null.wav",4,&in,&out)==1);CHECK(out.direct_open_events==1&&out.fallback_open_events==0&&strcmp(out.path,"null.wav")==0&&out.forward_flags==6);
 in.direct_open_result=-1;CHECK(gpm2_race_wal_file_dispatch("null.wav",4,&in,&out)==1);CHECK(out.fallback_open_events==1&&strcmp(out.path,"c:\\gpm\\wal\\null.wav")==0);
 in.fallback_open_result=-1;CHECK(gpm2_race_wal_file_dispatch("null.wav",4,&in,&out)==0);
 in.mode_word_6b4754=0;in.direct_open_result=5;CHECK(gpm2_race_wal_file_dispatch("null.wav",4,&in,&out)==0&&out.direct_open_events==0);
}

static void test_wave145_music_select(void){
 gpm2_rng_t rng;uint32_t playback;gpm2_race_music_select_in_t in;gpm2_race_music_select_out_t out;memset(&in,0,sizeof(in));in.rng=&rng;in.playback_61b258=&playback;
 gpm2_msvc_srand(&rng,1);in.selector_word_69eb24=0;in.current_5caf60=0;CHECK(gpm2_race_music_select(&in,&out)==1);CHECK(out.rand_calls==1&&playback==1&&out.sound_id==9&&out.forward_events==1);
 gpm2_msvc_srand(&rng,5006);in.selector_word_69eb24=3;in.current_5caf60=16;CHECK(gpm2_race_music_select(&in,&out)==1);CHECK(playback==0&&out.selector==3&&out.forward_events==0);
 gpm2_msvc_srand(&rng,1);in.selector_word_69eb24=7;in.current_5caf60=0;CHECK(gpm2_race_music_select(&in,&out)==1);CHECK(out.sound_id==14);
}

static void test_wave146_music_advance(void){
 gpm2_race_music_advance_in_t in;gpm2_race_music_advance_out_t out;memset(&in,0,sizeof(in));in.playback_61b258=1;in.strcmp_result=1;in.current_5caf60=0x24;
 CHECK(gpm2_race_music_advance(&in,&out)==1);CHECK(out.play_events==1&&out.sound_id==0x23);
 in.current_5caf60=0x18;CHECK(gpm2_race_music_advance(&in,&out)==1);CHECK(out.sound_id==0x22);
 in.current_5caf60=0x26;CHECK(gpm2_race_music_advance(&in,&out)==1);CHECK(out.icon_events==1);
 in.current_5caf60=1;CHECK(gpm2_race_music_advance(&in,&out)==1);CHECK(out.close_events==1);
 in.current_5caf60=2;CHECK(gpm2_race_music_advance(&in,&out)==1);CHECK(out.sound_id==3);
 in.playback_61b258=0;CHECK(gpm2_race_music_advance(&in,&out)==1);CHECK(out.close_events==1&&out.play_events==0);
 in.playback_61b258=1;in.strcmp_result=0;in.last_61b25c=2;in.current_5caf60=2;CHECK(gpm2_race_music_advance(&in,&out)==1);CHECK(out.play_events==0&&out.speech_play_events==1);
 in.field_61b250=1;CHECK(gpm2_race_music_advance(&in,&out)==1);CHECK(out.helper3690_events==1);
 in.field_61b23c=1;CHECK(gpm2_race_music_advance(&in,&out)==1);CHECK(out.helper3690_events==0&&out.play_events==0);
}

static void test_wave147_track_music_select(void){
 static uint8_t table[2372*3];gpm2_race_track_music_in_t in;gpm2_race_track_music_out_t out;in.table_69f2a6=table;table[0]=0;table[2372]=10;table[2372*2]=11;
 CHECK(gpm2_race_track_music_select(0,&in,&out)==1);CHECK(out.selector==0&&out.sound_id==0x20);
 CHECK(gpm2_race_track_music_select(1,&in,&out)==1);CHECK(out.selector==10&&out.sound_id==0x1e);
 CHECK(gpm2_race_track_music_select(2,&in,&out)==1);CHECK(out.selector==11&&out.sound_id==0x11);
}

static void test_wave205_network_progress_paint(void){
 gpm2_network_progress_paint_in_t in;gpm2_network_progress_paint_out_t out;memset(&in,0,sizeof(in));in.window_71b9a8=0x100;in.client_right=230;in.viewport_x=10;in.hdc=0x200;in.progress=5;in.total=10;in.old_55dbec=6;in.brush4=4;in.brush2=2;in.format_text="%d/%d";in.field30=30;in.field40=40;in.field38=38;in.field4c=76;in.field5a=90;CHECK(gpm2_network_progress_paint(&in,&out)==1&&out.getdc_events==1&&out.clientrect_events==1&&out.x_margin==15&&out.bar_width==200&&out.fillrect_events==2&&out.fillrect_brushes[0]==4&&out.fillrect_brushes[1]==2&&out.progress_fill_width==100&&strcmp(out.text,"5/10")==0&&out.textout_events==1&&out.releasedc_events==1&&out.copied[0]==30&&out.copied[1]==40&&out.copied[2]==5&&out.copied[3]==38&&out.copied[4]==76&&out.copied[5]==10&&out.copied[6]==90);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.client_right=230;in.viewport_x=10;in.hdc=0x200;in.progress=5;in.total=10;in.old_55dbec=5;in.format_text="%d/%d";CHECK(gpm2_network_progress_paint(&in,&out)==1&&out.fillrect_events==0&&out.textout_events==0&&out.releasedc_events==1);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.client_right=60;in.viewport_x=10;in.hdc=0x200;in.progress=1;in.total=100;in.old_55dbec=0;in.format_text="%d/%d";CHECK(gpm2_network_progress_paint(&in,&out)==1&&out.fillrect_events==1&&out.progress_fill_width==0);
}

static void test_wave204_network_timer_chain(void){
 gpm2_network_timer_chain_in_t in;gpm2_network_timer_chain_out_t out;memset(&in,0,sizeof(in));in.timer_55d424=0x1234;in.timer_proc_55d420=0x5678;CHECK(gpm2_network_timer_callback_508210(&in,&out)==1&&out.killtimer_events==1&&out.killtimer_args[0][0]==0&&out.killtimer_args[0][1]==0x1234&&out.local_one==1&&out.prep507f10_events==1&&out.prep507f10_args[0]==0xfe&&out.prep507f10_args[1]==0&&out.prep507f10_args[3]==0x508270&&out.settimer_events==1&&out.settimer_args[0]==0&&out.settimer_args[1]==1&&out.settimer_args[2]==0x7d0&&out.settimer_args[3]==0x5678);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.record_field10=1;CHECK(gpm2_network_timer_record_508270(&in,&out)==1&&out.helper508290_events==1);in.record_field10=0;memset(&out,0,sizeof(out));CHECK(gpm2_network_timer_record_508270(&in,&out)==1&&out.helper508290_events==0);
}

static void test_wave203_network_setup_helpers(void){
 gpm2_network_setup_helpers_in_t in;gpm2_network_setup_helpers_out_t out;memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));CHECK(gpm2_network_teardown_if_null(0,&in,&out)==1&&out.teardown_events==1&&out.helper504ca0_events==1&&out.helper43b8a0_events==1);memset(&out,0,sizeof(out));CHECK(gpm2_network_teardown_if_null(1,&in,&out)==1&&out.teardown_events==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.local_player_flag=1;CHECK(gpm2_network_timing_reset(&in,&out)==1&&out.value_57b3c8==10&&out.value_55dbcc==10&&out.value_57b3cc==0&&out.value_57b294==0&&out.byte_55dbd0==0&&out.byte_71b940==0&&out.byte_54e7fa==1);in.local_player_flag=0;memset(&out,0,sizeof(out));CHECK(gpm2_network_timing_reset(&in,&out)==1&&out.byte_54e7fa==0);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_runtime_pair(&out)==1&&out.runtime538940_events==1&&out.runtime538730_events==1);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.object_present=0;CHECK(gpm2_network_object_metric(&in,&out)==0&&out.object_callback_events==0);in.object_present=1;in.metric_18=9;in.sign_0c=0;memset(&out,0,sizeof(out));CHECK(gpm2_network_object_metric(&in,&out)==9&&out.object_callback_events==1);in.sign_0c=-1;memset(&out,0,sizeof(out));CHECK(gpm2_network_object_metric(&in,&out)==-9);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_dead_timer_start(&out)==1&&out.helper44c2b0_events==1);
}

static void test_wave202_network_retry_watch(void){
 gpm2_network_retry_watch_in_t in;gpm2_network_retry_watch_out_t out;memset(&in,0,sizeof(in));in.compare_result=0;in.count_55dbd0=2;CHECK(gpm2_network_retry_watch(&in,&out)==1&&out.compare_events==1&&out.count_after==3&&out.serializer_events==1&&out.serializer_args[0]==4&&out.serializer_args[1]==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.compare_result=1;in.count_55dbd0=2;CHECK(gpm2_network_retry_watch(&in,&out)==1&&out.compare_events==1&&out.count_after==2&&out.serializer_events==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.compare_result=0;in.count_55dbd0=0;CHECK(gpm2_network_retry_watch(&in,&out)==1&&out.count_after==1&&out.serializer_events==0);
}

static void test_wave201_network_player_broadcast(void){
 gpm2_network_player_broadcast_in_t in;gpm2_network_player_broadcast_out_t out;memset(&in,0,sizeof(in));in.player_count=3;in.local_index=1;in.mask_71b970=1;memcpy(in.player_names[1],"host",5);in.edit_text="hello";in.flag_71b968=1;in.flag_71b964=1;
 CHECK(gpm2_network_player_broadcast(&in,&out)==1&&out.entered==1&&strcmp(out.text,"host: hello")==0&&out.sendmessage_events==1&&out.root_events==2&&out.recipients[0]==0&&out.recipients[1]==1&&out.root_args[0][0]==0&&out.root_args[0][1]==1&&out.root_args[0][2]==0&&out.root_args[0][3]==0&&out.sleep_events==1&&out.helper4f50e0_events==1);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.player_count=3;in.local_index=1;in.mask_71b970=0;memcpy(in.player_names[1],"host",5);in.edit_text="x";CHECK(gpm2_network_player_broadcast(&in,&out)==1&&out.root_events==1&&out.recipients[0]==1&&out.sleep_events==0);
}

static void test_wave200_network_flag_helpers(void){
 gpm2_network_misc_helpers_out_t out;memset(&out,0,sizeof(out));CHECK(gpm2_network_flag_set_506680(&out)==1&&out.stored[0]==1);memset(&out,0,sizeof(out));CHECK(gpm2_network_flag_clear_5066a0(&out)==1&&out.stored[0]==0&&out.entered==1);
}

static void test_wave199_network_timer_dialog_chain(void){
 gpm2_network_timer_dialog_in_t in;gpm2_network_timer_dialog_out_t out;memset(&in,0,sizeof(in));in.timer_55d424=0x88;in.timer_proc_55d420=0x508210;
 CHECK(gpm2_network_timer_proc(&in,&out)==1&&out.killtimer_events==1&&out.killtimer_args[0]==0&&out.killtimer_args[1]==0x88&&out.forward_events==1&&out.forward_args[0]==0xfe&&out.forward_args[3]==0x508270&&out.settimer_events==1&&out.settimer_args[0]==0&&out.settimer_args[1]==1&&out.settimer_args[2]==0x7d0&&out.settimer_args[3]==0x508210&&out.timer_after!=0);
 memset(&out,0,sizeof(out));in.record_field10=1;CHECK(gpm2_network_timer_record_callback(&in,&out)==1&&out.teardown_events==1);in.record_field10=0;memset(&out,0,sizeof(out));CHECK(gpm2_network_timer_record_callback(&in,&out)==1&&out.teardown_events==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.parent_57b2c4=0x111;in.instance_6e932c=0x222;CHECK(gpm2_network_timer_dialog_launch(&in,&out)==1&&out.dialog_events==1&&out.dialog_args[0]==0x222&&out.dialog_args[1]==0x71&&out.dialog_args[2]==0x111&&out.dialog_args[3]==0x5082f0&&out.dialog_args[4]==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.window=0x333;in.message=0x110;in.instance_6e932c=0x222;in.title_57b2ce=0x444;CHECK(gpm2_network_timer_dialog_proc(&in,&out)==1&&out.dialog_handle_final==0x333&&out.center_events==1&&out.settext_events==1&&out.show_events==1&&out.settimer_events==1&&out.settimer_args[0]==0x333&&out.settimer_args[2]==0x7d0);
 memset(&out,0,sizeof(out));in.message=0x113;in.arg_56c6a8=0x99;CHECK(gpm2_network_timer_dialog_proc(&in,&out)==1&&out.root_events==1&&out.root_args[0]==9&&out.root_args[4]==0x99);
 memset(&out,0,sizeof(out));in.message=0x44;CHECK(gpm2_network_timer_dialog_proc(&in,&out)==0x44&&out.root_events==0);
 memset(&out,0,sizeof(out));in.message=0x204;CHECK(gpm2_network_timer_dialog_proc(&in,&out)==1&&out.enddialog_events==1);
 memset(&out,0,sizeof(out));in.message=0x10;in.dialog_timer_56c6a4=0x77;CHECK(gpm2_network_timer_dialog_proc(&in,&out)==1&&out.dialog_handle_final==0&&out.killtimer_events==1&&out.killtimer_args[0]==0x333&&out.killtimer_args[1]==0x77);
 memset(&out,0,sizeof(out));in.message=0xf;CHECK(gpm2_network_timer_dialog_proc(&in,&out)==1&&out.paint_events==1);
}

static void test_wave198_network_player_add(void){
 gpm2_network_player_add_in_t in;gpm2_network_player_add_out_t out;memset(&in,0,sizeof(in));in.player_count=4;CHECK(gpm2_network_player_add(&in,&out)==-1&&out.entered==1);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.player_count=2;in.record[0]=1;in.record[2]=1;in.record[4]=0x44;in.record[33]=0x77;CHECK(gpm2_network_player_add(&in,&out)==1&&out.selected_index==1&&memcmp(out.table_after[1],in.record,34)==0&&out.table_after[0][0]==0);
}

static void test_wave197_network_misc_helpers(void){
 gpm2_network_misc_helpers_in_t in;gpm2_network_misc_helpers_out_t out;memset(&in,0,sizeof(in));
 CHECK(gpm2_network_destroy_window(&in,&out)==0&&out.entered==1&&out.destroy_events==0);in.window_57b2d2=0x1234;memset(&out,0,sizeof(out));CHECK(gpm2_network_destroy_window(&in,&out)==1&&out.destroy_events==1&&out.destroy_arg==0x1234);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_callback_set3(1,2,3,&out)==1&&out.stored[0]==1&&out.stored[1]==2&&out.stored[2]==3);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_callback_set_owner(4,&out)==1&&out.stored[0]==4);memset(&out,0,sizeof(out));CHECK(gpm2_network_callback_set_object(5,&out)==1&&out.stored[1]==5);memset(&out,0,sizeof(out));CHECK(gpm2_network_callback_set_extra(6,&out)==1&&out.stored[2]==6);
 in.timer_55d424=0x88;memset(&out,0,sizeof(out));CHECK(gpm2_network_timer_teardown(&in,&out)==1&&out.killtimer_events==1&&out.killtimer_args[0]==0&&out.killtimer_args[1]==0x88&&out.dialog_teardown_events==1);
}

static void test_wave196_network_shutdown_notify(void){
 gpm2_network_shutdown_notify_in_t in;gpm2_network_shutdown_notify_out_t out;memset(&in,0,sizeof(in));CHECK(gpm2_network_shutdown_notify(&in,&out)==1&&out.entered==1&&out.record_events==0&&out.dialog_teardown_events==0&&out.helper5025b0_events==0);
 in.network_mode=1;in.flag_66dc37=1;memset(&out,0,sizeof(out));CHECK(gpm2_network_shutdown_notify(&in,&out)==1&&out.record_events==1&&out.record_args[0]==0xfe&&out.record_args[1]==0&&out.record_value==0x75&&out.record_args[3]==0x502670&&out.dialog_teardown_events==0);
 in.flag_66dc37=0;memset(&out,0,sizeof(out));CHECK(gpm2_network_shutdown_notify(&in,&out)==1&&out.record_events==0&&out.dialog_teardown_events==1&&out.helper5025b0_events==1);
}

static void test_wave195_network_confirm_proc(void){
 gpm2_network_confirm_proc_in_t in;gpm2_network_confirm_proc_out_t out;memset(&in,0,sizeof(in));in.window=0x111;in.instance=0x222;memcpy(in.second,"prompt",7);
 in.message=0x110;CHECK(gpm2_network_confirm_proc(&in,&out)==1&&out.center_events==1&&out.set_text_events==1&&out.show_events==1);
 memset(&out,0,sizeof(out));in.message=0x111;in.wparam=0x403;CHECK(gpm2_network_confirm_proc(&in,&out)==1&&out.enddialog_events==1&&out.enddialog_result==0);
 memset(&out,0,sizeof(out));in.wparam=0x402;CHECK(gpm2_network_confirm_proc(&in,&out)==0&&out.enddialog_events==0);
 memset(&out,0,sizeof(out));in.message=0x44;CHECK(gpm2_network_confirm_proc(&in,&out)==0&&out.pump_events==1);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.window=0x111;in.message=0xf;memcpy(in.first,"abcdef",7);in.rect[0]=0;in.rect[1]=0;in.rect[2]=100;in.rect[3]=80;CHECK(gpm2_network_confirm_proc(&in,&out)==0&&out.beginpaint_events==1&&out.clientrect_events==1&&out.rect_after[0]==10&&out.rect_after[1]==20&&out.rect_after[2]==80&&out.rect_after[3]==40&&out.drawtext_events==1&&out.drawtext_flags==0x110&&out.endpaint_events==1);
 memset(&out,0,sizeof(out));in.message=0x999;CHECK(gpm2_network_confirm_proc(&in,&out)==0&&out.entered==1&&out.pump_events==0&&out.drawtext_events==0);
}

static void test_wave194_network_file_copy(void){
 gpm2_network_file_copy_in_t in;gpm2_network_file_copy_out_t out;memset(&in,0,sizeof(in));in.source_open_result=3;in.dest_open_result=4;in.file_size=10;in.read_results[0]=10;in.write_results[0]=10;in.eof_after[0]=1;
 CHECK(gpm2_network_file_copy(&in,&out)==0&&out.entered==1&&out.source_open_events==1&&out.dest_open_events==1&&out.dest_open_flags[0]==0x8502&&out.filelength_events==2&&out.allocation_events==1&&out.allocation_sizes[0]==10&&out.read_events==1&&out.write_events==1&&out.copy_sizes[0]==10&&out.close_events==2&&out.free_events==1);
 memset(&out,0,sizeof(out));in.file_size=70000;CHECK(gpm2_network_file_copy(&in,&out)==0&&out.allocation_sizes[0]==0xff00);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.source_open_result=-1;in.errno_value=2;CHECK(gpm2_network_file_copy(&in,&out)==2&&out.dest_open_events==0&&out.close_events==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.source_open_result=3;in.dest_open_result=-1;in.open_errno=0x11;in.dest_open_fallback=5;in.file_size=1;in.read_results[0]=1;in.write_results[0]=1;in.eof_after[0]=1;CHECK(gpm2_network_file_copy(&in,&out)==0&&out.dest_open_events==2&&out.dest_open_flags[1]==0x8302);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.source_open_result=3;in.dest_open_result=4;in.file_size=70000;in.allocation_fail=1;CHECK(gpm2_network_file_copy(&in,&out)==12&&out.allocation_events==2&&out.allocation_sizes[1]==0x2ee0&&out.close_events==0);
}

static void test_wave193_network_confirm_dialog(void){
 gpm2_network_confirm_dialog_in_t in;gpm2_network_confirm_dialog_out_t out;memset(&in,0,sizeof(in));memcpy(in.first,"yes",4);memcpy(in.second,"no",3);in.parent_57b2c4=0x1111;in.instance_6e932c=0x2222;
 CHECK(gpm2_network_confirm_dialog(&in,&out)==1&&out.entered==1&&out.early_exit==0&&memcmp(out.copied_first,"yes",4)==0&&memcmp(out.copied_second,"no",3)==0&&out.proc_value==0x50a1d0&&out.dialog_events==1&&out.dialog_args[0]==0x2222&&out.dialog_args[1]==0x88&&out.dialog_args[2]==0x1111&&out.dialog_args[3]==0x50a1d0&&out.dialog_args[4]==0&&out.active_final==0);
 memset(&out,0,sizeof(out));in.active_56c744=1;CHECK(gpm2_network_confirm_dialog(&in,&out)==1&&out.early_exit==1&&out.dialog_events==0);
}

static void test_wave192_network_queue_purge(void){
 gpm2_network_queue_purge_in_t in;gpm2_network_queue_purge_out_t out;memset(&in,0,sizeof(in));
 CHECK(gpm2_network_queue_purge(&in,&out)==1&&out.entered==1&&out.early_exit==1&&out.initial_log_events==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.network_mode=1;in.queue_count=2;in.slots[0][4]=9;in.slots[0][5]=0x11;in.slots[1][4]=9;in.slots[1][5]=0x22;CHECK(gpm2_network_queue_purge(&in,&out)==1&&out.initial_log_events==1&&out.final_log_events==1&&out.delete_events==1&&out.queue_after==1&&out.slots_after[0][5]==0x22);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.network_mode=2;in.queue_count=2;in.slots[0][4]=2;in.slots[0][7]=0x33;in.slots[0][0x19]=0x66;in.slots[1][4]=2;in.slots[1][7]=5;in.validator_results[1]=1;CHECK(gpm2_network_queue_purge(&in,&out)==1&&out.legacy_events==1&&out.delete_events==0&&out.queue_after==2);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.network_mode=1;in.queue_count=2;in.slots[0][4]=2;in.slots[0][7]=0x33;in.slots[0][0x19]=0x65;in.slots[1][4]=9;in.slots[1][5]=0x22;CHECK(gpm2_network_queue_purge(&in,&out)==1&&out.delete_events==1&&out.queue_after==1&&out.slots_after[0][5]==0x22);
}

static void test_wave191_network_mode_wrappers(void){
 gpm2_network_mode_forward_in_t in;gpm2_network_mode_forward_out_t out;gpm2_network_reset_display_in_t rin;gpm2_network_reset_display_out_t rout;memset(&in,0,sizeof(in));in.a1=0xaa;in.a2=1;in.a3=2;in.a4=3;
 CHECK(gpm2_network_type96_forward(&in,&out)==1&&out.entered==1&&out.root_events==0);in.network_mode=1;memset(&out,0,sizeof(out));CHECK(gpm2_network_type96_forward(&in,&out)==1&&out.root_events==1&&out.root_args[0]==0x60&&out.root_args[1]==0&&out.root_args[2]==0xaa&&out.root_args[3]==0&&out.root_args[5]==0xc&&out.root_payload[0]==1&&out.root_payload[1]==2&&out.root_payload[2]==3);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_mode_purge_dispatch(&in,&out)==1&&out.purge_events==1&&out.legacy_events==0);in.network_mode=2;memset(&out,0,sizeof(out));CHECK(gpm2_network_mode_purge_dispatch(&in,&out)==1&&out.legacy_events==1&&out.purge_events==0);in.network_mode=0;memset(&out,0,sizeof(out));CHECK(gpm2_network_mode_purge_dispatch(&in,&out)==1&&out.legacy_events==0&&out.purge_events==0);
 memset(&rin,0,sizeof(rin));CHECK(gpm2_network_reset_display(&rin,&rout)==1&&rout.helper5066c0_events==1&&rout.queue_count_final==0&&rout.helper504cf0_events==1&&rout.dialog_teardown_events==1&&rout.resource_id==0x3b60&&rout.loadstring_events==1&&rout.text_events==1&&rout.helper43b8a0_events==1);
 rin.reason=1;memset(&rout,0,sizeof(rout));CHECK(gpm2_network_reset_display(&rin,&rout)==1&&rout.resource_id==0x3b65);rin.reason=2;memset(&rout,0,sizeof(rout));CHECK(gpm2_network_reset_display(&rin,&rout)==1&&rout.resource_id==0x3b64);rin.reason=3;memset(&rout,0,sizeof(rout));CHECK(gpm2_network_reset_display(&rin,&rout)==1&&rout.resource_id==0x3b66);
}

static void test_wave190_network_transfer_receive(void){
 gpm2_network_transfer_in_t in;gpm2_network_transfer_out_t out;memset(&in,0,sizeof(in));in.handler_len=4;in.header[0]=7;in.header[1]=0x12;in.header[2]=0x34;in.header[3]=0x55;in.header[4]=2;in.checksum_value=0x1234;
 CHECK(gpm2_network_transfer_receive(&in,&out)==1&&out.entered==1&&out.ack_events==1&&out.receive_events==1&&out.payload_receive_events==1&&out.payload_len==2&&out.packet_type==2&&out.packet_sender==0x55&&out.response[0]==0x97&&out.response[1]==2&&out.root_dispatch_events==1&&out.lane==2);
 memset(&out,0,sizeof(out));in.checksum_value=0x1235;CHECK(gpm2_network_transfer_receive(&in,&out)==0&&out.checksum_fail==1&&out.response[0]==0xa1&&out.root_dispatch_events==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.handler_len=4;in.header[0]=0;in.header[4]=4;in.checksum_value=0;in.header[1]=0;in.header[2]=0;CHECK(gpm2_network_transfer_receive(&in,&out)==0&&out.payload_len==0&&out.response[0]==0xa1&&out.join_dialog_events==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.handler_len=4;in.header[0]=37;in.header[4]=4;in.checksum_value=0;CHECK(gpm2_network_transfer_receive(&in,&out)==1&&out.payload_len==32&&out.session_copy_events==1&&out.join_dialog_events==1&&out.lane==4);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.handler_len=4;in.header[0]=7;in.header[4]=5;in.callback_present=1;CHECK(gpm2_network_transfer_receive(&in,&out)==1&&out.object_callback_events==1&&out.lane==5);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.handler_len=4;in.header[0]=7;in.header[4]=10;in.network_mode=0;CHECK(gpm2_network_transfer_receive(&in,&out)==1&&out.state_71b99c==1&&out.lane==10);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.handler_len=4;in.header[0]=7;in.header[4]=7;in.network_mode=1;CHECK(gpm2_network_transfer_receive(&in,&out)==1&&out.serializer_events==1&&out.serializer_args[0][0]==1&&out.serializer_args[0][1]==0&&out.queue_process_events==0&&out.lane==7);
}

static void test_wave189_network_submit(void){
 gpm2_network_submit_in_t in;gpm2_network_submit_out_t out;memset(&in,0,sizeof(in));in.type=9;in.payload[0]=1;in.payload[1]=2;in.payload_len=2;in.network_mode=1;
 CHECK(gpm2_network_submit(&in,&out)==1&&out.entered==1&&out.buffered_type==9&&out.buffered_payload[0]==1&&out.buffered_payload[1]==2&&out.serializer_events==1&&out.serializer_args[0][0]==5&&out.serializer_args[0][1]==3&&out.root_events==0);
 memset(&out,0,sizeof(out));in.alternate=1;CHECK(gpm2_network_submit(&in,&out)==1&&out.serializer_args[0][0]==6&&out.serializer_args[0][1]==3);
 memset(&out,0,sizeof(out));in.network_mode=2;CHECK(gpm2_network_submit(&in,&out)==1&&out.serializer_events==0&&out.root_events==1&&out.root_args[0]==9&&out.root_args[1]==0&&out.root_args[2]==0xfe&&out.root_args[3]==0&&out.root_args[4]!=0&&out.root_args[5]==2);
}

static void test_wave188_network_end_dialog(void){
 gpm2_network_end_dialog_in_t in;gpm2_network_end_dialog_out_t out;memset(&in,0,sizeof(in));CHECK(gpm2_network_end_dialog(&in,&out)==1&&out.entered==1&&out.enddialog_events==0);
 in.dialog_56c6a0=0x1234;CHECK(gpm2_network_end_dialog(&in,&out)==1&&out.enddialog_events==1&&out.enddialog_args[0][0]==0x1234&&out.enddialog_args[0][1]==0);
}

static void test_wave187_network_status_dispatch(void){
 gpm2_network_status_dispatch_in_t in;gpm2_network_status_dispatch_out_t out;memset(&in,0,sizeof(in));in.type=2;in.reliable_result=1;
 CHECK(gpm2_network_status_dispatch(&in,&out)==0&&out.entered==1&&out.queue_insert_events==1&&out.reliable_events==0&&out.busy_final==0);
 memset(&out,0,sizeof(out));in.busy_initial=1;CHECK(gpm2_network_status_dispatch(&in,&out)==0&&out.log_events==1&&out.queue_insert_events==1&&out.busy_final==1);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.type=1;in.reliable_result=1;CHECK(gpm2_network_status_dispatch(&in,&out)==1&&out.reliable_events==1&&out.reliable_args[0]==1&&out.queue_insert_events==0&&out.busy_final==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.type=4;in.reliable_result=1;CHECK(gpm2_network_status_dispatch(&in,&out)==0&&out.queue_insert_events==1&&out.type4_queued_final==1&&out.reliable_events==0);
 memset(&out,0,sizeof(out));in.type4_queued=1;CHECK(gpm2_network_status_dispatch(&in,&out)==1&&out.reliable_events==1&&out.type4_queued_final==1);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.type=2;in.retransmit_flag=1;in.reliable_result=0;CHECK(gpm2_network_status_dispatch(&in,&out)==0&&out.reliable_events==1&&out.queue_insert_events==0);
 memset(&out,0,sizeof(out));in.queue_count=1;in.reliable_result=1;CHECK(gpm2_network_status_dispatch(&in,&out)==0&&out.reliable_events==0&&out.queue_insert_events==1);
}

static void test_wave186_network_reliable_handler(void){
 gpm2_network_reliable_in_t in;gpm2_network_reliable_out_t out;memset(&in,0,sizeof(in));in.packet_type_arg=2;in.packet[4]=2;in.packet[7]=3;in.packet[0x27]=0x75;
 CHECK(gpm2_network_reliable_handler(&in,&out)==1&&out.fast_path==1&&out.ack_send_events==0&&out.busy_set==0);
 memset(&out,0,sizeof(out));in.reentry=1;CHECK(gpm2_network_reliable_handler(&in,&out)==0&&out.reentry_exit==1&&out.ack_send_events==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.packet_type_arg=2;in.packet[4]=2;in.handler_len=3;in.handshake_response[0]=0x83;in.post_response[0]=0x97;in.post_echo[0]=2;in.callback_present=1;in.packet[5]=9;in.packet[6]=8;in.packet[7]=7;
 CHECK(gpm2_network_reliable_handler(&in,&out)==1&&out.busy_set==1&&out.ack_send_events==1&&out.ack_receive_events==1&&out.packet_send_events==1&&out.post_receive_events==1&&out.busy_final==0&&out.callback_events==1&&out.callback_record[0]==1&&out.callback_record[2]==12&&out.callback_record[14]==7&&out.callback_original[0]==9&&out.retry_events==0&&out.queue_insert_events==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.packet_type_arg=4;in.packet[4]=4;in.handler_len=3;in.handshake_response[0]=0xab;in.handshake_response[1]=0x83;in.post_response[0]=0x97;in.post_echo[0]=4;CHECK(gpm2_network_reliable_handler(&in,&out)==1&&out.ack_send_events==2&&out.retry_events==1&&out.display_lock_events==1&&out.session_dialog_events==1);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.packet_type_arg=1;in.packet[4]=1;in.handshake_response[0]=0;in.handshake_response[1]=0xab;in.handshake_response[2]=0;in.handshake_response[3]=0x83;in.post_response[0]=0;in.post_response[1]=0;in.post_response[2]=0;CHECK(gpm2_network_reliable_handler(&in,&out)==0&&out.ack_send_events==4&&out.retry_timeout_events==1&&out.queue_insert_events==1&&out.busy_final==0&&out.callback_events==0);
}

static void test_wave185_network_retry_helpers(void){
 gpm2_network_host_predicate_in_t hin;gpm2_network_host_predicate_out_t hout;gpm2_network_retry_timeout_in_t in;gpm2_network_retry_timeout_out_t out;memset(&hin,0,sizeof(hin));
 CHECK(gpm2_network_host_predicate(&hin,&hout)==0&&hout.entered==1);hin.value_55d5c4=1;CHECK(gpm2_network_host_predicate(&hin,&hout)==1);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));CHECK(gpm2_network_retry_timeout(&in,&out)==0&&out.entered==1&&out.retry_after_increment==0&&out.display_lock_events==0);
 memset(&out,0,sizeof(out));in.packet_type=4;in.retry_count=2;CHECK(gpm2_network_retry_timeout(&in,&out)==0&&out.retry_after_increment==3&&out.retry_final==3&&out.session_dialog_events==0);
 memset(&out,0,sizeof(out));in.retry_count=9;CHECK(gpm2_network_retry_timeout(&in,&out)==1&&out.retry_after_increment==10&&out.display_lock_events==1&&out.display_lock_args[0]==0x7d0&&out.value_71b974==1&&out.retry_final==0&&out.queue_count_final==0&&out.session_dialog_events==1);
 memset(&out,0,sizeof(out));in.packet_type=8;in.retry_count=9;CHECK(gpm2_network_retry_timeout(&in,&out)==1&&out.retry_after_increment==10&&out.session_dialog_events==1);
}

static void test_wave184_network_queue_process(void){
 gpm2_network_queue_process_in_t in;gpm2_network_queue_process_out_t out;memset(&in,0,sizeof(in));
 CHECK(gpm2_network_queue_process(&in,&out)==1&&out.entered==1&&out.early_exit==1&&out.dispatch_events==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.queue_count=2;in.slots[0][0]=5;in.slots[0][4]=9;in.slots[1][0]=6;in.slots[1][4]=8;in.dispatch_results[0]=1;in.dispatch_results[1]=1;CHECK(gpm2_network_queue_process(&in,&out)==1&&out.copy_events==2&&out.dispatch_events==2&&out.dispatch_types[0]==9&&out.dispatch_types[1]==8&&out.queue_after==0&&out.empty_log_events==1&&out.serializer_events==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.queue_count=3;in.slots[0][0]=5;in.slots[0][4]=9;in.slots[1][0]=6;in.slots[1][4]=8;in.slots[1][5]=0x51;in.slots[2][0]=7;in.slots[2][4]=7;in.slots[2][5]=0x52;in.dispatch_results[0]=1;in.dispatch_results[1]=0;in.retransmit_flag_54e7fa=1;CHECK(gpm2_network_queue_process(&in,&out)==1&&out.dispatch_events==2&&out.blocked_events==1&&out.blocked_index==1&&out.queue_after==2&&out.shifted[0][5]==0x51&&out.shifted[1][5]==0x52&&out.serializer_events==1&&out.serializer_args[0][0]==1&&out.serializer_args[0][1]==0&&out.log_events>0&&out.empty_log_events==0);
}

static void test_wave183_network_queue_insert(void){
 gpm2_network_queue_insert_in_t in;gpm2_network_queue_insert_out_t out;memset(&in,0,sizeof(in));in.packet_len=5;in.packet[0]=5;in.packet[1]=1;in.packet[2]=2;in.packet[3]=3;in.packet[4]=9;in.packet[5]=8;
 CHECK(gpm2_network_queue_insert(&in,&out)==1&&out.entered==1&&out.insert_events==1&&out.insert_index==0&&memcmp(out.inserted,in.packet,5)==0&&out.source_terminator_zeroed==1&&out.queue_after==1&&out.log_events==1);
 memset(&out,0,sizeof(out));in.packet[4]=1;CHECK(gpm2_network_queue_insert(&in,&out)==1&&out.early_exit==1&&out.insert_events==0&&out.queue_after==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.packet_len=5;in.packet[0]=5;in.packet[1]=1;in.packet[2]=2;in.packet[3]=3;in.packet[4]=9;in.queue_count=1;memcpy(in.slots[0],in.packet,5);CHECK(gpm2_network_queue_insert(&in,&out)==1&&out.duplicate_events==1&&out.duplicate_index==0&&out.insert_events==0&&out.queue_after==1);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.packet_len=6;in.packet[0]=6;in.packet[4]=6;in.packet[5]=0x44;in.queue_count=1;in.slots[0][4]=6;in.slots[0][5]=0x44;CHECK(gpm2_network_queue_insert(&in,&out)==1&&out.replace_events==1&&out.replace_kind==6&&memcmp(out.replaced,in.packet,6)==0&&out.insert_events==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.packet_len=8;in.packet[0]=8;in.packet[4]=2;in.queue_count=1;in.slots[0][7]=0x52;CHECK(gpm2_network_queue_insert(&in,&out)==1&&out.replace_events==1&&out.replace_kind==2&&memcmp(out.replaced,in.packet,8)==0&&out.insert_events==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.packet_len=5;in.packet[0]=5;in.packet[4]=9;in.queue_count=20;CHECK(gpm2_network_queue_insert(&in,&out)==1&&out.insert_events==1&&out.queue_after==21&&out.helper50a3d0_events==1&&out.reset_events==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.packet_len=5;in.packet[0]=5;in.packet[4]=9;in.queue_count=99;CHECK(gpm2_network_queue_insert(&in,&out)==1&&out.cap_events==1&&out.reset_events==1&&out.queue_after==0);
}

static void test_wave182_network_receive_pump(void){
 gpm2_network_receive_pump_in_t in;gpm2_network_receive_pump_out_t out;memset(&in,0,sizeof(in));in.object_57b2ca=1;in.object_handler=1;in.handler_len=3;in.network_57b2ee=1;in.byte_71b98c=1;in.first_542310=0xab;
 CHECK(gpm2_network_receive_pump(&in,&out)==1&&out.entered==1&&out.busy_after_set==1&&out.receive_events==1&&out.receive_args[0]==0x7f&&out.receive_args[1]==0x542310&&out.zero_events==1&&out.zero_index==3&&out.helper508950_events==1&&out.watchdog_events==1&&out.busy_final==0);
 memset(&out,0,sizeof(out));in.byte_71b98c=0;CHECK(gpm2_network_receive_pump(&in,&out)==0&&out.entered==0&&out.receive_events==0&&out.watchdog_events==0);
 memset(&out,0,sizeof(out));in.byte_71b98c=1;in.byte_71b9e8=1;CHECK(gpm2_network_receive_pump(&in,&out)==0&&out.entered==0);
 memset(&out,0,sizeof(out));in.byte_71b9e8=0;in.handler_len=0;in.first_542310=0;CHECK(gpm2_network_receive_pump(&in,&out)==1&&out.zero_events==0&&out.helper508950_events==0&&out.watchdog_events==1);
}

static void test_wave181_network_log_helpers(void){
 gpm2_network_small_out_t small;gpm2_network_log_in_t in;gpm2_network_log_out_t out;memset(&in,0,sizeof(in));in.window_57b2d6=0x1234;in.send_results[0]=0x55;in.send_results[1]=0x66;
 CHECK(gpm2_network_constant_one_509940(&small)==1&&small.result==1);CHECK(gpm2_network_empty_509960(&small)==1&&small.entered==1);
 CHECK(gpm2_network_log_send(0x77aa,&in,&out)==1&&out.sendmessage_events==2&&out.sendmessage_args[0][0]==0x1234&&out.sendmessage_args[0][1]==0x180&&out.sendmessage_args[0][2]==0&&out.sendmessage_args[0][3]==0x77aa&&out.sendmessage_args[1][0]==0x1234&&out.sendmessage_args[1][1]==0x186&&out.sendmessage_args[1][2]==0x55&&out.sendmessage_args[1][3]==0);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_log_send_alt(0x77ab,&in,&out)==1&&out.sendmessage_args[0][3]==0x77ab&&out.sendmessage_args[1][1]==0x186);
}

static void test_wave180_network_watchdog(void){
 gpm2_network_watchdog_in_t in;gpm2_network_watchdog_out_t out;memset(&in,0,sizeof(in));in.counter_71b998=0xd3;in.local_57b2e6=0;
 CHECK(gpm2_network_watchdog(&in,&out)==1&&out.counter_71b998_after==0xd4&&out.reset_events==1&&out.reset_args[0]==3&&out.serializer_events==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.counter_71b99c=0x33;in.local_57b2e6=1;CHECK(gpm2_network_watchdog(&in,&out)==1&&out.counter_71b99c_after==0x34&&out.reset_events==1&&out.reset_args[0]==2);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.active_54e7fa=1;in.base_55dbcc=4;in.hostbase_57b3c8=8;in.elapsed_57b3cc=8;CHECK(gpm2_network_watchdog(&in,&out)==1&&out.elapsed_after==9&&out.serializer_events==1&&out.serializer_args[0]==1&&out.serializer_args[1]==0&&out.reset_events==0);
 memset(&out,0,sizeof(out));in.local_57b2e6=1;in.elapsed_57b3cc=3;CHECK(gpm2_network_watchdog(&in,&out)==1&&out.elapsed_after==4&&out.serializer_events==0);
}

static void test_wave179_network_serializer(void){
 static const uint8_t five[5]={1,2,3,4,5};gpm2_network_serializer_in_t in;gpm2_network_serializer_out_t out;memset(&in,0,sizeof(in));in.network_57b2ee=1;in.object_57b2ca=1;in.object_handler=1;in.checksum=0xbeaf;in.status_result=1;
 in.type=8;in.value=0x41;CHECK(gpm2_network_serializer(&in,&out)==1&&out.entered==1&&out.object_callback_events==0&&out.selected_len==1&&out.packet_len==6&&out.packet[0]==6&&out.packet[1]==0xbe&&out.packet[2]==0xaf&&out.packet[3]==0x41&&out.packet[4]==8&&out.packet[5]==1&&out.status_events==1&&out.status_result==1);
 memset(&out,0,sizeof(out));in.type=1;in.payload=five;in.payload_len=5;in.dword_71b984=0x7000;CHECK(gpm2_network_serializer(&in,&out)==1&&out.object_callback_events==1&&out.selected_len==5&&out.stored_55d410==0x7000&&out.packet_len==10&&memcmp(out.packet+5,five,5)==0);
 memset(&out,0,sizeof(out));in.type=3;in.value=0x63;CHECK(gpm2_network_serializer(&in,&out)==1&&out.object_callback_events==1&&out.selected_len==1&&out.packet_len==6&&out.packet[5]==1);
 memset(&out,0,sizeof(out));in.type=4;in.value=0x22;CHECK(gpm2_network_serializer(&in,&out)==1&&out.selected_len==0x20&&out.packet_len==0x25&&out.disconnect_gate_events==1&&out.byte_71b990==1&&out.log_events==1);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.network_57b2ee=2;CHECK(gpm2_network_serializer(&in,&out)==0&&out.entered==0&&out.packet_len==0);
}

static void test_wave178_network_serialize_helpers(void){
 static const uint8_t bytes[3]={9,8,7};gpm2_network_serialize_helper_in_t in;gpm2_network_serialize_helper_out_t out;memset(&in,0,sizeof(in));in.helper508490_result=1;
 memset(&out,0,sizeof(out));CHECK(gpm2_network_emit_byte(0x41,&out)==1&&out.emitted_count==1&&out.emitted[0]==0x41&&out.cursor_delta==1&&out.count_after==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_emit_bytes(3,bytes,&out)==1&&out.emitted_count==3&&out.emitted[0]==9&&out.emitted[2]==7&&out.cursor_delta==3&&out.count_after==3);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_status_check(1,&in,&out)==1&&out.helper508490_events==1&&out.log_events==1&&out.clear_54e7fa==1&&out.clear_66d254==1&&out.clear_57b3cc==1);
 in.helper508490_result=0;memset(&out,0,sizeof(out));CHECK(gpm2_network_status_check(7,&in,&out)==0&&out.log_events==1&&out.log_args[0]==0x71bd04);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_threshold_set(35,-24,&out)==1&&out.value_57b3c8==3&&out.value_55dbcc==-2);
}

static void test_wave177_network_file_transfer(void){
 static const uint8_t bytes[7]={1,2,3,4,5,6,7};gpm2_network_file_transfer_in_t in;gpm2_network_file_transfer_out_t out;memset(&in,0,sizeof(in));in.arg1=0x22;in.path="c:\\gpm2\\DataFile.tmp";in.arg3=0x77;in.file_bytes=bytes;in.file_size=7;in.chunk_54e7f6=3;in.throttle_54e7f2=2;in.alloc_result=0x9000;in.open_result=5;
 CHECK(gpm2_network_file_transfer(&in,&out)==1&&out.open_events==1&&out.open_args[1]==0x10&&out.seek_events==2&&out.seek_args[0][1]==0&&out.seek_args[0][2]==2&&out.malloc_events==1&&out.malloc_size==6&&out.displaywait_events==1&&out.displaywait_args[0]==2000&&out.root_events==4&&out.root_types[0]==0x63&&out.root_lens[0]==1&&out.root_types[1]==0x17&&out.root_lens[1]==6&&out.root_lens[2]==6&&out.root_lens[3]==4&&out.packet_head[1][0]==3&&out.packet_head[1][1]==0x77&&out.packet_head[1][2]==0&&out.packet_head[2][2]==1&&out.packet_head[3][2]==0x82&&out.read_events==3&&out.read_lens[0]==3&&out.read_lens[2]==1&&out.sleep_events==3&&out.free_events==1&&out.close_events==1);
 memset(&out,0,sizeof(out));in.alloc_result=0;CHECK(gpm2_network_file_transfer(&in,&out)==1&&out.root_events==0&&out.free_events==0&&out.close_events==1);
}

static void test_wave176_network_player_remove(void){
 gpm2_network_player_remove_in_t in;gpm2_network_player_remove_out_t out;memset(&in,0,sizeof(in));in.players_57b2ea=4;in.local_57b2e6=3;in.index=1;
 CHECK(gpm2_network_player_remove(&in,&out)==1&&out.copy_events==3&&out.copies[0][0]==1&&out.copies[0][1]==2&&out.copies[2][0]==3&&out.copies[2][1]==4&&out.local_after==2&&out.first_byte==0);
 in.local_57b2e6=1;memset(&out,0,sizeof(out));CHECK(gpm2_network_player_remove(&in,&out)==1&&out.local_after==1);
 in.index=0;memset(&out,0,sizeof(out));CHECK(gpm2_network_player_remove(&in,&out)==1&&out.first_byte==1);
 in.index=4;memset(&out,0,sizeof(out));CHECK(gpm2_network_player_remove(&in,&out)==-1&&out.copy_events==0);
}

static void test_wave175_network_root_dispatch(void){
 gpm2_network_root_in_t in;gpm2_network_root_out_t out;memset(&in,0,sizeof(in));in.block_71b944=1;in.network_57b2ee=1;in.object_57b2ca=1;in.object_handler=1;in.players_57b2ea=4;in.local_57b2e6=1;in.type=0;in.recipient=0xfb;in.var0=0x5000;in.string_payload="abc";in.send_result=0;
 gpm2_network_root_dispatch(&in,&out);CHECK(out.entered==1&&out.sequence_reset_events==1&&out.object_callback_events==1&&out.busy_55dc00==0&&out.recipient_first==0&&out.recipient_last==3&&out.payload_len==4&&out.payload_value==0x5000&&out.header_type0==0x1f&&out.header_type==0&&out.header_sender==1&&out.varargs_consumed==1&&out.local_mask==2&&out.send_mask==0xd&&out.callback_mask==0xd&&out.send_lengths[0]==0x17&&out.result_unknown==1);
 memset(&out,0,sizeof(out));in.type=8;in.recipient=0xfe;in.var0=0x12345678;gpm2_network_root_dispatch(&in,&out);CHECK(out.recipient_first==0&&out.recipient_last==3&&out.payload_len==4&&out.payload_value==0x12345678&&out.varargs_consumed==1&&out.local_mask==0&&out.send_mask==0xf);
 memset(&out,0,sizeof(out));in.type=2;in.recipient=0xff;in.var0=0x6000;in.var1=9;gpm2_network_root_dispatch(&in,&out);CHECK(out.recipient_first==1&&out.recipient_last==1&&out.payload_len==9&&out.payload_value==0x6000&&out.varargs_consumed==2&&out.local_mask==2&&out.send_mask==0);
 memset(&out,0,sizeof(out));in.type=3;in.recipient=2;in.var0=0x7000;gpm2_network_root_dispatch(&in,&out);CHECK(out.recipient_first==2&&out.recipient_last==2&&out.payload_len==0x84&&out.varargs_consumed==1&&out.type3_count_events==1&&out.type3_copy_events==1&&out.send_mask==4);
 memset(&out,0,sizeof(out));in.network_57b2ee=1;in.block_71b944=0;CHECK(gpm2_network_root_dispatch(&in,&out)==0&&out.entered==0&&out.early==1);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.block_71b944=1;in.network_57b2ee=1;in.object_57b2ca=1;in.players_57b2ea=4;in.type=0;in.recipient=0xfb;CHECK(gpm2_network_root_dispatch(&in,&out)==0&&out.early==2&&out.entered==0);
 memset(&out,0,sizeof(out));in.object_handler=1;in.recipient=9;CHECK(gpm2_network_root_dispatch(&in,&out)==0&&out.early==3&&out.entered==1);
}

static void test_wave174_network_record_forward(void){
 static const uint32_t rec[6]={1,2,3,4,5,6};gpm2_network_record_forward_in_t in;gpm2_network_record_forward_out_t out;memset(&in,0,sizeof(in));in.arg1=0x11;in.flags=8;in.record=rec;in.arg4=0;
 CHECK(gpm2_network_record_forward(&in,&out)==1&&out.stored_55d5b0==0&&out.expected_55d548==0&&out.count_55d54c==0&&memcmp(out.record_copy,rec,sizeof(rec))==0&&out.selected_type==7&&out.flags_after==8&&out.root_events==1&&out.root_args[0]==7&&out.root_args[1]==1&&out.root_args[2]==0x11&&out.root_args[3]==8&&out.root_args[5]==0x84);
 in.arg4=1;memset(&out,0,sizeof(out));CHECK(gpm2_network_record_forward(&in,&out)==1&&out.stored_55d5b0==1&&out.selected_type==3&&out.flags_after==10&&out.root_args[0]==3&&out.root_args[3]==10);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_record_forward_wrapper(&in,&out)==1&&out.wrapper_forward_events==1&&out.wrapper_args[0]==0x11&&out.wrapper_args[1]==8&&out.wrapper_args[3]==0&&out.selected_type==7);
}

static void test_wave173_network_ui_cleanup(void){
 gpm2_network_ui_cleanup_in_t in;gpm2_network_ui_cleanup_out_t out;memset(&in,0,sizeof(in));in.main_window_6e932c=0x111;in.class_cursor=0x222;in.loaded_cursor=0x333;in.setcursor_result=0x444;in.network_57b2ee=1;in.desktop_window=0x555;in.instance_6f7348=0x666;in.resource_text="network down";in.dialog_result=0x777;in.cursor509e50_result=0x888;
 CHECK(gpm2_network_cursor_cleanup(0x7f00,&in,&out)==(int32_t)0x444&&out.showcursor_events==2&&out.showcursor_args[0]==0&&out.showcursor_args[1]==1&&out.getclasslong_args[0]==0x111&&out.getclasslong_args[1]==0xfffffff4&&out.destroycursor_args[0]==0x222&&out.loadcursor_args[0]==0&&out.loadcursor_args[1]==0x7f00&&out.setclasslong_args[0]==0x111&&out.setclasslong_args[1]==0xfffffff4&&out.setclasslong_args[2]==0x333&&out.setcursor_args[0]==0x333);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_disconnect_gate(&in,&out)==1&&out.helper509f00_events==1);in.network_57b2ee=2;memset(&out,0,sizeof(out));CHECK(gpm2_network_disconnect_gate(&in,&out)==0&&out.helper509f00_events==0);
 in.network_57b2ee=1;memset(&out,0,sizeof(out));CHECK(gpm2_network_disconnect_prompt(&in,&out)==1&&out.desktop_events==1&&out.clientrect_args[0]==0x555&&out.loadstring_args[0]==0x666&&out.loadstring_args[1]==0x3b58&&strcmp(out.resource_text_copy,"network down")==0&&out.dialogforward_args[1]==1&&out.dialogforward_args[2]==0&&out.stored_71b9ec==0x777&&out.cleanup509e50_events==1&&out.cleanup509e50_args[0]==0x7f02&&out.stored_55dc10==0x888);
}

static void test_wave172_network_packet_forward(void){
 static const uint8_t payload[5]={1,2,3,4,5};gpm2_network_packet_forward_in_t in;gpm2_network_packet_forward_out_t out;memset(&in,0,sizeof(in));in.network_57b2ee=1;in.arg1=0x11;in.arg2=0x22;in.arg3=0xabcdef01;in.payload=payload;in.payload_len=5;in.install_path="c:\\gpm2";in.create_result=7;in.write4_result=4;in.writepayload_result=5;in.close_result=1;
 CHECK(gpm2_network_packet_forward(&in,&out)==1&&out.lane==1&&out.create_events==1&&strcmp(out.path,"c:\\gpm2\\DataFile.tmp")==0&&out.write_events==2&&out.write_lens[0]==4&&out.write_lens[1]==5&&out.write4_value==0xabcdef01&&memcmp(out.write_payload,payload,5)==0&&out.close_events==1&&out.helper5068a0_events==1&&out.helper5068a0_args[0]==0x11&&out.helper5068a0_args[2]==0x22);
 in.network_57b2ee=2;in.alloc_result=0x9000;memset(&out,0,sizeof(out));CHECK(gpm2_network_packet_forward(&in,&out)==1&&out.lane==2&&out.malloc_events==1&&out.malloc_size==9&&out.alloc_first==0xabcdef01&&memcmp(out.alloc_payload,payload,5)==0&&out.root_events==1&&out.root_args[0]==0x22&&out.root_args[1]==0&&out.root_args[2]==0x11&&out.root_args[3]==0&&out.root_args[4]==0x9000&&out.root_args[5]==9&&out.free_events==1);
 in.alloc_result=0;memset(&out,0,sizeof(out));CHECK(gpm2_network_packet_forward(&in,&out)==1&&out.lane==2&&out.root_events==0&&out.free_events==0);
}

static void test_wave171_network_join_dialog(void){
 gpm2_network_join_dialog_in_t in;gpm2_network_join_dialog_out_t out;gpm2_network_small_out_t small;memset(&in,0,sizeof(in));in.parent_57b2c0=0x111;in.object_handler=0x333;in.value_71b9a4=0x444;in.value_71b9a0=0x777;in.dialog_result=0x555;in.terminal_value_55dc38=0x666;
 CHECK(gpm2_network_join_dialog(&in,&out)==1&&out.sequence_reset_events==1&&out.sequence_values[0]==0xffffffffu&&out.sequence_values[6]==0xffffffffu&&out.helper53a4e0_events==1&&out.createdialog_events==1&&out.createdialog_args[0]==0&&out.createdialog_args[1]==0x6d&&out.createdialog_args[2]==0x111&&out.createdialog_args[3]==0x507650&&out.createdialog_args[4]==0);
 CHECK(out.helper53a4f0_events==1&&out.helper53a4f0_args[0]==0x333&&out.helper53a4f0_args[1]==0&&out.helper53a4f0_args[2]==0x777&&out.helper53a4f0_args[3]==0&&out.destroy_events==1&&out.byte_71b98c_final==0&&out.byte_55d414==0&&out.value_71b978_final==0&&out.terminal_callback_events==1&&out.terminal_value==0x666&&out.helper450a70_events==1&&out.value_690a00==0x10&&out.value_6973c0==3);
 CHECK(gpm2_network_empty_509d40(&small)==1&&small.entered==1);
}

static void test_wave170_network_session_dialog(void){
 gpm2_network_session_dialog_in_t in;gpm2_network_session_dialog_out_t out;memset(&in,0,sizeof(in));in.parent_57b2c0=0x111;in.object_57b2ca=0x222;in.object_handler=0x333;in.value_71b9a4=0x444;in.dialog_result=0x555;in.cleanup_gate_71b9ec=1;in.terminal_55dc3c=0xfb;in.terminal_value_55dc38=0x666;
 CHECK(gpm2_network_session_dialog(&in,&out)==1&&out.byte_71b990==0&&out.byte_71b98c_initial==1&&out.byte_71b98c_final==0&&out.value_71b978_initial==1&&out.value_71b978_final==0&&out.byte_55dbd0==0&&out.stored_55dbe0==0x55dc20&&out.value_55d5cc==1&&out.value_55d69c==0);
 CHECK(out.helper53a4e0_events==1&&out.helper53a4e0_args[0]==0x444&&out.createdialog_events==1&&out.createdialog_args[0]==0&&out.createdialog_args[1]==0x6d&&out.createdialog_args[2]==0x111&&out.createdialog_args[3]==0x507650&&out.createdialog_args[4]==1&&out.dialog_handle==0x555);
 CHECK(out.helper53a290_events==1&&out.helper53a290_args[0]==0x333&&out.helper53a290_args[1]==0x54e800&&out.helper53a290_args[2]==0x507950&&out.helper53a290_args[3]==0x5079b0&&out.helper53a290_args[4]==0);
 CHECK(out.destroy_events==1&&out.destroy_args[0]==0x555&&out.cleanup_events==1&&out.teardown_events==1&&out.helper509e50_events==1&&out.byte_55d414==0&&out.value_71b974==0&&out.terminal_callback_events==1&&out.terminal_value==0x666&&out.helper450a70_events==1&&out.value_690a00==0x10&&out.value_6973c0==3);
 memset(&out,0,sizeof(out));in.terminal_55dc3c=0;CHECK(gpm2_network_session_dialog(&in,&out)==1&&out.terminal_callback_events==0&&out.helper450a70_events==0);
}

static void test_wave169_network_session_cleanup(void){
 gpm2_network_session_cleanup_in_t in;gpm2_network_session_cleanup_out_t out;in.dialog_gate_71b9ec=1;CHECK(gpm2_network_session_cleanup(&in,&out)==1&&out.teardown_events==1&&out.helper509e50_events==1&&out.helper509e50_args[0]==0x7f00);in.dialog_gate_71b9ec=0;memset(&out,0,sizeof(out));CHECK(gpm2_network_session_cleanup(&in,&out)==1&&out.teardown_events==0&&out.helper509e50_events==1);
}

static void test_wave168_network_window_create(void){
 gpm2_network_window_in_t in;gpm2_network_window_out_t out;memset(&in,0,sizeof(in));in.hwnd=0x1234;in.version=4;in.getwindowlong_result=0x77;in.createwindow_result=0x88;
 CHECK(gpm2_network_window_create(&in,&out)==1&&out.version_events==1&&out.getwindowlong_events==1&&out.getwindowlong_args[0]==0x1234&&out.getwindowlong_args[1]==0xfffffffa&&out.createwindow_events==1&&out.createwindow_args[0]==0&&out.createwindow_args[1]==0x71be60&&out.createwindow_args[2]==0&&out.createwindow_args[3]==0x50800084&&out.createwindow_args[6]==0x80000000&&out.createwindow_args[7]==0x80000000&&out.createwindow_args[8]==0x1234&&out.createwindow_args[9]==0&&out.createwindow_args[10]==0x77&&out.createwindow_args[11]==0&&out.result_handle==0x88);
 in.version=3;memset(&out,0,sizeof(out));CHECK(gpm2_network_window_create(&in,&out)==1&&out.createwindow_args[0]==0&&out.createwindow_args[1]==0x71be6c&&out.createwindow_args[2]==0x71be68&&out.createwindow_args[3]==0x50800080&&out.createwindow_args[6]==5&&out.createwindow_args[7]==5&&out.createwindow_args[8]==0x1234&&out.createwindow_args[9]==0&&out.createwindow_args[10]==0x77&&out.createwindow_args[11]==0);
}

static void test_wave167_network_timeout_helpers(void){
 gpm2_network_timeout_in_t in;gpm2_network_timeout_out_t out;memset(&in,0,sizeof(in));in.network_57b2ee=1;in.local_57b2e6=1;in.callback_695f00=0x52c400;in.timer_71b9f4=0x44;in.state_71b9f8=1;in.killtimer_result=1;in.timer_create_result=0x55;
 CHECK(gpm2_network_timeout_cleanup(&in,&out)==1&&out.killtimer_events==1&&out.timer_value==0&&out.helper533c90_events==1&&out.helper509e50_events==1&&out.state_value==0);
 in.dialog_state_55d5c4=0;memset(&out,0,sizeof(out));CHECK(gpm2_network_timeout_cleanup(&in,&out)==1&&out.stateflag_events==1&&out.flagclear_events==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_timeout_start(&in,&out)==1&&out.cleanup_events==1&&out.settimer_events==1&&out.settimer_args[2]==0xfa0&&out.settimer_args[3]==0x50ad10&&out.timer_value==0x55&&out.state_value==0);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_timeout_dispatch(&in,&out)==1&&out.start_events==1&&out.cleanup_events==1);
 in.callback_695f00=1;memset(&out,0,sizeof(out));CHECK(gpm2_network_timeout_dispatch(&in,&out)==1&&out.start_events==0&&out.cleanup_events==1);
 in.network_57b2ee=0;memset(&out,0,sizeof(out));CHECK(gpm2_network_timeout_start(&in,&out)==0&&out.settimer_events==0);memset(&out,0,sizeof(out));CHECK(gpm2_network_timeout_shutdown(&in,&out)==1&&out.state_value==0);
}

static void test_wave166_network_misc_helpers(void){
 gpm2_network_version_in_t in;gpm2_network_misc_out_t out;in.version=0x00000003;CHECK(gpm2_network_version_supported(&in,&out)==0);in.version=0x00000004;CHECK(gpm2_network_version_supported(&in,&out)==1);in.version=0x00005f01;CHECK(gpm2_network_version_supported(&in,&out)==1);
 CHECK(gpm2_network_queue_index_reset(&out)==1&&out.written_value==0);CHECK(gpm2_network_dead_empty_50a850(&out)==1&&out.entered==1);CHECK(gpm2_network_dead_empty_50a8c0(&out)==1);CHECK(gpm2_network_dead_empty_50a960(&out)==1);CHECK(gpm2_network_dead_empty_50aac0(&out)==1);CHECK(gpm2_network_dead_one_50a9b0(&out)==1&&out.result==1);
}

static void test_wave165_network_cleanup_helpers(void){
 gpm2_network_cleanup_in_t in;gpm2_network_cleanup_out_t out;memset(&in,0,sizeof(in));in.timer_71b94c=0x44;in.killtimer_result=1;
 CHECK(gpm2_network_timer_cleanup(&in,&out)==1&&out.killtimer_events==1&&out.killtimer_args[0]==0&&out.killtimer_args[1]==0x44&&out.timer_value==0&&out.callback_value==0);
 in.killtimer_result=0;memset(&out,0,sizeof(out));CHECK(gpm2_network_timer_cleanup(&in,&out)==1&&out.timer_value==0x44);
 in.timer_71b94c=0;memset(&out,0,sizeof(out));CHECK(gpm2_network_timer_cleanup(&in,&out)==1&&out.killtimer_events==0);
 CHECK(gpm2_network_flag_set(&out)==1&&out.flag_value==1);CHECK(gpm2_network_flag_clear(&out)==1&&out.flag_value==0);
 in.flag_55dc0c=0;CHECK(gpm2_network_flag_is_clear(&in,&out)==1);in.flag_55dc0c=7;CHECK(gpm2_network_flag_is_clear(&in,&out)==0);CHECK(gpm2_network_flag_value(&in,&out)==7);
}

static void test_wave164_network_empty_509b10(void){
 gpm2_network_small_out_t out;CHECK(gpm2_network_empty_509b10(&out)==1&&out.entered==1);
}

static void test_wave163_network_sequence_reset(void){
 gpm2_network_sequence_reset_out_t out;int i;CHECK(gpm2_network_sequence_reset(&out)==1&&out.entered==1);for(i=0;i<7;i++)CHECK(out.values[i]==0xffffffffu);
}

static void test_wave162_network_message_dispatch(void){
 uint8_t packet[16];uint32_t payload[8];gpm2_network_message_dispatch_in_t in;gpm2_network_message_dispatch_out_t out;int type;
 memset(packet,0,sizeof(packet));memset(payload,0,sizeof(payload));packet[2]=0;packet[10]=2;payload[0]=1;payload[1]=11;payload[2]=22;payload[3]=33;payload[4]=44;payload[5]=55;
 memset(&in,0,sizeof(in));in.network_sender_57b2e6=1;in.window_57b2d6=0x66;in.window_57b2d2=0x77;in.parent_6e932c=0x88;in.beep_71b958=1;in.top_71b95c=1;in.reposition_71b960=1;in.callback_57b2f2=1;in.callback_57b2f6=1;in.callback_57b2fa=1;in.callback_55dbb0=1;in.callback_55d5b0=1;in.queue_head_55d540=0x99;in.expected_55d548=1;in.case8_count=1;in.case8_flag=1;in.root_result=7;
 for(type=0;type<=10;type++){memset(&out,0,sizeof(out));memset(packet+2,0,4);packet[2]=(uint8_t)type;gpm2_network_message_dispatch(packet,payload,&in,&out);CHECK(out.case_reached==type);}
 memset(&out,0,sizeof(out));packet[2]=0;CHECK(gpm2_network_message_dispatch(packet,payload,&in,&out)==7&&out.sendmessage_events==2&&out.sendmessage_args[0][1]==0x180&&out.sendmessage_args[1][1]==0x186&&out.messagebeep_events==1&&out.bringtop_events==1&&out.reposition_events==1);
 memset(&out,0,sizeof(out));packet[2]=2;CHECK(gpm2_network_message_dispatch(packet,payload,&in,&out)==7&&out.callback_events==1&&out.callback_kind[0]==2&&out.forward_events==0);
 memset(&out,0,sizeof(out));packet[2]=3;CHECK(gpm2_network_message_dispatch(packet,payload,&in,&out)==7&&out.callback_kind[0]==3&&out.forward_events==1&&out.forward_args[0][0]==4&&out.forward_args[0][2]==2);
 memset(&out,0,sizeof(out));packet[2]=4;CHECK(gpm2_network_message_dispatch(packet,payload,&in,&out)==7&&out.record_field14==1&&out.record_field10==0x99&&out.record_copy[1]==11&&out.count_after==1&&out.queue_callback_events==1);
 memset(&out,0,sizeof(out));packet[2]=5;CHECK(gpm2_network_message_dispatch(packet,payload,&in,&out)==7&&out.callback_kind[0]==5&&out.forward_args[0][0]==6&&out.forward_args[0][2]==2);
 memset(&out,0,sizeof(out));packet[2]=6;CHECK(gpm2_network_message_dispatch(packet,payload,&in,&out)==7&&out.callback_kind[0]==6&&out.forward_events==0);
 memset(&out,0,sizeof(out));packet[2]=7;CHECK(gpm2_network_message_dispatch(packet,payload,&in,&out)==7&&out.callback_kind[0]==7&&out.forward_events==0);
 memset(&out,0,sizeof(out));packet[2]=8;CHECK(gpm2_network_message_dispatch(packet,payload,&in,&out)==7&&out.case8_byte==1&&out.case8_count==0&&out.helper504bb0_events==1&&out.helper508460_events==1);
 memset(&out,0,sizeof(out));packet[2]=10;CHECK(gpm2_network_message_dispatch(packet,payload,&in,&out)==7&&out.forward_args[0][0]==9&&out.forward_args[0][4]==1);
 memset(&out,0,sizeof(out));packet[2]=1;CHECK(gpm2_network_message_dispatch(packet,payload,&in,&out)==7&&out.callback_events==0&&out.forward_events==0);
 memset(&out,0,sizeof(out));packet[2]=9;CHECK(gpm2_network_message_dispatch(packet,payload,&in,&out)==7&&out.callback_events==0&&out.forward_events==0);
}

static void test_wave161_network_dialog_proc(void){
 uint32_t oldwin;gpm2_network_dialog_proc_in_t in;gpm2_network_dialog_proc_out_t out;oldwin=0;memset(&in,0,sizeof(in));in.teardown.window_55d5c4=&oldwin;in.parent_6e932c=0x99;in.dialog_55d5c4=0x123;in.dlgitem_result=0x77;in.value_55d5cc=1;in.open_result=-1;in.dialog_text="dialog text";in.resource_title0="title0";in.resource_title1="title1";in.resource_title2="title2";in.resource_button="button";
 CHECK(gpm2_network_dialog_proc(0x123,0x110,0,0,&in,&out)==1);CHECK(out.helper503930_events==1&&out.stored_541ea0==0&&out.loadstring_ids[0]==0x3e87&&out.loadstring_ids[1]==0x12f9&&strcmp(out.setwindowtext[0],"title0")==0&&strcmp(out.setwindowtext[1],"button")==0);CHECK(out.open_events==1&&out.close_events==1&&out.show_events==2&&out.show_args[0][0]==0x77&&out.show_args[0][1]==0&&out.show_args[1][0]==0x123&&out.show_args[1][1]==5);
 memset(&out,0,sizeof(out));in.open_result=3;CHECK(gpm2_network_dialog_proc(0x123,0x110,0,2,&in,&out)==1&&out.loadstring_ids[0]==0x3a9f&&out.loadstring_events==1&&out.show_events==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_dialog_proc(0x123,0x111,2,0,&in,&out)==1&&out.busy_55dc00==1&&out.value_55d5c8==1&&out.teardown_events==1);
 memset(&out,0,sizeof(out));in.rect_right=100;in.rect_bottom=80;CHECK(gpm2_network_dialog_proc(0x123,0xf,0,0,&in,&out)==0&&out.beginpaint_events==1&&out.clientrect_events==1&&out.rect[0]==10&&out.rect[1]==20&&out.rect[2]==80&&out.rect[3]==40&&out.drawtext_events==1&&strcmp(out.drawtext,"dialog text")==0&&out.endpaint_events==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_dialog_proc(0x123,0x44,0,0,&in,&out)==0&&out.helper509970_events==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_dialog_proc(0x123,0x111,3,0,&in,&out)==0&&out.teardown_events==0);
}

static void test_wave160_network_wrappers(void){
 gpm2_network_display_lock_in_t in;gpm2_network_display_lock_out_t out;gpm2_network_forward_in_t fin;gpm2_network_forward_out_t fout;uint32_t rec[6]={1,2,3,4,5,6};memset(&in,0,sizeof(in));in.network_57b2ee=1;in.helper509e50_first=0x1234;
 CHECK(gpm2_network_display_lock_call(9,&in,&out)==1&&out.helper509e50_events==2&&out.helper509e50_args[0]==0x7f02&&out.helper509e50_args[1]==0x1234&&out.helper537790_events==1&&out.helper537790_arg==9&&out.lock_values[0]==1&&out.lock_values[1]==0);
 in.network_57b2ee=2;memset(&out,0,sizeof(out));CHECK(gpm2_network_display_lock_call(9,&in,&out)==0&&out.helper509e50_events==0);
 fin.dispatcher_result=7;CHECK(gpm2_network_forward_record(0x11,3,rec,0x99,&fin,&fout)==7&&fout.stored_55dbb0==0x99&&memcmp(fout.copied,rec,sizeof(rec))==0&&fout.flags_after_mask==2&&fout.dispatcher_args[0]==5&&fout.dispatcher_args[1]==1&&fout.dispatcher_args[2]==0x11&&fout.dispatcher_args[3]==6);
}

static void test_wave159_network_dialog_forwarders(void){
 uint32_t oldwin;gpm2_network_dialog_gate_in_t in;gpm2_network_dialog_gate_out_t out;gpm2_network_dialog_message_in_t min;gpm2_network_dialog_message_out_t mout;oldwin=0;memset(&in,0,sizeof(in));in.create.owner_57b2c0=1;in.create.instance_result=2;in.create.dialog_result=3;in.create.helper50ab80_result=1;in.create.timer_result=4;in.create.teardown.window_55d5c4=&oldwin;
 CHECK(gpm2_network_dialog_gate("x",5,6,&in,&out)==3&&out.create_events==1&&out.forward_args[1]==5&&out.forward_args[2]==6);
 in.mode_6e8ef0=10;memset(&out,0,sizeof(out));CHECK(gpm2_network_dialog_gate("x",5,6,&in,&out)==0&&out.create_events==0);
 in.mode_6e8ef0=0;in.byte_66dc37=1;in.callback_695f00=1;in.callback_58abe0=2;memset(&out,0,sizeof(out));CHECK(gpm2_network_dialog_gate("x",5,6,&in,&out)==0&&out.create_events==0);
 in.callback_695f00=0x52c400;memset(&out,0,sizeof(out));CHECK(gpm2_network_dialog_gate("x",5,6,&in,&out)==3&&out.create_events==1);
 in.mode_6e8ef0=10;memset(&min,0,sizeof(min));min.gate=in;min.resource_text="resource text";memset(&mout,0,sizeof(mout));CHECK(gpm2_network_dialog_message(&min,&mout)==1&&mout.loadstring_events==1&&mout.loadstring_id==0x3b58&&mout.gate_events==1&&mout.gate.create_events==1&&mout.gate.forward_args[1]==1&&mout.gate.forward_args[2]==0&&mout.final_mode==in.mode_6e8ef0&&mout.helper50a6f0_events==1);
}

static void test_wave158_network_dialog_create(void){
 uint32_t oldwin;gpm2_network_dialog_create_in_t in;gpm2_network_dialog_create_out_t out;oldwin=0;memset(&in,0,sizeof(in));in.owner_57b2c0=0x99;in.instance_result=0x77;in.dialog_result=0x123;in.helper50ab80_result=1;in.timer_result=0x55;in.teardown.window_55d5c4=&oldwin;
 CHECK(gpm2_network_dialog_create("hello",0x22,0x33,&in,&out)==0x123);CHECK(strcmp(out.copied_text,"hello")==0&&out.create_dialog_events==1&&out.create_dialog_args[0]==0x77&&out.create_dialog_args[1]==0x6d&&out.create_dialog_args[2]==0x99&&out.create_dialog_args[3]==0x507650&&out.create_dialog_args[4]==2);
 CHECK(out.dialog_state==0x123&&out.stored_55d5cc==0x22&&out.stored_55d69c==0x33&&out.stored_55d5c8==0&&out.helper509e50_events==1&&out.settimer_events==1&&out.settimer_args[2]==0x61a8&&out.timer_state==0x55);
 in.byte_66dc37=1;in.network_57b2e6=1;memset(&out,0,sizeof(out));CHECK(gpm2_network_dialog_create("x",1,2,&in,&out)==0x123&&out.settimer_args[2]==0x3a98);
 in.helper50ab80_result=0;memset(&out,0,sizeof(out));CHECK(gpm2_network_dialog_create("x",1,2,&in,&out)==0x123&&out.helper50ab10_events==1&&out.stored_55d5d0==1);
 in.blocker_71b974=1;memset(&out,0,sizeof(out));CHECK(gpm2_network_dialog_create("x",1,2,&in,&out)==0&&out.create_dialog_events==0&&out.settimer_events==0);
}

static void test_wave157_network_dialog_teardown(void){
 uint32_t window;gpm2_network_dialog_teardown_in_t in;gpm2_network_dialog_teardown_out_t out;window=0x44;memset(&in,0,sizeof(in));in.window_55d5c4=&window;in.callback_55d69c=1;in.value_55d5c8=0;in.cleanup_55d5d0=1;
 CHECK(gpm2_network_dialog_teardown(&in,&out)==1);CHECK(out.destroy_events==1&&out.destroy_arg==0x44&&out.window_value==0&&out.helper50a6f0_events==1&&out.helper509e50_events==1&&out.helper509e50_arg==0x7f00&&out.callback_events==1&&out.callback_arg==1&&out.helper50ab30_events==1);
 window=0x44;in.value_55d5c8=1;memset(&out,0,sizeof(out));CHECK(gpm2_network_dialog_teardown(&in,&out)==1&&out.callback_arg==0);
 window=0;memset(&out,0,sizeof(out));CHECK(gpm2_network_dialog_teardown(&in,&out)==0&&out.destroy_events==0&&out.helper50a6f0_events==0&&out.callback_events==0);
}

static void test_wave156_network_state_helpers(void){
 gpm2_network_state_in_t in;gpm2_network_small_out_t out;memset(&in,0,sizeof(in));
 CHECK(gpm2_network_busy_check(0,&in,&out)==0&&out.result==0);in.busy_55dc00=1;CHECK(gpm2_network_busy_check(0,&in,&out)==-605&&out.result==-605);
 in.state_55d5c4=0;CHECK(gpm2_network_state_flag(&in,&out)==0);in.state_55d5c4=7;CHECK(gpm2_network_state_flag(&in,&out)==1);
}

static void test_wave155_network_small_helpers(void){
 gpm2_network_small_out_t out;CHECK(gpm2_network_empty_5072c0(&out)==1&&out.entered==1);CHECK(gpm2_network_constant_one(&out)==1&&out.result==1);
 CHECK(gpm2_network_message_type_filter(7,&out)==1);CHECK(gpm2_network_message_type_filter(8,&out)==0);CHECK(gpm2_network_message_type_filter(10,&out)==0);CHECK(gpm2_network_message_type_filter(11,&out)==1);
}

static void test_wave154_sound_initialize(void){
 uint8_t file[128];gpm2_race_sound_init_in_t in;gpm2_race_sound_init_out_t out;memset(file,0,sizeof(file));file[0x2c]=4;memcpy(file+0x38,"\x0a\x0b\x0c\x0d",4);memset(&in,0,sizeof(in));in.open_result=3;in.file_image=file;in.file_size=sizeof(file);in.install_level="FULL";
 CHECK(gpm2_race_sound_initialize(&in,&out)==1);CHECK(out.open_events==1&&out.header_read_events==1&&out.payload_read_events==1&&out.close_events==1&&out.profile_events==1&&out.rate==4&&out.mode_7191f0==1&&memcmp(out.payload,"\x0a\x0b\x0c\x0d",4)==0);
 CHECK(strcmp(out.profile_section,"GPM_INSTALL")==0&&strcmp(out.profile_key,"LEVEL")==0&&strcmp(out.profile_default,"MINIMAL")==0&&strcmp(out.profile_file,"GPM2MICP.INI")==0);
 in.install_level="MINIMAL";memset(&out,0,sizeof(out));CHECK(gpm2_race_sound_initialize(&in,&out)==1&&out.mode_7191f0==0);
 in.open_result=-1;memset(&out,0,sizeof(out));CHECK(gpm2_race_sound_initialize(&in,&out)==0&&out.header_read_events==0);
}

static void test_wave153_mm_wrappers(void){
 gpm2_race_mm_wrapper_in_t in;gpm2_race_mm_wrapper_out_t out;memset(&in,0,sizeof(in));in.waveout_61b238=0x44;in.sndplay_result=1;in.waveclose_result=0;
 CHECK(gpm2_race_mm_empty_3600(&out)==1&&out.entered==1);CHECK(gpm2_race_mm_empty_3610(&out)==1);CHECK(gpm2_race_mm_empty_3640(&out)==1);CHECK(gpm2_race_mm_empty_3650(&out)==1);CHECK(gpm2_race_mm_empty_3660(&out)==1);
 CHECK(gpm2_race_mm_sound_stop(&in,&out)==1&&out.sndplay_events==1&&out.sndplay_args[0]==0&&out.sndplay_args[1]==3);
 CHECK(gpm2_race_mm_wave_close(&in,&out)==0&&out.waveclose_events==1&&out.waveclose_arg==0x44);
}

static void test_wave152_music_sample_play(void){
 uint32_t current,playback;gpm2_race_music_sample_in_t in;gpm2_race_music_sample_out_t out;current=99;playback=0;memset(&in,0,sizeof(in));in.mode_word_6b4754=1;in.current_5caf60=&current;in.playback_61b258=&playback;in.resource_text="music.wav";in.file_play.open_result=4;in.file_play.window_6e932c=0x1234;in.file_play.speech_play_result=1;
 CHECK(gpm2_race_music_sample_play(-2,&in,&out)==1);CHECK(out.loadstring_events==1&&out.loadstring_id==0x4267&&out.file_play_events==1&&strcmp(out.file_play.speech_text,"music.wav")==0&&out.current_value==0&&out.playback_value==1&&out.sleep_events==1&&strcmp(out.sleep_labels[0],"end play_music_sample")==0);
 current=0;playback=0;memset(&out,0,sizeof(out));CHECK(gpm2_race_music_sample_play(0,&in,&out)==0&&out.loadstring_events==0&&out.file_play_events==0&&out.sleep_events==1&&strcmp(out.sleep_labels[0],"play_music_sample: early exit")==0);
 playback=1;memset(&out,0,sizeof(out));CHECK(gpm2_race_music_sample_play(0,&in,&out)==1&&out.loadstring_events==1);
 in.mode_word_6b4754=0;memset(&out,0,sizeof(out));CHECK(gpm2_race_music_sample_play(5,&in,&out)==0&&out.playback_value==0&&out.loadstring_events==0&&out.sleep_events==1);
}

static void test_wave151_sound_file_play(void){
 gpm2_race_sound_file_play_in_t in;gpm2_race_sound_file_play_out_t out;memset(&in,0,sizeof(in));in.open_result=4;in.window_6e932c=0x1234;in.speech_play_result=1;
 CHECK(gpm2_race_sound_file_play(0,"sound.wav",&in,&out)==1);CHECK(out.open_events==1&&out.close_events==1&&out.speech_play_events==1&&out.speech_window==0x1234&&strcmp(out.speech_text,"sound.wav")==0&&strcmp(out.current_7192c0,"sound.wav")==0);
 in.open_result=-1;in.mode_word_6b4754=2;memset(&out,0,sizeof(out));CHECK(gpm2_race_sound_file_play(0,"sound.wav",&in,&out)==1);CHECK(strcmp(out.speech_text,"c:\\gpm2\\wav\\sound.wav")==0&&out.close_events==1);
 in.mode_word_6b4754=0;memset(&out,0,sizeof(out));CHECK(gpm2_race_sound_file_play(0,"sound.wav",&in,&out)==1);CHECK(strcmp(out.speech_text,"c:\\gpm2\\wal\\sound.wav")==0);
}

static void test_wave150_speech_timer_helpers(void){
 uint32_t counter,threshold,control;uint8_t cycle;gpm2_race_speech_timer_in_t in;gpm2_race_speech_timer_out_t out;
 counter=4;threshold=5;control=0;cycle=0;memset(&in,0,sizeof(in));in.counter_61b254=&counter;in.threshold_7191ec=&threshold;in.window_6e932c=0x1234;in.icon_cycle_index=&cycle;in.icon_control_flag=&control;in.window_state_result=1;
 CHECK(gpm2_race_speech_timer_tick(&in,&out)==1);CHECK(out.counter_value==5&&out.threshold_value==0&&out.killtimer_events==1&&out.killtimer_args[0]==0x1234&&out.killtimer_args[1]==0x47&&out.icon_events==1&&out.icon_code==0x2b);
 counter=3;threshold=5;memset(&out,0,sizeof(out));CHECK(gpm2_race_speech_timer_tick(&in,&out)==0&&out.counter_value==4&&out.threshold_value==5&&out.killtimer_events==0&&out.icon_events==0);
 threshold=9;memset(&out,0,sizeof(out));CHECK(gpm2_race_speech_timer_stop(&in,&out)==1&&out.killtimer_events==1&&out.threshold_value==0&&out.icon_events==0);
}


static void test_wave357_small_frontier(void) {
    uint8_t object[0x40];
    uint8_t buttons[0x80];
    uint8_t cars[2 * 0x606];
    uint8_t teams[3 * 0xe78];
    uint8_t ptrslot[4];
    char text[256];
    gpm2_wave357_in_t in;
    gpm2_wave343_out_t out;

    memset(&in, 0, sizeof(in));
    memset(object, 0, sizeof(object));
    test_put_u32(object, 0x20, 0x5000);
    test_put_u32(object, 0x38, 4);
    in.table = object;
    in.table_capacity = sizeof(object);
    in.arg[0] = 0x6000;
    in.arg[1] = 0x77;
    in.helper_result[0] = 0x12;
    in.helper_result[1] = 0x34;
    in.helper_result[2] = 999;
    in.helper_result[3] = 0x1234;
    CHECK(gpm2_checksum_verify53d050(&in, &out) == 0);
    CHECK(out.event_count == 4);
    CHECK(out.events[0].helper == 0x53cae0 && out.events[1].helper == 0x53cae0);
    CHECK(out.events[2].helper == 0x53a1d0 && out.events[2].args[0] == 0x5000 && out.events[2].args[1] == 4);
    CHECK(out.events[3].helper == 0x53a220 && out.events[3].args[0] == 0x77 && out.events[3].args[1] == 999);
    in.helper_result[3] = 0x1235;
    CHECK(gpm2_checksum_verify53d050(&in, &out) == -1);
    in.helper_result[0] = -7;
    CHECK(gpm2_checksum_verify53d050(&in, &out) == -7 && out.event_count == 1);

    memset(&in, 0, sizeof(in));
    memset(buttons, 0, sizeof(buttons));
    test_put_u32(buttons, 0x40, 1);
    in.table = buttons;
    in.table_capacity = sizeof(buttons);
    in.count_71760c = 2;
    in.arg[0] = 1;
    CHECK(gpm2_button_state44fe20(&in, &out) == 1);
    CHECK(out.event_count == 2 && out.events[0].helper == 0x450010);
    CHECK(out.events[1].helper == 0x44eb90 && out.events[1].args[0] == 1 && out.events[1].args[1] == 4);
    CHECK(test_u32_at(buttons, 0x40) == 3);
    in.arg[1] = 5;
    CHECK(gpm2_button_state44fe20(&in, &out) == 1 && out.events[1].args[1] == 0);
    in.arg[0] = 2;
    test_put_u32(buttons, 0x40, 1);
    CHECK(gpm2_button_state44fe20(&in, &out) == 1 && out.event_count == 0 && test_u32_at(buttons, 0x40) == 1);

    memset(&in, 0, sizeof(in));
    memset(text, 0, sizeof(text));
    in.string_out = text;
    in.string_out_capacity = sizeof(text);
    in.string = "C:\\GPM2";
    in.arg[0] = 0x141;
    CHECK(gpm2_savegame_notice411b80(&in, &out) == 1);
    CHECK(strcmp(text, "C:\\GPM2\\SaveGame.GPS") == 0);
    CHECK(out.final_values[0] == 0x41);
    CHECK(out.event_count == 4);
    CHECK(out.events[1].helper == 0x4ac150 && out.events[1].args[0] == 1);
    CHECK(out.events[2].helper == 0x507f90 && out.events[2].args[0] == 2000);
    CHECK(out.events[3].helper == 0x5068a0 && out.events[3].args[0] == 0xfe && out.events[3].args[2] == 0x141);

    memset(&in, 0, sizeof(in));
    memset(text, 0, sizeof(text));
    in.string_out = text;
    in.string_out_capacity = sizeof(text);
    in.arg[0] = -123;
    CHECK(gpm2_currency_format474e00(&in, &out) == 1 && strcmp(text, "$ -123") == 0);
    in.word_716250 = 2;
    memset(text, 0, sizeof(text));
    CHECK(gpm2_currency_format474e00(&in, &out) == 1 && strcmp(text, "Y -123") == 0);
    in.word_716250 = 1;
    memset(text, 0, sizeof(text));
    CHECK(gpm2_currency_format474e00(&in, &out) == 1);
    CHECK((uint8_t)text[0] == 0xa3 && text[1] == ' ' && strcmp(text + 1, " -123") == 0);

    memset(&in, 0, sizeof(in));
    in.arg[1] = 2;
    in.word_6dc7e0 = 5;
    in.helper_result[0] = 100;
    in.helper_result[1] = 40;
    in.helper_result[2] = 70;
    in.helper_result[3] = 90;
    CHECK(gpm2_finance_difference4d0090(&in, &out) == 40);
    CHECK(out.event_count == 4);
    CHECK(out.events[0].helper == 0x4cff40 && out.events[0].args[0] == 5 && out.events[0].args[1] == 0);
    CHECK(out.events[1].args[1] == 10 && out.events[2].args[1] == 1 && out.events[3].args[1] == 10);

    memset(&in, 0, sizeof(in));
    in.value_6e8eec = 100;
    in.value_6be744 = 200;
    in.value_6f734c = 300;
    in.count_646046 = 2;
    CHECK(gpm2_grid_rows526b00(&in, &out) == 1);
    CHECK(out.event_count == 3);
    CHECK(out.events[0].helper == 0x44af20);
    CHECK(out.events[0].args[0] == 0x12 + 100 && out.events[0].args[1] == 0x22 + 200);
    CHECK(out.events[0].args[2] == 300 - 0x24 && out.events[0].args[3] == 0xeb && out.events[0].args[4] == 1);
    CHECK(out.events[1].helper == 0x526b70 && out.events[1].args[0] == 0 && out.events[1].args[1] == 0);
    CHECK(out.events[2].args[0] == 1);

    memset(&in, 0, sizeof(in));
    in.helper_result[0] = 0x51;
    CHECK(gpm2_netdde_start5351e0(&in, &out) == 1);
    CHECK(out.event_count == 1 && out.events[0].helper == 0x720828 && out.final_values[0] == 0x51);
    memset(&in, 0, sizeof(in));
    in.helper_result[1] = 0x21;
    in.helper_result[2] = 0x55;
    CHECK(gpm2_netdde_start5351e0(&in, &out) == 1);
    CHECK(out.event_count == 3 && out.events[1].helper == 0x7205a0 && out.final_values[0] == 0x55);
    in.helper_result[1] = 0x1f;
    CHECK(gpm2_netdde_start5351e0(&in, &out) == 0 && out.event_count == 2);

    memset(&in, 0, sizeof(in));
    in.object_71eaa4 = 0x7000;
    in.allocation_5487d8 = 0x8000;
    in.arg[2] = 0x1234;
    in.helper_result[0] = 0;
    CHECK(gpm2_dplay_release5384a0(&in, &out) == 0);
    CHECK(out.event_count == 2 && out.events[0].helper == 0x539b94 && out.events[0].args[0] == 0x8000);
    CHECK(out.events[1].helper == 0x1234 && out.events[1].args[0] == 0x7000);
    CHECK(out.final_values[0] == 0 && out.final_values[1] == 0);
    memset(&in, 0, sizeof(in));
    CHECK((uint32_t)gpm2_dplay_release5384a0(&in, &out) == 0x80004005u && out.event_count == 0);

    memset(&in, 0, sizeof(in));
    memset(ptrslot, 0, sizeof(ptrslot));
    in.table = ptrslot;
    in.table_capacity = sizeof(ptrslot);
    in.counter_71c7fc = 7;
    in.arg[0] = 0x70000;
    in.arg[1] = 32;
    in.helper_result[0] = 0x9000;
    CHECK(gpm2_realloc_tracked534dd0(&in, &out) == 0);
    CHECK(test_u32_at(ptrslot, 0) == 0x9000 && out.final_values[0] == 8);
    CHECK(out.event_count == 1 && out.events[0].helper == 0x539d02);
    in.counter_71c7fc = 7;
    in.arg[1] = 0;
    CHECK(gpm2_realloc_tracked534dd0(&in, &out) == 0 && out.final_values[0] == 6);
    in.helper_result[0] = 0;
    test_put_u32(ptrslot, 0, 0x8000);
    CHECK(gpm2_realloc_tracked534dd0(&in, &out) == 8 && test_u32_at(ptrslot, 0) == 0x8000);

    memset(&in, 0, sizeof(in));
    memset(cars, 0, sizeof(cars));
    memset(teams, 0, sizeof(teams));
    test_put_s16(cars, 0x606 + 0x24, 2);
    in.table = cars;
    in.table_capacity = sizeof(cars);
    in.table2 = teams;
    in.table2_capacity = sizeof(teams);
    in.arg[0] = 1;
    in.helper_result[0] = 0x7a;
    CHECK(gpm2_ai_fuel_update520980(&in, &out) == 1);
    CHECK(out.event_count == 1 && out.events[0].helper == 0x514530 && out.events[0].args[0] == 1);
    CHECK(cars[0x606 + 0x7e] == 0x7a);
    teams[2 * 0xe78 + 0xb] = 1;
    cars[0x606 + 0x7e] = 0;
    CHECK(gpm2_ai_fuel_update520980(&in, &out) == 1 && out.event_count == 0 && cars[0x606 + 0x7e] == 0);
}

static void test_wave356_small_runtime_frontier(void){
 static uint8_t memory[0x1000],object[0x100],packet[0x40],source[0x20];
 gpm2_wave356_in_t in;gpm2_wave343_out_t out;int32_t i;uint32_t offset;
 memset(&in,0,sizeof(in));in.table=memory;in.table_capacity=sizeof(memory);in.table2=packet;in.table2_capacity=sizeof(packet);
 memset(memory,0,sizeof(memory));memset(object,0,sizeof(object));memset(packet,0,sizeof(packet));memset(source,0,sizeof(source));

 in.instance_6f7348=0x1234;
 CHECK(gpm2_resource_heading43bc80(&in,&out)==1);
 CHECK(out.event_count==4&&out.events[0].helper==0x40bd30&&out.events[0].args[0]==0x63&&out.events[1].helper==0x411410&&out.events[1].args[0]==0x16&&out.events[1].args[1]==0xd8&&out.events[2].helper==0x7208a0&&out.events[2].args[0]==0x1234&&out.events[2].args[1]==0x113a&&out.events[2].args[2]==0x6dace0&&out.events[2].args[3]==0xff&&out.events[3].helper==0x4039a0&&out.events[3].args[1]==0x22&&out.events[3].args[2]==0x22&&out.events[3].args[3]==4&&out.final_values[0]==0xb);

 for(i=0;i<14;i++)source[i]=(uint8_t)('a'+i);
 memset(memory,0,sizeof(memory));memset(packet,0,sizeof(packet));memset(&in,0,sizeof(in));in.table=memory;in.table_capacity=sizeof(memory);in.table2=packet;in.table2_capacity=sizeof(packet);in.bytes_69c930=source;in.byte_57b2ea=0x42;in.dword_57b2e6=2;
 test_put_u32(memory,2*0x22,0xabcdef01u);
 CHECK(gpm2_dplay_data_send44cfd0(&in,&out)==1);
 CHECK(out.event_count==3&&out.events[0].helper==0x509b10&&out.events[0].args[0]==0x717528&&out.events[1].helper==0x539be2&&out.events[1].args[1]==0x69c930&&out.events[1].args[2]==0xe&&out.events[2].helper==0x538510&&out.events[2].args[0]==0xabcdef01u&&out.events[2].args[1]==0&&out.events[2].args[2]==1&&out.events[2].args[3]!=0&&out.events[2].args[4]==0x10);
 CHECK(packet[0]==2&&packet[1]==0x42&&memcmp(packet+2,source,14)==0&&out.final_values[0]==2*0x22);

 memset(&in,0,sizeof(in));in.arg[0]=0xabc;in.object_717604=0xdef;in.helper_result[0]=0x456;
 CHECK(gpm2_device_context_cleanup44e090(&in,&out)==1);
 CHECK(out.event_count==3&&out.events[0].helper==0x720590&&out.events[0].args[0]==0xabc&&out.events[0].args[1]==0xdef&&out.events[1].helper==0x720584&&out.events[1].args[0]==0x456&&out.events[2].helper==0x720578&&out.events[2].args[0]==0xabc);
 in.object_717604=0;CHECK(gpm2_device_context_cleanup44e090(&in,&out)==1&&out.event_count==0);

 memset(memory,0,sizeof(memory));memset(&in,0,sizeof(in));in.table=memory;in.table_capacity=sizeof(memory);in.count_71760c=3;in.arg[0]=7;in.arg[1]=9;
 test_put_u32(memory,0,7);test_put_u32(memory,0x40,5);test_put_u32(memory,0x80,7);
 CHECK(gpm2_matching_record_scan44fee0(&in,&out)==2);
 CHECK(out.event_count==2&&out.events[0].helper==0x450160&&out.events[0].args[0]==0&&out.events[0].args[1]==9&&out.events[1].args[0]==2&&out.result==2);
 in.arg[0]=4;in.uninitialized_seed=0x1357;CHECK(gpm2_matching_record_scan44fee0(&in,&out)==0x1357&&out.event_count==0&&out.result==0x1357);

 memset(memory,0,sizeof(memory));memset(&in,0,sizeof(in));in.table=memory;in.table_capacity=sizeof(memory);in.dword_57b2ee=1;in.arg[0]=1;in.arg[1]=2;
 offset=2*0x90+1*0x1b0;test_put_s16(memory,(int32_t)offset,(int16_t)-3);
 CHECK(gpm2_network_word_state46f100(&in,&out)==1);
 CHECK(out.event_count==1&&out.events[0].helper==0x506c40&&out.events[0].args[0]==0x6c&&out.events[0].args[1]==0&&out.events[0].args[2]==0xfe&&out.events[0].args[3]==0&&out.events[0].args[4]!=0&&out.events[0].args[5]==0xc);
 CHECK(out.final_values[0]==1&&out.final_values[1]==2&&out.final_values[2]==(uint32_t)-3);
 in.dword_57b2ee=0;CHECK(gpm2_network_word_state46f100(&in,&out)==1&&out.event_count==0);

 memset(&in,0,sizeof(in));in.tm_mon=3;in.tm_mday=1;in.buffer_713cf0=0x713cf0;
 CHECK(gpm2_april_first_loader47e2f0(&in,&out)==1);
 CHECK(out.event_count==3&&out.events[0].helper==0x539b88&&out.events[1].helper==0x539c5a&&out.events[2].helper==0x403340&&out.events[2].args[0]==0x7186b0&&out.events[2].args[1]==0x713cf0&&out.events[2].args[2]==0x6900);
 in.tm_mon=2;CHECK(gpm2_april_first_loader47e2f0(&in,&out)==1&&out.event_count==2);

 memset(&in,0,sizeof(in));in.buffer_6e8ed0=0x1000;
 CHECK(gpm2_sponsor_assets47e770(&in,&out)==1);
 CHECK(out.event_count==3&&out.events[0].helper==0x47e7f0&&out.events[1].helper==0x403340&&out.events[1].args[0]==0x7186c0&&out.events[1].args[1]==0x1000&&out.events[1].args[2]==0xa500&&out.events[2].args[0]==0x7186d0&&out.events[2].args[1]==0x1000+0xa500&&out.events[2].args[2]==0x300&&out.final_values[0]==0&&out.final_values[1]==0x1000);

 memset(&in,0,sizeof(in));in.arg[0]=2;CHECK(gpm2_sponsor_screen_dispatch47f430(&in,&out)==1);CHECK(out.event_count==2&&out.events[0].helper==0x47e770&&out.events[1].helper==0x4793d0);
 in.arg[0]=5;CHECK(gpm2_sponsor_screen_dispatch47f430(&in,&out)==1&&out.event_count==1);

 memset(&in,0,sizeof(in));for(i=0;i<7;i++)in.arg[i]=10+i;in.helper_result[0]=0x40;
 CHECK(gpm2_two_part_text4a4260(&in,&out)==1);
 CHECK(out.event_count==2&&out.events[0].helper==0x4039a0&&out.events[0].args[0]==10&&out.events[0].args[1]==14&&out.events[0].args[2]==15&&out.events[0].args[3]==16&&out.events[1].args[0]==11&&out.events[1].args[1]==0x43&&out.events[1].args[2]==15&&out.events[1].args[3]==16&&out.final_values[0]==12&&out.final_values[1]==13&&out.final_values[2]==0x43);

 memset(&in,0,sizeof(in));in.arg[0]=1;in.arg[1]=2;in.arg[2]=100;in.arg[3]=7;in.arg[4]=8;in.mode_69c874=0x24;in.helper_result[0]=0x20;
 CHECK(gpm2_right_aligned_formatted_text4a6230(&in,&out)==1);
 CHECK(out.event_count==3&&out.events[0].helper==0x4a6450&&out.events[0].args[0]==0x24&&out.events[0].args[2]==1&&out.events[0].args[3]==2&&out.events[1].helper==0x407d40&&out.events[1].args[1]==8&&out.events[1].args[2]==7&&out.events[1].args[3]==8&&out.events[2].helper==0x4039a0&&out.events[2].args[1]==68&&out.events[2].args[2]==7&&out.events[2].args[3]==8&&out.final_values[0]==0x20&&out.final_values[1]==68);

 memset(&in,0,sizeof(in));in.buffer_6e8ed0=0x3000;
 CHECK(gpm2_font_general_assets4d7f00(&in,&out)==1);
 CHECK(out.event_count==3&&out.events[0].helper==0x403340&&out.events[0].args[0]==0x71a85c&&out.events[0].args[1]==0x705cf0&&out.events[0].args[2]==0xe000&&out.events[1].helper==0x403340&&out.events[1].args[0]==0x71a86c&&out.events[1].args[1]==0x3000&&out.events[1].args[2]==0xb9a0&&out.events[2].helper==0x4d7f60&&out.final_values[0]==0&&out.final_values[1]==0x3000);

 memset(&in,0,sizeof(in));in.arg[0]=1;in.arg[1]=2;in.arg[2]=3;in.dword_57b2ee=1;
 CHECK(gpm2_commentary_network_forward4e5950(&in,&out)==1);
 CHECK(out.event_count==2&&out.events[0].helper==0x4e59b0&&out.events[0].args[0]==1&&out.events[0].args[1]==2&&out.events[0].args[2]==3&&out.events[1].helper==0x506c40&&out.events[1].args[0]==0x51&&out.events[1].args[5]==0xc&&out.final_values[0]==1&&out.final_values[1]==2&&out.final_values[2]==3);
 in.dword_57b2ee=0;CHECK(gpm2_commentary_network_forward4e5950(&in,&out)==1&&out.event_count==1);

 memset(&in,0,sizeof(in));in.arg[0]=0x1000;in.arg[1]=0x8000;
 CHECK(gpm2_stack_probe539c98(&in,&out)==2&&out.final_values[0]==2&&out.final_values[1]==0x8000-0x1000&&out.final_values[2]==1);
 in.arg[0]=0x2001;CHECK(gpm2_stack_probe539c98(&in,&out)==3&&out.final_values[1]==0x8000-0x2001&&out.final_values[2]==0);
 in.arg[0]=1;CHECK(gpm2_stack_probe539c98(&in,&out)==1&&out.final_values[1]==0x8000-1);

 memset(memory,0,sizeof(memory));memset(object,0,sizeof(object));memset(&in,0,sizeof(in));in.table=memory;in.table_capacity=sizeof(memory);in.table2=object;in.table2_capacity=sizeof(object);
 memory[0x73]=5;memory[0x72]=6;test_put_u32(memory,4,0x1234);test_put_u32(object,0,0x5150);in.helper_result[0]=0xaaaa;in.helper_result[1]=1;
 CHECK(gpm2_runtime_record_initialize53b8b0(&in,&out)==1);
 CHECK(test_u32_at(memory,0x88)==5&&test_u32_at(memory,0x8c)==6&&test_u32_at(memory,0)==0xaaaa&&out.event_count==2&&out.events[0].helper==0x53b050&&out.events[0].args[0]==0x1234&&out.events[1].helper==0x5150&&out.events[1].args[0]==0xaaaa);
 in.helper_result[1]=0;CHECK(gpm2_runtime_record_initialize53b8b0(&in,&out)==0);

 memset(memory,0,sizeof(memory));memset(&in,0,sizeof(in));in.table=memory;in.table_capacity=sizeof(memory);test_put_u32(memory,0xc,0x12345678);in.arg[1]=0x99;
 CHECK(gpm2_runtime_dword_report53b8f0(&in,&out)==1);
 CHECK(out.event_count==2&&out.events[0].helper==0x53bf40&&out.events[1].helper==0x53cd50&&out.events[1].args[0]==0x99&&out.events[1].args[1]!=0&&out.final_values[0]==0x78&&out.final_values[1]==0x56&&out.final_values[2]==0x34&&out.final_values[3]==0x12);
 in.helper_result[0]=1;CHECK(gpm2_runtime_dword_report53b8f0(&in,&out)==1&&out.event_count==1);

 memset(memory,0,sizeof(memory));memset(&in,0,sizeof(in));in.table=memory;in.table_capacity=sizeof(memory);test_put_u32(memory,0x28,0x2222);test_put_u32(memory,0x34,0x77);in.helper_result[0]=1;in.helper_result[1]=2;
 CHECK(gpm2_runtime_next_char53ca30(&in,&out)==0x77);
 CHECK(out.event_count==2&&out.events[0].helper==0x53d600&&out.events[0].args[0]==0x2222&&out.events[1].helper==0x53bf40);
 memset(&in,0,sizeof(in));in.table=memory;in.table_capacity=sizeof(memory);in.helper_result[0]=0;in.helper_result[1]=0x13;in.helper_result[2]=0;in.helper_result[3]=0x20;
 CHECK(gpm2_runtime_next_char53ca30(&in,&out)==0x20);
 CHECK(out.event_count==4&&out.events[1].helper==0x53d5b0&&out.events[1].args[1]==0x9c4&&out.events[3].helper==0x53d5b0);

 memset(packet,0,sizeof(packet));memset(&in,0,sizeof(in));in.table=packet;in.table_capacity=sizeof(packet);in.arg[0]=0x41;
 CHECK(gpm2_runtime_escape_byte53ccf0(&in,&out)==1&&packet[0]==0x41);
 in.arg[0]=0x11;CHECK(gpm2_runtime_escape_byte53ccf0(&in,&out)==2&&packet[0]==0x18&&packet[1]==0x51);
 in.arg[0]=0x90;CHECK(gpm2_runtime_escape_byte53ccf0(&in,&out)==2&&packet[0]==0x18&&packet[1]==0xd0);

 memset(memory,0,sizeof(memory));memset(&in,0,sizeof(in));in.table=memory;in.table_capacity=sizeof(memory);test_put_u32(memory,0x5c,7);in.helper_result[0]=0x20;
 CHECK(gpm2_runtime_header_type53c880(&in,&out)==0);
 CHECK(test_u32_at(memory,0x5c)==8&&out.event_count==1&&out.events[0].helper==0x53ca30);
 memset(memory,0,sizeof(memory));memset(&in,0,sizeof(in));in.table=memory;in.table_capacity=sizeof(memory);in.helper_result[0]=0x2a;in.helper_result[1]=0x18;in.helper_result[2]=-5;
 CHECK(gpm2_runtime_header_type53c880(&in,&out)==-5);
 CHECK(out.event_count==4&&out.events[3].helper==0x53c080&&out.events[3].args[1]==0x71f428&&out.events[3].args[2]==(uint32_t)-5&&test_u32_at(memory,0x5c)==0);

 memset(memory,0,sizeof(memory));memset(&in,0,sizeof(in));in.table=memory;in.table_capacity=sizeof(memory);test_put_u32(memory,0x50,0x6000);test_put_u32(memory,0x1c,0x6004);in.pump_71ed8c=0x6100;in.arg[0]=10;in.tick_values[0]=100;in.tick_values[1]=101;in.helper_result[0]=0;in.helper_result[1]=0;in.helper_result[2]=1;in.helper_result[3]=0x41;
 CHECK(gpm2_runtime_wait_receive53d5b0(&in,&out)==0x41);
 CHECK(out.event_count==6&&out.events[0].helper==0x53a690&&out.events[1].helper==0x6000&&out.events[2].helper==0x6100&&out.events[3].helper==0x53a690&&out.events[4].helper==0x6000&&out.events[5].helper==0x6004&&out.final_values[0]==100&&out.final_values[1]==110);
 memset(memory,0,sizeof(memory));memset(&in,0,sizeof(in));in.table=memory;in.table_capacity=sizeof(memory);test_put_u32(memory,0x50,0x6000);in.pump_71ed8c=0x6100;in.arg[0]=10;in.tick_values[0]=100;in.tick_values[1]=110;in.helper_result[0]=0;in.helper_result[1]=0;
 CHECK(gpm2_runtime_wait_receive53d5b0(&in,&out)==-8);

 memset(memory,0,sizeof(memory));memset(&in,0,sizeof(in));in.table=memory;in.table_capacity=sizeof(memory);in.pump_71ed8c=0x6100;in.arg[0]=10;in.tick_values[0]=100;in.tick_values[1]=101;in.helper_result[0]=-7;
 CHECK(gpm2_runtime_wait_pump53d9f0(&in,&out)==-7);
 memset(&in,0,sizeof(in));in.table=memory;in.table_capacity=sizeof(memory);in.pump_71ed8c=0x6100;in.arg[0]=10;in.tick_values[0]=100;in.tick_values[1]=110;
 CHECK(gpm2_runtime_wait_pump53d9f0(&in,&out)==0);

 memset(memory,0,sizeof(memory));memset(&in,0,sizeof(in));in.table=memory;in.table_capacity=sizeof(memory);test_put_u32(memory,0x5c,0x6200);test_put_u32(memory,0x18,1);in.helper_result[0]=-8;in.helper_result[1]=-5;
 CHECK(gpm2_runtime_read_retry53da20(&in,&out)==-5);
 CHECK(out.event_count==2&&out.events[0].helper==0x6200&&out.events[0].args[0]==0x40&&out.events[1].helper==0x6200);
 memset(&in,0,sizeof(in));in.table=memory;in.table_capacity=sizeof(memory);test_put_u32(memory,0x5c,0x6200);test_put_u32(memory,0x18,0);in.helper_result[0]=0;
 CHECK(gpm2_runtime_read_retry53da20(&in,&out)==0&&out.event_count==1);
}

static void test_wave355_table_state_wrappers(void){
 static uint8_t t[0x50000],t2[0x1000],so[256];gpm2_wave355_in_t in;gpm2_wave343_out_t out;uint32_t o;memset(&in,0,sizeof(in));memset(t,0,sizeof(t));in.table=t;in.table2=t2;in.table_capacity=sizeof(t);in.table2_capacity=sizeof(t2);in.string_out=so;
 memset(t,0,sizeof(t));in.arg[0]=1;in.arg[1]=6;in.arg[2]=7;in.arg[3]=2;o=0x10;*(uint32_t *)(t+o)=1;*(uint32_t *)(t+o+4)=2;*(uint32_t *)(t+o+8)=3;*(uint32_t *)(t+0x4c)=4;*(uint32_t *)(t+0x60)=5;*(uint32_t *)(t+0x5c)=8;CHECK(gpm2_table_forward_screen46f210(&in,&out)==1&&out.events[0].helper==0x46f8b0&&out.final_values[0]==1&&out.final_values[3]==4&&out.final_values[4]==5&&out.final_values[7]==10&&out.final_values[8]==1);
 memset(t,0,sizeof(t));o=0x40;*(uint32_t *)(t+o)=5;*(uint32_t *)(t+o+4)=7;in.value_71760c=2;in.arg[3]=3;in.arg[4]=4;CHECK(gpm2_button_relative_size44e800(&in,&out)==1&&*(uint32_t *)(t+o+8)==8&&*(uint32_t *)(t+o+0xc)==11&&out.events[0].helper==0x44e240);
 in.arg[3]=2;in.arg[4]=4;CHECK(gpm2_button_grid_size44e900(&in,&out)==1&&*(uint32_t *)(t+o+8)==0x45&&*(uint32_t *)(t+o+0xc)==0x27&&out.events[0].args[5]==(4|4));
 in.arg[1]=10;in.arg[2]=11;in.arg[3]=12;in.arg[4]=13;CHECK(gpm2_button_absolute_rect44ea10(&in,&out)==1&&*(uint32_t *)(t+o)==10&&*(uint32_t *)(t+o+4)==11&&*(uint32_t *)(t+o+8)==12&&*(uint32_t *)(t+o+0xc)==13);
 memset(t,0,sizeof(t));in.value_715088=2;o=0x10;*(uint32_t *)(t+o)=5;*(uint32_t *)(t+o+4)=7;in.arg[3]=2;in.arg[4]=4;CHECK(gpm2_screen_grid_size44e880(&in,&out)==1&&*(uint32_t *)(t+o+8)==0x45&&*(uint32_t *)(t+0x4c)==0x27);
 in.arg[1]=10;in.arg[2]=11;in.arg[3]=12;in.arg[4]=13;CHECK(gpm2_screen_absolute_rect4066f0(&in,&out)==1&&*(uint32_t *)(t+o)==10&&*(uint32_t *)(t+o+4)==11&&*(uint32_t *)(t+o+8)==12&&*(uint32_t *)(t+0x4c)==13);
 in.value_69c874=0x24;in.arg[0]=1;in.arg[1]=2;in.arg[2]=3;in.arg[3]=4;in.arg[4]=5;in.arg[5]=6;CHECK(gpm2_format_forward4a6290(&in,&out)==1&&out.events[0].helper==0x4a6450&&out.events[1].helper==0x443340&&out.events[1].args[4]==6);CHECK(gpm2_format_forward_alt4a6300(&in,&out)==1&&out.events[1].helper==0x4433b0);
 memset(t,0,sizeof(t));in.arg[0]=1;*(uint32_t *)(t+0xc)=5;*(uint32_t *)(t+0x10)=6;in.arg[1]=1;CHECK(gpm2_icon_marker_draw4d6460(&in,&out)==1&&out.event_count==2&&out.events[0].args[0]==5&&out.events[1].helper==0x44d6a0);in.arg[1]=0;CHECK(gpm2_icon_marker_draw4d6460(&in,&out)==1&&out.event_count==1);
 memset(t,0,sizeof(t));in.arg[0]=2;in.helper_result[0]=9;CHECK(gpm2_car_status_init4870a0(&in,&out)==1&&t[2*0x606+0x517]==9&&t[2*0x606+0x519]==100&&t[2*0x606+0x518]==0&&t[2*0x606+0x511]==0);
 memset(t,0,sizeof(t));*(uint32_t *)(t+0x44)=1;in.helper_result[0]=0;CHECK((uint32_t)gpm2_stream_guard53a4c0(&in,&out)==0xfffffd96u);in.helper_result[0]=1;CHECK(gpm2_stream_guard53a4c0(&in,&out)==0);*(uint32_t *)(t+0x44)=0;CHECK(gpm2_stream_guard53a4c0(&in,&out)==0&&out.event_count==0);
 in.value_5c9490=3;CHECK(gpm2_track_config_send4d6240(&in,&out)==1&&out.events[0].helper==0x506c40&&out.events[0].args[0]==0xfe&&out.events[0].args[2]==0xfb);
 in.value_6e5864=10;in.value_6e5868=20;CHECK(gpm2_centred_heading46d880(&in,&out)==1&&out.final_values[0]==0xb&&out.events[1].args[1]==40&&out.events[1].args[2]==21);
 CHECK(gpm2_stripe_draw_loop4a1880(&in,&out)==1&&out.event_count==270&&out.events[0].args[0]==0x17&&out.events[269].args[0]==0x17+269&&out.events[269].args[2]==0x17+269);
 in.arg[0]=1;in.arg[2]=3;in.value_53e1ac_state=0;CHECK(gpm2_save_dialog4ad480(&in,&out)==1&&out.final_values[0]==1&&out.final_values[1]==3&&out.final_values[2]==2&&out.events[0].helper==0x6f000020u);in.value_53e1ac_state=2;CHECK(gpm2_save_dialog4ad480(&in,&out)==1&&out.final_values[3]==0);
 in.value_6e8ed0=9;in.value_6e8b04=9;CHECK(gpm2_options_resources4d21d0(&in,&out)==1&&out.final_values[0]==9&&out.final_values[1]==0&&out.final_values[2]==0&&out.event_count==4);
 in.arg[0]=1;in.arg[2]=3;in.value_53e1ac_state=1;CHECK(gpm2_open_dialog4ad420(&in,&out)==1&&out.final_values[2]==0x1004&&out.events[0].helper==0x6f000021u);
 CHECK(gpm2_confirm_mode453320(&in,&out)==1&&out.final_values[0]==9&&out.final_values[1]==0x10e&&out.final_values[2]==0xd8&&out.events[2].args[0]==1);CHECK(gpm2_confirm_mode_alt4534a0(&in,&out)==1&&out.events[2].args[0]==0x10);
 in.value_69c994=5;in.value_718794=5;in.value_713cf0=99;CHECK(gpm2_animated_button4a8000(&in,&out)==1&&out.final_values[0]==0&&out.event_count==3&&out.events[1].args[5]==99);in.value_718794=1;CHECK(gpm2_animated_button4a8000(&in,&out)==1&&out.final_values[0]==2);
 in.helper_result[0]=44;CHECK(gpm2_two_part_heading4733b0(&in,&out)==1&&out.event_count==6&&out.events[4].args[1]==54&&out.events[5].helper==0x473450);
 in.value_6b7414=8;in.value_69c920=9;in.value_6e8eec=100;in.helper_result[0]=7;CHECK(gpm2_formatted_resource_draw418f70(&in,&out)==1&&out.final_values[0]==0xb&&out.events[3].args[1]==125);
 in.arg[0]=4;in.arg[1]=5;CHECK(gpm2_editor_mode_register4de790(&in,&out)==1&&out.final_values[0]==4&&out.final_values[1]==5&&out.final_values[2]==5&&out.event_count==4);
 memset(t,0,sizeof(t));in.value_5c9490=1;in.value_719f20=0;*(uint32_t *)(t+0xc)=1;CHECK(gpm2_track_countdown4d6e60(&in,&out)==1&&out.final_values[0]==1&&*(uint32_t *)(t+0xc)==100&&out.events[1].helper==0x4d6340);
 in.helper_result[0]=1;in.helper_result[1]=1;in.helper_result[2]=0;CHECK(gpm2_message_pump53a630(&in,&out)==0&&out.event_count==7&&out.events[1].helper==0x6f000023u&&out.events[6].helper==0x6f000022u);
 in.helper_result[0]=0;in.helper_result[1]=0x100;CHECK(gpm2_style_add5378f0(&in,&out)==1&&out.event_count==4&&out.events[2].args[2]==0x80100);in.helper_result[0]=0x80000;CHECK(gpm2_style_add5378f0(&in,&out)==1&&out.event_count==0);
 in.helper_result[0]=0x80000;in.helper_result[1]=0x80100;CHECK(gpm2_style_remove537890(&in,&out)==1&&out.event_count==4&&out.events[2].args[2]==0x100);in.helper_result[0]=0;CHECK(gpm2_style_remove537890(&in,&out)==1&&out.event_count==0);
 CHECK(gpm2_speed_labels524fb0(&in,&out)==1&&out.event_count==7&&out.final_values[0]==0xb&&out.events[6].helper==0x5250f0);
 in.value_715088=5;CHECK(gpm2_sixteen_button_redraw452e80(&in,&out)==1&&out.event_count==19&&out.events[2].args[1]==4&&out.events[18].args[0]==15);
 memset(t,0,sizeof(t));t[0]=1;t[2]=2;CHECK(gpm2_global_handle_release408210(&in,&out)==1&&out.event_count==4&&t[0]==0&&t[2]==0);
}

static void test_wave354_small_wrappers(void){
 static uint8_t t[0x50000],t2[0x1000],so[256];gpm2_wave354_in_t in;gpm2_wave343_out_t out;uint32_t o;memset(&in,0,sizeof(in));memset(t,0,sizeof(t));in.table=t;in.table2=t2;in.table_capacity=sizeof(t);in.table2_capacity=sizeof(t2);in.string_out=so;
 in.arg[0]=1;in.arg[1]=2;in.arg[2]=3;CHECK(gpm2_dde_post_advise535470(&in,&out)==1&&out.events[0].helper==0x6f000010u&&out.events[0].args[2]==3);
 memset(so,0,sizeof(so));in.arg[0]=5;in.string="resource";CHECK(gpm2_load_string_copy47e090(&in,&out)==1&&out.events[0].args[0]==0x906&&strcmp((char *)so,"resource")==0);
 CHECK(gpm2_edit_text_dialog4130c0(&in,&out)==1&&out.final_values[0]==0x413100&&out.events[0].helper==0x6f000011u);
 CHECK(gpm2_network_dialog44d190(&in,&out)==1&&out.event_count==3&&out.events[0].helper==0x509e50&&out.events[2].helper==0x6f000011u);
 CHECK(gpm2_heading_draw43d340(&in,&out)==1&&out.event_count==3&&out.events[1].helper==0x7208a0&&out.events[2].helper==0x406de0);
 memset(so,0,sizeof(so));in.arg[0]=12;in.arg[1]=1;in.arg[2]=2;in.arg[3]=3;in.arg[4]=4;CHECK(gpm2_decimal_label4432a0(&in,&out)==1&&strcmp((char *)so,"12")==0&&out.events[0].helper==0x4433b0&&out.events[0].args[4]==4);
 memset(so,0,sizeof(so));CHECK(gpm2_long_label4432f0(&in,&out)==1&&strcmp((char *)so,"12")==0&&out.events[0].helper==0x4433b0);
 CHECK(gpm2_color_heading428990(&in,&out)==1&&out.final_values[0]==0xb&&out.events[1].helper==0x406de0);
 CHECK(gpm2_timearea_draw4488f0(&in,&out)==1&&out.events[0].helper==0x403340&&out.events[1].helper==0x4091c0&&out.events[1].args[5]==0x690);
 CHECK(gpm2_track_edit_dialog4d5750(&in,&out)==1&&out.final_values[0]==0&&out.final_values[1]==0x4d5790&&out.events[0].helper==0x6f000011u);
 CHECK(gpm2_track_mode_register4ce7e0(&in,&out)==1&&out.event_count==3&&out.events[0].args[0]==0x4ce860&&out.events[2].helper==0x44ead0);
 CHECK(gpm2_driver_edit_dialog4d5000(&in,&out)==1&&out.final_values[0]==0&&out.final_values[1]==0x4d5040);
 CHECK(gpm2_position_mode_register521050(&in,&out)==1&&out.event_count==3&&out.events[0].args[0]==0x5210b0);
 in.arg[0]=7;in.arg[1]=8;in.arg[2]=9;in.arg[3]=10;in.arg[4]=11;in.value_69c874=0x24;CHECK(gpm2_formatted_text_draw4a61e0(&in,&out)==1&&out.events[0].helper==0x4a6450&&out.events[1].helper==0x4039a0&&out.events[1].args[1]==9);
 CHECK(gpm2_race_screen_register4eb8a0(&in,&out)==1&&out.event_count==4&&out.events[0].helper==0x4ec420&&out.events[3].helper==0x44ead0);
 CHECK(gpm2_system_menu_label523290(&in,&out)==1&&out.event_count==3&&out.events[2].helper==0x6f000012u);
 memset(t,0,sizeof(t));o=0x40;*(uint32_t *)(t+o)=77;in.arg[0]=1;in.value_715090=6;CHECK(gpm2_screen_entry_refresh46f430(&in,&out)==1&&out.final_values[0]==0&&out.final_values[1]==6&&out.events[0].helper==0x46f210&&out.events[0].args[1]==77);
 memset(t,0,sizeof(t));*(uint32_t *)(t+o)=88;in.value_717610=8;CHECK(gpm2_button_entry_refresh46f490(&in,&out)==1&&out.final_values[1]==8&&out.events[0].helper==0x46f290&&out.events[0].args[1]==88);
 CHECK(gpm2_confirm_dialog47bb50(&in,&out)==1&&out.event_count==4&&out.events[1].helper==0x405b30&&out.events[3].helper==0x406770);
 CHECK(gpm2_radar_screen_draw4757c0(&in,&out)==1&&out.final_values[0]==0xb&&out.events[2].helper==0x411d80);
 in.value_6be738=0xabc;CHECK(gpm2_mode2_screen_register4aa1c0(&in,&out)==1&&out.final_values[0]==0xabc&&out.event_count==3&&out.events[0].args[0]==0x4aa220);
 in.arg[0]=0x12345678;in.helper_result[0]=99;CHECK(gpm2_subclass_window44d950(&in,&out)==1&&out.final_values[0]==0x5678&&out.final_values[1]==0x44d9a0&&out.final_values[2]==99);
 memset(t,0,sizeof(t));in.arg[0]=2;in.arg[1]=1234;in.value_66dc37=5;t[2*0x606+0x21]=9;CHECK(gpm2_result_marker_write52ffd0(&in,&out)==1&&out.events[0].helper==0x522da0&&out.events[0].args[3]==1&&out.events[0].args[4]==2&&out.events[0].args[5]==9);in.value_66dc37=0;CHECK(gpm2_result_marker_write52ffd0(&in,&out)==1&&out.event_count==0);
 CHECK(gpm2_handfont_screen424860(&in,&out)==1&&out.event_count==4&&out.events[0].helper==0x403340&&out.events[3].helper==0x44ead0);
 memset(t,0,sizeof(t));o=0xb7c+2*0x2a;*(int16_t *)(t+o)=7;in.arg[0]=1;in.arg[1]=2;CHECK(gpm2_pit_sign_negative4d8530(&in,&out)==1&&*(int16_t *)(t+o)==-7&&out.events[0].helper==0x4de6b0);
 memset(t,0,sizeof(t));in.value_6dc7e0=1;in.value_6e8eec=100;in.value_6be744=200;*(uint32_t *)(t+0xe78)=444;CHECK(gpm2_money_draw410350(&in,&out)==1&&out.event_count==3&&out.events[2].helper==0x4a61e0&&out.events[2].args[1]==444);
 in.arg[0]=0x006400c8;CHECK(gpm2_split_windows535250(&in,&out)==0&&out.event_count==2&&out.events[0].args[3]==200&&out.events[0].args[4]==50&&out.events[1].args[2]==50);
 memset(t,0,sizeof(t));*(uint32_t *)(t+0x18)=1;CHECK(gpm2_optional_format_callback53c080(&in,&out)==1&&out.event_count==2&&out.events[1].helper==0xffff0002u);*(uint32_t *)(t+0x18)=0;CHECK(gpm2_optional_format_callback53c080(&in,&out)==1&&out.event_count==0);
 CHECK(gpm2_practice_screen52f3b0(&in,&out)==1&&out.event_count==5&&out.events[0].helper==0x427b70&&out.events[4].helper==0x4875a0);
 in.arg[0]=9;in.arg[1]=3;in.arg[2]=4;in.arg[3]=0x55;in.value_6e8eec=100;in.value_6be744=200;in.value_6dd4f8=0xb;CHECK(gpm2_colored_text_wrapper427c40(&in,&out)==1&&out.final_values[0]==0x55&&out.final_values[1]==0xb&&out.events[0].args[1]==103&&out.events[0].args[2]==204);
}

static void test_wave353_scan_branch_helpers(void){
 static uint8_t t[0x50000],t2[0x10000];gpm2_wave353_in_t in;gpm2_wave343_out_t out;uint32_t o;memset(&in,0,sizeof(in));memset(t,0,sizeof(t));memset(t2,0,sizeof(t2));in.table=t;in.table2=t2;in.table_capacity=sizeof(t);in.table2_capacity=sizeof(t2);
 in.value_715088=2;in.helper_result[0]=0;in.helper_result[1]=1;CHECK(gpm2_hit_scan4074b0(&in,&out)==1&&out.events[1].helper==0x403630);in.value_715088=1;CHECK(gpm2_hit_scan4074b0(&in,&out)==9999);
 memset(t,0,sizeof(t));memset(t2,0,sizeof(t2));in.arg[0]=1;in.byte_6e8ef0=11;t[0x40]=1;CHECK(gpm2_flag_test450060(&in,&out)==1);in.byte_6e8ef0=0;t2[0x40]=1;CHECK(gpm2_flag_test450060(&in,&out)==1);t2[0x40]=0;CHECK(gpm2_flag_test450060(&in,&out)==0);in.arg[0]=-1;CHECK(gpm2_flag_test450060(&in,&out)==1);
 in.arg[0]=1;in.byte_6e8ef0=11;t[0x40]=2;CHECK(gpm2_flag_test4500e0(&in,&out)==1);t[0x40]=0;in.byte_6e8ef0=0;t2[0x40]=2;CHECK(gpm2_flag_test4500e0(&in,&out)==1);in.arg[0]=-1;CHECK(gpm2_flag_test4500e0(&in,&out)==1);
 memset(t,0,sizeof(t));in.helper_result[0]=7;in.helper_result[1]=0;CHECK(gpm2_inactive_team_scan444910(&in,&out)==1&&out.event_count==3&&out.events[1].helper==0x5032e0&&out.events[1].args[1]==7);
 memset(t,0,sizeof(t));o=0x1b0;*(int16_t *)(t+o+0x1a)=0;t[o+0x28]=1;in.arg[0]=1;in.helper_result[0]=1;CHECK(gpm2_track_eligibility4d14f0(&in,&out)==1);*(int16_t *)(t+o+0x1a)=-1;CHECK(gpm2_track_eligibility4d14f0(&in,&out)==0);in.helper_result[0]=0;CHECK(gpm2_track_eligibility4d14f0(&in,&out)==0);
 memset(t,0,sizeof(t));o=0x40;*(uint32_t *)(t+o)=5;*(uint32_t *)(t+o+4)=6;in.arg[0]=1;in.arg[1]=0;in.arg[2]=1;CHECK(gpm2_button_panel_draw44f3c0(&in,&out)==1&&out.event_count==2&&out.events[0].args[0]==1&&out.events[0].args[1]==5);in.arg[1]=0x40;CHECK(gpm2_button_panel_draw44f3c0(&in,&out)==1&&out.events[0].args[0]==0);in.arg[0]=0;CHECK(gpm2_button_panel_draw44f3c0(&in,&out)==1&&out.event_count==0);
 memset(t,0,sizeof(t));in.value_690a04=1;in.arg[1]=0x72;*(uint32_t *)(t+0x40)=100;*(uint32_t *)(t+0xc0)=201;CHECK(gpm2_skip_button_scan4088f0(&in,&out)==1&&out.events[0].helper==0x451200&&out.events[0].args[0]==1);
 memset(t,0,sizeof(t));in.value_71760c=3;t[0x38]=1;in.helper_result[1]=1;CHECK(gpm2_visible_button_scan44fce0(&in,&out)==1);in.helper_result[1]=0;CHECK(gpm2_visible_button_scan44fce0(&in,&out)==9999);
 in.helper_result[0]=5;in.arg[0]=0;in.value_54dfc8=9;in.value_54dfac=0;CHECK(gpm2_range_select524f00(&in,&out)==1&&out.final_values[0]==5&&out.final_values[1]==9&&out.events[1].helper==0x524cf0);in.helper_result[0]=-1;CHECK(gpm2_range_select524f00(&in,&out)==1&&out.event_count==1);
 in.arg[0]=1;in.arg[1]=2;in.arg[2]=3;in.arg[3]=4;in.helper_result[0]=7;in.value_716250=1;CHECK(gpm2_color_text_draw407610(&in,&out)==1&&out.events[0].args[1]==2&&out.events[1].helper==0x403830&&out.events[1].args[1]==12);
 in.value_697434=1;CHECK(gpm2_mode34_branch448770(&in,&out)==1&&out.event_count==3&&out.events[2].helper==0x482840);in.value_697434=3;CHECK(gpm2_mode34_branch448770(&in,&out)==1&&out.event_count==6&&out.events[5].helper==0x448530);
 in.value_717610=1;CHECK(gpm2_race_mode_switch477dc0(&in,&out)==1&&out.final_values[0]==6&&out.events[0].helper==0x453c40);in.value_717610=4;CHECK(gpm2_race_mode_switch477dc0(&in,&out)==1&&out.events[0].helper==0x46a170&&out.final_values[1]==0);in.value_717610=5;CHECK(gpm2_race_mode_switch477dc0(&in,&out)==1&&out.events[0].helper==0x477e50);
 in.value_69c900=1;in.value_71625a=3;CHECK(gpm2_screen_counter448590(&in,&out)==1&&out.final_values[0]==2&&out.event_count==1);in.value_69c900=2;in.value_6ba645=0;in.byte_6e8ef0=10;CHECK(gpm2_screen_counter448590(&in,&out)==1&&out.event_count==5&&out.events[4].args[0]==0);
 in.value_717610=1;in.value_57b2ee=1;in.value_67d9d6=0;CHECK(gpm2_network_refresh52a7a0(&in,&out)==1&&out.events[0].helper==0x506c40&&out.events[1].helper==0x519760);in.value_67d9d6=1;in.value_57b2e6=1;CHECK(gpm2_network_refresh52a7a0(&in,&out)==1&&out.events[1].helper==0x52bcb0&&out.final_values[0]==0);
 memset(t,0,sizeof(t));*(int16_t *)(t+2*0x1b0+3*0x90)=10;in.arg[0]=2;in.arg[1]=3;in.helper_result[0]=14;CHECK(gpm2_threshold_band4e2630(&in,&out)==1&&out.final_values[0]==1);in.helper_result[0]=6;CHECK(gpm2_threshold_band4e2630(&in,&out)==2);in.helper_result[0]=10;CHECK(gpm2_threshold_band4e2630(&in,&out)==0);
 in.value_6f7380=8;in.value_715054=9;CHECK(gpm2_startup_chain401490(&in,&out)==1&&out.event_count==12&&out.events[6].helper==0x403510&&out.events[11].helper==0x408210);in.value_6f7380=0;in.value_715054=0;CHECK(gpm2_startup_chain401490(&in,&out)==1&&out.event_count==10);
 in.value_57b2ee=0;CHECK(gpm2_network_mode8_send416e90(&in,&out)==1&&out.final_values[0]==8&&out.events[0].helper==0x416f20);in.value_57b2ee=1;in.value_69c994=7;CHECK(gpm2_network_mode8_send416e90(&in,&out)==1&&out.event_count==4&&out.events[3].helper==0x506b90);
 in.value_713cf4=1;CHECK(gpm2_shutdown_chain402a10(&in,&out)==1&&out.events[5].helper==0x6f000001u&&out.final_values[0]==0&&out.events[out.event_count-1].helper==0x6f000004u);
 in.helper_result[0]=1;in.value_71b944=0;in.value_57b2ee=1;CHECK(gpm2_startup_result_branch411ac0(&in,&out)==1&&out.events[2].helper==0x6f000005u);in.value_57b2ee=2;CHECK(gpm2_startup_result_branch411ac0(&in,&out)==1&&out.events[2].helper==0x50a830);in.helper_result[0]=0;CHECK(gpm2_startup_result_branch411ac0(&in,&out)==1&&out.final_values[0]==1);
 in.helper_result[0]='a';in.helper_result[1]='f';CHECK(gpm2_hex_pair_parse53ca70(&in,&out)==0xaf);in.helper_result[0]='1';in.helper_result[1]='2';CHECK(gpm2_hex_pair_parse53ca70(&in,&out)==0x12);in.helper_result[1]='g';CHECK(gpm2_hex_pair_parse53ca70(&in,&out)==-1);
 in.value_66d3ac=1;in.helper_result[0]=4;CHECK(gpm2_position_advance527fb0(&in,&out)==1&&out.final_values[0]==2&&out.events[2].helper==0x5274b0);in.value_66d3ac=4;in.helper_result[1]=0;in.byte_6e8ef0=10;CHECK(gpm2_position_advance527fb0(&in,&out)==1&&out.events[3].helper==0x520e50&&out.events[4].helper==0x5270a0);
 in.arg[0]=4;CHECK(gpm2_message_class535870(&in,&out)==1);in.arg[0]=0xfc;CHECK(gpm2_message_class535870(&in,&out)==1);in.arg[0]=5;CHECK(gpm2_message_class535870(&in,&out)==0);
 in.value_54df34=0;CHECK(gpm2_menu_mode_branch52bcb0(&in,&out)==1&&out.events[0].helper==0x480420);in.value_54df34=1;in.value_57b2ee=1;in.value_57b2e6=1;CHECK(gpm2_menu_mode_branch52bcb0(&in,&out)==1&&out.events[0].helper==0x523130&&out.events[1].helper==0x532960&&out.final_values[0]==0);
 memset(t,0,sizeof(t));*(int16_t *)(t+2*0x1b0+3*0x90)=12;in.arg[0]=2;in.arg[1]=3;in.helper_result[0]=9;in.helper_result[1]=8;CHECK(gpm2_class_compare4e2aa0(&in,&out)==1);in.helper_result[1]=10;CHECK(gpm2_class_compare4e2aa0(&in,&out)==2);in.helper_result[1]=9;CHECK(gpm2_class_compare4e2aa0(&in,&out)==0);
 memset(t,0,sizeof(t));memset(t2,0,sizeof(t2));*(int16_t *)t2=3;*(int16_t *)t=7;*(int16_t *)(t+0x2a)=7;*(int16_t *)(t+0x54)=8;in.arg[0]=0;in.arg[1]=7;CHECK(gpm2_count_matching_pit4de500(&in,&out)==2);
}

static void test_wave352_small_state_helpers(void){
 static uint8_t t[0x40000],t2[0x10000],so[256];gpm2_wave352_in_t in;gpm2_wave343_out_t out;memset(&in,0,sizeof(in));memset(t,0,sizeof(t));memset(t2,0,sizeof(t2));in.table=t;in.table2=t2;in.table_capacity=sizeof(t);in.table2_capacity=sizeof(t2);in.string_out=so;
 in.rand_result[0]=32767;in.arg[0]=10;CHECK(gpm2_bounded_random4035a0(&in,&out)==9);in.arg[0]=1;CHECK(gpm2_bounded_random4035a0(&in,&out)==0);
 memset(so,0,sizeof(so));in.string="abc   ";CHECK(gpm2_trim_spaces477ad0(&in,&out)==1&&strcmp((char *)so,"abc")==0);
 in.byte_6e8ef0=10;in.value_715090=3;CHECK(gpm2_clear_mode_selection450770(&in,&out)==1&&out.final_values[0]==9999&&out.events[0].helper==0x406830);in.byte_6e8ef0=11;in.value_717610=4;CHECK(gpm2_clear_mode_selection450770(&in,&out)==1&&out.final_values[1]==9999&&out.events[0].helper==0x44eb90);
 in.arg[0]=9;in.value_57b2ee=0;CHECK(gpm2_network_mode_write52b4d0(&in,&out)==1&&out.final_values[0]==9&&out.events[0].helper==0x44ead0);in.value_57b2ee=1;in.value_57b2e6=1;CHECK(gpm2_network_mode_write52b4d0(&in,&out)==1&&out.events[0].helper==0x509e50&&out.events[1].helper==0x506c40);
 in.arg[0]=-3;CHECK(gpm2_resource_select457e40(&in,&out)==0x26ae);in.arg[0]=0;CHECK(gpm2_resource_select457e40(&in,&out)==0x26ad);in.arg[0]=9;CHECK(gpm2_resource_select457e40(&in,&out)==0x26b0);
 in.value_6dc7e0=7;in.arg[0]=0;CHECK(gpm2_mode_switch453970(&in,&out)==1&&out.final_values[0]==7&&out.events[0].helper==0x453c40);in.arg[0]=3;CHECK(gpm2_mode_switch453970(&in,&out)==1&&out.events[0].helper==0x46a170);in.arg[0]=6;CHECK(gpm2_mode_switch453970(&in,&out)==1&&out.events[0].helper==0x4618a0);
 memset(t2,0,sizeof(t2));in.arg[1]=2;CHECK(gpm2_availability469520(&in,&out)==1);in.arg[1]=3;in.helper_result[0]=2;t2[0xae]=3;CHECK(gpm2_availability469520(&in,&out)==1);t2[0xae]=2;CHECK(gpm2_availability469520(&in,&out)==0);
 memset(t,0,sizeof(t));in.arg[0]=3;t[13]=2;CHECK(gpm2_mode2_scan4aa140(&in,&out)==1&&out.events[0].helper==0x4aa1c0);memset(t,0,sizeof(t));CHECK(gpm2_mode2_scan4aa140(&in,&out)==1&&out.events[0].helper==0x50b100&&out.events[1].helper==0x526e60);
 in.value_6be730=10;in.value_6be734=20;in.arg[0]=1;in.arg[1]=2;in.arg[2]=30;in.arg[3]=40;CHECK(gpm2_hit_encode403630(&in,&out)==1);in.value_6be730=0;CHECK((uint32_t)gpm2_hit_encode403630(&in,&out)==0);
 in.value_6be730=10;in.value_6be734=20;in.arg[0]=1;in.arg[1]=2;CHECK(gpm2_hit_encode324036a0(&in,&out)==1);
}

static void test_wave351_controlled_state_chains(void){
 static uint8_t t[0x40000],t2[0x10000];gpm2_wave351_in_t in;gpm2_wave343_out_t out;uint32_t o;memset(&in,0,sizeof(in));in.table=t;in.table2=t2;in.table_capacity=sizeof(t);in.table2_capacity=sizeof(t2);
 in.arg[1]=1;in.helper_result[0]=0;CHECK(gpm2_conditional_callback4a2080(&in,&out)==1&&out.event_count==4&&out.events[2].helper==0x4a2100&&out.events[3].helper==0x4f55b0);in.helper_result[0]=1;CHECK(gpm2_conditional_callback4a2080(&in,&out)==1&&out.events[2].helper==0xffff0000);
 in.arg[0]=8;in.arg[1]=9;in.arg[2]=15;in.helper_result[0]=1;in.helper_result[1]=77;CHECK(gpm2_mode15_guard46e8c0(&in,&out)==77&&out.events[1].helper==0x4ce400);in.arg[2]=2;CHECK(gpm2_mode15_guard46e8c0(&in,&out)==1&&out.event_count==1);in.helper_result[0]=0;CHECK(gpm2_mode15_guard46e8c0(&in,&out)==0);
 in.value_717610=1;in.byte_6e8ef0=10;in.value_71508c=1;CHECK(gpm2_race_bit_refresh524e90(&in,&out)==1&&out.event_count==2&&out.events[0].helper==0x524f00);in.value_71508c=2;CHECK(gpm2_race_bit_refresh524e90(&in,&out)==1&&out.event_count==0);in.byte_6e8ef0=0;in.value_690a00=1;CHECK(gpm2_race_bit_refresh524e90(&in,&out)==1&&out.event_count==2);
 memset(t,0,sizeof(t));in.value_6dc7e0=0;t[0xe78]=1;CHECK(gpm2_next_active_team40bbf0(&in,&out)==1&&out.final_values[0]==1&&out.events[0].helper==0x40d760);
 in.value_57b2e6=0;in.value_715078=0xabc;CHECK(gpm2_track_mode_send4d6660(&in,&out)==1&&out.events[0].helper==0x4d66d0&&out.events[0].args[1]==0xabc);in.value_57b2e6=2;CHECK(gpm2_track_mode_send4d6660(&in,&out)==1&&out.events[0].helper==0x506c40&&out.events[0].args[0]==0xfc);
 in.value_57b2ee=0;CHECK(gpm2_timer_branch4a3d80(&in,&out)==1&&out.events[0].helper==0x4a3e80);in.value_57b2ee=1;in.value_57b2e6=1;in.value_69c994=0;CHECK(gpm2_timer_branch4a3d80(&in,&out)==1&&out.event_count==2&&out.events[0].helper==0x509ed0&&out.events[1].args[0]==0xfc);
 memset(t,0,sizeof(t));memset(t2,0,sizeof(t2));in.helper_result[0]=2;CHECK(gpm2_availability_test42b140(&in,&out)==1);t[0x30]=1;t[0x32]=6;t2[0xae]=5;CHECK(gpm2_availability_test42b140(&in,&out)==1);t2[0xae]=7;CHECK(gpm2_availability_test42b140(&in,&out)==0&&out.events[1].helper==0x42aef0);
 in.arg[1]=99;in.arg[0]=4;CHECK(gpm2_four_case_dispatch4415c0(&in,&out)==1&&out.events[0].helper==0x441650&&out.events[0].args[0]==99);in.arg[0]=7;CHECK(gpm2_four_case_dispatch4415c0(&in,&out)==1&&out.events[0].helper==0x441770);in.arg[0]=8;CHECK(gpm2_four_case_dispatch4415c0(&in,&out)==1&&out.event_count==0);
 in.value_717610=1;in.value_57b2ee=0;CHECK(gpm2_race_screen_setup4a8080(&in,&out)==1&&out.event_count==7&&out.events[3].helper==0x411d80);in.value_57b2ee=1;CHECK(gpm2_race_screen_setup4a8080(&in,&out)==1&&out.event_count==8&&out.events[7].helper==0x538980);in.value_717610=0;CHECK(gpm2_race_screen_setup4a8080(&in,&out)==1&&out.event_count==0);
 memset(t,0,sizeof(t));in.arg[0]=0;in.arg[1]=1;t[0xe78]=1;CHECK(gpm2_next_matching_team4ab510(&in,&out)==1);in.arg[1]=2;CHECK(gpm2_next_matching_team4ab510(&in,&out)==-1);in.arg[0]=0;in.arg[1]=1;t[12*0xe78]=1;CHECK(gpm2_prev_matching_team4ab590(&in,&out)==12);in.arg[1]=3;CHECK(gpm2_prev_matching_team4ab590(&in,&out)==-1);
 in.value_66dc37=1;in.value_57b2ee=0;CHECK(gpm2_startup_branch411700(&in,&out)==1&&out.event_count==2&&out.events[1].helper==0x4117b0);in.value_57b2ee=1;CHECK(gpm2_startup_branch411700(&in,&out)==1&&out.events[1].helper==0x509e50&&out.events[3].helper==0x4119f0);in.value_57b2ee=0;CHECK(gpm2_startup_branch411a40(&in,&out)==1&&out.events[1].helper==0x411ac0);in.value_57b2ee=1;CHECK(gpm2_startup_branch411a40(&in,&out)==1&&out.events[3].helper==0x4119f0);
 in.value_71755c=1;CHECK(gpm2_timer_or_mode_callback4506e0(&in,&out)==1&&out.events[0].helper==0x450770);in.value_71755c=0;in.byte_6e8ef0=10;in.helper_result[0]=5;in.value_715090=5;CHECK(gpm2_timer_or_mode_callback4506e0(&in,&out)==1&&out.events[1].helper==0xffff0000);in.byte_6e8ef0=11;in.value_717610=5;CHECK(gpm2_timer_or_mode_callback4506e0(&in,&out)==1&&out.events[1].helper==0xffff0001);in.value_717610=6;CHECK(gpm2_timer_or_mode_callback4506e0(&in,&out)==1&&out.event_count==1);
 memset(t,0,sizeof(t));in.value_6dc7e0=7;in.value_717610=1;*(uint32_t *)(t+0x40)=0x20;CHECK(gpm2_mode_table_dispatch4860d0(&in,&out)==1&&out.final_values[0]==7&&out.events[1].helper==0x453c40);*(uint32_t *)(t+0x40)=0x21;CHECK(gpm2_mode_table_dispatch4860d0(&in,&out)==1&&out.events[1].helper==0x457140);*(uint32_t *)(t+0x40)=0x22;CHECK(gpm2_mode_table_dispatch4860d0(&in,&out)==1&&out.events[1].helper==0x458c60);
 memset(t,0,sizeof(t));*(uint32_t *)(t+0x4c)=11;*(uint32_t *)(t+0x3000+0x4c)=22;*(uint32_t *)(t+0x6000+0x4c)=33;*(uint32_t *)(t+0x9000+0x4e)=44;in.arg[1]=1;in.arg[0]=4;CHECK(gpm2_switch_table_lookup41ddc0(&in,&out)==11);in.arg[0]=5;CHECK(gpm2_switch_table_lookup41ddc0(&in,&out)==22);in.arg[0]=6;CHECK(gpm2_switch_table_lookup41ddc0(&in,&out)==33);in.arg[0]=7;CHECK(gpm2_switch_table_lookup41ddc0(&in,&out)==44);
 in.arg[0]=100;in.arg[2]=5;in.value_6e5718=20;CHECK(gpm2_vertical_copy_loop405150(&in,&out)==1&&out.event_count==5&&out.final_values[0]==164&&out.final_values[1]==36&&out.events[0].helper==0x408fa0);
 in.helper_result[0]=0x777;CHECK(gpm2_thirteen_button_init447210(&in,&out)==1&&out.event_count==15&&out.final_values[0]==0x777&&out.events[13].args[0]==12&&out.events[14].helper==0x447270);
 in.arg[0]=5;in.arg[1]=0;CHECK(gpm2_conditional_button_state44f460(&in,&out)==1&&out.events[0].args[1]==4);in.arg[1]=1;CHECK(gpm2_conditional_button_state44f460(&in,&out)==1&&out.events[0].args[1]==0);in.arg[0]=0;CHECK(gpm2_conditional_button_state44f460(&in,&out)==1&&out.event_count==0);
 CHECK(gpm2_mode99_button_loop446620(&in,&out)==1&&out.event_count==16&&out.events[2].helper==0x44ad40&&out.events[3].helper==0x446680&&out.events[15].args[0]==12);
 in.value_57b2ee=1;in.value_57b2e6=0;in.value_717610=1;CHECK(gpm2_network_mode_refresh4a5140(&in,&out)==1&&out.event_count==2&&out.events[0].helper==0x506c40&&out.events[1].helper==0x4a5360);in.value_57b2e6=1;CHECK(gpm2_network_mode_refresh4a5140(&in,&out)==1&&out.event_count==1);
 memset(t,0,sizeof(t));in.arg[0]=1;in.helper_result[0]=0;CHECK(gpm2_track_width_write4d1570(&in,&out)==1&&*(uint16_t *)(t+0xe7a)==0);in.helper_result[0]=1;CHECK(gpm2_track_width_write4d1570(&in,&out)==1&&*(uint16_t *)(t+0xe7a)==200);
 CHECK(gpm2_sixteen_item_loop452ae0(&in,&out)==1&&out.event_count==19&&out.events[2].helper==0x406de0&&out.events[3].helper==0x452f10&&out.events[18].args[0]==15);
 memset(t,0,sizeof(t));o=0x40;*(uint32_t *)(t+o)=1;*(uint32_t *)(t+o+4)=2;*(uint32_t *)(t+o+8)=3;*(uint32_t *)(t+o+0xc)=4;*(uint32_t *)(t+o+0x20)=5;*(uint32_t *)(t+o+0x1c)=8;in.arg[0]=1;in.arg[1]=6;in.arg[2]=7;in.arg[3]=2;CHECK(gpm2_table_forward_init46f290(&in,&out)==1&&out.events[0].helper==0x46f8b0&&out.final_values[0]==1&&out.final_values[3]==4&&out.final_values[4]==5&&out.final_values[5]==6&&out.final_values[6]==7&&out.final_values[7]==10&&out.final_values[8]==1);
 in.value_69c99c=2;in.arg[0]=0;CHECK(gpm2_heading_redraw447270(&in,&out)==1&&out.event_count==3&&out.events[1].args[0]==0x3b36);in.arg[0]=1;CHECK(gpm2_heading_redraw447270(&in,&out)==1&&out.event_count==4&&out.events[3].helper==0x44d6a0);
}

static void test_wave350_mixed_state_chains(void){
 static uint8_t t[0x40000],t2[0x10000];gpm2_wave350_in_t in;gpm2_wave343_out_t out;uint32_t o;memset(&in,0,sizeof(in));memset(t,0,sizeof(t));memset(t2,0,sizeof(t2));in.table=t;in.table2=t2;in.table_capacity=sizeof(t);in.table2_capacity=sizeof(t2);
 memset(t,0,sizeof(t));*(uint32_t *)(t+0x40)=7;in.arg[0]=1;in.arg[1]=0;CHECK(gpm2_button_enable44fe90(&in,&out)==1&&*(uint32_t *)(t+0x40)==4&&out.events[0].helper==0x44eb90&&out.events[0].args[1]==4);in.arg[1]=1;CHECK(gpm2_button_enable44fe90(&in,&out)==1&&out.events[0].args[1]==0);
 in.arg[0]=1;in.helper_result[0]=0;CHECK(gpm2_track_length_write4d15d0(&in,&out)==1&&*(uint16_t *)(t+0xe78)==0);in.helper_result[0]=2;CHECK(gpm2_track_length_write4d15d0(&in,&out)==1&&*(uint16_t *)(t+0xe78)==0x15e);
 in.value_6dc7e0=3;in.helper_result[0]=1;in.arg[0]=8;in.arg[1]=2;CHECK(gpm2_sync_marks46ef50(&in,&out)==1&&out.event_count==5&&out.events[4].helper==0x46ef20&&out.events[4].args[0]==3);in.helper_result[0]=2;CHECK(gpm2_sync_marks46ef50(&in,&out)==1&&out.event_count==1);
 in.value_6dc7e0=4;in.arg[1]=3;in.helper_result[0]=10;in.helper_result[1]=20;in.helper_result[2]=30;CHECK(gpm2_sum_fixed_cost4d0030(&in,&out)==60&&out.event_count==3&&out.events[0].args[1]==10);CHECK(gpm2_sum_indexed_cost4cffd0(&in,&out)==60&&out.events[2].args[1]==2);
 in.rand_result[0]=in.rand_result[1]=in.rand_result[2]=32767;CHECK(gpm2_random_grid_init4e5700(&in,&out)==1&&out.final_values[0]==10&&out.final_values[1]==10&&out.final_values[2]==10&&out.events[0].helper==0x4e5330);
 memset(t,0,sizeof(t));in.arg[0]=1;in.arg[1]=2;in.arg[2]=9;o=0xb7c+2*0x2a;*(int16_t *)(t+o)=4;*(int32_t *)(t+o+2)=0;CHECK(gpm2_pit_button_select4d8130(&in,&out)==1&&out.events[0].helper==0x450270);*(int32_t *)(t+o+2)=1;CHECK(gpm2_pit_button_select4d8130(&in,&out)==1&&out.events[0].helper==0x450010);
 in.arg[0]=1;in.arg[1]=2;in.helper_result[0]=0;CHECK(gpm2_table_or_minus42ae80(&in,&out)==-1);in.helper_result[0]=1;o=(2+4)*0x34+0xe78;t[o]=77;CHECK(gpm2_table_or_minus42ae80(&in,&out)==77);
 in.value_69c998=0;CHECK(gpm2_password_flash4d3950(&in,&out)==1&&out.final_values[0]==1&&out.events[0].helper==0x40d810&&out.events[0].args[3]==0xe0);in.value_69c998=1;CHECK(gpm2_password_flash4d3950(&in,&out)==1&&out.final_values[0]==0&&out.events[0].args[3]==10);
 in.helper_result[0]=0;CHECK(gpm2_table_dword42b270(&in,&out)==0);in.helper_result[0]=1;in.helper_result[1]=0x20;*(uint32_t *)(t+0x22)=0x12345678;CHECK(gpm2_table_dword42b270(&in,&out)==0x12345678&&out.events[1].helper==0x42aef0);
 in.value_69c998=0;CHECK(gpm2_password_flash_alt4d39c0(&in,&out)==1&&out.final_values[0]==1&&out.events[0].args[4]==0xf&&out.events[1].helper==0x44d6a0);in.value_69c998=1;CHECK(gpm2_password_flash_alt4d39c0(&in,&out)==1&&out.events[0].args[4]==0xb);
 in.value_717610=1;in.value_645d02=0;CHECK(gpm2_race_mode_branch4ec130(&in,&out)==1&&out.events[0].helper==0x4e8400);in.value_645d02=10;CHECK(gpm2_race_mode_branch4ec130(&in,&out)==1&&out.events[0].helper==0x4c3df0);in.value_645d02=2;CHECK(gpm2_race_mode_branch4ec130(&in,&out)==1&&out.events[0].helper==0x480000);in.value_717610=0;CHECK(gpm2_race_mode_branch4ec130(&in,&out)==1&&out.event_count==0);
 in.arg[0]=0;CHECK(gpm2_race_menu_select4707e0(&in,&out)==1&&out.events[0].helper==0x473290);in.arg[0]=1;CHECK(gpm2_race_menu_select4707e0(&in,&out)==1&&out.final_values[0]==0&&out.events[0].helper==0x470860);in.arg[0]=2;CHECK(gpm2_race_menu_select4707e0(&in,&out)==1&&out.final_values[1]==1&&out.events[0].helper==0x472180);
 memset(t,0,0x3000);in.value_57b2e6=1;in.byte_6adb1e=10;CHECK(gpm2_track_mode_init4d2150(&in,&out)==1&&out.final_values[0]==1&&out.final_values[1]==0x19&&out.events[0].helper==0x4ce7e0);in.byte_6adb1e=0;CHECK(gpm2_track_mode_init4d2150(&in,&out)==1&&out.final_values[1]==0x18);*(int32_t *)(t+0xe78)=1;CHECK(gpm2_track_mode_init4d2150(&in,&out)==1&&out.final_values[1]==0x39);
 in.arg[0]=2;in.value_66e508=1;in.value_6e8ed0=0x444;CHECK(gpm2_race_display_mode480000(&in,&out)==1&&out.final_values[0]==9&&out.final_values[1]==0x444&&out.final_values[2]==2&&out.event_count==3);in.arg[0]=4;CHECK(gpm2_race_display_mode480000(&in,&out)==1&&out.final_values[0]==0);
 in.value_6be730=1;in.value_6be734=2;in.value_6803a8=3;in.value_6803ac=4;in.arg[0]=9;CHECK(gpm2_position_swap470770(&in,&out)==1&&out.final_values[0]==3&&out.final_values[1]==4&&out.final_values[2]==1&&out.final_values[3]==2&&out.events[0].helper==0x46f490);
 memset(t,0,0x200);memset(t2,0,0x200);*(uint32_t *)(t+0x40)=11;*(uint32_t *)(t2+0x40)=22;in.value_715090=1;in.byte_6e8ef0=10;CHECK(gpm2_menu_value_refresh4193c0(&in,&out)==1&&out.final_values[0]==11&&out.event_count==3);in.byte_6e8ef0=0;in.value_717610=1;CHECK(gpm2_menu_value_refresh4193c0(&in,&out)==1&&out.final_values[0]==22);
 in.value_645d02=10;CHECK(gpm2_race_exit_branch424d10(&in,&out)==1&&out.events[0].helper==0x406e20&&out.events[1].helper==0x4c3df0);in.value_645d02=0;in.value_6b7420=8;CHECK(gpm2_race_exit_branch424d10(&in,&out)==1&&out.events[1].helper==0x413200);in.value_6b7420=0;CHECK(gpm2_race_exit_branch424d10(&in,&out)==1&&out.events[1].helper==0x41b090);
 in.value_6dc7e0=5;in.value_6e8b04=5;CHECK(gpm2_owner_buttons416e20(&in,&out)==1&&out.events[0].helper==0x450270&&out.event_count==3);in.value_6e8b04=4;CHECK(gpm2_owner_buttons416e20(&in,&out)==1&&out.events[0].helper==0x450160);
 in.value_57b2ee=0;CHECK(gpm2_multiplayer_prompt4793d0(&in,&out)==1&&out.events[0].helper==0x479430);in.value_57b2ee=1;CHECK(gpm2_multiplayer_prompt4793d0(&in,&out)==1&&out.events[0].helper==0x509ed0&&out.events[1].helper==0x506b90);
 in.value_57b2ee=0;in.value_6dc7e0=7;in.value_6e8ed0=0x333;CHECK(gpm2_personnel_resources413200(&in,&out)==1&&out.final_values[0]==7&&out.final_values[1]==0&&out.final_values[2]==0x333&&out.events[0].helper==0x403340&&out.events[0].args[0]==0x715cd0&&out.events[1].args[0]==0x715ce0&&out.events[2].helper==0x413280);
 CHECK(gpm2_mtcstrip_loop444ce0(&in,&out)==1&&out.event_count==16&&out.events[0].helper==0x40bd30&&out.events[3].helper==0x4452f0&&out.events[13].args[0]==10&&out.events[15].helper==0x4039a0&&out.final_values[0]==10);
 memset(t,0,sizeof(t));o=2*0x555au;*(uint32_t *)(t+o)=1;*(uint32_t *)(t+o+4)=1;CHECK(gpm2_first_active_screen4f5050(&in,&out)==1&&out.events[0].helper==0x4f50e0&&out.events[0].args[0]==2);memset(t,0,sizeof(t));CHECK(gpm2_first_active_screen4f5050(&in,&out)==1&&out.events[0].args[0]==7);
 memset(t,0,sizeof(t));memset(t2,0,sizeof(t2));in.arg[0]=1;memcpy(t+0x46,"b2",3);memcpy(t2,"b0",3);memcpy(t2+10,"b1",3);memcpy(t2+20,"b2",3);CHECK(gpm2_team_name_index535fb0(&in,&out)==2);memcpy(t+0x46,"zz",3);CHECK(gpm2_team_name_index535fb0(&in,&out)==0);
 in.helper_result[0]=9999;in.helper_result[1]=5;in.value_715074=4;CHECK(gpm2_front_screen_refresh40ad20(&in,&out)==1&&out.event_count==6&&out.events[0].helper==0x40ac00&&out.events[1].args[0]==9999&&out.events[5].helper==0x409cf0);in.helper_result[0]=1;CHECK(gpm2_front_screen_refresh40ad20(&in,&out)==1&&out.event_count==2);
}

static void test_wave349_ui_branches(void){
 gpm2_wave348_in_t in;gpm2_wave343_out_t out;memset(&in,0,sizeof(in));in.state1=10;
 CHECK(gpm2_mtcstrip_mode10_429f90(&in,&out)==1&&out.event_count==3&&out.events[0].helper==0x411d80&&out.events[0].args[0]==0x715f44&&out.events[2].helper==0x403d00&&out.events[2].args[1]==300&&out.final_values[0]==10);in.state1=9;CHECK(gpm2_mtcstrip_mode10_429f90(&in,&out)==1&&out.event_count==0);
 CHECK(gpm2_track_dialog_setup4d6290(&in,&out)==1&&out.event_count==5&&out.events[2].helper==0x44e0e0&&out.events[2].args[0]==0x4d62f0&&out.events[4].helper==0x720880&&out.events[4].args[2]==500&&out.final_values[0]==0x4d6e60);
 in.state1=0x6000;CHECK(gpm2_pit_resources4618a0(&in,&out)==1&&out.events[0].helper==0x403340&&out.events[0].args[0]==0x717a50&&out.events[0].args[1]==0x6000&&out.events[0].args[2]==0x7bc0&&out.events[1].args[0]==0x717a60&&out.events[1].args[1]==0x6f7344&&out.events[2].helper==0x461900&&out.final_values[0]==0&&out.final_values[1]==9);
 in.state1=0x1000;in.state2=0x2000;in.count=4;CHECK(gpm2_button_row_loop42a450(&in,&out)==1&&out.event_count==4&&out.events[0].helper==0x44af20&&out.events[0].args[0]==0x1014&&out.events[0].args[2]==0x1fd8&&out.events[2].helper==0x42a4c0&&out.events[2].args[0]==3&&out.events[3].helper==0x42a680);
 in.state1=0;CHECK(gpm2_sponsor_branch47b000(&in,&out)==1&&out.event_count==1&&out.events[0].args[0]==0);in.state1=1;CHECK(gpm2_sponsor_branch47b000(&in,&out)==1&&out.event_count==2&&out.events[1].helper==0x47bb50);
 in.state1=0;CHECK(gpm2_sponsor_branch47c640(&in,&out)==1&&out.event_count==1);in.state1=1;CHECK(gpm2_sponsor_branch47c640(&in,&out)==1&&out.events[1].helper==0x47a9f0);
 in.state1=0;CHECK(gpm2_sound_branch428180(&in,&out)==1&&out.events[0].helper==0x406e20&&out.events[1].helper==0x41d550&&out.events[1].args[0]==1);in.state1=1;CHECK(gpm2_sound_branch428180(&in,&out)==1&&out.events[1].args[0]==0);
 in.state1=0;CHECK(gpm2_sound_menu_branch4289f0(&in,&out)==1&&out.event_count==2&&out.events[1].helper==0x429910);in.state1=1;CHECK(gpm2_sound_menu_branch4289f0(&in,&out)==1&&out.event_count==1&&out.events[0].args[0]==0);in.state1=2;CHECK(gpm2_sound_menu_branch4289f0(&in,&out)==1&&out.event_count==0);
 in.state1=0x4544d0;CHECK(gpm2_callback_branch46ec20(&in,&out)==1&&out.event_count==2&&out.events[0].helper==0x453b20&&out.events[1].helper==0x44ea90);in.state1=0x457870;CHECK(gpm2_callback_branch46ec20(&in,&out)==1&&out.events[0].helper==0x453a20);in.state1=0;CHECK(gpm2_callback_branch46ec20(&in,&out)==1&&out.event_count==1);
 in.state1=0x111;in.state2=0x222;in.arg[0]=1;CHECK(gpm2_icon_draw46af70(&in,&out)==1&&out.event_count==3&&out.events[0].helper==0x49d850&&out.events[1].helper==0x4091c0&&out.events[1].args[2]==0x111&&out.events[1].args[5]==0x9282&&out.events[2].helper==0x44d6a0);in.arg[0]=0;CHECK(gpm2_icon_draw46af70(&in,&out)==1&&out.event_count==1);
}

static void test_wave348_loops_and_chains(void){
 static uint8_t t[0x4000];gpm2_wave348_in_t in;gpm2_wave343_out_t out;memset(&in,0,sizeof(in));memset(t,0,sizeof(t));in.table=t;in.table_capacity=sizeof(t);
 in.state1=1;CHECK(gpm2_race_mode_select467da0(&in,&out)==1&&out.events[0].args[0]==4);in.state1=0;CHECK(gpm2_race_mode_select467da0(&in,&out)==1&&out.events[0].args[0]==3);
 CHECK(gpm2_mainmenu_reset449e00(&in,&out)==1&&out.event_count==4&&out.events[0].helper==0x40fba0&&out.events[1].helper==0x4126e0&&out.events[2].helper==0x44d6a0&&out.events[3].helper==0x449e50&&out.final_values[0]==0&&out.final_values[1]==0);
 in.arg[0]=0;CHECK(gpm2_track_edit_select4d6120(&in,&out)==1&&out.events[0].helper==0x4ce500);in.arg[0]=1;in.state2=1;CHECK(gpm2_track_edit_select4d6120(&in,&out)==1&&*(uint32_t *)(t+0xe78)==0);
 CHECK(gpm2_mode99_slot_loop43fe10(&in,&out)==1&&out.event_count==26&&out.events[0].helper==0x40bd30&&out.events[1].helper==0x411340&&out.events[25].args[0]==0x17);
 in.count=3;CHECK(gpm2_track_redraw_loop4d62f0(&in,&out)==1&&out.event_count==5&&out.events[0].helper==0x412760&&out.events[3].helper==0x4d64d0&&out.events[4].helper==0x4d6340);
 in.state1=7;in.state2=1;CHECK(gpm2_track_timer_cleanup4d6600(&in,&out)==1&&out.events[0].helper==0x720884&&out.events[1].helper==0x40b0a0&&out.final_values[0]==0);
 in.flag=8;in.limit=3;CHECK(gpm2_conditional_car_loop48a030(&in,&out)==1&&out.event_count==3&&out.events[2].args[0]==2);in.flag=0;CHECK(gpm2_conditional_car_loop48a030(&in,&out)==1&&out.event_count==0);
 memset(t,0,sizeof(t));*(int32_t *)(t+0x40)=9;in.count=3;in.arg[0]=9;in.arg[1]=5;CHECK(gpm2_matching_buttons44ffb0(&in,&out)==1&&out.event_count==1&&out.events[0].helper==0x450270&&out.events[0].args[0]==1&&out.events[0].args[1]==5);
 in.helper_result[0]=1;in.helper_result[1]=1;in.helper_result[2]=1;CHECK(gpm2_three_zero_scan464e40(&in,&out)==1&&out.event_count==3);in.helper_result[1]=0;CHECK(gpm2_three_zero_scan464e40(&in,&out)==0&&out.event_count==2);
 CHECK(gpm2_nested_pair_loop430b50(&in,&out)==1&&out.event_count==39&&out.events[0].helper==0x430bb0&&out.events[38].args[0]==12&&out.events[38].args[1]==2);
}

static void test_wave347_pure_state_helpers(void){
 static uint8_t t[0x40000],t2[0x10000],dst[0x50000];gpm2_wave347_in_t in;gpm2_wave343_out_t out;int32_t i;uint32_t base;
 memset(&in,0,sizeof(in));memset(t,0,sizeof(t));memset(t2,0,sizeof(t2));memset(dst,0,sizeof(dst));in.table=t;in.table2=t2;in.dest=dst;in.table_capacity=sizeof(t);in.table2_capacity=sizeof(t2);in.dest_capacity=sizeof(dst);in.string="c:" "\\" "dir" "\\" "file.txt";
 in.arg[0]=1996;in.arg[1]=3;in.arg[2]=1;CHECK(gpm2_date_serial53d610(&in,&out)==2450144);in.arg[1]=1;CHECK(gpm2_date_serial53d610(&in,&out)==2450084);
 CHECK(gpm2_path_basename53c460(&in,&out)==7);in.string="c:file";CHECK(gpm2_path_basename53c460(&in,&out)==2);in.string="plain";CHECK(gpm2_path_basename53c460(&in,&out)==0);
 in.arg[0]=0;CHECK(gpm2_table_entry_address408860(&in,&out)==0x6b1620);in.arg[0]=-1;CHECK(gpm2_table_entry_address408860(&in,&out)==0x6b3940);
 memset(t,0,sizeof(t));memset(dst,0,sizeof(dst));t[0x6a]=1;t[0]=2;t[0xae+0x6a]=1;t[0xae]=13;t[2*0xae+0x6a]=1;t[2*0xae]=3;CHECK(gpm2_collect_active41a8f0(&in,&out)==2&&dst[0]==0&&dst[1]==2);
 in.rand_result=0;in.byte_680396=0;CHECK(gpm2_random_lock464470(&in,&out)==0&&out.final_values[0]==1);in.rand_result=30000;in.byte_680396=0;CHECK(gpm2_random_lock464470(&in,&out)==1);
 memset(t,0,sizeof(t));memset(t2,0,sizeof(t2));in.arg[0]=1;in.arg[1]=2;in.mask_69cefc=3;t[0xe78]=1;t[0xe78+1]=1;t[0xe78+2]=1;CHECK(gpm2_available_bits4c9870(&in,&out)==1&&*(uint16_t *)(t2+0x1b0+2*0x90)==4);
 memset(t,0xaa,0x100);CHECK(gpm2_race_words_reset52bc30(&in,&out)==1);for(i=0;i<3;i++)CHECK(*(uint16_t *)(t+i*2)==0xffff);CHECK(*(uint16_t *)(t+0xa+0x27*2)==0xffff&&*(uint16_t *)(t+6)==0&&*(uint16_t *)(t+8)==0&&*(uint16_t *)(t+0x5c)==0);
 memset(dst,0,0x5000);memset(t,0,sizeof(t));dst[2*0x280+3]=4;dst[2*0x280+4]=5;t[9+4]=44;t[9+5]=45;in.arg[0]=3;in.arg[1]=2;in.arg[2]=2;in.arg[3]=1;in.arg[4]=9;CHECK(gpm2_lookup_rect409ba0(&in,&out)==1&&dst[2*0x280+3]==44&&dst[2*0x280+4]==45);
 memset(t,0,sizeof(t));CHECK(gpm2_distance_defaults430c60(&in,&out)==1&&*(uint16_t *)t==1500&&*(uint16_t *)(t+0x20)==1000&&*(uint16_t *)(t+0xc0)==1400&&*(uint16_t *)(t+0x160)==1300&&*(uint16_t *)(t+0x100)==1100);
 in.mode_716250=0;CHECK(gpm2_editor_mode_costs43d790(&in,&out)==1&&out.final_values[0]==0x24&&out.final_values[1]==0x24);in.mode_716250=1;CHECK(gpm2_editor_mode_costs43d790(&in,&out)==1&&out.final_values[0]==0x7b&&out.final_values[1]==0xa3);in.mode_716250=2;CHECK(gpm2_editor_mode_costs43d790(&in,&out)==1&&out.final_values[0]==0x7c&&out.final_values[1]==0xa5);
 memset(t,0,sizeof(t));in.base_638ba8=0x100;in.arg[0]=1;base=0x100+0x606+6;*(int16_t *)(t+base)=0x84;CHECK(gpm2_car_status_boolean4aba40(&in,&out)==1);*(int16_t *)(t+base)=0x1234;CHECK(gpm2_car_status_boolean4aba40(&in,&out)==0x1200);
 memset(t,0,sizeof(t));in.arg[0]=2;base=2*0x4c;*(int8_t *)(t+base)=2;*(int16_t *)(t+base+0xc)=1;*(int16_t *)(t+base+0xe)=2;CHECK(gpm2_weighted_staff_score4c1580(&in,&out)==100+20+80);
 memset(t,0,sizeof(t));in.arg[0]=1;base=0xae;t[base]=13;t[base+8]=8;CHECK(gpm2_table_predicate429720(&in,&out)==1);t[base+8]=9;CHECK(gpm2_table_predicate429720(&in,&out)==0);t[base]=14;CHECK(gpm2_table_predicate429720(&in,&out)==1);
 memset(t,0,sizeof(t));in.arg[0]=1;in.arg[1]=2;base=0x1b0+2*0x90;CHECK(gpm2_all_zero_scan464eb0(&in,&out)==1);*(int16_t *)(t+base+10*2)=3;CHECK(gpm2_all_zero_scan464eb0(&in,&out)==0);
 memset(t,0,sizeof(t));in.arg[0]=1;in.arg[1]=2;base=0x1b0+2*0x90;t[base]=4;*(int16_t *)(t+base+0x28)=6;in.arg[2]=4*0x19+0x29e;CHECK(gpm2_cost_threshold49d1f0(&in,&out)==1);in.arg[2]++;CHECK(gpm2_cost_threshold49d1f0(&in,&out)==0);
 in.arg[0]=30;CHECK(gpm2_range_class4d1da0(&in,&out)==2);in.arg[0]=31;CHECK(gpm2_range_class4d1da0(&in,&out)==1);in.arg[0]=61;CHECK(gpm2_range_class4d1da0(&in,&out)==0);
 in.arg[0]=0;CHECK(gpm2_bit8_toggle40e580(&in,&out)==1&&out.final_values[0]==8&&out.final_values[1]==0);in.arg[0]=8;CHECK(gpm2_bit8_toggle40e580(&in,&out)==1&&out.final_values[0]==0);
 memset(t,0,sizeof(t));memset(t2,0,sizeof(t2));memset(dst,0,0x3000);in.byte_6adb1e=2;in.arg[0]=1;in.arg[1]=2;base=0x1b0+2*0x90;*(int16_t *)(t+base)=-1;dst[0xe78]=3;*(int32_t *)(t2+3*0x20)=77;CHECK(gpm2_finance_cost4cff40(&in,&out)==270077);in.arg[1]=3;CHECK(gpm2_finance_cost4cff40(&in,&out)==270000);
}

static void test_wave346_chains_and_state(void){
 static uint8_t t[0x10000];gpm2_wave346_in_t in;gpm2_wave343_out_t out;int32_t i;
 memset(&in,0,sizeof(in));memset(t,0,sizeof(t));in.table=t;in.table_capacity=sizeof(t);in.mode_717610=1;in.state_715090=0;in.byte_6e8ef0=10;in.callback_6be6f0=0x44a4c0;in.value_697444=0x777;in.value_6dc7e0=1;
 CHECK(gpm2_conditional_refresh444db0(&in,&out)==1&&out.event_count==1&&out.events[0].helper==0x444fd0);in.mode_717610=0;CHECK(gpm2_conditional_refresh444db0(&in,&out)==1&&out.event_count==0);in.mode_717610=1;
 CHECK(gpm2_mode13_chain47e7d0(&in,&out)==1&&out.event_count==3&&out.events[0].helper==0x47e770&&out.events[1].helper==0x40bd30&&out.events[1].args[0]==0xd&&out.events[2].helper==0x47e8e0);
 CHECK(gpm2_shutdown_chain4a8f00(&in,&out)==1&&out.events[0].helper==0x4f50e0&&out.events[1].helper==0x4ab0e0&&out.final_values[0]==1);
 in.arg[0]=22;CHECK(gpm2_timed_draw465570(&in,&out)==1&&out.events[0].helper==0x411d00&&out.events[1].helper==0x403d00&&out.events[1].args[0]==22&&out.events[1].args[1]==0x140&&out.final_values[0]==10);
 in.arg[0]=33;CHECK(gpm2_restore_video44ea90(&in,&out)==1&&out.events[0].helper==0x509e50&&out.events[0].args[0]==0x7f02&&out.events[1].helper==0x44ead0&&out.events[1].args[0]==33&&out.events[2].args[0]==0x7f00);
 in.arg[0]=1;in.arg[1]=2;in.arg[2]=3;CHECK(gpm2_dialog_setup44e0e0(&in,&out)==1&&out.final_values[0]==1&&out.events[0].helper==0x4f50e0&&out.events[1].helper==0x44e120&&out.events[1].args[3]==1);
 in.helper_result[0]=88;CHECK(gpm2_load_helmet414540(&in,&out)==1&&out.events[0].helper==0x414580&&out.events[1].helper==0x403460&&out.events[1].args[0]==0x715cf4&&out.events[1].args[1]==0x713cf0&&out.events[1].args[2]==0x1000&&out.events[1].args[3]==88);
 in.arg[0]=1;in.arg[1]=2;in.arg[2]=3;in.arg[3]=4;in.arg[4]=5;CHECK(gpm2_triple_draw443340(&in,&out)==1&&out.event_count==3&&out.events[0].helper==0x407d40&&out.events[1].helper==0x409ad0&&out.events[1].args[3]==0x10&&out.events[2].helper==0x4039a0);
 CHECK(gpm2_conditional_mode11_4cf1b0(&in,&out)==1&&out.final_values[0]==0xb&&out.events[0].helper==0x4e4e90);in.mode_717610=0;CHECK(gpm2_conditional_mode11_4cf1b0(&in,&out)==1&&out.event_count==0);in.mode_717610=1;
 in.arg[0]=7;CHECK(gpm2_set_editor_index43be10(&in,&out)==1&&out.final_values[0]==7&&out.events[0].helper==0x44ead0);in.arg[0]=-1;CHECK(gpm2_set_editor_index43be10(&in,&out)==1&&out.final_values[0]==0);
 CHECK(gpm2_conditional_sound_restore494090(&in,&out)==1&&out.event_count==2);in.state_715090=1;CHECK(gpm2_conditional_sound_restore494090(&in,&out)==1&&out.event_count==0);in.state_715090=0;
 in.arg[0]=0;CHECK(gpm2_zero_input_write44c7c0(&in,&out)==1&&out.events[0].helper==0x506c40&&out.events[0].args[0]==0xf&&out.events[0].args[5]==1);in.arg[0]=1;CHECK(gpm2_zero_input_write44c7c0(&in,&out)==1&&out.event_count==0);
 CHECK(gpm2_write_four_and_refresh4d65c0(&in,&out)==1&&out.events[0].helper==0x506c40&&out.events[0].args[0]==0xfc&&out.events[0].args[5]==4&&out.events[1].helper==0x4d6600);
 CHECK(gpm2_loop_five_slots41b640(&in,&out)==1&&out.event_count==5&&out.events[0].args[0]==1&&out.events[4].args[0]==5&&out.events[0].helper==0x41d970);
 in.arg[0]=9;CHECK(gpm2_loop_three_rows46eeb0(&in,&out)==1&&out.event_count==3&&out.events[0].helper==0x46ee00&&out.events[0].args[0]==9&&out.events[2].args[1]==2);
 CHECK(gpm2_conditional_menu_close44ac00(&in,&out)==1&&out.event_count==2&&out.events[0].helper==0x406e20&&out.events[1].helper==0x44ac50&&out.events[1].args[0]==0x777);in.byte_6e8ef0=9;CHECK(gpm2_conditional_menu_close44ac00(&in,&out)==1&&out.event_count==0);in.byte_6e8ef0=10;
 in.helper_result[0]=12;in.helper_result[1]=34;in.arg[0]=1;in.arg[1]=2;in.arg[2]=3;in.arg[3]=4;CHECK(gpm2_two_line_measure4e4810(&in,&out)==34&&out.events[0].helper==0x4039a0&&out.events[1].args[1]==15&&out.events[1].args[3]==6);
 in.arg[0]=5;in.arg[1]=1;CHECK(gpm2_conditional_restore4a2050(&in,&out)==1&&out.event_count==3&&out.events[2].helper==0x4f55b0);in.arg[1]=0;CHECK(gpm2_conditional_restore4a2050(&in,&out)==1&&out.event_count==2);
 in.arg[0]=6;CHECK(gpm2_editor_index_chain43d670(&in,&out)==1&&out.final_values[0]==6&&out.events[0].helper==0x43d790&&out.events[1].helper==0x43cf50);in.arg[0]=-1;CHECK(gpm2_editor_index_chain43d670(&in,&out)==1&&out.event_count==1&&out.events[0].helper==0x43cf50);
 in.arg[0]=0;CHECK(gpm2_conditional_rect44f4e0(&in,&out)==1&&out.event_count==3&&out.events[2].helper==0x44d670);in.arg[0]=4;CHECK(gpm2_conditional_rect44f4e0(&in,&out)==1&&out.event_count==2);
 memset(t,0,0x200);*(int32_t *)(t+0x40)=20;in.helper_result[0]=1;CHECK(gpm2_selected_scroll517140(&in,&out)==1&&out.events[0].helper==0x44fce0&&out.events[1].helper==0x512ff0&&out.events[1].args[0]==420);in.helper_result[0]=9999;CHECK(gpm2_selected_scroll517140(&in,&out)==1&&out.event_count==1);
 memset(t,0xaa,0x4000);in.arg[0]=1;in.arg[1]=2;CHECK(gpm2_mark_six_one46ed50(&in,&out)==1);for(i=0;i<6;i++)CHECK(t[0xe78+2+i*3]==1);CHECK(out.events[0].helper==0x46efc0);memset(t,0xaa,0x4000);CHECK(gpm2_mark_six_zero46ee00(&in,&out)==1);for(i=0;i<6;i++)CHECK(t[0xe78+2+i*3]==0);
 memset(t,0,0x4000);CHECK(gpm2_default_driver42a010(&in,&out)==1&&strcmp((char *)t+0xe78+1,"Malcolm Dugdale")==0&&t[0xe78]==0&&out.final_values[0]==4&&out.final_values[1]==0&&out.events[0].helper==0x424860);
 in.helper_result[0]=0x253d8c;in.arg[3]=1;in.arg[4]=2;in.arg[5]=3;CHECK(gpm2_time_serial53d950(&in,&out)==3600+120+3);in.helper_result[0]=0x253d8b;CHECK(gpm2_time_serial53d950(&in,&out)==0);
}

static void test_wave345_small_wrappers(void){
 static uint8_t t[0x10000];static uint8_t src[0x50000];static uint8_t dst[0x50000];gpm2_wave345_in_t in;gpm2_wave343_out_t out;uint32_t o;
 memset(&in,0,sizeof(in));memset(t,0,sizeof(t));memset(src,0,sizeof(src));memset(dst,0,sizeof(dst));in.table=t;in.source=src;in.dest=dst;in.table_capacity=sizeof(t);in.copy_capacity=sizeof(src);in.string="adam";in.value_69c874=0x111;in.value_697438=0x222;in.value_6dc7e0=0x333;in.value_69c99c=0x444;in.value_69c994=2;in.value_69c998=3;in.count_71760c=3;in.byte_5c9488=0x55;in.byte_5c9489=0x66;in.flags_690a00=2;
 in.arg[0]=11;in.arg[1]=22;in.arg[2]=33;in.arg[3]=44;in.arg[4]=55;in.arg[5]=66;
 CHECK(gpm2_forward_type2_4555a0(&in,&out)==1&&out.event_count==1&&out.events[0].helper==0x4555d0&&out.events[0].args[0]==2&&out.events[0].args[1]==11&&out.events[0].args[4]==1);
 CHECK(gpm2_load_mbex42cbf0(&in,&out)==1&&out.events[0].helper==0x403340&&out.events[0].args[0]==0x716328&&out.events[0].args[1]==0x6f7378&&out.events[0].args[2]==0x3de0);
 CHECK(gpm2_forward_five44b000(&in,&out)==1&&out.events[0].helper==0x409ad0&&out.events[0].args[0]==11&&out.events[0].args[4]==55);
 CHECK(gpm2_load_hotbutts42bf40(&in,&out)==1&&out.events[0].args[0]==0x7162e8&&out.events[0].args[1]==0x6f7350&&out.events[0].args[2]==0xd480);
 CHECK(gpm2_load_mainbutt42cbc0(&in,&out)==1&&out.events[0].args[0]==0x716318&&out.events[0].args[1]==0x6be73c&&out.events[0].args[2]==0xce40);
 CHECK(gpm2_invoke_active47a030(&in,&out)==1&&out.events[0].helper==0x47a060&&out.events[0].args[0]==0x333&&out.events[0].args[1]==0&&out.events[0].args[2]==0x444&&out.events[0].args[3]==0xffffffffu&&out.events[0].args[4]==1);
 CHECK(gpm2_format_state4a63f0(&in,&out)==0x69eaf0&&out.events[0].helper==0x4a6450&&out.events[0].args[0]==0x111&&out.events[0].args[1]==0x69eaf0&&out.events[0].args[2]==11);
 CHECK(gpm2_format_state4a6420(&in,&out)==0x69eb10&&out.events[0].args[1]==0x69eb10);
 CHECK(gpm2_format_mode4a6370(&in,&out)==0x69eaf0&&out.events[0].args[0]==0x222&&out.events[0].args[2]==0x718b5c);
 CHECK(gpm2_format_mode4a63b0(&in,&out)==0x69eb10&&out.events[0].args[1]==0x69eb10&&out.events[0].args[2]==0x718b60);
 CHECK(gpm2_draw_team_cell45f640(&in,&out)==1&&out.events[0].helper==0x406de0&&out.events[0].args[0]==2*0x1b0+3*0x90+0x6b47ea&&out.events[0].args[1]==0x21&&out.events[0].args[4]==0xb);
 in.arg[0]=0x1234;in.arg[1]=0x56;o=((0x56*2)^((0x1234>>7)&0xfffffffe));*(uint16_t *)(t+o)=0x7777;CHECK(gpm2_hash_mixer53a220(&in,&out)==(int32_t)(uint16_t)(0x7777^0x3400));
 in.arg[0]=77;CHECK(gpm2_chain_pair4428c0(&in,&out)==1&&out.event_count==2&&out.events[0].helper==0x4428f0&&out.events[1].helper==0x442b50&&out.events[0].args[0]==77&&out.events[1].args[0]==77);
 CHECK(gpm2_clear_and_refresh494860(&in,&out)==1&&out.events[0].helper==0x49d850&&out.events[0].args[2]==0x280&&out.events[0].args[3]==400&&out.events[1].helper==0x481230);
 CHECK(gpm2_mode29_draw4d2660(&in,&out)==1&&out.events[0].helper==0x40bd30&&out.events[0].args[0]==0x1d&&out.events[1].helper==0x4d2dd0&&out.events[1].args[0]==2);
 CHECK(gpm2_mode29_bytes4de820(&in,&out)==1&&out.events[1].helper==0x4d85a0&&out.events[1].args[0]==0x66&&out.events[1].args[1]==0x55);
 CHECK(gpm2_mode29_values4d7af0(&in,&out)==1&&out.events[1].args[0]==0x333&&out.events[1].args[1]==0x444);
 CHECK(gpm2_load_radgfx477e70(&in,&out)==1&&out.events[0].helper==0x403340&&out.events[0].args[0]==0x717e7c&&out.events[0].args[2]==5000&&out.events[1].helper==0x477ea0);
 in.arg[0]=1;in.arg[1]=2;in.arg[2]=3;in.arg[3]=4;CHECK(gpm2_paired_draw473050(&in,&out)==1&&out.events[0].helper==0x473090&&out.events[0].args[0]==1&&out.events[0].args[1]==2&&out.events[0].args[2]==0&&out.events[0].args[3]==4&&out.events[1].helper==0x472f60&&out.events[1].args[0]==3&&out.events[1].args[1]==4);
 memset(t,0,0x100);in.arg[0]=2;CHECK(gpm2_name_copy44f4a0(&in,&out)==1&&strcmp((char *)t+2*0x32,"adam")==0&&out.events[0].helper==0x44eb90&&out.events[0].args[0]==2);
 CHECK(gpm2_qualdlog_draw494050(&in,&out)==1&&out.events[0].helper==0x411d80&&out.events[0].args[0]==0x718938&&out.events[0].args[1]==0x34&&out.events[1].helper==0x406de0&&out.events[1].args[0]==0x661140&&out.events[1].args[4]==0xdc);
 src[5*0x280+7]=0x9a;in.arg[0]=7;in.arg[1]=5;CHECK(gpm2_copy_framebuffer_pixel49d810(&in,&out)==1&&dst[5*0x280+7]==0x9a);
 memset(t,0,0x200);in.count_71760c=3;in.arg[0]=1;in.arg[1]=2;in.arg[2]=3;in.arg[3]=4;in.arg[4]=5;in.arg[5]=66;
 CHECK(gpm2_button_kind9_44e980(&in,&out)==1&&out.events[0].helper==0x44e800&&*(uint32_t *)(t+2*0x40)==9);
 CHECK(gpm2_button_payload44e7c0(&in,&out)==1&&*(uint32_t *)(t+2*0x40+0x18)==66);
 CHECK(gpm2_button_kind11_44e780(&in,&out)==1&&out.events[0].helper==0x44e7c0&&*(uint32_t *)(t+2*0x40)==0xb);
 CHECK(gpm2_button_kind10_44e9c0(&in,&out)==1&&*(uint32_t *)(t+2*0x40)==10&&out.final_flags==0x12);
}

static void test_wave344_pure_mixed_accessors(void){
 static uint8_t t[0x50000];static uint8_t t2[0x50000];gpm2_wave344_in_t in;uint32_t base;
 memset(&in,0,sizeof(in));memset(t,0,sizeof(t));memset(t2,0,sizeof(t2));in.table=t;in.table2=t2;in.table_capacity=sizeof(t);in.table2_capacity=sizeof(t2);
 in.index_69eb24=2;*(int16_t *)(t+4)=1;t2[0x94]=4;in.arg1=50;CHECK(gpm2_nested_scaled_value4568d0(&in)==2);
 base=0xe78;*(uint32_t *)(t+base)=10;*(uint32_t *)(t+base+4)=2;*(uint32_t *)(t+base+8)=9;*(uint32_t *)(t+base+12)=3;in.arg1=1;CHECK(gpm2_table_quotient_sum474e70(&in)==8);
 base=in.arg1*0x1b0+in.arg2*0x90;*(int16_t *)(t+base)=100;in.base_69cefa=50;CHECK(gpm2_table_scaled_offset4e26c0(&in)==60);CHECK(gpm2_table_scaled_threshold4e2c60(&in)==1);*(int16_t *)(t+base)=90;CHECK(gpm2_table_scaled_threshold4e2c60(&in)==0);
 in.arg1=0;CHECK(gpm2_empty_delay53a1d0(&in)==0);in.arg1=5;CHECK(gpm2_empty_delay53a1d0(&in)==5&&gpm2_empty_delay53da80(&in)==5);
 t[0x70]=0x44;t[0x71]=0x33;t[0x72]=0x22;t[0x73]=0x11;CHECK(gpm2_endian_bytes53b940(&in)==0x11223344);
 memset(t,0,sizeof(t));in.arg1=1;base=0x62;*(int16_t *)(t+base)=10;in.byte_66dc37=1;in.word_645d02=5;in.arg2=4;CHECK(gpm2_conditional_word_subtract45c000(&in)==1&&*(int16_t *)(t+base)==6);in.arg2=20;CHECK(gpm2_conditional_word_subtract45c000(&in)==0&&*(int16_t *)(t+base)==6);in.word_645d02=4;CHECK(gpm2_conditional_word_subtract45c000(&in)==1&&*(int16_t *)(t+base)==6);
 in.arg1=-100;in.rand_result=3000;CHECK(gpm2_randomized_low_bound427750(&in)==52);in.arg1=0;CHECK(gpm2_randomized_low_bound427750(&in)==49);
 memset(t,0,sizeof(t));in.arg1=1;in.arg2=2;base=0xe78+2*0x18;*(int16_t *)(t+base)=3;*(int16_t *)(t+base+2)=5;*(int16_t *)(t+base+4)=10;*(int16_t *)(t+base+6)=-2;CHECK(gpm2_variable_subtract_sum476ab0(&in)==87);
 memset(t,0,sizeof(t));in.arg1=5;in.arg2=7;t[0x34+2*0xe78]=7;CHECK(gpm2_scan_table41d4d0(&in)==2);in.arg2=8;CHECK(gpm2_scan_table41d4d0(&in)==0xe);
 memset(t,0,sizeof(t));in.limit_71760c=3;*(int32_t *)(t+0x40)=2;in.arg1=2;CHECK(gpm2_scan_dword_table44ff50(&in)==1);in.arg1=9;CHECK(gpm2_scan_dword_table44ff50(&in)==-1);
 memset(t,0,sizeof(t));t[0]=7;t[6]=1;t[0xe78]=7;t[0xe78+6]=2;t[2*0xe78]=8;in.arg1=7;CHECK(gpm2_count_type_filter452350(&in)==1);
 memset(t,0xaa,0x12000);in.arg1=0;CHECK(gpm2_table_ratios_reset4724d0(&in)==1);CHECK(*(uint32_t *)t==0&&*(uint32_t *)(t+4)==0&&*(uint32_t *)(t+8)==0&&*(uint32_t *)(t+12)==1&&*(uint32_t *)(t+0x10)==1&&*(uint32_t *)(t+0x14)==1&&*(uint32_t *)(t+12*0xe78+0x14)==1);
 memset(t,0,sizeof(t));t[2*0xe78]=5;CHECK(gpm2_scan_type5_4cf360(&in)==2);t[2*0xe78]=0;CHECK(gpm2_scan_type5_4cf360(&in)==-1);
}

static void test_wave343_state_loops(void){
 static uint8_t t[0x50000];static uint8_t t2[0x50000];static uint8_t rec[0x3800];static uint8_t srcbuf[2048];static uint8_t dstbuf[2048];static uint8_t newrec[0xf0];
 gpm2_wave343_in_t in;gpm2_wave343_out_t out;int32_t i;int32_t x;
 memset(&in,0,sizeof(in));memset(rec,0,sizeof(rec));memset(newrec,0x5a,sizeof(newrec));*(int16_t *)(rec+0x3660)=1;in.record=rec;in.new_record=newrec;in.record_capacity=sizeof(rec);
 CHECK(gpm2_record240_append4e77e0(&in,&out)==1);CHECK(out.result==1&&out.bytes_copied==0xf0&&memcmp(rec+0xf0,newrec,0xf0)==0&&*(int16_t *)(rec+0x3660)==2);*(int16_t *)(rec+0x3660)=0x3a;CHECK(gpm2_record240_append4e77e0(&in,&out)==0);
 memset(t,0xaa,4*0x46+1);in.table=t;in.table_capacity=sizeof(t);CHECK(gpm2_clear4_records536d70(&in,&out)==1);for(i=0;i<4;i++)CHECK(t[i*0x46]==0&&*(uint32_t *)(t+i*0x46+0x14)==0&&t[i*0x46+0x18]==0);
 memset(srcbuf,0,sizeof(srcbuf));memset(dstbuf,0,sizeof(dstbuf));srcbuf[0]=7;srcbuf[16+3]=9;in.source=srcbuf;in.dest=dstbuf;CHECK(gpm2_expand_bytes4d1fa0(&in,&out)==1);CHECK(*(uint32_t *)dstbuf==7&&*(uint32_t *)(dstbuf+0x68+3*4)==9);
 x=1;in.allocation=&x;CHECK(gpm2_free_alt_allocation4a3cf0(&in,&out)==1);CHECK(out.event_count==1&&out.events[0].helper==0x539b94&&out.final_allocation_66e538==0);in.allocation=0;CHECK(gpm2_free_alt_allocation4a3cf0(&in,&out)==1&&out.event_count==0);
 in.dword_66d108=1;in.timer_67d824=0x777;CHECK(gpm2_timer_state_cleanup4a3e30(&in,&out)==1);CHECK(out.final_66d108==0&&out.final_timer_67d824==0&&out.events[0].helper==0x720884);in.dword_66d108=0;CHECK(gpm2_timer_state_cleanup4a3e30(&in,&out)==1&&out.event_count==0&&out.final_timer_67d824==0x777);
 memset(t,0,sizeof(t));memset(t2,0,sizeof(t2));*(uint32_t *)(t+0x80)=2;*(uint32_t *)(t2+0x80)=4;in.table=t;in.table2=t2;in.table_capacity=sizeof(t);in.table2_capacity=sizeof(t2);in.arg1=2;in.byte_6e8ef0=11;CHECK(gpm2_conditional_flag_set450010(&in,&out)==1&&*(uint32_t *)(t+0x80)==3&&*(uint32_t *)(t2+0x80)==4);in.byte_6e8ef0=10;CHECK(gpm2_conditional_flag_set450010(&in,&out)==1&&*(uint32_t *)(t2+0x80)==5);in.arg1=-1;CHECK(gpm2_conditional_flag_set450010(&in,&out)==1&&*(uint32_t *)(t2+0x80)==5);
 in.byte_690a04=1;CHECK(gpm2_state_reset450a70(&in,&out)==1);for(i=0;i<5;i++)CHECK(out.final_values[i]==0xffffffff);CHECK(out.final_values[5]==0);
 memset(t,0,sizeof(t));*(uint16_t *)(t+0x502)=0x1234;*(uint16_t *)(t+0x26*0x606+0x502)=0x5678;in.byte_6b1fac=0x11;in.byte_6b1ca2=0x22;CHECK(gpm2_car_words_copy487020(&in,&out)==1);CHECK(*(uint16_t *)(t+0xc)==0x1234&&*(uint16_t *)(t+0x26*0x606+0xc)==0x5678&&out.final_645dda==0x11&&out.final_638ba7==0x22);
 in.byte_66d3b6=1;in.byte_645fca=1;CHECK(gpm2_conditional_nine_or_six487130(&in,&out)==9);in.byte_645fca=2;CHECK(gpm2_conditional_nine_or_six487130(&in,&out)==6);
 memset(t,0,sizeof(t));memset(t2,0,sizeof(t2));in.arg1=1;t[0xae]=3;t2[3*0xe78]=1;CHECK(gpm2_nested_table_predicate42b2c0(&in,&out)==0);t2[3*0xe78]=2;CHECK(gpm2_nested_table_predicate42b2c0(&in,&out)==1);t[0xae]=13;CHECK(gpm2_nested_table_predicate42b2c0(&in,&out)==1);
 memset(t,0,64);in.limit_66d3b4=6;in.arg1=5;in.arg2=7;*(int16_t *)(t+4)=5;*(int16_t *)(t+6)=7;CHECK(gpm2_pair_scan49d7a0(&in,&out)==2);in.arg2=8;CHECK(gpm2_pair_scan49d7a0(&in,&out)==6);
}

static void test_wave342_pure_state_helpers(void){
 static uint8_t t[0x40000];gpm2_wave342_in_t in;gpm2_wave342_out_t out;uint32_t base;int32_t i;
 memset(&in,0,sizeof(in));memset(t,0,sizeof(t));in.table=t;in.table_capacity=sizeof(t);
 in.arg1=1;t[2*0xe78]=1;CHECK(gpm2_next_type1_4449a0(&in,&out)==1&&out.result==2);memset(t,0,4*0xe78);CHECK(gpm2_next_type1_4449a0(&in,&out)==1&&out.result==0);
 memset(t,0,0x1000);in.arg1=1;base=0x62;t[base]=3;t[base+1]=4;t[base+2]=1;CHECK(gpm2_stride62_value4a76f0(&in)==20000);t[base+2]=0;CHECK(gpm2_stride62_value4a76f0(&in)==12000);
 memset(t,0,0x40000);t[2*0xe78]=7;in.arg1=7;CHECK(gpm2_dead_type_scan4c3bb0(&in,&out)==1&&out.scan_count==2);in.arg1=8;CHECK(gpm2_dead_type_scan4c3bb0(&in,&out)==1&&out.scan_count==13);
 in.arg1=0;in.byte_645fca=2;CHECK(gpm2_conditional_increment4d1d60(&in)==1);in.arg1=1;CHECK(gpm2_conditional_increment4d1d60(&in)==1);in.byte_645fca=1;in.arg1=0;CHECK(gpm2_conditional_increment4d1d60(&in)==0);
 in.byte_6ac4d1=10;in.dword_645fca=2;CHECK(gpm2_base_plus_five4e2bd0(&in)==15);in.dword_645fca=1;CHECK(gpm2_base_plus_five4e2bd0(&in)==10);
 memset(t,0,0x40000);in.arg1=1;in.arg2=2;base=0xe78+2;for(i=0;i<26;i++)t[base+i*6]=1;CHECK(gpm2_subtract26_offset407cc0(&in)==74);
 for(i=0;i<19;i++)t[0xe78+i]=2;CHECK(gpm2_subtract19_461fe0(&in)==62);
 for(i=0;i<26;i++)t[0xe78+i*6]=1;CHECK(gpm2_subtract26_47f2a0(&in)==74);
 memset(t,1,0x27*0x606+0x596);CHECK(gpm2_car_words_reset489770(&in)==1);CHECK(*(uint16_t *)(t+0x57c)==0xffff&&*(uint16_t *)(t+0x588)==0xffff&&*(uint16_t *)(t+0x594)==0xffff&&*(uint16_t *)(t+0x26*0x606+0x594)==0xffff);
 CHECK(gpm2_empty_nested_loops4d2020()==1);
 memset(t,0xaa,0x400);CHECK(gpm2_records_default4e54c0(&in,&out)==1);CHECK(*(uint16_t *)(t+0x2a)==0xff&&*(uint16_t *)(t+0x2c)==0&&*(uint16_t *)(t+0x2e)==0&&t[0x3a]==0&&*(uint16_t *)(t+0x3c0)==0);CHECK(*(uint16_t *)(t+15*0x3c+0x2a)==0xff);
 in.byte_6ac4d1=80;in.dword_645fca=2;CHECK(gpm2_clamped_mode_value4e2c10(&in)==0x57);in.byte_6ac4d1=10;CHECK(gpm2_clamped_mode_value4e2c10(&in)==22);in.dword_645fca=1;CHECK(gpm2_clamped_mode_value4e2c10(&in)==17);
 CHECK(gpm2_membership_low4c3a00(0)==1&&gpm2_membership_low4c3a00(8)==1&&gpm2_membership_low4c3a00(3)==0);CHECK(gpm2_membership_high4ce4c0(8)==0&&gpm2_membership_high4ce4c0(0x10)==0&&gpm2_membership_high4ce4c0(9)==0&&gpm2_membership_high4ce4c0(7)==1);
}

static void test_wave341_pure_loops(void){
 static uint8_t t[0x40000];gpm2_wave341_in_t in;uint32_t base;int32_t i;
 memset(&in,0,sizeof(in));memset(t,0,sizeof(t));in.table=t;in.table_capacity=sizeof(t);
 t[0]=1;t[0xe78]=2;t[2*0xe78]=0;t[3*0xe78]=2;
 CHECK(gpm2_count_type1_4ab610(&in)==1);CHECK(gpm2_count_type2_4ab680(&in)==2);CHECK(gpm2_count_not_type2_4ab6f0(&in)==11);CHECK(gpm2_count_type0_4ab760(&in)==10);
 in.arg1=1;base=0xe78;t[base]=2;t[base+1]=0;t[base+2]=2;t[base+3]=1;t[base+4]=0;t[base+5]=2;CHECK(gpm2_count6_type2_4617c0(&in)==3&&gpm2_count6_type0_461830(&in)==2);
 memset(t,0,0x4e*0xae);t[0]=1;t[0xae]=2;t[2*0xae]=3;CHECK(gpm2_count_nonzero_stride_41a890(&in)==3);
 memset(t,0,0x40000);for(i=0;i<3;i++){*(int16_t *)(t+i*0x1a)=(int16_t)(i==1?6:5);*(uint32_t *)(t+i*0x1a+2)=(uint32_t)((i+1)*10);}in.arg1=5;CHECK(gpm2_sum_matching_word_47bae0(&in)==40);
 memset(t,0,sizeof(t));in.arg1=1;base=0xe78;for(i=0;i<20;i++)*(uint32_t *)(t+0x2f4+base+i*4)=(uint32_t)(i+1);t[0x2e0+base+2]=1;CHECK(gpm2_sum_zero_flags_47df70(&in)==207);
 memset(t,0xff,0x2000);for(i=0;i<30;i++)*(uint32_t *)(t+0x20e+base+i*4)=2;t[0x1f0+base]=0;t[0x1f0+base+1]=1;CHECK(gpm2_sum_active_entries_47e000(&in)==4);
}

static void test_wave340_pure_accessors(void){
 static uint8_t table[0x40000];static uint8_t frame[0x47b80];static uint8_t back[0x47b80];static uint8_t dest[64];static uint8_t src[64];
 gpm2_wave340_in_t in;gpm2_wave340_out_t out;uint32_t off;
 memset(&in,0,sizeof(in));memset(table,0,sizeof(table));in.table=table;in.table_capacity=sizeof(table);
 in.arg1=2;in.arg2=3;off=2*0xe78+3;table[off]=4;CHECK(gpm2_table69f339_below5_417310(&in,&out)==1&&out.result==1);table[off]=5;CHECK(gpm2_table69f339_below5_417310(&in,&out)==1&&out.result==0);
 off=2*0xe78;table[off]=7;in.arg2=7;CHECK(gpm2_table69eb35_equals4522f0(&in,&out)==1&&out.result==1);in.arg2=8;CHECK(gpm2_table69eb35_equals4522f0(&in,&out)==1&&out.result==0);
 in.arg1=1;in.arg2=2;off=in.arg1*0x1b0+in.arg2*0x90;*(int16_t *)(table+off)=700;CHECK(gpm2_table6b47f4_scaled46d020(&in,&out)==1&&out.result==32);
 off=2*0x606+0x5a0;table[off]=0x55;in.arg1=2;CHECK(gpm2_car_table_read522490(&in)==0x55);
 memset(frame,0,sizeof(frame));memset(back,0x5a,sizeof(back));in.framebuffer=frame;in.background=back;CHECK(gpm2_framebuffer_from_background412760(&in,&out)==1);CHECK(out.bytes_copied==0x47b80&&frame[0]==0x5a&&frame[sizeof(frame)-1]==0x5a);
 in.arg1=1;in.arg2=2;in.text="abc";off=in.arg1*0xe78+in.arg2*0x42;CHECK(gpm2_table_name_copy46ec70(&in,&out)==1);CHECK(memcmp(table+off,"abc",4)==0&&out.bytes_copied==4);
 table[off]=9;in.arg1=2;in.arg2=1;in.arg3=3;off=2*0xe78+1+3*3;table[off]=9;CHECK(gpm2_table69f978_clear46edc0(&in,&out)==1&&table[off]==0);
 in.arg1=2;in.arg2=0x5c;off=2*0xe78;CHECK(gpm2_table69f977_write46ef20(&in,&out)==1&&table[off]==0x5c);
 memset(dest,0,sizeof(dest));memset(src,0x33,sizeof(src));in.dest=dest;in.source=src;in.copy_size=17;CHECK(gpm2_copy_to5ca010_4cb710(&in,&out)==1&&out.bytes_copied==17&&dest[0]==0x33&&dest[16]==0x33&&dest[17]==0);
 memset(dest,0,sizeof(dest));CHECK(gpm2_copy_to5c94e0_4cb730(&in,&out)==1&&dest[16]==0x33);
}

static void test_wave339_table_accessors(void){
 static uint8_t table[0x40000];gpm2_wave339_in_t in;uint32_t off;
 memset(&in,0,sizeof(in));in.table=table;in.table_capacity=sizeof(table);in.left_value=9;in.right_value=4;
 CHECK(gpm2_compare_offset4_4e2610(&in)==5);CHECK(gpm2_noop4e83e0()==1&&gpm2_noop4d6ed0()==1&&gpm2_noop47d490()==1);CHECK(gpm2_equals_two49d370(2)==1&&gpm2_equals_two49d370(3)==0);
 in.arg1=2;off=2*0xe78;table[off]=0x42;CHECK(gpm2_table69f977_read46eef0(&in)==0x42);
 in.arg1=2;in.arg2=1;in.arg3=3;off=in.arg1*0xe78+in.arg2+in.arg3*3;table[off]=0x43;CHECK(gpm2_table69f978_read46ee70(&in)==0x43);
 in.arg1=1;in.arg2=7;off=in.arg1*0xe78;*(int32_t *)(table+off)=7;CHECK(gpm2_table69f136_limit4c1760(&in)==1);in.arg2=8;CHECK(gpm2_table69f136_limit4c1760(&in)==0);
 in.arg1=2;in.arg2=3;off=in.arg1*0xe78+(in.arg2+4)*0x34;table[off]=0x44;CHECK(gpm2_table69ef14_read42ae40(&in)==0x44);
 in.arg1=1;in.arg2=2;in.base_value=50;off=in.arg1*0x1b0+in.arg2*0x90;*(int16_t *)(table+off)=151;CHECK(gpm2_table6b47f4_threshold4e2710(&in)==1);*(int16_t *)(table+off)=150;CHECK(gpm2_table6b47f4_threshold4e2710(&in)==0);
}

static void test_wave338_small_chains_frontier(void){
 static uint8_t framebuffer[0x1000];static uint8_t background[0x1000];static uint8_t record[1024];static uint8_t newrec[0x1a];
 gpm2_wave338_in_t in;gpm2_wave338_out_t out;uint32_t rect[4]={1,2,3,4};int32_t i;
 memset(&in,0,sizeof(in));
 for(i=0;i<0x1000;i++){framebuffer[i]=0;background[i]=(uint8_t)i;}
 in.framebuffer=framebuffer;in.background=background;in.copy_capacity=sizeof(framebuffer);in.row_start=1;in.row_end=3;
 CHECK(gpm2_framebuffer_rows_copy407ee0(&in,&out)==1);CHECK(out.bytes_copied==0x500&&framebuffer[0x280]==0x80&&framebuffer[0x77f]==0x7f&&framebuffer[0x27f]==0&&out.events[0].helper==0x539be2);
 CHECK(gpm2_ui_shutdown_chain530fa0(&out)==1);CHECK(out.event_count==3&&out.events[0].helper==0x4aa220&&out.events[1].helper==0x4aae80&&out.events[2].helper==0x44d6a0&&out.events[2].args[2]==0x280&&out.events[2].args[3]==0x1cc);
 in.rect=rect;in.draw_source=0x1234;in.draw_flags=0x20;CHECK(gpm2_ui_rect_draw4129e0(&in,&out)==1);CHECK(out.rect_6b7600[0]==1&&out.rect_6b7600[3]==4&&out.event_count==1&&out.events[0].helper==0x411de0&&out.events[0].args[0]==0x1234&&out.events[0].args[3]==0x280&&out.events[0].args[4]==0x1cc&&out.events[0].args[5]==0x220);
 in.alloc_cars=0xaaaa;in.alloc_framebuffer=0xbbbb;CHECK(gpm2_ui_allocations_reset4a7780(&in,&out)==1);CHECK(out.event_count==4&&out.events[0].helper==0x4a3d20&&out.events[1].helper==0x4a3cf0&&out.events[2].helper==0x539c66&&out.events[2].args[0]==0x27&&out.events[2].args[1]==0x606&&out.events[3].args[0]==1&&out.events[3].args[1]==0x47b80);CHECK(out.final_alloc_638ba8==0xaaaa&&out.final_alloc_66e53c==0xaaaa&&out.final_alloc_67d820==0xbbbb&&out.final_alloc_66e538==0xbbbb);
 in.mode_715078=1;in.mode_717610=7;in.dispatch_695f04=0x465a70;CHECK(gpm2_ui_mode_close44fa20(&in,&out)==1);CHECK(out.event_count==2&&out.events[0].helper==0x44eb90&&out.events[0].args[0]==7&&out.events[1].helper==0x465a70&&out.final_mode_717610==9999&&out.final_mode_715078==0);
 in.mode_717610=9999;CHECK(gpm2_ui_mode_close44fa20(&in,&out)==1);CHECK(out.event_count==0&&out.final_mode_717610==9999&&out.final_mode_715078==0);
 in.main_window_6e932c=0xabc;in.byte_6e8ef0=9;in.dispatch_695f04=0x1111;in.dispatch_6be6f4=0x2222;CHECK(gpm2_timer_dispatch4505d0(&in,&out)==1);CHECK(out.event_count==2&&out.events[0].helper==0x720880&&out.events[0].args[0]==0xabc&&out.events[0].args[1]==10&&out.events[0].args[2]==500&&out.events[1].helper==0x1111);
 in.byte_6e8ef0=10;CHECK(gpm2_timer_dispatch4505d0(&in,&out)==1);CHECK(out.events[1].helper==0x2222);
 in.data_buffer_6e8ed0=0x6000;in.data_buffer_6be738=0x7000;in.word_645d00=-3;CHECK(gpm2_dumgame_setup52aa10(&in,&out)==1);CHECK(out.event_count==4&&out.events[0].helper==0x50ac70&&out.events[1].helper==0x4f8bf0&&out.events[2].helper==0x411d80&&out.events[2].args[0]==0x71c548&&out.events[2].args[1]==4&&out.events[3].helper==0x52aa70&&out.events[3].args[0]==0xfffffffd);CHECK(out.final_67db2a==0&&out.final_69c994==0xfffffffd&&out.intermediate_6dc704==0x6000&&out.final_6dc704==0x7000);
 memset(record,0,sizeof(record));memset(newrec,0x5a,sizeof(newrec));*(int16_t *)(record+0x30c)=2;in.record=record;in.new_record=newrec;CHECK(gpm2_record26_append522d30(&in,&out)==1);CHECK(out.result==1&&memcmp(record+2*0x1a,newrec,0x1a)==0&&*(int16_t *)(record+0x30c)==3);
 *(int16_t *)(record+0x30c)=30;CHECK(gpm2_record26_append522d30(&in,&out)==0);CHECK(out.result==0&&*(int16_t *)(record+0x30c)==30);
}

static void test_wave337_exported_small_frontier(void){
 static uint32_t source[11];static uint32_t table[33];
 gpm2_wave337_in_t in;gpm2_wave337_out_t out;int32_t i;
 memset(&in,0,sizeof(in));in.main_window_6e932c=0xabc;
 CHECK(gpm2_ui_timer_pair_close450620(&in,&out)==1);CHECK(out.event_count==2&&out.events[0].helper==0x720884&&out.events[0].args[0]==0xabc&&out.events[0].args[1]==10&&out.events[1].args[1]==0xb);
 in.dword_717610=1;CHECK(gpm2_conditional_shutdown_chain4aae50(&in,&out)==1);CHECK(out.event_count==3&&out.events[0].helper==0x4aae80&&out.events[1].helper==0x526e60&&out.events[2].helper==0x50b100);
 in.dword_717610=0;CHECK(gpm2_conditional_shutdown_chain4aae50(&in,&out)==1);CHECK(out.event_count==0);
 CHECK(gpm2_cfgmain_screen_draw444d80(&out)==1);CHECK(out.event_count==1&&out.events[0].helper==0x411de0&&out.events[0].args[0]==0x717298&&out.events[0].args[3]==0x280&&out.events[0].args[4]==0x1cc&&out.events[0].args[5]==0x14);
 in.loader_result=0;CHECK(gpm2_records_load_or_default4e5490(&in,&out)==1);CHECK(out.event_count==2&&out.events[0].helper==0x403340&&out.events[0].args[0]==0x71abc8&&out.events[0].args[1]==0x5be7c0&&out.events[0].args[2]==0x3c2&&out.events[1].helper==0x4e54c0);
 in.loader_result=1;CHECK(gpm2_records_load_or_default4e5490(&in,&out)==1);CHECK(out.event_count==1);
 in.byte_5ca098=0x55;CHECK(gpm2_state_reset_chain4c3dc0(&in,&out)==1);CHECK(out.final_byte_5ca008==0x55&&out.final_dword_5ca098==0&&out.final_byte_5ca094==0xff&&out.event_count==2&&out.events[0].helper==0x50ab30&&out.events[1].helper==0x4c3df0);
 in.mode_715078=0x20;in.dispatch_695f04=0x465a70;CHECK(gpm2_dispatch_mode32_reset465a70(&in,&out)==1);CHECK(out.final_717610==8&&out.final_mode_715078==0&&out.event_count==1&&out.events[0].helper==in.dispatch_695f04);
 in.mode_715078=0x21;CHECK(gpm2_dispatch_mode32_reset465a70(&in,&out)==1);CHECK(out.event_count==0&&out.final_mode_715078==0x21);
 in.data_buffer_6e8ed0=0x6000;CHECK(gpm2_chasbutt_load4d0100(&in,&out)==1);CHECK(out.final_6dc704==0x6000&&out.event_count==2&&out.events[0].helper==0x403340&&out.events[0].args[0]==0x7199e0&&out.events[0].args[1]==0x6000&&out.events[0].args[2]==0x2940&&out.events[1].helper==0x4d0300);
 for(i=0;i<11;i++)source[i]=(uint32_t)(0x100+i);memset(table,0,sizeof(table));in.index_5ca008=2;in.dword_5ca098=9;in.copy_source=source;in.copy_table=table;in.copy_table_capacity=sizeof(table);CHECK(gpm2_record44_copy4cbc60(&in,&out)==1);CHECK(out.copied_dwords==11&&table[22]==0x100&&table[32]==0x10a&&out.final_dword_5ca098==10&&out.final_byte_5ca008==3);
 i=7;in.allocation_66e53c=&i;CHECK(gpm2_allocation_free4a3d20(&in,&out)==1);CHECK(out.event_count==1&&out.events[0].helper==0x539b94&&out.events[0].args[0]==(uint32_t)(uintptr_t)&i&&out.final_allocation_66e53c==0&&out.final_638ba8==0);
 in.allocation_66e53c=0;CHECK(gpm2_allocation_free4a3d20(&in,&out)==1);CHECK(out.event_count==0);
 in.index1=2;in.index2=3;CHECK(gpm2_table_cell_address42aef0(&in,&out)==2*0xe78+(3+4)*0x34);CHECK(out.result_offset==2*0xe78+(3+4)*0x34);
}

static void test_wave336_ui_small_frontier(void){
 static uint8_t frame[0x47b80];static uint8_t background[0x47b80];static uint8_t third[0x47b80];
 gpm2_ui_wave336_in_t in;gpm2_ui_wave336_out_t out;
 memset(&in,0,sizeof(in));
 CHECK(gpm2_ui_callback411780(&in,&out)==1);CHECK(out.event_count==4&&out.events[0].helper==0x4119f0&&out.events[1].helper==0x50ab30&&out.events[2].helper==0x509e50&&out.events[2].args[0]==0x7f00&&out.events[3].helper==0x4117b0);
 in.main_window_6e932c=0xabc;CHECK(gpm2_ui_callback411980(&in,&out)==1);CHECK(out.event_count==3&&out.events[0].helper==0x4119f0&&out.events[1].helper==0x504cf0&&out.events[2].helper==0x72087c&&out.events[2].args[0]==0xabc);
 in.palette_probe_result=1;CHECK(gpm2_ui_callback4119b0(&in,&out)==1);CHECK(out.event_count==5&&out.events[0].helper==0x4119f0&&out.events[1].helper==0x4112e0&&out.events[2].helper==0x4a2100&&out.events[2].args[0]==0x407550&&out.events[3].helper==0x504cf0&&out.events[4].helper==0x43b8a0);
 in.palette_probe_result=0;CHECK(gpm2_ui_callback4119b0(&in,&out)==1);CHECK(out.event_count==4&&out.events[2].helper==0x504cf0&&out.events[3].helper==0x43b8a0);
 in.dword_7153f4=7;in.timer_7153f8=0x777;in.killtimer_result=1;CHECK(gpm2_ui_timer_cleanup4119f0(&in,&out)==1);CHECK(out.final_7153f4==0&&out.final_timer_7153f8==0&&out.event_count==1&&out.events[0].helper==0x720884&&out.events[0].args[0]==0&&out.events[0].args[1]==0x777);
 in.killtimer_result=0;CHECK(gpm2_ui_timer_cleanup4119f0(&in,&out)==1);CHECK(out.final_timer_7153f8==0x777);
 CHECK(gpm2_ui_callback411b50(&in,&out)==1);CHECK(out.event_count==4&&out.events[0].helper==0x4119f0&&out.events[1].helper==0x509e50&&out.events[1].args[0]==0x7f00&&out.events[2].helper==0x50ab30&&out.events[3].helper==0x411ac0);
 CHECK(gpm2_ui_mtcstrip_load411cd0(&out)==1);CHECK(out.event_count==1&&out.events[0].helper==0x403340&&out.events[0].args[0]==0x715c34&&out.events[0].args[1]==0x6b7610&&out.events[0].args[2]==0x1f40);
 in.framebuffer_58aa10=0xfeed;CHECK(gpm2_ui_mtcstrip_draw411d00(&in,&out)==1);CHECK(out.event_count==1&&out.events[0].helper==0x412380&&out.events[0].args[0]==0xfeed&&out.events[0].args[1]==0x6b7690&&out.events[0].args[2]==0&&out.events[0].args[3]==0x280&&out.events[0].args[4]==0x15&&out.events[0].args[5]==0);
 in.base_text_6dadf0="base:";in.arg1_text="x";in.arg1=0x1234;in.arg2=0x20;CHECK(gpm2_ui_text_prepare411d30(&in,&out)==1);CHECK(strcmp(out.concatenated,"base:x")==0&&out.event_count==3&&out.events[0].helper==0x539b8e&&out.events[1].helper==0x539bac&&out.events[2].helper==0x411d80&&out.events[2].args[0]==0x1234&&out.events[2].args[1]==0x20);
 memset(frame,0x5a,sizeof(frame));memset(background,0,sizeof(background));memset(third,0,sizeof(third));in.framebuffer_6dd4f4=frame;in.background_6b75f0=background;in.buffer_67d820=third;in.copy_capacity=sizeof(frame);
 CHECK(gpm2_ui_framebuffer_to_background4126e0(&in,&out)==1);CHECK(out.event_count==1&&out.events[0].helper==0x539be2&&out.events[0].args[2]==0x47b80&&out.bytes_copied==0x47b80&&background[0]==0x5a&&background[sizeof(background)-1]==0x5a);
 CHECK(gpm2_ui_framebuffer_to_buffer412720(&in,&out)==1);CHECK(out.bytes_copied==0x47b80&&third[0]==0x5a&&third[sizeof(third)-1]==0x5a);
}

static void test_wave335_small_frontier(void){
 static uint8_t framebuffer[0x47b80];
 uint8_t cheat_text[32];uint8_t table[4096];uint8_t small[16];char photo[16];
 gpm2_ui_remapfli_in_t ri;gpm2_ui_remapfli_out_t ro;
 gpm2_ui_framebuffer_fill_in_t fi;gpm2_ui_framebuffer_fill_out_t fo;
 gpm2_ui_cheat_mode_text_in_t ci;gpm2_ui_cheat_mode_text_out_t co;
 gpm2_ui_conditional_mode_dispatch_in_t di;gpm2_ui_conditional_mode_dispatch_out_t dout;
 gpm2_ui_photo_filename_in_t pi;gpm2_ui_photo_filename_out_t po;
 gpm2_ui_mode0_refresh_chain_out_t chain;
 gpm2_word_table_in_t wi;gpm2_word_table_out_t wo;
 memset(&ri,0,sizeof(ri));ri.window_device_context_6dacd0=0x111;ri.wing_memory_context_6f7380=0x222;
 CHECK(gpm2_ui_remapfli_update(1,&ri,&ro)==1);CHECK(ro.helper40fae0_calls==1&&ro.helper40fae0_args[0]==0x715a18&&ro.helper40fae0_args[1]==0);CHECK(ro.wingbitblt_calls==1&&ro.wingbitblt_args[0]==0x111&&ro.wingbitblt_args[3]==0x280&&ro.wingbitblt_args[4]==0x1cc&&ro.wingbitblt_args[5]==0x222);
 memset(&ro,0,sizeof(ro));CHECK(gpm2_ui_remapfli_update(0,&ri,&ro)==1&&ro.wingbitblt_calls==0);
 memset(framebuffer,0xff,sizeof(framebuffer));memset(&fi,0,sizeof(fi));fi.framebuffer_6dd4f4=framebuffer;fi.framebuffer_capacity=sizeof(framebuffer);
 CHECK(gpm2_ui_framebuffer_fill10(&fi,&fo)==1);CHECK(fo.memset_calls==1&&fo.memset_args[0]==(uint32_t)(uintptr_t)framebuffer&&fo.memset_args[1]==0xa&&fo.memset_args[2]==0x47b80&&fo.bytes_written==0x47b80);CHECK(framebuffer[0]==0xa&&framebuffer[sizeof(framebuffer)-1]==0xa);
 memset(cheat_text,0,sizeof(cheat_text));memset(&ci,0,sizeof(ci));ci.cheat_flag_6ba644=1;ci.text_6dd6f4=cheat_text;ci.text_capacity=sizeof(cheat_text);
 CHECK(gpm2_ui_cheat_mode_text_update(&ci,&co)==1);CHECK(strcmp((char*)cheat_text,"Cheat Mode: On")==0&&co.strcpy_calls==1&&co.strcpy_destination==0x6dd6f4&&co.strcpy_source==0x715a44);
 ci.cheat_flag_6ba644=0;memset(cheat_text,0,sizeof(cheat_text));memset(&co,0,sizeof(co));CHECK(gpm2_ui_cheat_mode_text_update(&ci,&co)==1);CHECK(strcmp((char*)cheat_text,"Cheat Mode: Off")==0&&co.strcpy_source==0x715a54);
 memset(&di,0,sizeof(di));di.dword_717610=1;di.word_645d02=10;CHECK(gpm2_ui_conditional_mode_dispatch(&di,&dout)==1&&dout.helper4c3df0_calls==1&&dout.helper4cf1e0_calls==0);
 di.word_645d02=9;memset(&dout,0,sizeof(dout));CHECK(gpm2_ui_conditional_mode_dispatch(&di,&dout)==1&&dout.helper4c3df0_calls==0&&dout.helper4cf1e0_calls==1);
 di.dword_717610=0;memset(&dout,0,sizeof(dout));CHECK(gpm2_ui_conditional_mode_dispatch(&di,&dout)==1&&dout.helper4c3df0_calls==0&&dout.helper4cf1e0_calls==0);
 memset(photo,0,sizeof(photo));memset(&pi,0,sizeof(pi));pi.word_6dc7e0=3;pi.helper4108b0_result=2;pi.dest=photo;pi.dest_capacity=sizeof(photo);
 CHECK(gpm2_ui_photo_filename_format(&pi,&po)==1);CHECK(po.helper4108b0_calls==1&&po.helper4108b0_arg==3&&po.sprintf_calls==1&&po.sprintf_format==0x715c08&&po.sprintf_value==0x63&&po.result_character==0x63);CHECK(strcmp(photo,"photc.pcx")==0);
 CHECK(gpm2_ui_mode0_refresh_chain(&chain)==1);CHECK(chain.helper406e20_calls==1&&chain.helper406e20_arg==0&&chain.helper523390_calls==1&&chain.helper5270a0_calls==1);
 memset(table,0,sizeof(table));table[0xeb0]=0x34;table[0xeb1]=0x12;memset(&wi,0,sizeof(wi));wi.table=table;wi.table_capacity=sizeof(table);
 CHECK(gpm2_word69f3e0_read(1,2,&wi,&wo)==0x1234);CHECK(wo.byte_offset==0xeb0&&wo.index1==1&&wo.index2==2);
 memset(&wo,0,sizeof(wo));CHECK(gpm2_word69f3e0_write(1,2,0x89abcdefu,&wi,&wo)==0x89abcdefu);CHECK(table[0xeb0]==0xef&&table[0xeb1]==0xcd&&wo.value==0x89abcdefu);
 memset(small,0,sizeof(small));wi.table=small;wi.table_capacity=sizeof(small);memset(&wo,0,sizeof(wo));CHECK(gpm2_word71615a_write(3,0xabcd1234u,&wi,&wo)==0xabcd1234u);CHECK(small[6]==0x34&&small[7]==0x12&&wo.byte_offset==6);
 memset(small,0,sizeof(small));memset(&wo,0,sizeof(wo));CHECK(gpm2_word7161fa_write(2,0x5678u,&wi,&wo)==0x5678u);CHECK(small[4]==0x78&&small[5]==0x56&&wo.byte_offset==4);
}

static void test_wave334_packet_setup(void){
 gpm2_packet_forward_out_t fo;gpm2_packet_setup_in_t in;gpm2_packet_setup_out_t out;gpm2_packet_forward(&fo);CHECK(fo.forward_calls==1);
 in.mode=0;gpm2_packet_setup(&in,&out);CHECK(out.state_writes==3&&out.clear_iterations==4&&out.copy_bytes==24&&out.protocol==7&&out.flags_or2==0&&out.forward_calls==1);
 in.mode=1;gpm2_packet_setup(&in,&out);CHECK(out.protocol==3&&out.flags_or2==1&&out.forward_calls==1);
}

static void test_wave333_player_table(void){
 gpm2_comm_setter_out_t so;gpm2_player_insert_in_t ii;gpm2_player_insert_out_t io;gpm2_player_remove_in_t ri;gpm2_player_remove_out_t ro;
 gpm2_comm_set_all(&so);CHECK(so.writes==3);gpm2_comm_set_first(&so);CHECK(so.writes==1);gpm2_comm_set_second(&so);CHECK(so.writes==1);gpm2_comm_set_third(&so);CHECK(so.writes==1);
 ii.count=4;ii.input_index=2;gpm2_player_insert(&ii,&io);CHECK(io.result==-1&&io.copy_bytes==0);ii.count=2;gpm2_player_insert(&ii,&io);CHECK(io.result==2&&io.copy_bytes==34&&io.selected==2);
 ri.count=2;ri.index=2;ri.selected=1;gpm2_player_remove(&ri,&ro);CHECK(ro.result==-1&&ro.shift_iterations==0);ri.index=0;gpm2_player_remove(&ri,&ro);CHECK(ro.result==0&&ro.shift_iterations==1&&ro.copy_bytes==34&&ro.selected_adjustments==1&&ro.first_byte_writes==1);
 ri.count=4;ri.index=1;ri.selected=1;gpm2_player_remove(&ri,&ro);CHECK(ro.shift_iterations==2&&ro.copy_bytes==68&&ro.selected_adjustments==0&&ro.first_byte_writes==0);
}

static void test_wave332_comm_process(void){
 gpm2_comm_process_in_t pi;gpm2_comm_process_out_t po;gpm2_comm_byte_out_t bo;gpm2_comm_update_in_t ui;gpm2_comm_update_out_t uo;memset(&pi,0,sizeof(pi));
 pi.player_count=4;pi.selected_player=2;pi.enable_mask=1;pi.sound_flag=1;pi.screen_flag=1;gpm2_comm_process(&pi,&po);CHECK(po.format_calls==1&&po.length_calls==1&&po.append_calls==1&&po.window_messages==1&&po.scan_iterations==4&&po.send_calls==2&&po.sound_calls==1&&po.screen_calls==1);
 pi.sound_flag=0;pi.screen_flag=0;pi.enable_mask=0;gpm2_comm_process(&pi,&po);CHECK(po.send_calls==1&&po.sound_calls==0&&po.screen_calls==0);
 gpm2_comm_byte_set(&bo);CHECK(bo.byte_value==1);gpm2_comm_byte_clear(&bo);CHECK(bo.byte_value==0);
 ui.window_exists=0;gpm2_comm_update_window(&ui,&uo);CHECK(uo.update_calls==0&&uo.result==0);ui.window_exists=1;gpm2_comm_update_window(&ui,&uo);CHECK(uo.update_calls==1&&uo.result==1);
}

static void test_wave331_comm_dialog_proc(void){
 gpm2_comm_dialog_in_t in;gpm2_comm_dialog_out_t out;memset(&in,0,sizeof(in));
 in.message=0x110;in.player_count=3;in.selected_player=1;in.flag_mask=0x3f;gpm2_comm_dialog_proc(&in,&out);CHECK(out.center_calls==1&&out.radio_writes==4&&out.text_writes==3&&out.feature_writes==6&&out.speed_writes==2&&out.result==1);
 in.flag_mask=0;gpm2_comm_dialog_proc(&in,&out);CHECK(out.feature_writes==0&&out.speed_writes==2);
 in.message=0xf;gpm2_comm_dialog_proc(&in,&out);CHECK(out.close_reads==1&&out.result_writes==1&&out.result==0);
 in.message=0x111;in.command=0x405;in.player_count=3;in.selected_player=0;gpm2_comm_dialog_proc(&in,&out);CHECK(out.result==0&&out.radio_writes==0);
 in.selected_player=2;gpm2_comm_dialog_proc(&in,&out);CHECK(out.radio_writes==1&&out.result==0);
 in.command=1;in.player_count=3;in.checked_mask=5;in.radio_index=4;gpm2_comm_dialog_proc(&in,&out);CHECK(out.scan_iterations==12&&out.state_writes==8&&out.end_dialogs==1&&out.result==1);
 in.command=2;gpm2_comm_dialog_proc(&in,&out);CHECK(out.scan_iterations==0&&out.end_dialogs==1&&out.result==1);
 in.command=9;gpm2_comm_dialog_proc(&in,&out);CHECK(out.end_dialogs==0&&out.result==0);
 in.message=0x222;gpm2_comm_dialog_proc(&in,&out);CHECK(out.result==0);
}

static void test_wave330_comm_window_proc(void){
 gpm2_comm_window_proc_in_t in;gpm2_comm_window_proc_out_t out;memset(&in,0,sizeof(in));
 in.message=1;gpm2_comm_window_proc(&in,&out);CHECK(out.create_windows==2&&out.helper_calls==1&&out.resource_loads==1&&out.copy_calls==1&&out.measure_calls==1&&out.dc_calls==2&&out.focus_calls==1&&out.result==0);
 in.message=2;gpm2_comm_window_proc(&in,&out);CHECK(out.clear_writes==1&&out.result==0&&out.forward_calls==0);
 in.message=5;in.wparam=0;gpm2_comm_window_proc(&in,&out);CHECK(out.move_calls==3&&out.resource_loads==1&&out.measure_calls==1&&out.dc_calls==2&&out.result==0);
 in.wparam=1;gpm2_comm_window_proc(&in,&out);CHECK(out.forward_calls==1&&out.move_calls==0);
 in.message=0x111;in.command_target_match=1;gpm2_comm_window_proc(&in,&out);CHECK(out.helper_calls==1&&out.forward_calls==1);
 in.command_target_match=0;gpm2_comm_window_proc(&in,&out);CHECK(out.helper_calls==0&&out.forward_calls==1);
 in.message=0x112;in.wparam=1;gpm2_comm_window_proc(&in,&out);CHECK(out.dialog_creates==1&&out.forward_calls==1);
 in.message=0x10;gpm2_comm_window_proc(&in,&out);CHECK(out.update_calls==1&&out.result==0);
 in.message=0xf;gpm2_comm_window_proc(&in,&out);CHECK(out.subclass_calls==2&&out.forward_calls==1);
 in.message=0x222;gpm2_comm_window_proc(&in,&out);CHECK(out.forward_calls==1);
}

static void test_wave329_comm_subclass_proc(void){
 gpm2_comm_subclass_proc_in_t in;gpm2_comm_subclass_proc_out_t out;in.message=0xf;
 gpm2_comm_subclass_proc(&in,&out);CHECK(out.subclass_calls==2&&out.forward_calls==1);
 in.message=1;gpm2_comm_subclass_proc(&in,&out);CHECK(out.subclass_calls==0&&out.forward_calls==1);
 in.message=0x222;gpm2_comm_subclass_proc(&in,&out);CHECK(out.subclass_calls==0&&out.forward_calls==1);
}

static void test_wave328_comm_main_proc(void){
 gpm2_comm_main_proc_in_t in;gpm2_comm_main_proc_out_t out;memset(&in,0,sizeof(in));
 in.message=0x100;in.wparam=0xd;gpm2_comm_main_proc(&in,&out);CHECK(out.key_calls==3&&out.result==0&&out.forward_calls==0);
 in.wparam=9;gpm2_comm_main_proc(&in,&out);CHECK(out.forward_calls==1);
 in.message=0x84;in.notify_result=0x10;gpm2_comm_main_proc(&in,&out);CHECK(out.forward_calls==1&&out.result==0);
 in.notify_result=0x20;gpm2_comm_main_proc(&in,&out);CHECK(out.forward_calls==2);
 in.message=1;gpm2_comm_main_proc(&in,&out);CHECK(out.create_calls==1&&out.gdi_setup_calls==4&&out.copy_calls==1&&out.measure_calls==2&&out.layout_calls==1&&out.center_calls==1&&out.result==0);
 in.message=2;gpm2_comm_main_proc(&in,&out);CHECK(out.clear_writes==1&&out.forward_calls==1);
 in.message=5;in.wparam=0;gpm2_comm_main_proc(&in,&out);CHECK(out.move_calls==1&&out.center_calls==0&&out.window_calls==2&&out.result==0);
 in.wparam=1;gpm2_comm_main_proc(&in,&out);CHECK(out.forward_calls==1);
 in.message=0x111;gpm2_comm_main_proc(&in,&out);CHECK(out.command_calls==1&&out.result==0);
 in.message=0xf;gpm2_comm_main_proc(&in,&out);CHECK(out.cleanup_calls==5&&out.window_calls==3&&out.result==0);
 in.message=0x222;gpm2_comm_main_proc(&in,&out);CHECK(out.forward_calls==1);
}

static void test_wave327_comm_class_proc(void){
 gpm2_comm_class_proc_in_t in;gpm2_comm_class_proc_out_t out;memset(&in,0,sizeof(in));
 in.message=0x100;in.wparam=0xd;gpm2_comm_class_proc(&in,&out);CHECK(out.send_messages==3&&out.helper_calls==1&&out.forward_calls==0&&out.result==0);
 in.wparam=9;gpm2_comm_class_proc(&in,&out);CHECK(out.send_messages==0&&out.forward_calls==1);
 in.message=0x222;gpm2_comm_class_proc(&in,&out);CHECK(out.forward_calls==1);
 in.message=0x233;in.extension_match=0;in.enum_count=3;gpm2_comm_class_proc(&in,&out);CHECK(out.forward_calls==0&&out.copy_calls==1&&out.compare_calls==2&&out.enum_iterations==3&&out.text_updates==3&&out.helper_calls==3&&out.close_calls==1&&out.free_calls==1);
 in.extension_match=1;in.enum_count=0;gpm2_comm_class_proc(&in,&out);CHECK(out.enum_iterations==0&&out.close_calls==0&&out.free_calls==1);
}

static void test_wave326_comm_windows(void){
 gpm2_comm_unregister_out_t u;gpm2_comm_child_in_t ci;gpm2_comm_child_out_t co;gpm2_comm_window_out_t wo;
 gpm2_comm_unregister(&u);CHECK(u.unregister_calls==1);
 ci.existing=1;gpm2_comm_child_window(&ci,&co);CHECK(co.copy_calls==1&&co.message_calls==2&&co.create_calls==0&&co.show_calls==1&&co.update_calls==1&&co.move_calls==1);
 ci.existing=0;gpm2_comm_child_window(&ci,&co);CHECK(co.copy_calls==1&&co.message_calls==0&&co.create_calls==1&&co.show_calls==1&&co.update_calls==1&&co.move_calls==1);
 gpm2_comm_window_create(&wo);CHECK(wo.create_calls==1&&wo.dc_calls==1&&wo.message_calls==2&&wo.resource_loads==1&&wo.show_calls==1&&wo.update_calls==1);
 CHECK(gpm2_comm_window_exists(1)==1&&gpm2_comm_window_exists(0)==0);
}

static void test_wave325_class_init(void){
 gpm2_class_init_in_t in;gpm2_class_init_out_t out;memset(&in,0,sizeof(in));in.registration_bits=0x1234;
 gpm2_class_init(&in,&out);CHECK(out.owner_queries==1&&out.create_calls==1&&out.style_reads==1&&out.global_writes==2&&out.class_registrations==4&&out.resource_calls==2&&out.callback_values[0]==0x5053e0&&out.callback_values[1]==0x505a40&&out.callback_values[2]==0x505ac0&&out.result==0x1234);
 in.argument=7;gpm2_class_init(&in,&out);CHECK(out.owner_queries==0&&out.create_calls==1);
}

static void test_wave324_shutdown_cluster(void){
 gpm2_slot_close_in_t ci;gpm2_slot_close_out_t co;gpm2_slot_scan_in_t si;gpm2_slot_scan_out_t so;gpm2_shutdown_a_in_t ai;gpm2_shutdown_a_out_t ao;gpm2_shutdown_b_in_t bi;gpm2_shutdown_b_out_t bo;gpm2_shutdown_final_out_t fo;
 ci.active=0;gpm2_slot_close(&ci,&co);CHECK(co.result==0&&co.close_calls==0);ci.active=1;gpm2_slot_close(&ci,&co);CHECK(co.result==1&&co.close_calls==1&&co.clear_writes==1);
 si.active_mask=0;gpm2_slot_scan(&si,&so);CHECK(so.result==0&&so.iterations==1);si.active_mask=0x1f;gpm2_slot_scan(&si,&so);CHECK(so.result==-1&&so.iterations==5);si.active_mask=7;gpm2_slot_scan(&si,&so);CHECK(so.result==3&&so.iterations==4);CHECK(gpm2_slot_scan_wrapper(&si)==3);
 ai.enabled=0;gpm2_shutdown_a(&ai,&ao);CHECK(ao.helper_calls==1&&ao.message_calls==0&&ao.clear_writes==1&&ao.result==1);ai.enabled=1;gpm2_shutdown_a(&ai,&ao);CHECK(ao.message_calls==1);
 bi.mode=2;bi.flag=1;gpm2_shutdown_b(&bi,&bo);CHECK(bo.helper_calls==4&&bo.message_calls==3&&bo.clear_writes==1&&bo.result==1);bi.flag=0;gpm2_shutdown_b(&bi,&bo);CHECK(bo.message_calls==2);
 gpm2_shutdown_final(&fo);CHECK(fo.helper_calls==3&&fo.free_calls==1&&fo.result==1);
}

static void test_wave323_comm_init(void){
 gpm2_comm_init_in_t in;gpm2_comm_init_out_t out;memset(&in,0,sizeof(in));
 gpm2_comm_init(&in,&out);CHECK(out.initial_global_writes==8&&out.allocation_calls==1&&out.result==0&&out.object_calls==0);
 in.allocation_success=1;gpm2_comm_init(&in,&out);CHECK(out.object_writes==25&&out.object_calls==1&&out.close_calls==2&&out.result==0);
 in.object_success=1;in.final_result=0;gpm2_comm_init(&in,&out);CHECK(out.close_calls==0&&out.communication_writes==5&&out.copy_calls==1&&out.helper_calls==1&&out.reset_iterations==6&&out.final_calls==1&&out.result==0);
 in.final_result=1;gpm2_comm_init(&in,&out);CHECK(out.result==1);
}

static void test_wave322_pack4_helpers(void){
 gpm2_dead_state_out_t d;gpm2_pack4_in_t in;gpm2_pack4_out_t out;
 gpm2_dead_state(&d);CHECK(d.dead_writes==2);
 in.enabled=0;gpm2_pack4_message(&in,&out);CHECK(out.byte_writes==1&&out.packed_bytes==0&&out.message_calls==0);
 in.enabled=1;gpm2_pack4_message(&in,&out);CHECK(out.byte_writes==1&&out.packed_bytes==4&&out.message_calls==1);
}

static void test_wave321_state_init(void){
 gpm2_state_init_in_t in;gpm2_state_init_out_t out;memset(&in,0,sizeof(in));
 gpm2_state_init(&in,&out);CHECK(out.initial_writes==2&&out.reset_iterations==0&&out.terminal_calls==0);
 in.enabled=1;in.player_count=2;in.mode=2;gpm2_state_init(&in,&out);CHECK(out.reset_iterations==15&&out.player_iterations==2&&out.search_iterations==26&&out.assignment_writes==6&&out.team_iterations==3&&out.static_byte_writes==4&&out.message_iterations==1&&out.copy_calls==1&&out.dispatch_calls==1&&out.mode2_calls==1&&out.format_calls==1&&out.terminal_calls==4&&out.final_writes==4);
 in.mode=1;gpm2_state_init(&in,&out);CHECK(out.mode2_calls==0&&out.terminal_calls==4);
}

static void test_wave320_dead_copy(void){
 gpm2_dead_copy_out_t out;gpm2_dead_copy(&out);CHECK(out.local_reads==4&&out.external_writes==0&&out.calls==0);
}

static void test_wave319_diag_export(void){
 gpm2_diag_export_in_t in;gpm2_diag_export_out_t out;in.index=3;
 gpm2_diag_export(&in,&out);CHECK(out.format_calls==1&&out.open_calls==1&&out.write_calls==7&&out.helper_calls==4&&out.byte_copies==24&&out.close_calls==1&&out.final_calls==1);
 CHECK(out.table_selections[0]==1&&out.table_selections[1]==1&&out.table_selections[2]==1&&out.table_selections[3]==1);
}

static void test_wave318_diag_helpers(void){
 gpm2_diag_write_out_t wo;gpm2_diag_init_out_t io;gpm2_diag_dispatch_in_t di;gpm2_diag_dispatch_out_t dout;gpm2_diag_forward_out_t fo;
 gpm2_diag_write(&wo);CHECK(wo.log_writes==6&&wo.format_calls==3);
 gpm2_diag_init(0x1234,&io);CHECK(io.global_writes==2&&io.helper_calls==1&&io.type_value==0xfe);
 di.first_flag=1;di.second_flag=0;gpm2_diag_dispatch(&di,&dout);CHECK(dout.indirect_calls==1&&dout.direct_calls==0&&dout.local_writes==2);
 di.second_flag=1;gpm2_diag_dispatch(&di,&dout);CHECK(dout.indirect_calls==0&&dout.direct_calls==1&&dout.local_writes==0);
 di.first_flag=0;di.second_flag=0;gpm2_diag_dispatch(&di,&dout);CHECK(dout.indirect_calls==0&&dout.direct_calls==0);
 gpm2_diag_forward(&fo);CHECK(fo.forward_calls==1&&fo.first_arg==0x4f&&fo.third_arg==0xfc);
}

static void test_wave317_alt_dialog(void){
 gpm2_alt_dialog_in_t in;gpm2_alt_dialog_out_t out;memset(&in,0,sizeof(in));
 in.message=0x110;in.mode=1;gpm2_alt_dialog_proc(&in,&out);CHECK(out.center_calls==1&&out.title_loads==1&&out.enable_calls==2&&out.radio_checks==2&&out.result==1);
 in.mode=0x63;gpm2_alt_dialog_proc(&in,&out);CHECK(out.title_loads==0&&out.result==1);
 in.message=0xf;gpm2_alt_dialog_proc(&in,&out);CHECK(out.result==0);
 in.message=0x111;in.command=2;gpm2_alt_dialog_proc(&in,&out);CHECK(out.end_dialogs==1&&out.scan_loops==0&&out.result==1);
 in.command=5;in.mode=0x63;in.first_selection=2;in.second_selection=3;gpm2_alt_dialog_proc(&in,&out);CHECK(out.text_copies==1&&out.scan_loops==2&&out.baud_value==0x7080&&out.end_dialogs==1&&out.result==1);
 in.command=5;in.mode=1;in.second_selection=0;gpm2_alt_dialog_proc(&in,&out);CHECK(out.text_copies==0&&out.baud_value==0x2580);
 in.command=0x3eb;gpm2_alt_dialog_proc(&in,&out);CHECK(out.radio_checks==1&&out.result==0);in.command=0x3ef;gpm2_alt_dialog_proc(&in,&out);CHECK(out.radio_checks==1&&out.result==0);
 in.command=9;gpm2_alt_dialog_proc(&in,&out);CHECK(out.end_dialogs==0&&out.result==0);in.message=0x222;gpm2_alt_dialog_proc(&in,&out);CHECK(out.result==0);
}

static void test_wave316_center_dialog(void){
 gpm2_center_in_t in;gpm2_center_out_t out;in.parent_width=300;in.parent_height=200;in.child_width=90;in.child_height=40;
 gpm2_center_dialog(&in,&out);CHECK(out.rect_queries==3&&out.metric_calls==3&&out.x==70&&out.y==80&&out.move_calls==1);
}

static void test_wave315_dialogs(void){
 gpm2_file_dialog_create_in_t ci;gpm2_file_dialog_create_out_t co;gpm2_file_dialog_proc_in_t pi;gpm2_file_dialog_proc_out_t po;memset(&pi,0,sizeof(pi));
 ci.mode=1;gpm2_file_dialog_create(&ci,&co);CHECK(co.create_calls==1&&co.callback_id==1&&co.message_id==0x70);
 ci.mode=2;gpm2_file_dialog_create(&ci,&co);CHECK(co.create_calls==1&&co.callback_id==2&&co.message_id==0x86);
 ci.mode=0x63;gpm2_file_dialog_create(&ci,&co);CHECK(co.create_calls==1&&co.callback_id==1&&co.message_id==0x87);
 ci.mode=0;gpm2_file_dialog_create(&ci,&co);CHECK(co.create_calls==0);
 pi.message=0x110;gpm2_file_dialog_proc(&pi,&po);CHECK(po.init_calls==1&&po.text_calls==1&&po.result==1);
 pi.message=0xf;gpm2_file_dialog_proc(&pi,&po);CHECK(po.close_reads==1&&po.result_writes==1&&po.result==0);
 pi.message=0x111;pi.command=1;pi.text_len=3;pi.trailing_slash=0;gpm2_file_dialog_proc(&pi,&po);CHECK(po.append_calls==1&&po.result_writes==1&&po.result==1);
 pi.trailing_slash=1;gpm2_file_dialog_proc(&pi,&po);CHECK(po.append_calls==0&&po.result==1);
 pi.text_len=1;pi.trailing_slash=0;gpm2_file_dialog_proc(&pi,&po);CHECK(po.append_calls==0&&po.result==1);
 pi.command=2;pi.text_len=3;gpm2_file_dialog_proc(&pi,&po);CHECK(po.append_calls==0&&po.result_writes==1&&po.result==1);
 pi.command=3;gpm2_file_dialog_proc(&pi,&po);CHECK(po.result_writes==0&&po.result==0);
 pi.message=0x222;gpm2_file_dialog_proc(&pi,&po);CHECK(po.result==0&&po.init_calls==0);
}

static void test_wave314_player_swap(void){
 gpm2_player_swap_in_t in;gpm2_player_swap_out_t out;memset(&in,0,sizeof(in));in.a=1;in.b=2;in.first_a_matches=3;in.first_b_matches=2;in.second_a_matches=1;in.second_b_matches=4;
 gpm2_player_swap(&in,&out);CHECK(out.lookup_calls==8&&out.cross_byte_writes==8&&out.first_scan_iterations==78&&out.first_replacements==5&&out.second_scan_iterations==16&&out.second_replacements==5&&out.large_copy_operations==3&&out.state_byte_writes==2&&out.block_copy_operations==12);
 in.first_a_matches=0;in.first_b_matches=0;in.second_a_matches=0;in.second_b_matches=0;gpm2_player_swap(&in,&out);CHECK(out.first_replacements==0&&out.second_replacements==0&&out.block_copy_operations==12);
}

static void test_wave313_small_wrappers(void){
 gpm2_action_select_in_t in;gpm2_action_select_out_t out;gpm2_swap_forward_out_t fo;
 in.arg=1;gpm2_action_select(&in,&out);CHECK(out.teardown_calls==1&&out.nonzero_calls==1&&out.zero_calls==0);
 in.arg=0;gpm2_action_select(&in,&out);CHECK(out.teardown_calls==1&&out.nonzero_calls==0&&out.zero_calls==1);
 gpm2_swap_forward(11,22,&fo);CHECK(fo.forward_calls==1&&fo.first==22&&fo.second==11);
}

static void test_wave312_session_dispatch(void){
 gpm2_session_dispatch_in_t in;gpm2_session_dispatch_out_t out;memset(&in,0,sizeof(in));in.first_create=1;in.second_create=1;in.validate_ok=1;in.global_is_99=1;
 in.arg=0;gpm2_session_dispatch(&in,&out);CHECK(out.copy_operations==1&&out.string_copies==2&&out.create_calls==1&&out.validation_calls==1&&out.error_calls==0&&out.success_calls==3&&out.result==1);
 in.arg=1;in.copied_field_is_two=1;gpm2_session_dispatch(&in,&out);CHECK(out.create_calls==0&&out.validation_calls==0&&out.result==0);
 in.copied_field_is_two=0;in.first_create=-1;gpm2_session_dispatch(&in,&out);CHECK(out.create_calls==1&&out.validation_calls==0&&out.result==0);
 in.first_create=1;in.validate_ok=0;gpm2_session_dispatch(&in,&out);CHECK(out.validation_calls==1&&out.error_calls==1&&out.success_calls==0&&out.result==0);
 in.validate_ok=1;in.global_is_99=0;in.second_create=-1;gpm2_session_dispatch(&in,&out);CHECK(out.create_calls==2&&out.success_calls==0&&out.result==0);
 in.second_create=1;gpm2_session_dispatch(&in,&out);CHECK(out.create_calls==2&&out.success_calls==3&&out.result==1);
}

static void test_wave311_small_callbacks(void){
 gpm2_small_forward_out_t co;gpm2_byte_event_in_t bi;gpm2_byte_event_out_t bo;gpm2_output_event_in_t ei;gpm2_output_event_out_t eo;
 gpm2_small_forward_create(&co);CHECK(co.create_calls==1&&co.first_value==2&&co.second_value==1);
 bi.event=0x3a;bi.gate=0;bi.byte=1;gpm2_byte_event_callback(&bi,&bo);CHECK(bo.byte_writes==1&&bo.nonzero_calls==1&&bo.zero_calls==0);
 bi.byte=0;gpm2_byte_event_callback(&bi,&bo);CHECK(bo.nonzero_calls==0&&bo.zero_calls==1);
 bi.gate=1;bi.byte=1;gpm2_byte_event_callback(&bi,&bo);CHECK(bo.byte_writes==1&&bo.nonzero_calls==0&&bo.zero_calls==0);
 bi.event=0;bi.gate=0;gpm2_byte_event_callback(&bi,&bo);CHECK(bo.byte_writes==0&&bo.nonzero_calls==0);
 ei.event=1;gpm2_output_event_callback(&ei,&eo);CHECK(eo.output_writes==2&&eo.pointer_id==1&&eo.teardown_calls==1);
 ei.event=0x3a;gpm2_output_event_callback(&ei,&eo);CHECK(eo.output_writes==2&&eo.pointer_id==2&&eo.teardown_calls==0);
 ei.event=0;gpm2_output_event_callback(&ei,&eo);CHECK(eo.output_writes==0&&eo.teardown_calls==0);
}

static void test_wave310_record_callback(void){
 gpm2_record_callback_in_t in;gpm2_record_callback_out_t out;memset(&in,0,sizeof(in));in.valid=1;in.header_equal=1;
 in.command=0;gpm2_record_callback(&in,&out);CHECK(out.scan_iterations==4&&out.reset_writes==2&&out.cleanup_calls==0&&out.action_calls==0);
 in.command=0x50;gpm2_record_callback(&in,&out);CHECK(out.cleanup_calls==1&&out.action_calls==1&&out.error_calls==1&&out.alt_calls==0);
 in.valid=0;gpm2_record_callback(&in,&out);CHECK(out.cleanup_calls==1&&out.action_calls==1&&out.error_calls==0&&out.alt_calls==1);
 in.command=0x47;in.valid=0;gpm2_record_callback(&in,&out);CHECK(out.cleanup_calls==1&&out.action_calls==1&&out.bool_arg==0);
 in.valid=1;gpm2_record_callback(&in,&out);CHECK(out.bool_arg==1);
 in.command=0x4d;in.valid=1;gpm2_record_callback(&in,&out);CHECK(out.cleanup_calls==1&&out.action_calls==1&&out.direct_arg==1);
 in.command=0x75;gpm2_record_callback(&in,&out);CHECK(out.cleanup_calls==1&&out.final_actions==2);in.valid=0;gpm2_record_callback(&in,&out);CHECK(out.cleanup_calls==0&&out.final_actions==0);
 in.command=0x99;in.valid=1;gpm2_record_callback(&in,&out);CHECK(out.reset_writes==2&&out.cleanup_calls==0&&out.action_calls==0);
 in.command=0x50;in.header_equal=0;gpm2_record_callback(&in,&out);CHECK(out.scan_iterations==4&&out.reset_writes==0&&out.cleanup_calls==0);
}

static void test_wave309_record_loop(void){
 gpm2_small_create_out_t co;gpm2_record_loop_in_t in;gpm2_record_loop_out_t out;
 gpm2_small_create(&co);CHECK(co.create_calls==1&&co.initial_value==1);
 in.total=3;in.current=0;in.mode_is_117=0;gpm2_record_loop(&in,&out);CHECK(out.iterations==3&&out.record_writes==6&&out.mode_one_writes==3&&out.mode_zero_writes==0&&out.callbacks==3&&out.final_calls==1);
 in.total=2;in.current=1;in.mode_is_117=1;gpm2_record_loop(&in,&out);CHECK(out.iterations==1&&out.mode_zero_writes==1&&out.mode_one_writes==0&&out.final_calls==1);
 in.total=0;in.current=0;gpm2_record_loop(&in,&out);CHECK(out.iterations==0&&out.final_calls==0);
 in.total=1;in.current=1;gpm2_record_loop(&in,&out);CHECK(out.iterations==0&&out.final_calls==1);
}

static void test_wave308_save_loader(void){
 gpm2_loader_in_t in;gpm2_loader_out_t out;memset(&in,0,sizeof(in));in.open_ok=1;in.types[0]=0;in.types[1]=1;in.types[2]=2;in.types[3]=3;
 gpm2_save_data_loader(&in,&out);CHECK(out.fixed_reads==7&&out.outer_iterations==4&&out.table_writes==20&&out.type_counts[0]==1&&out.type_counts[1]==1&&out.type_counts[2]==1&&out.type_counts[3]==1&&out.close_calls==1);
 in.types[0]=4;in.types[1]=0;in.types[2]=0;in.types[3]=0;gpm2_save_data_loader(&in,&out);CHECK(out.table_writes==15&&out.type_counts[0]==3&&out.close_calls==1);
 in.open_ok=0;gpm2_save_data_loader(&in,&out);CHECK(out.fixed_reads==0&&out.outer_iterations==0&&out.table_writes==0&&out.close_calls==0);
}

static void test_wave307_post_commands(void){
 gpm2_post_command_in_t in;gpm2_post_command_out_t out;gpm2_pack_out_t po;memset(&in,0,sizeof(in));in.lookup_result=1;
 in.command=0x20;in.flag=1;gpm2_post_command(&in,&out);CHECK(out.init_calls==3&&out.error_calls==1&&out.reset_calls==1&&out.lane_a_calls==0);
 in.command=0x58;in.flag=0;gpm2_post_command(&in,&out);CHECK(out.lane_a_calls==1&&out.base_calls==1&&out.reset_calls==0);
 in.command=0x59;gpm2_post_command(&in,&out);CHECK(out.lane_a_calls==0&&out.base_calls==1&&out.error_calls==0);
 in.command=0x6f;gpm2_post_command(&in,&out);CHECK(out.base_calls==0&&out.reset_calls==0&&out.error_calls==0);
 in.command=0x70;in.lookup_result=1;gpm2_post_command(&in,&out);CHECK(out.base_calls==1&&out.lane_d_calls==1&&out.success_calls==1&&out.failure_calls==0);
 in.lookup_result=-1;gpm2_post_command(&in,&out);CHECK(out.success_calls==0&&out.failure_calls==1);
 in.command=0x21;gpm2_post_command(&in,&out);CHECK(out.reset_calls==1&&out.lane_c_calls==1);
 gpm2_pack3_wrapper(1,2,3,&po);CHECK(po.pack_calls==1&&po.args[0]==1&&po.args[1]==2&&po.args[2]==3);
}

static void test_wave306_save_transition(void){
 gpm2_transition_in_t in;gpm2_transition_out_t out;memset(&in,0,sizeof(in));in.text_len=10;in.best=12;in.flag_count=5;in.first_stat_low=1;in.first_target_match=1;in.second_stat_low=1;
 gpm2_save_transition(&in,&out);CHECK(out.scan_iterations==20&&out.clamp_errors==0&&out.length_after==10&&out.early_return==0&&out.format_calls==1&&out.ui_updates==1&&out.sound_calls==1&&out.flag_iterations==5&&out.stat_adds==2&&out.byte_writes==1&&out.scaled_calls==1&&out.record_reset_iterations==40&&out.activation_calls==1&&out.record_init_writes==10&&out.final_calls==5);
 in.text_len=101;gpm2_save_transition(&in,&out);CHECK(out.clamp_errors==1&&out.length_after==100&&out.early_return==0);
 in.text_len=2;gpm2_save_transition(&in,&out);CHECK(out.clamp_errors==1&&out.length_after==3&&out.early_return==0);
 in.text_len=10;in.best=0;gpm2_save_transition(&in,&out);CHECK(out.empty_errors==1&&out.early_return==1&&out.record_reset_iterations==0&&out.final_calls==0);
 in.best=5;gpm2_save_transition(&in,&out);CHECK(out.confirm_errors==1&&out.length_after==5&&out.early_return==0&&out.record_reset_iterations==40);
}

static void test_wave305_big_list(void){
 gpm2_big_list_in_t in;gpm2_big_list_out_t out;memset(&in,0,sizeof(in));in.count=2;in.length[0]=1;in.year[0]=2000;in.extra[0]=7;in.length[1]=0;in.year[1]=1;in.extra[1]=3;
 gpm2_big_list_paint(&in,&out);CHECK(out.header_draws==6&&out.rows_drawn==2&&out.base_draws==8&&out.formatted_dates==1&&out.fallback_dates==1&&out.detail_lines==1&&out.final_row_effects==0);
 in.count=1;in.length[0]=1;in.year[0]=0x270f;in.extra[0]=2;gpm2_big_list_paint(&in,&out);CHECK(out.rows_drawn==1&&out.fallback_dates==1&&out.detail_lines==0&&out.final_row_effects==0);
}

static void test_wave304_grid_step(void){
 gpm2_grid_in_t in;gpm2_grid_out_t out;in.counter=0;
 gpm2_grid_step(&in,&out);CHECK(out.initial_draws==1&&out.tile_blits==8&&out.rect_calls==1&&out.counter_after==1&&out.finish_calls==0);
 in.counter=4;gpm2_grid_step(&in,&out);CHECK(out.tile_blits==1);
 in.counter=5;gpm2_grid_step(&in,&out);CHECK(out.tile_blits==1);
 in.counter=6;gpm2_grid_step(&in,&out);CHECK(out.tile_blits==2);
 in.counter=9;gpm2_grid_step(&in,&out);CHECK(out.tile_blits==8&&out.finish_calls==0);
 in.counter=10;gpm2_grid_step(&in,&out);CHECK(out.tile_blits==0&&out.counter_after==11&&out.finish_calls==2);
}

static void test_wave303_noise_step(void){
 gpm2_noise_in_t in;gpm2_noise_out_t out;in.counter=0;
 gpm2_noise_step(&in,&out);CHECK(out.iterations==400&&out.random_calls==800&&out.pixel_draws==400&&out.rect_calls==1&&out.counter_after==1&&out.finish_calls==0);
 in.counter=19;gpm2_noise_step(&in,&out);CHECK(out.counter_after==20&&out.finish_calls==2);
}

static void test_wave302_save_callbacks(void){
 gpm2_wipe_in_t wi;gpm2_wipe_out_t wo;gpm2_save_byte_in_t bi;gpm2_save_byte_out_t bo;gpm2_record_state_out_t ro;
 wi.counter=0;gpm2_wipe_step(&wi,&wo);CHECK(wo.width==0&&wo.first_blits==1&&wo.second_blits==0&&wo.counter_after==1&&wo.finish_calls==0);
 wi.counter=8;gpm2_wipe_step(&wi,&wo);CHECK(wo.width==32&&wo.first_blits==1&&wo.second_blits==1&&wo.finish_calls==0);
 wi.counter=15;gpm2_wipe_step(&wi,&wo);CHECK(wo.width==60&&wo.counter_after==16&&wo.finish_calls==2);
 bi.byte=-1;gpm2_save_byte_update(&bi,&bo);CHECK(bo.byte_writes==0&&bo.child_calls==0&&bo.format_calls==0);
 bi.byte=4;gpm2_save_byte_update(&bi,&bo);CHECK(bo.byte_writes==1&&bo.child_calls==1&&bo.format_calls==1&&bo.ui_updates==1);
 bi.byte=0;gpm2_record_state_update(&bi,&ro);CHECK(ro.state_writes==4&&ro.record_helpers==1&&ro.child_calls==1&&ro.selected_byte==9);
 bi.byte=-1;gpm2_record_state_update(&bi,&ro);CHECK(ro.state_writes==0&&ro.record_helpers==0&&ro.child_calls==1);
 bi.byte=2;gpm2_record_state_update(&bi,&ro);CHECK(ro.selected_byte==6&&ro.child_calls==1);
}

static void test_wave301_save_input_dispatch(void){
 gpm2_save_dispatch_in_t in;gpm2_save_dispatch_out_t out;memset(&in,0,sizeof(in));in.text_len=4;in.save_count=3;in.search_same=0;in.sound_enabled=1;
 in.mode=1;gpm2_save_input_dispatch(&in,&out);CHECK(out.state_copies==3&&out.close_calls==0&&out.helper_calls==0);
 in.mode=4;gpm2_save_input_dispatch(&in,&out);CHECK(out.state_copies==3&&out.close_calls==1);
 in.mode=5;gpm2_save_input_dispatch(&in,&out);CHECK(out.state_copies==0&&out.byte_writes==1&&out.helper_calls==1);
 in.mode=6;gpm2_save_input_dispatch(&in,&out);CHECK(out.byte_writes==1&&out.create_ui_calls==1);
 in.mode=7;gpm2_save_input_dispatch(&in,&out);CHECK(out.transition_calls==1&&out.error_calls==0);in.save_count=12;gpm2_save_input_dispatch(&in,&out);CHECK(out.transition_calls==0&&out.error_calls==1);
 in.mode=8;in.save_count=3;gpm2_save_input_dispatch(&in,&out);CHECK(out.search_calls==1&&out.sound_paths==1&&out.finish_calls==0);in.sound_enabled=0;gpm2_save_input_dispatch(&in,&out);CHECK(out.search_calls==1&&out.sound_paths==0&&out.finish_calls==1);
 in.mode=9;gpm2_save_input_dispatch(&in,&out);CHECK(out.length_after==4&&out.format_calls==0);
 in.mode=10;gpm2_save_input_dispatch(&in,&out);CHECK(out.length_after==5&&out.format_calls==1&&out.ui_update_calls==1);
 in.mode=11;in.text_len=1;gpm2_save_input_dispatch(&in,&out);CHECK(out.length_after==1&&out.format_calls==0);in.text_len=4;gpm2_save_input_dispatch(&in,&out);CHECK(out.length_after==3&&out.format_calls==1&&out.ui_update_calls==1);
 in.mode=12;gpm2_save_input_dispatch(&in,&out);CHECK(out.callback_installs==1&&out.callback_id==0x15);
 in.mode=13;gpm2_save_input_dispatch(&in,&out);CHECK(out.callback_installs==1&&out.callback_id==0x14);
 in.mode=14;gpm2_save_input_dispatch(&in,&out);CHECK(out.state_copies==0&&out.helper_calls==0&&out.callback_installs==0);
}

static void test_wave300_palette_helpers(void){
 gpm2_call_count_out_t co;gpm2_palette_out_t po;gpm2_palette_rotate_out_t ro;uint8_t src[1024];uint32_t entries[256];int i;
 for(i=0;i<1024;i++)src[i]=(uint8_t)i;for(i=0;i<256;i++)entries[i]=(uint32_t)i;
 gpm2_save_empty_callback();gpm2_save_failure_sequence(&co);CHECK(co.calls==3);
 gpm2_palette_extract(src,&po);CHECK(po.iterations==256&&po.entries[0][0]==2&&po.entries[0][1]==1&&po.entries[0][2]==0&&po.entries[0][3]==0);
 gpm2_palette_rotate(entries,&ro);CHECK(ro.rotations==244&&entries[10]==11&&entries[254]==10&&entries[255]==255&&ro.palette_creates==1&&ro.palette_applies==1);
 gpm2_window_callback_register(&co);CHECK(co.calls==1);
}

static void test_wave299_save_mode_input(void){
 gpm2_save_mode_ui_out_t out;gpm2_save_input_in_t in;gpm2_save_input_out_t io;
 gpm2_save_mode_ui_create(&out);CHECK(out.callback_registers==1&&out.control_creates==1&&out.finish_calls==1&&out.activation_calls==1);
 in.mode=1;in.selection=0;in.search_result=1;gpm2_save_mode_input(&in,&io);CHECK(io.selection_after==1&&io.search_calls==1&&io.failure_calls==0&&io.rebuild_calls==1);
 in.selection=2;in.search_result=-1;gpm2_save_mode_input(&in,&io);CHECK(io.selection_after==-1&&io.failure_calls==2&&io.rebuild_calls==0);
 in.mode=0;in.selection=2;in.search_result=1;gpm2_save_mode_input(&in,&io);CHECK(io.selection_after==2&&io.search_calls==0&&io.rebuild_calls==0);
}

static void test_wave298_save_list(void){
 gpm2_save_list_in_t in;gpm2_save_list_out_t out;memset(&in,0,sizeof(in));in.count=3;in.arg=1;
 in.rows[0][0x2a/2]=1;in.rows[0][0x12/2]=1;in.rows[1][0x2a/2]=0;in.rows[1][0x12/2]=2;in.rows[2][0x2a/2]=1;in.rows[2][0x12/2]=0x270f;
 gpm2_save_list_paint(&in,&out);CHECK(out.header_draws==4&&out.rows_drawn==3&&out.fallback_dates==2&&out.formatted_dates==1&&out.row_step==15&&out.final_rects==1);
 in.arg=0;in.count=0;gpm2_save_list_paint(&in,&out);CHECK(out.header_draws==4&&out.rows_drawn==0&&out.final_rects==0);
}

static void test_wave297_save_children(void){
 gpm2_save_child_in_t in;gpm2_save_child_out_t out;in.record_byte=6;in.arg=0;
 gpm2_save_child_a(&in,&out);CHECK(out.resource_id==0x3b3f&&out.text_calls==1&&out.border_calls==1&&out.extra_calls==0);in.record_byte=1;in.arg=1;gpm2_save_child_a(&in,&out);CHECK(out.resource_id==0x3b3e&&out.extra_calls==1);
 in.arg=0;gpm2_save_child_b(&in,3,&out);CHECK(out.resource_id==0x1d96&&out.text_calls==1&&out.border_calls==1&&out.extra_calls==0);in.arg=1;gpm2_save_child_b(&in,0,&out);CHECK(out.resource_id==0x1d93&&out.extra_calls==1);
}

static void test_wave296_save_paint(void){
 gpm2_save_paint_in_t in;gpm2_save_paint_out_t out;in.init_state=0;in.selection=2;
 gpm2_save_paint(&in,&out);CHECK(out.init_calls==1&&out.alt_init_calls==0&&out.state_after==0x5f&&out.chrome_calls==4&&out.detail_calls==1&&out.terminal_a==1&&out.terminal_b==1);
 in.init_state=0x5f;in.selection=-1;gpm2_save_paint(&in,&out);CHECK(out.init_calls==0&&out.alt_init_calls==1&&out.chrome_calls==4&&out.detail_calls==0&&out.terminal_a==1&&out.terminal_b==1);
}

static void test_wave295_save_ui(void){
 gpm2_save_ui_out_t out;gpm2_save_state_in_t in;gpm2_save_state_out_t so;
 gpm2_save_ui_build(&out);CHECK(out.callback_registers==1&&out.control_creates==12&&out.palette_ops==3&&out.text_format==1&&out.display_calls==1&&out.finish_calls==1);
 in.state=0x20;in.helper_result=0;gpm2_save_state_callback(&in,&so);CHECK(so.mode_writes==1&&so.indirect_calls==1&&so.state_after==0);in.helper_result=1;gpm2_save_state_callback(&in,&so);CHECK(so.mode_writes==0&&so.indirect_calls==0&&so.state_after==0x20);in.state=0x10;in.helper_result=0;gpm2_save_state_callback(&in,&so);CHECK(so.indirect_calls==0&&so.state_after==0x10);
}

static void test_wave294_selection_cycle(void){
 gpm2_candidate_search_in_t ci;gpm2_candidate_search_out_t co;gpm2_selection_in_t si;gpm2_selection_out_t so;gpm2_save_out_t vo;
 ci.start=0;ci.valid_mask=2;CHECK(gpm2_candidate_search(&ci,&co)==1&&co.byte_writes==1&&co.word_writes==1);ci.valid_mask=0;CHECK(gpm2_candidate_search(&ci,&co)==-1&&co.byte_writes==0);
 si.counter=0;si.search_result=2;gpm2_selection_cycle(&si,&so);CHECK(so.counter_after==2&&so.search_arg==2&&so.failure_calls==0&&so.record_copy_bytes==1542&&so.save_calls==1);si.counter=1;si.search_result=-1;gpm2_selection_cycle(&si,&so);CHECK(so.counter_after==0&&so.failure_calls==2&&so.record_copy_bytes==0);
 gpm2_record_save(0x100,&vo);CHECK(vo.path_base==0x500&&vo.format_calls==1&&vo.save_calls==1);
}

static void test_wave293_dialog_proc(void){
 gpm2_save_dialog_proc_in_t in;gpm2_save_dialog_proc_out_t out;memset(&in,0,sizeof(in));
 in.message=0x110;gpm2_dialog_proc(&in,&out);CHECK(out.result==1&&out.init_writes==15&&out.state_reads==0&&out.redraw==0);
 in.message=0xf;gpm2_dialog_proc(&in,&out);CHECK(out.result==0&&out.dc_get==1&&out.dc_release==1);
 in.message=0x111;in.command=0x400;gpm2_dialog_proc(&in,&out);CHECK(out.result==1&&out.state_reads==15&&out.text_format==1&&out.list_message==1&&out.redraw==1);
 in.command=0x401;gpm2_dialog_proc(&in,&out);CHECK(out.result==1&&out.state_reads==0&&out.text_format==0&&out.redraw==1);
 in.command=9;gpm2_dialog_proc(&in,&out);CHECK(out.result==0&&out.redraw==0);in.message=0x112;in.command=0x400;gpm2_dialog_proc(&in,&out);CHECK(out.result==0);
}

static void test_wave292_crosshair_install(void){
 gpm2_crosshair_paint_in_t pi;gpm2_crosshair_paint_out_t po;gpm2_callback_install_out_t io;
 pi.flag20=1;gpm2_crosshair_paint(&pi,&po);CHECK(po.rect_queries==3&&po.format_calls==1&&po.color_sets==1&&po.text_calls==1);pi.flag20=0;gpm2_crosshair_paint(&pi,&po);CHECK(po.rect_queries==0&&po.text_calls==0);
 gpm2_dialog_callback_install(&io);CHECK(io.window_lookup==1&&io.callback_value==0x4f94f0&&io.message_calls==1);
}

static void test_wave291_hook_cluster(void){
 gpm2_hook_unhook_in_t ui;gpm2_hook_out_t uo;gpm2_hook_proc_in_t pi;gpm2_hook_proc_out_t po;
 CHECK(gpm2_hook_install_deadlane()==1);
 ui.hook_exists=1;gpm2_hook_uninstall(&ui,&uo);CHECK(uo.result==1&&uo.unhook_calls==1);ui.hook_exists=0;gpm2_hook_uninstall(&ui,&uo);CHECK(uo.result==1&&uo.unhook_calls==0);
 memset(&pi,0,sizeof(pi));pi.code=0;pi.x=11;pi.y=22;gpm2_hook_proc(&pi,&po);CHECK(po.point_copies==2&&po.dc_get==1&&po.paint_calls==1&&po.dc_release==1&&po.next_calls==1);pi.code=-1;gpm2_hook_proc(&pi,&po);CHECK(po.point_copies==0&&po.dc_get==0&&po.next_calls==1);
}

static void test_wave290_dialog_support(void){
 gpm2_dialog_destroy_in_t di;gpm2_dialog_destroy_out_t dout;gpm2_dialog_clear_out_t cout;gpm2_dialog_class_in_t ci;gpm2_dialog_class_out_t co;
 di.window_exists=1;di.flags=0;gpm2_dialog_destroy(&di,&dout);CHECK(dout.result==1&&dout.destroy_calls==1&&dout.message_calls==0);di.flags=0x20;gpm2_dialog_destroy(&di,&dout);CHECK(dout.result==0&&dout.message_calls==1&&dout.destroy_calls==0);di.window_exists=0;di.flags=0;gpm2_dialog_destroy(&di,&dout);CHECK(dout.result==0&&dout.destroy_calls==0);
 gpm2_dialog_clear(&cout);CHECK(cout.zero_writes==4);
 ci.class_arg=0;ci.register_result=0x12345;gpm2_dialog_register_class(&ci,&co);CHECK(co.window_lookup==1&&co.string_load==1&&co.class_writes==8&&co.result==0x2345);ci.class_arg=77;gpm2_dialog_register_class(&ci,&co);CHECK(co.window_lookup==0);
}

static void test_wave289_state_callbacks(void){
 gpm2_counter_in_t ci;gpm2_state_callback_out_t out;gpm2_window0_dc_paint(1,2,3,4,&out);CHECK(out.dc_get==1&&out.palette_set==1&&out.paint_calls==1&&out.dc_release==1);
 ci.counter=0;gpm2_counter_decrement(&ci,&out);CHECK(out.counter_after==-1&&out.byte_after==0);ci.counter=-1;gpm2_counter_increment(&ci,&out);CHECK(out.counter_after==0&&out.byte_after==1);
 gpm2_counter_reset_inactive(&out);CHECK(out.counter_after==-10&&out.byte_after==0);gpm2_counter_reset_active(&out);CHECK(out.counter_after==0&&out.byte_after==1);
 gpm2_flag_set_a(&out);CHECK(out.flag==1);gpm2_flag_set_b(&out);CHECK(out.flag==1);
}

static void test_wave288_context_history(void){
 gpm2_context_reset_in_t ri;gpm2_context_reset_out_t ro;ri.depth=2;gpm2_context_pop_reset(&ri,&ro);CHECK(ro.depth_after==1&&ro.pop_calls==1&&ro.push_calls==1);ri.depth=0;gpm2_context_depth_decrement(&ri,&ro);CHECK(ro.depth_after==0);
 gpm2_window_base_init(&ro);CHECK(ro.base_writes==4&&ro.activation_calls==1);
 {gpm2_history_lookup_in_t li;memset(&li,0,sizeof(li));li.handle=9;li.count=3;li.entries[0]=1;li.entries[1]=9;li.entries[2]=3;CHECK(gpm2_history_lookup(&li)==1);li.entries[1]=2;li.start=1;CHECK(gpm2_history_lookup(&li)==-1);}
 {gpm2_history_insert_in_t ii;gpm2_history_insert_out_t io;memset(&ii,0,sizeof(ii));ii.handle=9;ii.count=3;ii.entries[0]=1;ii.entries[1]=9;ii.entries[2]=3;gpm2_history_insert(&ii,&io);CHECK(io.slot==1&&io.count_after==3&&io.copy_calls==1);ii.entries[1]=2;gpm2_history_insert(&ii,&io);CHECK(io.slot==3&&io.count_after==4);ii.count=6;gpm2_history_insert(&ii,&io);CHECK(io.slot==6&&io.count_after==0);}
}

static void test_wave287_window_stack(void){
 gpm2_window_stack_in_t pin;gpm2_window_push_out_t pout;gpm2_window_pop_in_t qin;gpm2_window_pop_out_t qout;
 pin.depth=1;pin.slot=3;gpm2_window_push_validation(&pin,&pout);CHECK(pout.result==3&&pout.push_copies==5&&pout.finalize_calls==1&&pout.depth_after==2&&pout.message_type==0);
 pin.depth=10;pin.slot=3;gpm2_window_push_validation(&pin,&pout);CHECK(pout.result==-1&&pout.message_type==16&&pout.finalize_calls==0);pin.depth=1;pin.slot=-1;gpm2_window_push_validation(&pin,&pout);CHECK(pout.result==-1&&pout.message_type==0);
 memset(&qin,0,sizeof(qin));qin.depth=1;qin.saved_font=1;qin.window_valid=1;qin.saved_slot=3;gpm2_window_pop_validation(&qin,&qout);CHECK(qout.depth_after==0&&qout.restore_copies==4&&qout.finalize_calls==1&&qout.destroy_zero==0);
 qin.depth=0;gpm2_window_pop_validation(&qin,&qout);CHECK(qout.message_type==0x30&&qout.finalize_calls==0);qin.depth=1;qin.saved_font=0;gpm2_window_pop_validation(&qin,&qout);CHECK(qout.message_type==0&&qout.restore_copies==0);
 qin.saved_font=1;qin.window_valid=0;qin.saved_slot=3;gpm2_window_pop_validation(&qin,&qout);CHECK(qout.destroy_zero==1&&qout.restore_copies==0);
}

static void test_wave286_window_dc(void){
 gpm2_window_dc_in_t in;gpm2_window_dc_out_t out;in.current_slot=2;gpm2_window_dc_paint(&in,&out);CHECK(out.rect_query==1&&out.dc_get==1&&out.palette_set==1&&out.paint_calls==1&&out.dc_release==1);
 in.current_slot=-1;gpm2_window_dc_paint(&in,&out);CHECK(out.dc_get==0&&out.paint_calls==0);
 gpm2_window_noop_callback();
 in.current_slot=2;gpm2_window_dc_paint_rect(&in,1,2,3,4,&out);CHECK(out.rect_query==0&&out.dc_get==1&&out.paint_calls==1&&out.dc_release==1);in.current_slot=-1;gpm2_window_dc_paint_rect(&in,1,2,3,4,&out);CHECK(out.paint_calls==0);
}

static void test_wave285_window_finalize(void){
 gpm2_window_finalize_out_t out;gpm2_window_finalize(3,&out);CHECK(out.slot==3&&out.dword_copies==23&&out.string_copies==3&&out.string_sizes[0]==0x2f80&&out.string_sizes[1]==0x32&&out.string_sizes[2]==0x251c&&out.final_copy==1);
}

static void test_wave284_window_activate(void){
 gpm2_window_activate_in_t in;gpm2_window_activate_out_t out;memset(&in,0,sizeof(in));in.object=0x1234;
 gpm2_window_activate(0,&in,&out);CHECK(out.object_source==0x6e932c&&out.alternate_resource_lane==0&&out.dword_copies==24&&out.enabled_value==1&&out.string_copies==3&&out.string_sizes[0]==0x2f80&&out.string_sizes[1]==0x32&&out.string_sizes[2]==0x251c);
 gpm2_window_activate(3,&in,&out);CHECK(out.object_source==0x1234&&out.alternate_resource_lane==1&&out.dword_copies==24&&out.string_copies==3);
}

static void test_wave283_window_create(void){
 gpm2_window_create_in_t in;gpm2_window_create_out_t out;memset(&in,0,sizeof(in));in.type=5;in.flags=2;in.window_ok=1;in.resource_ok=1;
 in.occupied_mask=0x7f;gpm2_window_create_shared(&in,&out);CHECK(out.result==0&&out.slot==-1&&out.duplicate_destroy==0);
 in.occupied_mask=1;in.duplicate_type=5;gpm2_window_create_shared(&in,&out);CHECK(out.result==0&&out.duplicate_destroy==1);
 in.duplicate_type=0;gpm2_window_create_shared(&in,&out);CHECK(out.result==1&&out.slot==1&&out.create_normal==1&&out.create_special==0&&out.state_writes==6&&out.finalize_calls==1&&out.release_calls==0&&out.byte_flag==1);
 in.flags=4;gpm2_window_create_shared(&in,&out);CHECK(out.font_calls==1&&out.create_special==1&&out.create_normal==0);
 in.flags=0x102;gpm2_window_create_shared(&in,&out);CHECK(out.byte_flag==0);
 in.window_ok=0;gpm2_window_create_shared(&in,&out);CHECK(out.result==1&&out.finalize_calls==0&&out.release_calls==1);
 in.window_ok=1;in.resource_ok=0;gpm2_window_create_shared(&in,&out);CHECK(out.release_calls==1);
}

static void test_wave282_type6_paint(void){
 gpm2_type6_paint_in_t in;gpm2_type6_paint_out_t out;memset(&in,0,sizeof(in));in.type6_slot=2;in.active_object=1;in.active_enabled=1;in.mode=1;
 gpm2_type6_paint(&in,&out);CHECK(out.background_calls==2&&out.frame_calls==1&&out.centered_text_calls==1&&out.color==10&&out.fallback_a==0);in.mode=3;gpm2_type6_paint(&in,&out);CHECK(out.centered_text_calls==1);in.mode=4;gpm2_type6_paint(&in,&out);CHECK(out.centered_text_calls==1);
 in.mode=2;gpm2_type6_paint(&in,&out);CHECK(out.centered_text_calls==0&&out.fallback_a==1&&out.fallback_b==1&&out.fallback_c==0);in.mode=9;gpm2_type6_paint(&in,&out);CHECK(out.fallback_a==1&&out.fallback_b==0&&out.fallback_c==1);
 in.type6_slot=-1;gpm2_type6_paint(&in,&out);CHECK(out.background_calls==0&&out.frame_calls==0);in.type6_slot=2;in.active_object=0;gpm2_type6_paint(&in,&out);CHECK(out.background_calls==0);
}

static void test_wave281_type56(void){
 gpm2_type56_in_t in;gpm2_type56_out_t out;memset(&in,0,sizeof(in));in.create_ok=1;in.mode=1;
 gpm2_type3_fixed_rect(&out);CHECK(out.rect_calls==1&&out.rect_slot_type==3);
 gpm2_type5_create(&in,&out);CHECK(out.create_type==5&&out.callback==0x4f7540&&out.command_subtype==3&&out.bitmap_calls==1&&out.clear_calls==1);in.create_ok=0;gpm2_type5_create(&in,&out);CHECK(out.command_subtype==0&&out.clear_calls==0);
 in.mode=1;gpm2_type5_paint(&in,&out);CHECK(out.background_calls==2&&out.centered_text_calls==1&&out.color==10&&out.fallback_a==0);in.mode=3;gpm2_type5_paint(&in,&out);CHECK(out.centered_text_calls==1);in.mode=4;gpm2_type5_paint(&in,&out);CHECK(out.centered_text_calls==1);
 in.mode=2;gpm2_type5_paint(&in,&out);CHECK(out.centered_text_calls==0&&out.fallback_a==1&&out.fallback_b==1&&out.fallback_c==0);in.mode=9;gpm2_type5_paint(&in,&out);CHECK(out.fallback_a==1&&out.fallback_b==0&&out.fallback_c==1);
 in.create_ok=1;gpm2_type6_create(&in,&out);CHECK(out.create_type==6&&out.callback==0x4f7710&&out.command_subtype==2&&out.bitmap_calls==1&&out.clear_calls==1);
}

static void test_wave280_panel7(void){
 gpm2_panel7_in_t in;gpm2_panel7_out_t out;memset(&in,0,sizeof(in));in.type7_slot=2;in.active_object=1;in.active_enabled=1;in.validation=0;in.mode=3;in.global_gate=1;
 gpm2_panel7_paint(&in,&out);CHECK(out.validation_calls==1&&out.paint_calls==1&&out.layout_calls==1&&out.table_calls==1&&out.clear_global==1&&out.final_calls==1);in.validation=-1;gpm2_panel7_paint(&in,&out);CHECK(out.final_calls==0);in.validation=0;in.active_object=0;gpm2_panel7_paint(&in,&out);CHECK(out.paint_calls==0&&out.final_calls==1);in.type7_slot=-1;in.active_object=1;gpm2_panel7_paint(&in,&out);CHECK(out.validation_calls==0&&out.final_calls==0);
 in.type7_slot=2;in.active_object=1;gpm2_panel7_input(9,1,&in,&out);CHECK(out.validation_calls==1&&out.table_calls==1&&out.final_calls==1&&out.reset_calls==0);gpm2_panel7_input(9,0,&in,&out);CHECK(out.reset_calls==1&&out.invalidate_calls==1);CHECK(out.dead_command_calls==0);in.type7_slot=-1;gpm2_panel7_input(9,0,&in,&out);CHECK(out.final_calls==0&&out.dead_command_calls==0);
}

static void test_wave279_panels(void){
 gpm2_panel_in_t in;gpm2_panel_out_t out;memset(&in,0,sizeof(in));in.create3_ok=1;in.create7_ok=1;in.type3_slot=2;in.active_object=1;in.active_enabled=1;in.validation=0;
 gpm2_panel_create_pair(&in,&out);CHECK(out.create_calls==2&&out.callbacks[0]==0x4f69f0&&out.callbacks[1]==0x4f6ac0&&out.command_calls==2&&out.command_subtypes[0]==1&&out.command_subtypes[1]==5&&out.bitmap_calls==2&&out.helper_a_calls==1&&out.helper_b_calls==1&&out.layout_calls==1&&out.clear_calls==2);
 in.create3_ok=0;in.create7_ok=0;gpm2_panel_create_pair(&in,&out);CHECK(out.create_calls==2&&out.command_calls==0&&out.clear_calls==0);
 in.create3_ok=1;gpm2_panel3_paint(&in,&out);CHECK(out.validation_calls==1&&out.paint_calls==1&&out.final_calls==1);in.validation=-1;gpm2_panel3_paint(&in,&out);CHECK(out.final_calls==0);in.validation=0;in.active_object=0;gpm2_panel3_paint(&in,&out);CHECK(out.paint_calls==0&&out.final_calls==1);in.type3_slot=-1;in.active_object=1;gpm2_panel3_paint(&in,&out);CHECK(out.validation_calls==0&&out.paint_calls==0&&out.final_calls==0);
}

static void test_wave278_record_layout(void){
 gpm2_record_layout_in_t in;gpm2_record_layout_out_t out;memset(&in,0,sizeof(in));in.type1_slot=2;in.enabled=1;in.current_mode=3;in.override_mode=3;in.record_width=50;in.record_height=40;in.client_width=100;in.client_height=80;in.empty_byte=1;
 gpm2_record_layout(&in,&out);CHECK(out.effective_mode==3&&out.x==25&&out.y==20&&out.width==50&&out.height==40&&out.rect_calls==1&&out.rect_mode==6&&out.validation_calls==0);
 in.record_width=800;in.record_height=700;gpm2_record_layout(&in,&out);CHECK(out.x==590&&out.y==360);
 in.record_width=0;in.record_height=0;gpm2_record_layout(&in,&out);CHECK(out.x==0&&out.y==0);
 in.record_width=50;in.record_height=40;in.override_flag=0;in.override_mode=9;in.override_ok=1;gpm2_record_layout(&in,&out);CHECK(out.effective_mode==9);
 in.empty_byte=0;in.validation=0;gpm2_record_layout(&in,&out);CHECK(out.validation_calls==1&&out.clear_calls==1&&out.final_calls==1);in.validation=-1;gpm2_record_layout(&in,&out);CHECK(out.final_calls==0);
 in.type1_slot=0;gpm2_record_layout(&in,&out);CHECK(out.rect_calls==0&&out.validation_calls==0);
}

static void test_wave277_record_nav(void){
 gpm2_record_nav_in_t in;gpm2_record_nav_out_t out;uint32_t i;memset(&in,0,sizeof(in));in.type1_present=1;in.match_byte=7;for(i=0;i<40;i++)in.table[i]=0;
 gpm2_record_text_update(&in,&out);CHECK(out.text_init_calls==1&&out.window_update_calls==1);in.type1_present=0;gpm2_record_text_update(&in,&out);CHECK(out.window_update_calls==0);
 in.type1_present=1;in.event=0x25;in.current_mode=3;in.override_mode=3;in.override_flag=0;in.table[4]=7;gpm2_record_navigate(&in,&out);CHECK(out.start_mode==3&&out.candidate==4&&out.steps==1&&out.finish_calls==2&&out.reset_override==0);
 in.override_flag=1;in.current_mode=5;in.override_mode=3;in.table[6]=7;gpm2_record_navigate(&in,&out);CHECK(out.start_mode==5&&out.candidate==6&&out.reset_override==1);
 in.override_flag=0;in.current_mode=0x26;in.override_mode=0x26;in.table[0]=7;gpm2_record_navigate(&in,&out);CHECK(out.candidate==0);
 in.event=0x27;in.current_mode=2;in.override_mode=2;in.table[1]=7;gpm2_record_navigate(&in,&out);CHECK(out.candidate==1);in.current_mode=0;in.override_mode=0;in.table[0x26]=7;gpm2_record_navigate(&in,&out);CHECK(out.candidate==0x26);
 in.event=9;gpm2_record_navigate(&in,&out);CHECK(out.finish_calls==0&&out.steps==0);
}

static void test_wave276_record_text(void){
 gpm2_record_text_in_t in;gpm2_record_text_out_t out;memset(&in,0,sizeof(in));in.mode=-1;gpm2_record_text_init(&in,&out);CHECK(out.effective_mode==-1&&out.direct_copy==1&&out.format_copy==0&&out.resource_id==0x2521);
 in.mode=3;gpm2_record_text_init(&in,&out);CHECK(out.effective_mode==3&&out.direct_copy==0&&out.format_copy==1&&out.lookup_stride==1542);
 in.override_flag=0;in.override_mode=9;in.override_ok=1;gpm2_record_text_init(&in,&out);CHECK(out.effective_mode==9);in.override_ok=0;gpm2_record_text_init(&in,&out);CHECK(out.effective_mode==3);
 gpm2_mode_record_init(&out);CHECK(out.command_kind==0xc&&out.callback==0x4f6650&&out.child_count==3);
}

static void test_wave275_window_rect(void){
 gpm2_window_rect_in_t in;gpm2_window_rect_out_t out;uint32_t i;memset(&in,0,sizeof(in));for(i=0;i<7;i++){in.objects[i]=0x20+i;in.enabled[i]=1;}in.validation=0;
 CHECK(gpm2_window_find_object(0x22,&in)==2&&gpm2_window_find_object(0x99,&in)==-1);in.enabled[3]=0;CHECK(gpm2_window_find_object(0x23,&in)==-1);in.enabled[3]=1;
 gpm2_window_refresh_object(0x22,&in,&out);CHECK(out.index==2&&out.validation_calls==1&&out.validation_slot==2&&out.middle_calls==1&&out.final_calls==1);in.validation=-1;gpm2_window_refresh_object(0x22,&in,&out);CHECK(out.final_calls==0);gpm2_window_refresh_object(0x99,&in,&out);CHECK(out.validation_calls==0&&out.middle_calls==0);
 in.validation=0;in.flags=4;gpm2_window_invalidate_current(&in,&out);CHECK(out.clear_calls==1&&out.rect_calls==0);in.flags=1;gpm2_window_invalidate_current(&in,&out);CHECK(out.callback_calls==1&&out.rect_calls==0);in.flags=9;gpm2_window_invalidate_current(&in,&out);CHECK(out.rect_calls==1&&out.rect_mode==0);in.flags=0;gpm2_window_invalidate_current(&in,&out);CHECK(out.rect_calls==1);
 gpm2_window_invalidate_rect(&out);CHECK(out.rect_calls==1&&out.rect_mode==0);
 gpm2_window_move_object(0x22,&in,&out);CHECK(out.validation_slot==0&&out.rect_calls==1&&out.rect_mode==2&&out.final_calls==1);
}

static void test_wave274_slot_query(void){
 gpm2_slot_query_in_t in;gpm2_slot_query_out_t out;uint32_t i;memset(&in,0,sizeof(in));for(i=0;i<7;i++){in.objects[i]=1;in.enabled[i]=1;in.types[i]=i+10;}
 CHECK(gpm2_slot_active_query(0,&in)==1&&gpm2_slot_active_query(6,&in)==1&&gpm2_slot_active_query(7,&in)==0&&gpm2_slot_active_query(-1,&in)==0);in.objects[2]=0;CHECK(gpm2_slot_active_query(2,&in)==0);
 CHECK(gpm2_slot_find_type(12,&in)==2&&gpm2_slot_find_type(99,&in)==-1);in.enabled[3]=0;CHECK(gpm2_slot_find_type(13,&in)==-1);
 CHECK(gpm2_slot_type_active(12,&in,&out)==0&&out.index==2&&out.lookup_calls==1);in.objects[2]=1;in.enabled[2]=0;CHECK(gpm2_slot_type_active(12,&in,&out)==0&&out.index==-1);
}

static void test_wave273_slot_visibility(void){
 gpm2_slot_visibility_in_t in;gpm2_slot_visibility_out_t out;memset(&in,0,sizeof(in));in.object=1;in.enabled=1;in.validation=0;
 gpm2_slot_hide(-1,&in,&out);CHECK(out.hide_calls==0);gpm2_slot_hide(2,&in,&out);CHECK(out.hide_calls==1);in.enabled=0;gpm2_slot_hide(2,&in,&out);CHECK(out.hide_calls==0);
 in.enabled=1;gpm2_slot_refresh(-1,&in,&out);CHECK(out.validation_calls==0&&out.middle_calls==0&&out.final_calls==0);gpm2_slot_refresh(2,&in,&out);CHECK(out.validation_calls==1&&out.middle_calls==1&&out.final_calls==1);in.validation=-1;gpm2_slot_refresh(2,&in,&out);CHECK(out.middle_calls==1&&out.final_calls==0);
}

static void test_wave272_slot_loops(void){
 gpm2_slot_loop_in_t in;gpm2_slot_loop_out_t out;uint32_t i;memset(&in,0,sizeof(in));in.byte_flag=1;in.type=2;in.object=1;in.enabled=1;in.current_equal=1;
 gpm2_slot_one_a(5,&out);CHECK(out.count5770==1&&out.calls5770[0]==5);gpm2_slot_all_a(&out);CHECK(out.count5770==7);for(i=0;i<7;i++)CHECK(out.calls5770[i]==i+1);
 gpm2_slot_all_b(&in,&out);CHECK(out.count56e0==7&&out.helper7d80==1);in.current_equal=0;gpm2_slot_all_b(&in,&out);CHECK(out.helper7d80==0);
 gpm2_slot_all_c(&in,&out);CHECK(out.count5610==7&&out.final50e0==1);in.byte_flag=0;gpm2_slot_all_c(&in,&out);CHECK(out.count5610==0&&out.final50e0==1);
 in.byte_flag=1;gpm2_slot_show(-1,&in,&out);CHECK(out.show_calls==0);gpm2_slot_show(2,&in,&out);CHECK(out.show_calls==1);in.type=1;in.mode_byte=0xb;in.special_active=1;gpm2_slot_show(2,&in,&out);CHECK(out.show_calls==1);in.special_active=0;gpm2_slot_show(2,&in,&out);CHECK(out.show_calls==0);
}

static void test_wave271_window_release(void){
 gpm2_window_release_in_t in;gpm2_window_release_out_t out;memset(&in,0,sizeof(in));in.type=1;in.special_active=1;
 gpm2_window_release(0,&in,&out);CHECK(out.early_exit==1&&out.release_calls==0);
 gpm2_window_release(2,&in,&out);CHECK(out.early_exit==0&&out.release_calls==2&&out.destroy_calls==1&&out.zeroed_fields==4&&out.command_kind==4&&out.command_calls==1&&out.deep_calls==1&&out.redraw_calls==1);
 in.type=3;gpm2_window_release(2,&in,&out);CHECK(out.child_close_type==7&&out.command_kind==1);in.type=7;gpm2_window_release(2,&in,&out);CHECK(out.child_close_type==3&&out.command_kind==5);
 in.type=2;gpm2_window_release(2,&in,&out);CHECK(out.command_calls==0&&out.redraw_calls==1);in.type=7;gpm2_window_release(2,&in,&out);CHECK(out.redraw_calls==0);
 in.type=5;in.special_active=0;gpm2_window_release(2,&in,&out);CHECK(out.command_kind==3&&out.redraw_calls==0);
}

static void test_wave270_window_destroy(void){
 gpm2_window_destroy_in_t in;gpm2_window_destroy_out_t out;memset(&in,0,sizeof(in));in.slot_valid=1;in.object=1;in.enabled=1;in.owner=1;in.peer=1;
 gpm2_window_destroy_deep(2,&in,&out);CHECK(out.owner_messages==2&&out.update_calls==1&&out.destroy_calls==1&&out.final_calls==1);
 in.owner=0;gpm2_window_destroy_deep(2,&in,&out);CHECK(out.owner_messages==0&&out.update_calls==1&&out.destroy_calls==1);
 in.owner=1;in.enabled=0;gpm2_window_destroy_deep(2,&in,&out);CHECK(out.owner_messages==0&&out.update_calls==0&&out.destroy_calls==0&&out.final_calls==0);
 in.enabled=1;gpm2_window_destroy_gate(-1,&in,&out);CHECK(out.forwarded==0&&out.destroy_calls==0);gpm2_window_destroy_gate(3,&in,&out);CHECK(out.forwarded==1);
 in.object=0;gpm2_window_destroy_gate(3,&in,&out);CHECK(out.forwarded==0);
}

static void test_wave269_window_small(void){
 gpm2_window_small_out_t out;uint32_t h[8]={0,9,0,9,9,0,9,0};uint32_t i;
 gpm2_window_small_init(&out);CHECK(out.class_style==0x1003&&out.class_callback==0x4f5950&&out.init_extra0==0&&out.init_extra1==0);
 gpm2_window_small_all(&out);CHECK(out.cleanup_calls==8);for(i=0;i<8;i++)CHECK(out.cleanup_args[i]==i);
 gpm2_window_small_scan(h,9,&out);CHECK(out.cleanup_calls==4&&out.cleanup_args[0]==1&&out.cleanup_args[1]==3&&out.cleanup_args[2]==4&&out.cleanup_args[3]==6);
 gpm2_window_small_one(5,&out);CHECK(out.cleanup_calls==1&&out.cleanup_args[0]==5);
 gpm2_window_small_close(&out);CHECK(out.cleanup_calls==8&&out.unregister_calls==1);
}

static void test_wave268_table_input(void){
 gpm2_table_input_in_t in;gpm2_table_input_out_t out;memset(&in,0,sizeof(in));in.command=1;in.length=5;
 gpm2_table_input(0,&in,&out);CHECK(out.close_calls==1&&out.redraw_lane==0&&out.detail_calls==0);
 gpm2_table_input(1,&in,&out);CHECK(out.close_calls==0&&out.redraw_lane==1&&out.redraw_target==0x4f38d0&&out.detail_calls==0);
 gpm2_table_input(2,&in,&out);CHECK(out.length_out==6&&out.update_calls==1&&out.detail_calls==1);
 in.length=99;gpm2_table_input(2,&in,&out);CHECK(out.length_out==100);in.length=100;gpm2_table_input(2,&in,&out);CHECK(out.length_out==100&&out.update_calls==0);
 in.length=2;gpm2_table_input(3,&in,&out);CHECK(out.length_out==1&&out.update_calls==1);in.length=1;gpm2_table_input(3,&in,&out);CHECK(out.length_out==1&&out.update_calls==0);
 in.length=150;gpm2_table_input(4,&in,&out);CHECK(out.length_out==100&&out.update_calls==1);in.length=0;gpm2_table_input(4,&in,&out);CHECK(out.length_out==1);in.length=20;gpm2_table_input(4,&in,&out);CHECK(out.length_out==20);
 in.command=4;in.length=5;gpm2_table_input(1,&in,&out);CHECK(out.redraw_target==0x4f4600);gpm2_table_input(9,&in,&out);CHECK(out.close_calls==0&&out.redraw_lane==0&&out.detail_calls==0);
}

static void test_wave267_detail_dispatch(void){
 gpm2_detail_dispatch_out_t out;gpm2_detail_dispatch(1,7,&out);CHECK(out.lane_index==0&&out.target==0x4f0ca0&&out.passed_arg==7&&out.calls==1);gpm2_detail_dispatch(2,8,&out);CHECK(out.lane_index==1&&out.target==0x4f1a20);gpm2_detail_dispatch(3,9,&out);CHECK(out.lane_index==2&&out.target==0x4f1e20);gpm2_detail_dispatch(4,10,&out);CHECK(out.lane_index==3&&out.target==0x4f2c30);gpm2_detail_dispatch(0,11,&out);CHECK(out.calls==0&&out.target==0);
}

static void test_wave266_table_paint(void){
 gpm2_table_paint_in_t in;gpm2_table_paint_out_t out;uint32_t i;memset(&in,0,sizeof(in));in.command=1;in.target=2;for(i=0;i<14;i++){in.states[i]=1;in.selections[i]=(i<5)?2:0;}in.states[1]=2;gpm2_table_paint(&in,&out);
 CHECK(out.lane_index==0&&out.selection_offset==0x3c&&out.painted==4&&out.paint_index[0]==0&&out.paint_index[1]==2&&out.paint_index[2]==3&&out.paint_index[3]==4&&out.paint_x[0]==0x28&&out.paint_x[1]==0x70&&out.paint_x[2]==0xb8&&out.paint_x[3]==0x28&&out.paint_y[0]==0x32&&out.paint_y[2]==0x32&&out.paint_y[3]==0x46&&out.empty_draws==0&&out.footer_draws==2&&out.final_callback==0x4f3660&&out.final_arg==0);
 in.command=4;memset(&out,0,sizeof(out));gpm2_table_paint(&in,&out);CHECK(out.lane_index==3&&out.selection_offset==0x50);in.target=9;memset(&out,0,sizeof(out));gpm2_table_paint(&in,&out);CHECK(out.painted==0&&out.empty_draws==1);
}

static void test_wave265_table_dispatch(void){
 gpm2_table_dispatch_in_t in;gpm2_table_dispatch_out_t out;memset(&in,0,sizeof(in));in.index_69c998=2;in.table[2]=0x55;gpm2_table_dispatch(1,&in,&out);CHECK(out.stored_command==1&&out.lane_index==0&&out.resource_id==0x22eb&&out.table_base==0x6bec10&&out.table_value==0x55&&out.first_callback==0x4f36f0&&out.second_callback==0x4f3110&&out.create_events==4&&out.draw_events==2&&out.finish_calls==1);
 gpm2_table_dispatch(2,&in,&out);CHECK(out.lane_index==1&&out.resource_id==0x22f8&&out.table_base==0x6e8b10);gpm2_table_dispatch(3,&in,&out);CHECK(out.lane_index==2&&out.resource_id==0x3aaa&&out.table_base==0x6be750);gpm2_table_dispatch(4,&in,&out);CHECK(out.lane_index==3&&out.resource_id==0x277e&&out.table_base==0x6dfa30);gpm2_table_dispatch(0,&in,&out);CHECK(out.lane_index==0xffffffff&&out.resource_id==0&&out.table_value==0&&out.create_events==4);
}

static void test_wave264_scaled_range_helpers(void){
 {gpm2_scaled_four_in_t in;gpm2_scaled_four_out_t out;memset(&in,0,sizeof(in));in.table[2]=1000;CHECK(gpm2_scaled_four_table_call_b(2,33,&in,&out)==1000&&out.table_value==1000&&out.scaled==12&&out.third==0xfa);}
 {gpm2_range_validate_out_t out;memset(&out,0,sizeof(out));CHECK(gpm2_range_validate_1_16(0,&out)==0&&out.resource_calls==2&&out.dialog_calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_range_validate_1_16(1,&out)==1&&out.resource_calls==0&&out.dialog_calls==0);memset(&out,0,sizeof(out));CHECK(gpm2_range_validate_1_16(16,&out)==1);memset(&out,0,sizeof(out));CHECK(gpm2_range_validate_1_16(17,&out)==0);memset(&out,0,sizeof(out));CHECK(gpm2_range_validate_1_16(-1,&out)==0);}
}

static void test_wave263_ranked_six_ui(void){
 gpm2_ranked_six_ui_in_t in;gpm2_ranked_six_ui_out_t out;memset(&in,0,sizeof(in));in.scores[0]=5;in.scores[1]=1;in.scores[2]=9;in.scores[3]=0;in.scores[4]=3;in.count_6dc7e0=8;in.mode_645d02=10;in.selected=9;in.source_6e8ed0=0x4567;gpm2_ranked_six_ui(&in,&out);
 CHECK(out.order[0]==2&&out.order[1]==0&&out.order[2]==4&&out.order[3]==1&&out.order[4]==3&&out.scores_out[0]==1&&out.scores_out[4]==10&&out.count_out==8&&out.selected_out==5&&out.copied_source==0x4567&&out.loader_events==1&&out.callback_base==0x407550&&out.main_events==1&&out.child_events==6&&out.child_y[0]==0x55&&out.child_y[1]==0x7b&&out.child_y[4]==0xed&&out.child_y[5]==0x115&&out.child_ptr[0]==0x6dfa30+2*36&&out.child_ptr[1]==0x6dfa30+0*36&&out.child_ptr[5]==0x6dfa30+0xb4&&out.finalize_call==0x450010&&out.close_events==1&&out.special_arg==0x1b);
 in.mode_645d02=9;in.selected=3;memset(&out,0,sizeof(out));gpm2_ranked_six_ui(&in,&out);CHECK(out.callback_base==0x40bd00&&out.selected_out==3&&out.finalize_call==0x4508b0);
}

static void test_wave262_scale_count_helpers(void){
 uint8_t states[14],selections[14];uint32_t i;for(i=0;i<14;i++){states[i]=1;selections[i]=(uint8_t)(i%5);}
 CHECK(gpm2_inverse_scale_quantized(10,33,0)==6);CHECK(gpm2_inverse_scale_quantized(10,33,1)==6);CHECK(gpm2_inverse_scale_quantized(10,33,4)==8);CHECK(gpm2_inverse_scale_quantized(10,33,5)==10);
 CHECK(gpm2_signed_scale_select(10,33,0)==13);CHECK(gpm2_signed_scale_select(10,-33,0)==6);CHECK(gpm2_signed_scale_select(10,33,4)==16);CHECK(gpm2_signed_scale_select(10,-33,4)==8);
 CHECK(gpm2_participation_count_c(2,states,selections)==3);CHECK(gpm2_spacing_variant_c(2,states,selections)==0x14);selections[1]=2;CHECK(gpm2_participation_count_c(2,states,selections)==4);CHECK(gpm2_spacing_variant_c(2,states,selections)==0x12);selections[0]=2;selections[3]=2;CHECK(gpm2_participation_count_c(2,states,selections)==6);CHECK(gpm2_spacing_variant_c(2,states,selections)==0x10);
 {gpm2_scaled_four_in_t in;gpm2_scaled_four_out_t out;memset(&in,0,sizeof(in));in.table[2]=1000;CHECK(gpm2_scaled_four_table_call(2,33,&in,&out)==1000&&out.table_value==1000&&out.scaled==14&&out.third==0xfa);}
}

static void test_wave261_helper_variants(void){
 uint8_t states[14],selections[14];uint32_t i;for(i=0;i<14;i++){states[i]=1;selections[i]=(uint8_t)(i%5);}
 {gpm2_scaled_call_in_t in;gpm2_scaled_call_out_t out;memset(&in,0,sizeof(in));in.table[3]=0x4321;in.helper_result=0x88;CHECK(gpm2_scaled_table_call_b(3,33,&in,&out)==0x88&&out.table_value==0x4321&&out.scaled==15&&out.third==0xfa);}
 CHECK(gpm2_participation_count_b(2,states,selections)==3);selections[1]=2;CHECK(gpm2_participation_count_b(2,states,selections)==4);CHECK(gpm2_spacing_variant_b(2,states,selections)==0x10);selections[1]=0;CHECK(gpm2_participation_count_b(2,states,selections)==3);CHECK(gpm2_spacing_variant_b(2,states,selections)==0x12);
 CHECK(gpm2_unsigned_round_helper(10,33,0)==13);CHECK(gpm2_unsigned_round_helper(10,33,1)==13);CHECK(gpm2_unsigned_round_helper(10,33,4)==16);CHECK(gpm2_unsigned_round_helper(10,33,5)==15);
 {gpm2_capped_random_in_t in;gpm2_capped_random_out_t out;memset(&in,0,sizeof(in));gpm2_capped_random_distribution(&in,&out);CHECK(out.draws==16&&out.counts[0]==5&&out.counts[1]==5&&out.counts[2]==5&&out.counts[3]==1&&out.counts[4]==0&&out.values[0]==0&&out.values[4]==0&&out.values[5]==1&&out.values[9]==1&&out.values[10]==2&&out.values[14]==2&&out.values[15]==3);}
}

static void test_wave260_five_fixed_ui(void){
 gpm2_five_fixed_ui_in_t in;gpm2_five_fixed_ui_out_t out;memset(&in,0,sizeof(in));in.count_6dc7e0=7;in.mode_645d02=10;in.random_value=13107;gpm2_five_fixed_ui(&in,&out);
 CHECK(out.count_out==7&&out.callback_base==0x407550&&out.main_events==1&&out.child_events==5&&out.child_y[0]==0x57&&out.child_y[1]==0x7f&&out.child_y[2]==0xa7&&out.child_y[3]==0xcf&&out.child_y[4]==0xf7&&out.child_ptr[0]==0x6e8b10&&out.child_ptr[1]==0x6e8b34&&out.child_ptr[4]==0x6e8ba0&&out.finalize_call==0x450010&&out.random_quotient==2&&out.close_events==1&&out.special_arg==0x1f);
 in.mode_645d02=9;memset(&out,0,sizeof(out));gpm2_five_fixed_ui(&in,&out);CHECK(out.callback_base==0x40bd00&&out.finalize_call==0x4508b0);
}

static void test_wave259_scaled_table_call(void){
 gpm2_scaled_call_in_t in;gpm2_scaled_call_out_t out;memset(&in,0,sizeof(in));in.table[2]=0x1234;in.helper_result=0x77;CHECK(gpm2_scaled_table_call(2,33,&in,&out)==0x77&&out.table_value==0x1234&&out.scaled==15&&out.third==0xfa);CHECK(gpm2_scaled_table_call(2,-33,&in,&out)==0x77&&out.scaled==-25);
}

static void test_wave258_participation_random(void){
 uint8_t states[14],selections[14];uint32_t i;for(i=0;i<14;i++){states[i]=1;selections[i]=(uint8_t)(i%5);}states[4]=2;selections[4]=2;
 CHECK(gpm2_participation_count(2,states,selections)==3);CHECK(gpm2_spacing_for_participants(2,states,selections)==0x14);selections[1]=2;CHECK(gpm2_participation_count(2,states,selections)==4);CHECK(gpm2_spacing_for_participants(2,states,selections)==0x12);selections[3]=2;CHECK(gpm2_participation_count(2,states,selections)==5);CHECK(gpm2_spacing_for_participants(2,states,selections)==0x10);
 {gpm2_random_assign_in_t in;gpm2_random_assign_out_t out;memset(&in,0,sizeof(in));in.randoms[0]=0;in.randoms[1]=0;in.randoms[2]=3277;in.randoms[3]=6554;in.randoms[4]=9831;in.randoms[5]=13107;gpm2_random_assign(&in,&out);CHECK(out.values[0]==0&&out.values[1]==1&&out.values[2]==2&&out.values[3]==3&&out.values[4]==4&&out.draws==6);}
}

static void test_wave257_table_render(void){
 gpm2_table_render_in_t in;gpm2_table_render_out_t out;uint32_t i;memset(&in,0,sizeof(in));in.selected=2;in.detail_color=0x33;for(i=0;i<14;i++){in.states[i]=1;in.selections[i]=(uint8_t)(i%5);}in.states[4]=2;in.selections[4]=2;gpm2_table_render(&in,&out);
 CHECK(out.row_count==5&&out.row_color[0]==11&&out.row_color[2]==100&&out.row_y[0]==0x5c&&out.row_y[1]==0x82&&out.row_y[4]==0xf4&&out.row_count_result[0]==3&&out.row_count_result[2]==3&&out.detail_calls==1&&out.detail_first==2&&out.detail_ptr==0x6be750+2*36&&out.detail_third==0x33);
 in.selected=5;memset(&out,0,sizeof(out));gpm2_table_render(&in,&out);CHECK(out.detail_calls==1&&out.detail_first==-1&&out.detail_ptr==0&&out.detail_third==0);
}

static void test_wave256_threshold_check(void){
 gpm2_threshold_in_t in;gpm2_threshold_out_t out;memset(&in,0,sizeof(in));in.row=2;in.score=3;CHECK(gpm2_threshold_check(&in,&out)==0&&out.scaled==3000000&&out.row_limit==2&&out.resource_calls==2&&out.format_calls==1&&out.dialog_calls==1);in.row=3;memset(&out,0,sizeof(out));CHECK(gpm2_threshold_check(&in,&out)==1&&out.scaled==3000000&&out.row_limit==3&&out.resource_calls==0);in.row=4;memset(&out,0,sizeof(out));CHECK(gpm2_threshold_check(&in,&out)==1&&out.scaled==3000000&&out.row_limit==4&&out.resource_calls==0&&out.format_calls==0&&out.dialog_calls==0);
}

static void test_wave255_ranked_ui(void){
 gpm2_ranked_ui_in_t in;gpm2_ranked_ui_out_t out;memset(&in,0,sizeof(in));in.scores[0]=5;in.scores[1]=1;in.scores[2]=9;in.scores[3]=0;in.scores[4]=3;in.count_6dc7e0=4;in.mode_645d02=10;gpm2_ranked_ui(&in,&out);
 CHECK(out.order[0]==2&&out.order[1]==0&&out.order[2]==4&&out.order[3]==1&&out.order[4]==3&&out.scores_out[0]==1&&out.scores_out[4]==10&&out.count_out==4&&out.callback_base==0x407550&&out.main_events==1&&out.child_events==5&&out.child_y[0]==0x56&&out.child_y[1]==0x7c&&out.child_ptr[0]==0x6bec10+2*36&&out.child_ptr[1]==0x6bec10+0*36&&out.finalize_call==0x450010&&out.close_events==1&&out.special_arg==0x19);
 in.mode_645d02=9;memset(&out,0,sizeof(out));gpm2_ranked_ui(&in,&out);CHECK(out.callback_base==0x40bd00&&out.finalize_call==0x4508b0);
}

static void test_wave254_mode_dispatch_ui(void){
 {gpm2_mode_dispatch_in_t in;gpm2_mode_dispatch_out_t out;memset(&in,0,sizeof(in));in.source_6e8ed0=0x1234;in.count_6dc7e0=2;in.table[926*2]=0x77;gpm2_mode_dispatch(0,&in,&out);CHECK(out.copied_source==0x1234&&out.loader_events==1&&out.count_out==2&&out.selected_byte==0x77&&out.lane==0x451710);gpm2_mode_dispatch(1,&in,&out);CHECK(out.lane==0x4eff60);gpm2_mode_dispatch(2,&in,&out);CHECK(out.lane==0x4ef440);gpm2_mode_dispatch(3,&in,&out);CHECK(out.lane==0x4f0f90);gpm2_mode_dispatch(4,&in,&out);CHECK(out.lane==0x4f2070);gpm2_mode_dispatch(5,&in,&out);CHECK(out.lane==0);}
 {gpm2_mode_ui_in_t in;gpm2_mode_ui_out_t out;memset(&in,0,sizeof(in));in.count_6dc7e0=3;in.mode_645d02=10;in.flags_6b4754=8;gpm2_mode_ui(&in,&out);CHECK(out.count_out==3&&out.callback_base==0x407550&&out.main_events==1&&out.child_events==5&&out.child_y[0]==0x58&&out.child_y[1]==0x7e&&out.child_ptr[0]==0x6be750&&out.child_ptr[1]==0x6be774&&out.finalize_call==0x450010&&out.close_events==1&&out.special_events==1);in.mode_645d02=9;in.flags_6b4754=0;memset(&out,0,sizeof(out));gpm2_mode_ui(&in,&out);CHECK(out.callback_base==0x40bd00&&out.finalize_call==0x4508b0&&out.special_events==0);}
}

static void test_wave253_line_text_ui(void){
 {gpm2_line_text_out_t out;gpm2_line_text_paint("ab\ncd",&out);CHECK(out.box_events==1&&out.color==0xb&&out.draw_count==2&&out.y[0]==400&&out.y[1]==415);}
 {gpm2_ui_chain_out_t o;gpm2_ui2_f0e0(&o);CHECK(o.n==5&&o.seq[0]==0x4a2100&&o.seq[1]==0x411d80&&o.seq[2]==0x4ef170&&o.seq[3]==0x44d6a0&&o.seq[4]==0x4076e0);gpm2_ui2_f140(&o);CHECK(o.n==4&&o.seq[0]==0x4b3f60&&o.seq[1]==0x4a2100&&o.seq[2]==0x4076a0&&o.seq[3]==0x43b8a0);}
 {gpm2_ui_chain_out_t o;gpm2_ui2_f280(&o);CHECK(o.n==1&&o.seq[0]==0x4ef290);gpm2_ui2_f290(&o);CHECK(o.n==2&&o.seq[0]==0x4b3f60&&o.seq[1]==0x4eeb30);}
 {gpm2_ui_chain_out_t o;gpm2_ui2_f2b0(&o);CHECK(o.n==4&&o.seq[0]==0x44e0e0&&o.seq[1]==0x44e7c0&&o.seq[2]==0x44ead0&&o.seq[3]==0x4076e0);gpm2_ui2_f310(&o);CHECK(o.n==2&&o.seq[0]==0x411d80&&o.seq[1]==0x4ef170);gpm2_ui2_f330(&o);CHECK(o.n==2&&o.seq[0]==0x4076a0&&o.seq[1]==0x4a2100);gpm2_ui2_f350(&o);CHECK(o.n==1&&o.seq[0]==0x40b0a0);}
}

static void test_wave252_marker_renderer(void){
 {gpm2_marker_render_in_t in;gpm2_marker_render_out_t out;memset(&in,0,sizeof(in));in.tick=1;in.cycle=1;in.count=1;in.lengths[0]=1;in.chars[0]='a';gpm2_marker_render(&in,&out);CHECK(out.skipped==1&&out.tick_out==2&&out.format_events==0&&out.draw_events==0);}
 {gpm2_marker_render_in_t in;gpm2_marker_render_out_t out;memset(&in,0,sizeof(in));in.tick=2;in.cycle=1;in.count=2;in.lengths[0]=1;in.lengths[1]=1;in.chars[0]='a';in.chars[1]='b';gpm2_marker_render(&in,&out);CHECK(out.skipped==0&&out.tick_out==0&&out.format_events==1&&out.text_events==1&&out.char_events==1&&out.draw_events==2&&out.invalidate_events==1&&out.index_out==1&&out.cycle_out==2);in.cycle=20;in.index=2;in.lengths[2]=1;memset(&out,0,sizeof(out));gpm2_marker_render(&in,&out);CHECK(out.cycle_out==1&&out.index_out==0&&out.refresh_events==1);}
 {gpm2_ui_chain_out_t out;gpm2_marker_refresh_callback(0,&out);CHECK(out.n==4&&out.seq[0]==0x407920);}
}

static void test_wave251_scroll_and_markers(void){
 {gpm2_scroll_text_in_t in;gpm2_scroll_text_out_t out;memset(&in,0,sizeof(in));in.y=350;in.index=0;gpm2_scroll_text(&in,&out);CHECK(out.draw_events==1&&out.y_out==346&&out.index_out==1&&out.invalidate_events==1);in.y=30;in.index=105;memset(&out,0,sizeof(out));gpm2_scroll_text(&in,&out);CHECK(out.draw_events==1&&out.y_out==61&&out.index_out==107&&out.invalidate_events==1);}
 {gpm2_marker_parse_in_t in;gpm2_marker_parse_out_t out;memset(&in,0,sizeof(in));in.chars[0]='a';in.chars[1]='-';in.chars[2]='b';in.chars[3]='!';gpm2_marker_parse(&in,&out);CHECK(out.count==1&&out.starts[0]==0&&out.lengths[0]==1&&out.clear1==0&&out.clear2==0);memset(&in,0,sizeof(in));in.chars[0]='!';memset(&out,0,sizeof(out));gpm2_marker_parse(&in,&out);CHECK(out.count==0);}
}

static void test_wave250_ui_chain(void){
 {gpm2_ui_chain_out_t o;gpm2_ui_chain_a30(9,&o);CHECK(o.n==1&&o.seq[0]==0x44e090);gpm2_ui_chain_a30(0,&o);CHECK(o.n==0);}
 {gpm2_ui_chain_out_t o;gpm2_ui_chain_a60(&o);CHECK(o.n==1&&o.seq[0]==0x4eea70);gpm2_ui_chain_a70(&o);CHECK(o.n==5&&o.seq[0]==0x4a2100&&o.seq[1]==0x44e0e0&&o.seq[2]==0x44e7c0&&o.seq[3]==0x44ead0&&o.seq[4]==0x4eead0);}
 {gpm2_ui_chain_out_t o;gpm2_ui_chain_ad0(&o);CHECK(o.n==2&&o.seq[0]==0x411d80&&o.seq[1]==0x4076e0);gpm2_ui_chain_b00(&o);CHECK(o.n==2&&o.seq[0]==0x4a2100&&o.seq[1]==0x4ef280);}
 {gpm2_ui_chain_out_t o;gpm2_ui_chain_b30(0x123,&o);CHECK(o.n==4&&o.seq[0]==0x4a2100&&o.seq[1]==0x403340&&o.seq[2]==0x411d80&&o.seq[3]==0x4076e0);}
 {gpm2_ui_chain_out_t o;gpm2_ui_chain_b90(0,&o);CHECK(o.n==4&&o.seq[0]==0x4a2100&&o.seq[1]==0x4b3e90&&o.seq[2]==0x4ed300&&o.seq[3]==0x4eebf0);gpm2_ui_chain_b90(1,&o);CHECK(o.n==3);}
 {gpm2_ui_chain_out_t o;gpm2_ui_chain_bf0(&o);CHECK(o.n==6&&o.seq[0]==0x4eede0&&o.seq[1]==0x4a2100&&o.seq[2]==0x44e0e0&&o.seq[3]==0x44e7c0&&o.seq[4]==0x44ead0&&o.seq[5]==0x407790);gpm2_ui_chain_c70(&o);CHECK(o.n==4&&o.seq[0]==0x407920&&o.seq[1]==0x44e0e0&&o.seq[2]==0x44e7c0&&o.seq[3]==0x44ead0);}
}

static void test_wave249_bitmap_helpers(void){
 {gpm2_bitmap_create_in_t in;gpm2_bitmap_create_out_t out;memset(&in,0,sizeof(in));in.init_result=1;in.dc=9;in.bitmap=7;gpm2_bitmap_create(0x140,0xc8,&in,&out);CHECK(out.neg_height==-200&&out.create_dc_events==1&&out.create_bitmap_events==1&&out.select_events==1&&out.delete_events==0&&out.result==9);in.bitmap=0;memset(&out,0,sizeof(out));gpm2_bitmap_create(0x140,0xc8,&in,&out);CHECK(out.delete_events==1&&out.result==0);in.init_result=0;memset(&out,0,sizeof(out));gpm2_bitmap_create(0x140,0xc8,&in,&out);CHECK(out.create_dc_events==0&&out.result==0);}
 {gpm2_bitmap_finish_in_t in;gpm2_bitmap_finish_out_t out;memset(&in,0,sizeof(in));in.dc=9;in.bitmap=7;in.old_object=3;in.reselect_result=1;in.info_result=1;gpm2_bitmap_finish(0x555,&in,&out);CHECK(out.select_events==2&&out.info_events==1&&out.memory_events==1&&out.memory_args[0]==9&&out.memory_args[1]==0&&out.memory_args[2]==0x100&&out.memory_args[3]==0x555&&out.result==1);in.info_result=0;memset(&out,0,sizeof(out));gpm2_bitmap_finish(0x555,&in,&out);CHECK(out.memory_events==0&&out.result==0);}
}

static void test_wave248_memory_file_helpers(void){
 {gpm2_mem_alloc_in_t in;gpm2_mem_alloc_out_t out;memset(&in,0,sizeof(in));in.alloc_handle=9;in.lock_ptr=0x777;gpm2_mem_alloc(100,&in,&out);CHECK(out.alloc_args[0]==0&&out.alloc_args[1]==100&&out.lock_events==1&&out.field0==0x777&&out.field4==0x777&&out.result==0);in.alloc_handle=0;memset(&out,0,sizeof(out));gpm2_mem_alloc(100,&in,&out);CHECK(out.lock_events==0&&out.result==-5);}
 {gpm2_mem_free_out_t out;gpm2_mem_free(9,&out);CHECK(out.unlock_events==1&&out.free_events==1);memset(&out,0,sizeof(out));gpm2_mem_free(0,&out);CHECK(out.unlock_events==0&&out.free_events==0);}
 {gpm2_file_open_in_t in;gpm2_file_open_out_t out;in.open_result=12;gpm2_file_open("abc",&in,&out);CHECK(out.handle_out==12&&out.result==0);in.open_result=-1;memset(&out,0,sizeof(out));gpm2_file_open("abc",&in,&out);CHECK(out.result==-4);}
 {gpm2_file_read_in_t in;gpm2_file_read_out_t out;in.bytes_read=16;gpm2_file_read(0x100,16,9,&in,&out);CHECK(out.args[0]==9&&out.args[1]==0x100&&out.args[2]==16&&out.result==0);in.bytes_read=15;memset(&out,0,sizeof(out));gpm2_file_read(0x100,16,9,&in,&out);CHECK(out.result==-6);}
 {gpm2_chunk_read_in_t in;gpm2_chunk_read_out_t out;memset(&in,0,sizeof(in));gpm2_chunk_read(0x10005,&in,&out);CHECK(out.count==2&&out.chunks[0]==0xfff0&&out.chunks[1]==0x15&&out.result==0);in.read_error=-9;memset(&out,0,sizeof(out));gpm2_chunk_read(0x10005,&in,&out);CHECK(out.count==1&&out.result==-9);}
}

static void test_wave247_draw_primitives(void){
 {gpm2_config_close_in_t in;gpm2_config_close_out_t out;in.handle=9;gpm2_config_close(&in,&out);CHECK(out.close_events==1&&out.end_out==0);in.handle=0;memset(&out,0,sizeof(out));gpm2_config_close(&in,&out);CHECK(out.close_events==0);}
 {gpm2_draw_buffer_t b;static const uint8_t lit[3]={7,8,9};memset(&b,0,sizeof(b));gpm2_draw_pixel(&b,3,2,0xaa);CHECK(b.buffer[643]==0xaa);memset(&b,0,sizeof(b));gpm2_draw_literal(&b,3,2,lit,3);CHECK(b.buffer[643]==7&&b.buffer[644]==8&&b.buffer[645]==9);memset(&b,0,sizeof(b));gpm2_draw_repeat(&b,3,2,0x55,3);CHECK(b.buffer[643]==0x55&&b.buffer[644]==0x55&&b.buffer[645]==0x55);memset(&b,0,sizeof(b));gpm2_draw_words(&b,4,1,0x1234,2);CHECK(b.buffer[324]==0x34&&b.buffer[325]==0x12&&b.buffer[326]==0x34&&b.buffer[327]==0x12);}
 {gpm2_empty_wrapper_out_t out;gpm2_empty_wrapper(3,4,5,&out);CHECK(out.empty_calls==1&&out.forwarded[0]==3&&out.forwarded[1]==4&&out.forwarded[2]==5&&out.discarded_sum==8);}
}

static void test_wave246_config_loader(void){
 {gpm2_config_load_in_t in;gpm2_config_load_out_t out;memset(&in,0,sizeof(in));in.contains_result=1;in.open1_result=9;in.validate_result=0;gpm2_config_load("abc",&in,&out);CHECK(out.contains_events==1&&out.open_events==1&&out.fallback_events==0&&out.read_events==1&&out.validate_events==1&&out.init_events==1&&out.result==1);}
 {gpm2_config_load_in_t in;gpm2_config_load_out_t out;memset(&in,0,sizeof(in));gpm2_config_load("",&in,&out);CHECK(out.contains_events==0&&out.open_events==0&&out.flag_out==0&&out.result==1);in.contains_result=1;in.open1_result=0;in.open2_result=7;in.validate_result=0;memset(&out,0,sizeof(out));gpm2_config_load("abc",&in,&out);CHECK(out.open_events==2&&out.fallback_events==1&&out.init_events==1);in.open2_result=0;memset(&out,0,sizeof(out));gpm2_config_load("abc",&in,&out);CHECK(out.result==0&&out.init_events==0);}
 {gpm2_config_load_in_t in;gpm2_config_load_out_t out;memset(&in,0,sizeof(in));in.contains_result=1;in.open1_result=9;in.validate_result=1;gpm2_config_load("abc",&in,&out);CHECK(out.result==0&&out.init_events==0);}
 {gpm2_config_table_in_t in;gpm2_config_table_out_t out;int i;memset(&in,0,sizeof(in));in.end_value=5;in.delay_value=2;for(i=0;i<3;i++){in.values[i][0]=(uint32_t)(10+i);in.values[i][1]=(uint32_t)(20+i);}gpm2_config_table_load(&in,&out);CHECK(out.end_out==5&&out.delay_out==2&&out.record_events==2&&out.values[0][0]==10&&out.values[1][1]==21&&out.values[2][1]==22&&out.nul_events==2);}
}

static void test_wave245_frame_decode_and_timer(void){
 {gpm2_frame_decode_in_t in;gpm2_frame_decode_out_t out;memset(&in,0,sizeof(in));in.validate_result=0;in.header0=0x10;in.header1=0xf1fa;in.frame_5b04ac=4;in.end_5b08d8=4;gpm2_frame_decode(&in,&out);CHECK(out.validate_events==1&&out.memory_events==0&&out.dispatch_events==0&&out.blit_kind==0x52&&out.end_events==1&&out.frame_out==5&&out.result==0);in.header1=0;memset(&out,0,sizeof(out));gpm2_frame_decode(&in,&out);CHECK(out.result==-3&&out.blit_kind==0&&out.frame_out==4);in.header1=0xf1fa;in.validate_result=-7;memset(&out,0,sizeof(out));gpm2_frame_decode(&in,&out);CHECK(out.result==-7&&out.blit_kind==0);}
 {gpm2_frame_decode_in_t in;gpm2_frame_decode_out_t out;memset(&in,0,sizeof(in));in.validate_result=0;in.header0=0x11;in.header1=0xf1fa;in.memory_result=0;in.decode_result=0;in.dispatch_result=2;in.flag_5b03e8=1;in.frame_5b04ac=9;in.end_5b08d8=9;in.delay_5b04a4=6;gpm2_frame_decode(&in,&out);CHECK(out.memory_events==1&&out.decode_events==1&&out.dispatch_events==1&&out.free_events==1&&out.result==6);}
 {gpm2_timer_frame_in_t in;gpm2_timer_frame_out_t out;memset(&in,0,sizeof(in));in.frame_5b04ac=1;in.end_5b08dc=2;in.first_decode_result=0;gpm2_timer_frame_callback(&in,&out);CHECK(out.first_decode_events==1&&out.reset_events==0&&out.second_decode_events==0&&out.cleanup_events==0);in.first_decode_result=-1;in.active_5b03ec=1;memset(&out,0,sizeof(out));gpm2_timer_frame_callback(&in,&out);CHECK(out.reset_events==1&&out.offset_events==1&&out.import_events==1&&out.second_decode_events==1&&out.frame_out==1);in.active_5b03ec=0;in.exit_7191ec=0;memset(&out,0,sizeof(out));gpm2_timer_frame_callback(&in,&out);CHECK(out.finish_events==1&&out.cleanup_events==1);}
}

static void test_wave244_blit_and_offset(void){
 {gpm2_blit_select_in_t in;gpm2_blit_select_out_t out;memset(&in,0,sizeof(in));in.obj_713cf4=1;in.window_5b03e0=0x10;in.width_5b08d0=3;in.height_5b0a84=4;in.x_5b04b8=5;in.y_5b04c4=6;in.target_6dacd0=7;in.flags_5b04bc=1;gpm2_blit_select(&in,&out);CHECK(out.map_events==1&&out.kind==0x6a&&out.args[0]==7&&out.args[1]==5&&out.args[2]==6&&out.args[3]==6&&out.args[4]==8&&out.args[5]==0x10&&out.args[8]==3&&out.args[9]==4);in.flags_5b04bc=2;memset(&out,0,sizeof(out));gpm2_blit_select(&in,&out);CHECK(out.kind==0x6a&&out.args[1]==0&&out.args[3]==0x280&&out.args[4]==0x1cc);in.flags_5b04bc=0;memset(&out,0,sizeof(out));gpm2_blit_select(&in,&out);CHECK(out.kind==0x52&&out.args[0]==7&&out.args[3]==3&&out.args[4]==4);}
 {gpm2_offset_update_in_t in;gpm2_offset_update_out_t out;memset(&in,0,sizeof(in));in.base50=100;in.read0=23;in.validate_result=0;gpm2_offset_update(&in,&out);CHECK(out.import_events==1&&out.validate_events==1&&out.field54==123&&out.result==0);in.validate_result=-4;memset(&out,0,sizeof(out));gpm2_offset_update(&in,&out);CHECK(out.result==-4&&out.field54==0);}
}

static void test_wave243_record_validate(void){
 {uint8_t rec[0x100];gpm2_record_validate_in_t in;gpm2_record_validate_out_t out;memset(rec,0,sizeof(rec));rec[4]=0x12;rec[5]=0xaf;rec[0x10]=7;memset(&in,0,sizeof(in));in.lookup1_result=0;in.validate_result=0;in.value_5b03e4=0x777;gpm2_record_validate(rec,"abc",&in,&out);CHECK(out.lookup_calls==1&&out.prefix_events==0&&out.validate_events==1&&out.cleanup_events==0&&out.import720614_events==1&&out.result==0&&out.stored_path_adjusted==0&&rec[0x10]==100);}
 {uint8_t rec[0x100];gpm2_record_validate_in_t in;gpm2_record_validate_out_t out;memset(rec,0,sizeof(rec));rec[4]=0x11;rec[5]=0xaf;rec[0x10]=7;memset(&in,0,sizeof(in));in.lookup1_result=0;in.validate_result=0;gpm2_record_validate(rec,"abc",&in,&out);CHECK(out.import720614_events==0&&out.result==0&&rec[0x50]==0x80&&rec[0x10]==100);}
 {uint8_t rec[0x100];gpm2_record_validate_in_t in;gpm2_record_validate_out_t out;memset(rec,0,sizeof(rec));rec[4]=1;memset(&in,0,sizeof(in));in.lookup1_result=0;in.validate_result=0;gpm2_record_validate(rec,"abc",&in,&out);CHECK(out.result==-2&&out.cleanup_events==1);}
 {uint8_t rec[0x100];gpm2_record_validate_in_t in;gpm2_record_validate_out_t out;memset(rec,0,sizeof(rec));memset(&in,0,sizeof(in));in.lookup1_result=-1;in.lookup2_result=-5;gpm2_record_validate(rec,"abc",&in,&out);CHECK(out.lookup_calls==2&&out.prefix_events==1&&out.validate_events==0&&out.cleanup_events==0&&out.result==-5);}
 {uint8_t rec[0x100];gpm2_record_validate_in_t in;gpm2_record_validate_out_t out;memset(rec,0,sizeof(rec));memset(&in,0,sizeof(in));in.lookup1_result=0;in.validate_result=-3;gpm2_record_validate(rec,"abc",&in,&out);CHECK(out.result==-3&&out.cleanup_events==1);}
}

static void test_wave242_rle_dispatch(void){
 static const uint8_t header[8]={0,0,0,0,0,0,7,0};
 static const uint8_t chunks[7*12]={0};
 uint8_t buf[7*12];gpm2_rle_dispatch_out_t out;uint32_t i;memcpy(buf,chunks,sizeof(buf));
 for(i=0;i<7;i++){uint32_t type=4+i;uint32_t pos=i*12;buf[pos]=12;buf[pos+1]=0;buf[pos+2]=0;buf[pos+3]=0;buf[pos+4]=(uint8_t)type;buf[pos+5]=0;}
 memset(&out,0,sizeof(out));gpm2_rle_dispatch(header,buf,&out);CHECK(out.count==7&&out.types[0]==4&&out.types[1]==5&&out.types[2]==6&&out.types[3]==7&&out.types[4]==8&&out.types[5]==9&&out.types[6]==10&&out.payload_offsets[0]==6&&out.payload_offsets[6]==78&&out.shift_writes[0]==0&&out.shift_count==1);
 for(i=0;i<7;i++){uint32_t type=11+i;uint32_t pos=i*12;buf[pos+4]=(uint8_t)type;}
 memset(&out,0,sizeof(out));gpm2_rle_dispatch(header,buf,&out);CHECK(out.count==7&&out.types[0]==11&&out.types[1]==12&&out.types[2]==13&&out.types[3]==14&&out.types[4]==15&&out.types[5]==16&&out.types[6]==17&&out.shift_writes[0]==2&&out.shift_count==1);
}

static void test_wave241_rle_word_parser(void){
 {static const uint8_t data[]={1,0,1,0,4,2,7,8,9,10};gpm2_rle_rows_in_t in;gpm2_rle_rows_out_t out;memset(&in,0,sizeof(in));in.data=data;in.row_5b08d4=0x40;in.limit_base_5b08d0=20;in.xstart_5b04b0=2;gpm2_rle_rows_decode_words(&in,&out);CHECK(out.call_count==1&&out.calls[0].kind==0x590&&out.calls[0].x==6&&out.calls[0].row==0x40&&out.calls[0].data==7&&out.calls[0].count==4);}
 {static const uint8_t data[]={1,0,0x04,0x80,0,0};gpm2_rle_rows_in_t in;gpm2_rle_rows_out_t out;memset(&in,0,sizeof(in));in.data=data;in.row_5b08d4=0x40;in.limit_base_5b08d0=20;in.xstart_5b04b0=2;gpm2_rle_rows_decode_words(&in,&out);CHECK(out.call_count==1&&out.calls[0].kind==0x560&&out.calls[0].x==21&&out.calls[0].row==0x40&&out.calls[0].count==-32764);}
 {static const uint8_t data[]={1,0,1,0,1,(uint8_t)-2,0x34,0x12};gpm2_rle_rows_in_t in;gpm2_rle_rows_out_t out;memset(&in,0,sizeof(in));in.data=data;in.row_5b08d4=0x40;in.limit_base_5b08d0=20;in.xstart_5b04b0=2;gpm2_rle_rows_decode_words(&in,&out);CHECK(out.call_count==1&&out.calls[0].kind==0x650&&out.calls[0].x==3&&out.calls[0].row==0x40&&out.calls[0].data==0x1234&&out.calls[0].count==2);}
}

static void test_wave240_rle_parsers(void){
 {static const uint8_t data[]={1,0,5,2,1,2,3,4,5,6};gpm2_rle_palette_in_t in;gpm2_rle_palette_out_t out;memset(&in,0,sizeof(in));in.data=data;in.shift_5b04a8=1;in.value_5b03e0=0x100;in.value_6dacd0=0x200;gpm2_rle_palette_load(&in,&out);CHECK(out.table[5*4+2]==2&&out.table[5*4+1]==4&&out.table[5*4]==6&&out.table[5*4+3]==0&&out.table[6*4+2]==8&&out.table[6*4+1]==10&&out.table[6*4]==12&&out.free_events==0&&out.create_args[0]==0x5b04d0&&out.create_args[1]==0x100&&out.map1_args[0]==0x100&&out.map2_args[0]==0x200);in.existing_713cf4=0x999;memset(&out,0,sizeof(out));gpm2_rle_palette_load(&in,&out);CHECK(out.free_events==1);}
 {static const uint8_t data[]={0,2,7,(uint8_t)-3,8,9,10};gpm2_rle_rows_in_t in;gpm2_rle_rows_out_t out;memset(&in,0,sizeof(in));in.data=data;in.line_count_5b0a84=1;in.row_5b08d4=0x40;in.limit_base_5b08d0=5;in.xstart_5b04b0=0;gpm2_rle_rows_decode(&in,&out);CHECK(out.call_count==2&&out.calls[0].kind==0x5f0&&out.calls[0].x==0&&out.calls[0].row==0x40&&out.calls[0].data==7&&out.calls[0].count==2&&out.calls[1].kind==0x590&&out.calls[1].x==2&&out.calls[1].data==8&&out.calls[1].count==3);}
 {static const uint8_t data[]={0,0,1,0,1,4,2,8,9};gpm2_rle_rows_in_t in;gpm2_rle_rows_out_t out;memset(&in,0,sizeof(in));in.data=data;in.line_count_5b0a84=0;in.row_5b08d4=0;in.limit_base_5b08d0=0;in.xstart_5b04b0=0;gpm2_rle_rows_decode_alt(&in,&out);CHECK(out.call_count==1&&out.calls[0].kind==0x590&&out.calls[0].x==4&&out.calls[0].row==0&&out.calls[0].data==8&&out.calls[0].count==2);}
 {static const uint8_t data[]={2,0,1,0,1,1,(uint8_t)-3,7};gpm2_rle_rows_in_t in;gpm2_rle_rows_out_t out;memset(&in,0,sizeof(in));in.data=data;in.row_5b08d4=0;in.xstart_5b04b0=0;gpm2_rle_rows_decode_alt(&in,&out);CHECK(out.call_count==1&&out.calls[0].kind==0x5f0&&out.calls[0].x==1&&out.calls[0].row==2&&out.calls[0].data==7&&out.calls[0].count==3);}
}

static void test_wave239_timer_wrapper_memory_cleanup(void){
 {gpm2_timer_start_wrapper_in_t in;gpm2_timer_start_wrapper_out_t out;int i;memset(&in,0,sizeof(in));for(i=0;i<7;i++)in.args[i]=(uint32_t)(0x100+i);in.inner_result=1;gpm2_timer_start_wrapper(&in,&out);CHECK(out.forwarded[0]==0x100&&out.forwarded[6]==0x106&&out.timer_events==1&&out.timer_args[0]==0x4ee1b0&&out.timer_args[1]==0x102&&out.dword_5b03ec==1&&out.result==1);in.inner_result=0;memset(&out,0,sizeof(out));gpm2_timer_start_wrapper(&in,&out);CHECK(out.timer_events==0&&out.dword_5b03ec==0&&out.result==0);}
 {gpm2_timer_memory_in_t in;gpm2_timer_memory_out_t out;memset(&in,0,sizeof(in));in.value_5b03d8=0x2000;gpm2_timer_memory_fill(&in,&out);CHECK(out.memory_args[0]==0x2000&&out.memory_args[1]==0xa&&out.memory_args[2]==0xfa00);memset(&out,0,sizeof(out));gpm2_timer_memory_copy(&in,0x3000,&out);CHECK(out.memory_args[0]==0x2000&&out.memory_args[1]==0x3000&&out.memory_args[2]==0xfa00);}
 {gpm2_timer_cleanup_in_t in;gpm2_timer_cleanup_out_t out;memset(&in,0,sizeof(in));in.flag_71b1cc=1;in.window_6e932c=0x555;in.value_5b03e4=0x777;gpm2_timer_cleanup(&in,1,&out);CHECK(out.close_events==1&&out.free_events==1&&out.flag_out==0&&out.helper4ee530_events==1&&out.final_callback_events==1);in.flag_71b1cc=0;memset(&out,0,sizeof(out));gpm2_timer_cleanup(&in,0,&out);CHECK(out.close_events==0&&out.free_events==0&&out.helper4ee530_events==1&&out.final_callback_events==0);}
}

static void test_wave238_timer_control_helpers(void){
 {gpm2_timer_control_in_t in;gpm2_timer_control_out_t out;memset(&in,0,sizeof(in));in.window_6e932c=0x555;gpm2_timer_control_close(&in,&out);CHECK(out.import720884_events==1&&out.import720884_args[0]==0x555&&out.import720884_args[1]==0x1f);}
 {gpm2_timer_probe_in_t in;gpm2_timer_probe_out_t out;memset(&in,0,sizeof(in));in.window_6e932c=0x555;in.word_5b03dc=77;in.probe_result=1;gpm2_timer_probe_or_dialog(&in,&out);CHECK(out.import720880_events==1&&out.import720880_args[0]==0x555&&out.import720880_args[1]==0x1f&&out.import720880_args[2]==77&&out.import720880_args[3]==0&&out.gettext_events==0&&out.result==1);in.probe_result=0;memset(&out,0,sizeof(out));gpm2_timer_probe_or_dialog(&in,&out);CHECK(out.gettext_events==1&&out.control==0x2301&&out.dialog_events==1&&out.cleanup_events==1&&out.result==0);}
}

static void test_wave237_commentary_timer2_cluster(void){
 {gpm2_commentary_timer2_init_in_t in;gpm2_commentary_timer2_init_out_t out;memset(&in,0,sizeof(in));in.value_6f7344=0x1000;gpm2_commentary_timer2_init(&in,&out);CHECK(out.helper4b3530_args[0]==0x22&&out.helper4b3530_args[1]==0&&out.byte_5b0ae0==0&&out.dword_5b0b04==0x15e&&out.callbacks[0]==0x4ed030&&out.callbacks[1]==0x4ed050&&out.callbacks[2]==0x407550&&out.ui_args[1]==0x71b1ac&&out.close_events==1&&out.loader_args[0]==0x71b1b0&&out.loader_args[1]==0x1000&&out.loader_args[2]==0xf230&&out.timer_args[0]==0x4ed080&&out.timer_args[1]==0xf);}
 {gpm2_commentary_display47_out_t out;gpm2_commentary_display4f(&out);CHECK(out.helper40bd30_events==1&&out.helper40bd30_arg==0x4f);}
 {gpm2_commentary_refresh_gate_in_t in;gpm2_commentary_refresh_gate_out_t out;memset(&in,0,sizeof(in));in.mode_717610=1;gpm2_commentary_refresh_gate(&in,&out);CHECK(out.helper407920_events==1&&out.call4c3df0_events==1);}
}

static void test_wave236_commentary_driver_cluster(void){
 {gpm2_commentary_driver_order_in_t in;gpm2_commentary_driver_order_out_t out;int i;memset(&in,0,sizeof(in));for(i=0;i<13;i++)in.score_word[i]=(uint16_t)(i+1);in.driver_state[12]=2;gpm2_commentary_driver_order(&in,&out);CHECK(out.active_count==12&&out.order[0]==11&&out.order[1]==10&&out.order[2]==9&&out.pointers[0]==0x69eb30+11*2372&&out.order_bytes[0]==11);}
 {gpm2_commentary_driver_init_in_t in;gpm2_commentary_driver_init_out_t out;memset(&in,0,sizeof(in));in.value_6f7344=0x1000;gpm2_commentary_driver_init(&in,&out);CHECK(out.order_events==1&&out.byte_5b0ae0==0&&out.dword_5b0b04==0x15e&&out.callbacks[0]==0x4ec9f0&&out.callbacks[1]==0x4eca10&&out.callbacks[2]==0x407550&&out.ui_args[1]==0x71b18c&&out.close_events==1&&out.loader_args[0]==0x71b190&&out.loader_args[1]==0x1000&&out.loader_args[2]==0xf230&&out.timer_args[0]==0x4ecb70&&out.timer_args[1]==0xf);}
 {gpm2_commentary_display47_out_t out;gpm2_commentary_display4e(&out);CHECK(out.helper40bd30_events==1&&out.helper40bd30_arg==0x4e);}
 {gpm2_commentary_refresh_gate_in_t in;gpm2_commentary_refresh_gate_out_t out;memset(&in,0,sizeof(in));in.mode_717610=1;gpm2_commentary_refresh_gate(&in,&out);CHECK(out.helper407920_events==1&&out.call4c3df0_events==1);}
}

static void test_wave235_commentary_sort_build(void){
 CHECK(gpm2_commentary_sort_compare(10,20)==-1&&gpm2_commentary_sort_compare(20,10)==1&&gpm2_commentary_sort_compare(10,10)==0);
 {gpm2_commentary_sort_build_in_t in;gpm2_commentary_sort_build_out_t out;int i;memset(&in,0,sizeof(in));for(i=0;i<78;i++)in.word_5a[i]=(uint16_t)(i+1);in.word_5a[0]=100;in.word_5a[1]=200;in.word_5a[2]=150;in.byte_52[1]=1;gpm2_commentary_sort_build(&in,&out);CHECK(out.active_count==1&&out.order[0]==1&&out.order[1]==2&&out.order[2]==0&&out.pointers[0]==0x6adb20+174&&out.pointers[1]==0x6adb20+2*174&&out.pointers[2]==0x6adb20);}
}

static void test_wave234_commentary_small_initializers(void){
 {gpm2_commentary_loader_init_in_t in;gpm2_commentary_loader_init_out_t out;memset(&in,0,sizeof(in));in.value_6f7344=0x1000;gpm2_commentary_loader_init(&in,&out);CHECK(out.loader_args[0]==0x71b154&&out.loader_args[1]==0x1000&&out.loader_args[2]==0xf230&&out.callbacks[0]==0x4ebdf0&&out.callbacks[1]==0x4ec130&&out.callbacks[2]==0x407550&&out.ui_args[0]==2&&out.ui_args[1]==0x71b164&&out.ui_args[5]==0x400d&&out.close_events==1);}
 {gpm2_commentary_standings_init_out_t out;gpm2_commentary_standings_init(&out);CHECK(out.helper4b3d40_events==1&&out.callbacks[0]==0x4ec220&&out.callbacks[1]==0x4ec2a0&&out.callbacks[2]==0x407550&&out.ui_args[1]==0x71b168&&out.close_events==1);}
 {gpm2_commentary_timer_init_in_t in;gpm2_commentary_timer_init_out_t out;memset(&in,0,sizeof(in));in.value_6f7344=0x1000;gpm2_commentary_timer_init(&in,&out);CHECK(out.helper4b3530_args[0]==0x22&&out.helper4b3530_args[1]==0&&out.helper4ec420_events==1&&out.byte_5b0ae0==0&&out.dword_5b0b04==0x15e&&out.callbacks[0]==0x4ec3d0&&out.callbacks[1]==0x4ec3f0&&out.callbacks[2]==0x407550&&out.ui_args[1]==0x71b16c&&out.close_events==1&&out.loader_args[0]==0x71b170&&out.loader_args[1]==0x1000&&out.loader_args[2]==0xf230&&out.timer_args[0]==0x4ec540&&out.timer_args[1]==0xf);}
}

static void test_wave233_commentary_compact_gates(void){
 {gpm2_commentary_mode1_gate_in_t in;gpm2_commentary_mode1_gate_out_t out;memset(&in,0,sizeof(in));in.mode_717610=0;gpm2_commentary_mode1_gate_a(&in,&out);CHECK(out.call4e8400_events==0&&out.call4c3df0_events==0&&out.helper480000_events==0);in.mode_717610=1;in.word_645d02=0;memset(&out,0,sizeof(out));gpm2_commentary_mode1_gate_a(&in,&out);CHECK(out.call4e8400_events==1);in.word_645d02=10;memset(&out,0,sizeof(out));gpm2_commentary_mode1_gate_a(&in,&out);CHECK(out.call4c3df0_events==1);in.word_645d02=5;memset(&out,0,sizeof(out));gpm2_commentary_mode1_gate_a(&in,&out);CHECK(out.helper480000_events==1);in.word_645d02=0;memset(&out,0,sizeof(out));gpm2_commentary_mode1_gate_b(&in,&out);CHECK(out.call4e8400_events==1);}
 {gpm2_commentary_display47_out_t out;gpm2_commentary_display47(&out);CHECK(out.helper40bd30_events==1&&out.helper40bd30_arg==0x47);}
 {gpm2_commentary_refresh_gate_in_t in;gpm2_commentary_refresh_gate_out_t out;memset(&in,0,sizeof(in));gpm2_commentary_refresh_gate(&in,&out);CHECK(out.helper407920_events==0&&out.call4c3df0_events==0);in.mode_717610=1;memset(&out,0,sizeof(out));gpm2_commentary_refresh_gate(&in,&out);CHECK(out.helper407920_events==1&&out.call4c3df0_events==1);}
}

static void test_wave232_commentary_dual_init(void){
 gpm2_commentary_dual_init_in_t in;gpm2_commentary_dual_init_out_t out;memset(&in,0,sizeof(in));in.flag_57b2ee=0;in.value_6f7344=0x1000;in.value_713cf0=0x2000;in.word_645d02=5;gpm2_commentary_dual_init(&in,&out);CHECK(out.byte_5b0ae0==0&&out.dword_71be7c==2&&out.dword_5b0b04==0x15e&&out.helper4a2100_events==0&&out.loader_args[0][0]==0x71b120&&out.loader_args[0][1]==0x1000&&out.loader_args[0][2]==0xf230&&out.loader_args[1][0]==0x71b130&&out.loader_args[1][1]==0x2000&&out.loader_args[1][2]==0x6e9a&&out.callbacks[0]==0x4eafb0&&out.callbacks[1]==0x4eafd0&&out.callbacks[2]==0x407550&&out.ui_args[0]==2&&out.ui_args[1]==0x71b140&&out.ui_args[5]==0x400d&&out.ui_args[6]==1&&out.ui_args[7]==1&&out.helper4508b0_events==1&&out.close_events==1&&out.timer_events==1&&out.timer_args[0]==0x4eb3f0&&out.timer_args[1]==0xf&&out.direct4eb040_events==0&&out.helper411d80_events==0);
 in.flag_57b2ee=1;in.word_645d02=10;memset(&out,0,sizeof(out));gpm2_commentary_dual_init(&in,&out);CHECK(out.helper4a2100_events==1&&out.helper4508b0_events==0&&out.timer_args[0]==0x4eb040&&out.timer_args[1]==1&&out.direct4eb040_events==1&&out.helper411d80_events==1&&out.helper411d80_args[0]==0x71b144&&out.helper411d80_args[1]==0x104);
}

static void test_wave231_commentary_scroll_and_gate_helpers(void){
 {gpm2_commentary_scroll_command_in_t in;gpm2_commentary_scroll_command_out_t out;memset(&in,0,sizeof(in));in.mode_717610=0;in.flag_7153fc=1;gpm2_commentary_scroll_command(&in,&out);CHECK(out.helper409dc0_events==1);in.mode_717610=1;memset(&out,0,sizeof(out));gpm2_commentary_scroll_command(&in,&out);CHECK(out.call4e8400_events==1);in.mode_717610=2;memset(&out,0,sizeof(out));gpm2_commentary_scroll_command(&in,&out);CHECK(out.call4e4e90_events==1);in.mode_717610=3;in.index_69c994=0;in.byte_6adb1e=40;memset(&out,0,sizeof(out));gpm2_commentary_scroll_command(&in,&out);CHECK(out.index_out==16&&out.fe20_events==0&&out.fe90_first==4&&out.close_events==1);in.index_69c994=32;memset(&out,0,sizeof(out));gpm2_commentary_scroll_command(&in,&out);CHECK(out.index_out==39&&out.fe20_events==1&&out.fe20_first==3);in.mode_717610=4;in.index_69c994=32;memset(&out,0,sizeof(out));gpm2_commentary_scroll_command(&in,&out);CHECK(out.index_out==16&&out.fe20_events==0&&out.fe90_first==3);in.index_69c994=16;memset(&out,0,sizeof(out));gpm2_commentary_scroll_command(&in,&out);CHECK(out.index_out==0&&out.fe20_events==1&&out.fe20_first==4);in.mode_717610=9;memset(&out,0,sizeof(out));gpm2_commentary_scroll_command(&in,&out);CHECK(out.helper450ad0_events==1);}
 {gpm2_commentary_display_helper_out_t out;gpm2_commentary_display_helper(&out);CHECK(out.helper40bd30_events==1&&out.helper40bd30_arg==0x50);}
 {gpm2_commentary_simple_gate_in_t in;gpm2_commentary_simple_gate_out_t out;memset(&in,0,sizeof(in));in.mode_717610=0;gpm2_commentary_simple_gate(&in,&out);CHECK(out.helper407920_events==0&&out.call4e8400_events==0);in.mode_717610=1;in.word_645d02=0;memset(&out,0,sizeof(out));gpm2_commentary_simple_gate(&in,&out);CHECK(out.helper407920_events==1&&out.call4e8400_events==1);in.word_645d02=10;memset(&out,0,sizeof(out));gpm2_commentary_simple_gate(&in,&out);CHECK(out.call4c3df0_events==1);in.word_645d02=5;memset(&out,0,sizeof(out));gpm2_commentary_simple_gate(&in,&out);CHECK(out.helper407920_events==1&&out.call4e8400_events==0&&out.call4c3df0_events==0);}
}

static void test_wave230_commentary_toggle_and_paged_init(void){
 {gpm2_commentary_toggle_command_in_t in;gpm2_commentary_toggle_command_out_t out;memset(&in,0,sizeof(in));in.mode_717610=0;in.flag_7153fc=1;gpm2_commentary_toggle_command(&in,&out);CHECK(out.helper409dc0_events==1);in.mode_717610=1;memset(&out,0,sizeof(out));gpm2_commentary_toggle_command(&in,&out);CHECK(out.call4e8400_events==1);in.mode_717610=2;in.index_69c994=0;memset(&out,0,sizeof(out));gpm2_commentary_toggle_command(&in,&out);CHECK(out.index_out==1&&out.label_events==1&&out.label_control==0xf&&out.label_text==0x71b0e4&&out.close_events==1);in.index_69c994=1;memset(&out,0,sizeof(out));gpm2_commentary_toggle_command(&in,&out);CHECK(out.index_out==0&&out.label_control==0xd&&out.label_text==0x71b0e8);in.mode_717610=3;memset(&out,0,sizeof(out));gpm2_commentary_toggle_command(&in,&out);CHECK(out.offset_out==16&&out.fe90_first==4&&out.fe20_first==3);in.mode_717610=4;memset(&out,0,sizeof(out));gpm2_commentary_toggle_command(&in,&out);CHECK(out.offset_out==0&&out.fe90_first==3&&out.fe20_first==4);in.mode_717610=9;memset(&out,0,sizeof(out));gpm2_commentary_toggle_command(&in,&out);CHECK(out.helper450ad0_events==1);}
 {gpm2_commentary_paged_init_in_t in;gpm2_commentary_paged_init_out_t out;memset(&in,0,sizeof(in));in.value_6e8ed0=0x1000;in.byte_6adb1e=15;in.value_71760c=9;in.word_645d02=5;gpm2_commentary_paged_init(&in,&out);CHECK(out.copied_value==0x1000&&out.loader_args[0]==0x71b0ec&&out.loader_args[1]==0x1000+0x3de0&&out.loader_args[2]==0x14a0&&out.index_out==0&&out.callbacks[0]==0x4ea8e0&&out.callbacks[1]==0x4ead70&&out.callbacks[2]==0x407550&&out.ui_events==2&&out.ui_args[0][1]==0x71b0f8&&out.ui_args[1][1]==0x71b0fc&&out.fe20_events==0&&out.helper4508b0_events==1&&out.close_events==1);in.byte_6adb1e=16;memset(&out,0,sizeof(out));gpm2_commentary_paged_init(&in,&out);CHECK(out.ui_events==4&&out.ui_args[2][1]==0x71b100&&out.ui_args[2][5]==0x4027&&out.ui_args[2][7]==5&&out.ui_args[3][1]==0x71b104&&out.ui_args[3][5]==0x4025&&out.ui_args[3][7]==3&&out.fe20_events==1&&out.fe20_first==8);}
}

static void test_wave229_commentary_extended_init(void){
 gpm2_commentary_extended_init_in_t in;gpm2_commentary_extended_init_out_t out;memset(&in,0,sizeof(in));{int z;for(z=0;z<78;z++)in.counter.group_58[z]=0xff;}in.counter.group_58[1]=2;in.counter.byte_22[1]=2;in.counter.word_5a[1]=1;in.value_6dc704=0x1000;in.word_645d02=5;gpm2_commentary_extended_init(&in,&out);CHECK(out.count_out==1&&out.index_out==0&&out.offset_out==0&&out.loader_args[0][0]==0x71b0a0&&out.loader_args[0][1]==0x1000&&out.loader_args[0][2]==0xce40&&out.loader_args[1][0]==0x71b0ac&&out.loader_args[1][1]==0x1000+0x7bc0&&out.loader_args[1][2]==0x2940&&out.callbacks[0]==0x4ea070&&out.callbacks[1]==0x4ea670&&out.callbacks[2]==0x407550&&out.ui_args[0][1]==0x71b0b8&&out.ui_args[0][5]==0x400d&&out.ui_args[0][7]==1&&out.ui_args[1][1]==0x71b0bc&&out.ui_args[1][2]==0x168&&out.ui_args[1][5]==0x70&&out.ui_args[1][7]==0xd&&out.ui_args[2][1]==0x71b0c0&&out.ui_args[2][5]==0x4027&&out.ui_args[2][7]==5&&out.ui_args[3][1]==0x71b0c4&&out.ui_args[3][5]==0x4025&&out.ui_args[3][7]==3&&out.fe20_events==1&&out.helper4508b0_events==1&&out.close_events==1);
 in.word_645d02=10;memset(&out,0,sizeof(out));gpm2_commentary_extended_init(&in,&out);CHECK(out.helper4508b0_events==0);
}

static void test_wave228_commentary_initializers(void){
 {gpm2_commentary_results_init_in_t in;gpm2_commentary_results_init_out_t out;gpm2_commentary_counter_out_t cin;memset(&in,0,sizeof(in));{int z;for(z=0;z<78;z++)in.counter.group_58[z]=0xff;}in.counter.group_58[1]=2;in.counter.byte_22[1]=2;in.counter.word_5a[1]=1;in.value_6dc704=0x1000;in.word_645d02=10;gpm2_commentary_results_init(&in,&out);memset(&cin,0,sizeof(cin));gpm2_commentary_group_counter(&in.counter,&cin);CHECK(out.loader_events==2&&out.loader_args[0][0]==0x71b044&&out.loader_args[0][1]==0x1000&&out.loader_args[0][2]==0x3de0&&out.loader_args[1][0]==0x71b050&&out.loader_args[1][2]==0x14a0&&out.count_out==cin.count&&out.count_out==1&&out.offset_out==0&&out.callbacks[0]==0x4e9160&&out.callbacks[1]==0x4e8e20&&out.callbacks[2]==0x407550&&out.ui_args[0][1]==0x71b060&&out.ui_args[1][1]==0x71b064&&out.ui_args[2][1]==0x71b068&&out.ui_args[1][5]==0x4027&&out.ui_args[1][7]==5&&out.ui_args[2][5]==0x4025&&out.ui_args[2][7]==3&&out.fe20_events==1&&out.helper4508b0_events==0&&out.close_events==1);in.word_645d02=5;memset(&out,0,sizeof(out));gpm2_commentary_results_init(&in,&out);CHECK(out.loader_events==1&&out.helper4508b0_events==1);}
 {gpm2_commentary_simple_init_in_t in;gpm2_commentary_simple_init_out_t out;memset(&in,0,sizeof(in));in.value_6f7344=0x2222;in.word_645d02=5;gpm2_commentary_simple_init(&in,&out);CHECK(out.loader_args[0]==0x71b07c&&out.loader_args[1]==0x2222&&out.loader_args[2]==0xd4f8&&out.callbacks[0]==0x4e97d0&&out.callbacks[1]==0x4e8e20&&out.callbacks[2]==0x407550&&out.ui_args[0]==2&&out.ui_args[1]==0x71b08c&&out.ui_args[5]==0x400d&&out.ui_args[6]==1&&out.ui_args[7]==1&&out.helper4508b0_events==1&&out.close_events==1);in.word_645d02=10;memset(&out,0,sizeof(out));gpm2_commentary_simple_init(&in,&out);CHECK(out.helper4508b0_events==0);}
}

static void test_wave227_commentary_group_counter(void){
 gpm2_commentary_counter_in_t in;gpm2_commentary_counter_out_t out;memset(&in,0,sizeof(in));{int z;for(z=0;z<78;z++)in.group_58[z]=0xff;}in.byte_22[1]=2;in.group_58[1]=2;in.word_5a[1]=0;in.driver_state[0]=1;gpm2_commentary_group_counter(&in,&out);CHECK(out.count==0);
 in.word_5a[1]=5;memset(&out,0,sizeof(out));gpm2_commentary_group_counter(&in,&out);CHECK(out.count==1&&out.entries[0]==0x00020001);
 in.word_5a[1]=0x8000;memset(&out,0,sizeof(out));gpm2_commentary_group_counter(&in,&out);CHECK(out.count==1);
 in.byte_22[1]=0;in.byte_21[1]=3;in.driver_state[3]=1;in.word_5a[1]=0;memset(&out,0,sizeof(out));gpm2_commentary_group_counter(&in,&out);CHECK(out.count==1);
 in.driver_state[3]=2;memset(&out,0,sizeof(out));gpm2_commentary_group_counter(&in,&out);CHECK(out.count==0);in.word_5a[1]=1;memset(&out,0,sizeof(out));gpm2_commentary_group_counter(&in,&out);CHECK(out.count==1);
 in.driver_state[3]=1;in.byte_21[1]=14;in.word_5a[1]=0;memset(&out,0,sizeof(out));gpm2_commentary_group_counter(&in,&out);CHECK(out.count==0);
}

static void test_wave226_commentary_pager_callback(void){
 gpm2_commentary_pager_in_t in;gpm2_commentary_pager_out_t out;memset(&in,0,sizeof(in));in.mode_717610=0;in.flag_7153fc=1;gpm2_commentary_pager_callback(&in,&out);CHECK(out.helper409dc0_events==1);
 in.mode_717610=1;in.flag_7153fc=0;in.word_645d02=0;memset(&out,0,sizeof(out));gpm2_commentary_pager_callback(&in,&out);CHECK(out.call4e8400_events==1);in.word_645d02=10;memset(&out,0,sizeof(out));gpm2_commentary_pager_callback(&in,&out);CHECK(out.call4c3df0_events==1);in.word_645d02=5;memset(&out,0,sizeof(out));gpm2_commentary_pager_callback(&in,&out);CHECK(out.helper480000_events==1);
 in.mode_717610=2;in.selected_value=101;memset(&out,0,sizeof(out));gpm2_commentary_pager_callback(&in,&out);CHECK(out.helper450ad0_events==1);in.selected_value=50;in.offset_69c998=0;in.count_69c99c=0;memset(&out,0,sizeof(out));gpm2_commentary_pager_callback(&in,&out);CHECK(out.offset_out==16&&out.fe20_events==1&&out.fe20_args[0]==2&&out.fe90_events==1&&out.fe90_args[0]==3&&out.close_events==1);in.offset_69c998=32;in.count_69c99c=100;memset(&out,0,sizeof(out));gpm2_commentary_pager_callback(&in,&out);CHECK(out.offset_out==48&&out.fe20_events==0);in.count_69c99c=60;memset(&out,0,sizeof(out));gpm2_commentary_pager_callback(&in,&out);CHECK(out.offset_out==48&&out.fe20_events==1&&out.fe20_args[0]==2);
 in.mode_717610=3;in.selected_value=101;memset(&out,0,sizeof(out));gpm2_commentary_pager_callback(&in,&out);CHECK(out.helper450ad0_events==1);in.selected_value=50;in.offset_69c998=16;in.count_69c99c=0;memset(&out,0,sizeof(out));gpm2_commentary_pager_callback(&in,&out);CHECK(out.offset_out==0&&out.fe90_events==1&&out.fe90_args[0]==2&&out.fe20_events==1&&out.fe20_args[0]==3&&out.close_events==1);in.offset_69c998=32;in.count_69c99c=1;memset(&out,0,sizeof(out));gpm2_commentary_pager_callback(&in,&out);CHECK(out.offset_out==16&&out.fe90_events==1&&out.fe20_events==0);in.count_69c99c=0;memset(&out,0,sizeof(out));gpm2_commentary_pager_callback(&in,&out);CHECK(out.offset_out==16&&out.fe90_events==0&&out.fe20_events==0);
 in.mode_717610=9;memset(&out,0,sizeof(out));gpm2_commentary_pager_callback(&in,&out);CHECK(out.helper450ad0_events==1);
}

static void test_wave225_commentary_mode_dispatch(void){
 gpm2_commentary_mode_dispatch_in_t in;gpm2_commentary_mode_dispatch_out_t out;memset(&in,0,sizeof(in));in.mode_717610=0;in.flag_7153fc=1;gpm2_commentary_mode_dispatch(&in,&out);CHECK(out.helper409dc0_events==1);in.flag_7153fc=0;memset(&out,0,sizeof(out));gpm2_commentary_mode_dispatch(&in,&out);CHECK(out.helper409dc0_events==0);
 in.mode_717610=1;in.word_645d02=0;memset(&out,0,sizeof(out));gpm2_commentary_mode_dispatch(&in,&out);CHECK(out.helper4a3d20_events==1&&out.call4e8400_events==1);in.word_645d02=10;memset(&out,0,sizeof(out));gpm2_commentary_mode_dispatch(&in,&out);CHECK(out.call4c3df0_events==1);in.word_645d02=5;memset(&out,0,sizeof(out));gpm2_commentary_mode_dispatch(&in,&out);CHECK(out.helper480000_events==1);
 in.mode_717610=2;in.selected_value=101;memset(&out,0,sizeof(out));gpm2_commentary_mode_dispatch(&in,&out);CHECK(out.helper450ad0_events==1&&out.helper521050_events==0);in.selected_value=100;memset(&out,0,sizeof(out));gpm2_commentary_mode_dispatch(&in,&out);CHECK(out.helper450ad0_events==0&&out.helper521050_events==1);
 in.mode_717610=9;memset(&out,0,sizeof(out));gpm2_commentary_mode_dispatch(&in,&out);CHECK(out.helper450ad0_events==1);
}

static void test_wave224_commentary_menu_helpers(void){
 {gpm2_commentary_hint_out_t out;gpm2_commentary_hint_paint(&out);CHECK(out.byte_6dd4f8==0xb&&out.gettext_events==1&&out.control==0x1b91&&out.draw_args[0]==0x6dace0&&out.draw_args[1]==0x140&&out.draw_args[2]==0x46&&out.draw_args[3]==0&&out.helper411d80[0]==0x71afe8&&out.helper411d80[1]==0x14);}
 {gpm2_commentary_menu_gate_in_t in;gpm2_commentary_menu_gate_out_t out;memset(&in,0,sizeof(in));gpm2_commentary_menu_gate(&in,&out);CHECK(out.gettext_events==2&&out.controls[0]==0x1b96&&out.controls[1]==0x1b95&&out.dialog_events==1&&out.helper406e20_events==0&&out.menu_init_events==0);in.word_69eb24=1;memset(&out,0,sizeof(out));gpm2_commentary_menu_gate(&in,&out);CHECK(out.dialog_events==0&&out.helper406e20_events==1&&out.menu_init_events==1);in.word_69eb24=0;in.byte_6adb1e=1;memset(&out,0,sizeof(out));gpm2_commentary_menu_gate(&in,&out);CHECK(out.dialog_events==0&&out.helper406e20_events==1&&out.menu_init_events==1);}
 {gpm2_commentary_menu_init_in_t in;gpm2_commentary_menu_init_out_t out;memset(&in,0,sizeof(in));in.word_645d02=10;in.value_6dc704=0x1000;gpm2_commentary_menu_init(&in,&out);CHECK(out.dword_69c99c==0&&out.callbacks[0]==0x4e8710&&out.callbacks[1]==0x4e8d00&&out.callbacks[2]==0x407550&&out.ui_args[0]==2&&out.ui_args[1]==0x71b004&&out.ui_args[4]==2&&out.ui_args[5]==0x400d&&out.ui_args[6]==1&&out.ui_args[7]==1&&out.loader_events==1&&out.loader_args[0]==0x71b008&&out.loader_args[1]==0x1000+0x14a0&&out.loader_args[2]==0x14a0&&out.second_ui_args[0]==2&&out.second_ui_args[1]==0x71b014&&out.second_ui_args[2]==0x1f4&&out.second_ui_args[4]==2&&out.second_ui_args[5]==0x72&&out.second_ui_args[6]==1&&out.second_ui_args[7]==3&&out.helper4508b0_events==0&&out.close_events==1);in.word_645d02=5;memset(&out,0,sizeof(out));gpm2_commentary_menu_init(&in,&out);CHECK(out.loader_events==0&&out.helper4508b0_events==1&&out.close_events==1);}
}

static void test_wave223_commentary_wrap_draw(void){
 gpm2_commentary_wrap_in_t in;gpm2_commentary_wrap_out_t out;memset(&in,0,sizeof(in));memcpy(in.text,"AAAA",5);in.width_by_len[4]=50;in.x=11;in.y=22;in.byte_mode=7;in.font=5;in.limit=100;gpm2_commentary_wrap_draw(&in,&out);CHECK(out.byte_6dd4f8==7&&out.measure_events==1&&out.draw_events==1&&out.draws[0].len==4&&out.draws[0].x==11&&out.draws[0].y==22&&out.draws[0].font==5&&out.split_events==0);
 memset(&in,0,sizeof(in));memcpy(in.text,"AAAA AAAA",10);in.width_by_len[9]=200;in.width_by_len[4]=50;in.x=11;in.y=22;in.byte_mode=7;in.font=10;in.limit=100;memset(&out,0,sizeof(out));gpm2_commentary_wrap_draw(&in,&out);CHECK(out.measure_events==3&&out.draw_events==2&&out.split_events==1&&out.split_positions[0]==4&&out.draws[0].len==4&&out.draws[0].y==22&&out.draws[1].len==4&&out.draws[1].y==49&&out.restore_events==0);
 memset(&out,0,sizeof(out));in.font=5;gpm2_commentary_wrap_draw(&in,&out);CHECK(out.draw_events==2&&out.draws[1].y==37);
}

static void test_wave222_commentary_alt_mode_helpers(void){
 {gpm2_commentary_alt_init_in_t in;gpm2_commentary_alt_init_out_t out;memset(&in,0,sizeof(in));in.mode=7;in.value=0x1234;in.callback=0xabcd;in.value_6dc704=0x777;gpm2_commentary_alt_init(&in,&out);CHECK(out.stored_callback==0xabcd&&out.stored_mode==7&&out.stored_value==0x1234&&out.word_5b42f0==0&&out.formatter_args[0]==0x5b0c90&&out.formatter_args[1]==7&&out.formatter_args[2]==0&&out.formatter_args[3]==0&&out.table_out==0x5b0c90&&out.loader_args[0]==0x71afd8&&out.loader_args[1]==0x777&&out.loader_args[2]==0x14a0&&out.callbacks[0]==0x4e8160&&out.callbacks[1]==0x4e81d0&&out.callbacks[2]==0x407550&&out.ui_args[0]==1&&out.ui_args[1]==0x71afe4&&out.ui_args[2]==0x23a&&out.ui_args[3]==0x199&&out.ui_args[5]==0x400d&&out.ui_args[7]==1&&out.close_events==1);}
 {gpm2_commentary_paint_preserve_in_t in;gpm2_commentary_paint_preserve_out_t out;memset(&in,0,sizeof(in));in.bytes_5b7980[0]=1;in.bytes_5b7980[1]=2;in.bytes_5b7980[2]=3;in.override_5bb142=9;in.index_69c994=44;gpm2_commentary_paint_preserve(&in,&out);CHECK(out.paint_events==1&&out.index_during==0&&out.mode_during==9&&out.index_out==44&&out.bytes_out[0]==1&&out.bytes_out[1]==2&&out.bytes_out[2]==3);}
 {gpm2_commentary_confirm_in_t in;gpm2_commentary_confirm_out_t out;memset(&in,0,sizeof(in));in.mode_717610=0;in.byte_5bb142=0x20;gpm2_commentary_confirm_callback(&in,&out);CHECK(out.callback_events==0);in.mode_717610=1;in.byte_5bb142=1;memset(&out,0,sizeof(out));gpm2_commentary_confirm_callback(&in,&out);CHECK(out.callback_events==1&&out.gettext_events==0);in.byte_5bb142=0x20;in.value_5bb148=0x2222;in.word_6dc7e0=5;in.helper4a6370_result=77;memset(&out,0,sizeof(out));gpm2_commentary_confirm_callback(&in,&out);CHECK(out.callback_events==1&&out.gettext_events==2&&out.controls[0]==0x1f3f&&out.controls[1]==0x1ede&&out.format_events==1&&out.helper_value==77&&out.dialog_events==1&&out.finance_events==1&&out.finance_args[0]==5&&out.finance_args[1]==0x1b&&out.finance_args[2]==0x2222);}
}

static void test_wave221_commentary_paint_callback(void){
 gpm2_commentary_paint_in_t in;gpm2_commentary_paint_out_t out;memset(&in,0,sizeof(in));in.index_69c994=2;in.table_5bb144=0x1000;in.flags_ec=3;in.value_e8=90;in.helper414580_result=7;in.loader_result=0;in.position_byte=1;in.page_byte=2;in.word_645d02=10;in.event_first=1;in.word_716120=44;gpm2_commentary_paint_callback(&in,&out);CHECK(out.record_offset==480&&out.byte_6dd4f8==10&&out.lane==1&&out.command==0x37&&out.position_args[0]==0x1000+480&&out.position_args[1]==0xba&&out.position_args[2]==0x40&&out.position_args[3]==10&&out.position_args[4]==10&&out.position_args[5]==0x140&&out.value_e8_out==0&&out.format_events==2&&out.format_ids[0]==0x71af98&&out.format_ids[1]==0x71afa8&&out.loader_events==1&&out.draw_args[1]==0x168&&out.draw_args[2]==0x41&&out.draw_args[3]==0x100&&out.draw_args[4]==0x15e&&out.draw_args[5]==0x37&&out.position==29&&out.page==1&&out.finance_args[1]==29&&out.finance_args[2]==11&&out.finance_args[3]==44&&out.final4037b0[0]==9&&out.final4037b0[1]==0x262&&out.final4037b0[2]==5&&out.final4037b0[3]==7&&out.final4039a0[1]==0x19&&out.final4039a0[2]==0x1b6&&out.final4039a0[3]==7);
 memset(&in,0,sizeof(in));in.index_69c994=1;in.table_5bb144=0x1000;in.flags_ec=1;in.value_e8=20;in.loader_result=1;in.position_byte=5;in.page_byte=4;in.word_645d02=5;in.word_716120=44;memset(&out,0,sizeof(out));gpm2_commentary_paint_callback(&in,&out);CHECK(out.lane==1&&out.value_e8_out==20&&out.format_events==1&&out.format_ids[0]==0x71afb0&&out.position==2&&out.page==4&&out.finance_args[2]==4);
 memset(&in,0,sizeof(in));in.index_69c994=1;in.table_5bb144=0x1000;in.flags_ec=0;in.position_byte=5;in.page_byte=4;in.word_645d02=5;memset(&out,0,sizeof(out));gpm2_commentary_paint_callback(&in,&out);CHECK(out.lane==2&&out.command==0x36&&out.position_args[1]==0x141&&out.position_args[2]==0x10e&&out.position_args[5]==0x24e&&out.format_events==1&&out.format_ids[0]==0x71afb8&&out.draw_args[1]==0x1a&&out.draw_args[2]==0x40&&out.draw_args[3]==0x24e&&out.draw_args[4]==0xc8&&out.draw_args[5]==0x27);
}

static void test_wave220_commentary_mode_callback(void){
 gpm2_commentary_callback_in_t in;gpm2_commentary_callback_out_t out;memset(&in,0,sizeof(in));in.mode_6e8ef0=10;in.table_a=1;in.table_b=9;in.flag_71ac70=1;in.value_71ac74=0x55;in.word_645d02=0;gpm2_commentary_mode_callback(&in,&out);CHECK(out.selected==1&&out.case_key==0&&out.lane==1&&out.copy_events==1&&out.byte_71ac70==0&&out.byte_71ac6c==0x55&&out.helper450270_events==1&&out.helper40b0a0_events==1&&out.helper4c3df0_events==0&&out.helper4ce7e0_events==0);
 in.word_645d02=10;memset(&out,0,sizeof(out));gpm2_commentary_mode_callback(&in,&out);CHECK(out.helper40b0a0_events==0&&out.helper4c3df0_events==1);
 in.word_645d02=3;memset(&out,0,sizeof(out));gpm2_commentary_mode_callback(&in,&out);CHECK(out.helper4ce7e0_events==1);
 memset(&in,0,sizeof(in));in.mode_6e8ef0=1;in.table_a=1;in.table_b=2;in.table_count=4;in.index_69c994=2;memset(&out,0,sizeof(out));gpm2_commentary_mode_callback(&in,&out);CHECK(out.selected==2&&out.lane==2&&out.index_out==3&&out.mode20_events==1&&out.mode20_args[0]==2&&out.mode90_events==1&&out.mode90_args[0]==3&&out.close_events==1);
 in.table_b=3;in.index_69c994=1;memset(&out,0,sizeof(out));gpm2_commentary_mode_callback(&in,&out);CHECK(out.lane==3&&out.index_out==0&&out.mode20_events==1&&out.mode20_args[0]==3&&out.mode90_events==1&&out.mode90_args[0]==2);
 in.table_b=4;memset(&out,0,sizeof(out));gpm2_commentary_mode_callback(&in,&out);CHECK(out.lane==4&&out.menu_events==3);
 in.table_b=5;memset(&out,0,sizeof(out));gpm2_commentary_mode_callback(&in,&out);CHECK(out.lane==5&&out.helper4d21d0_events==1);
 in.table_b=0;memset(&out,0,sizeof(out));gpm2_commentary_mode_callback(&in,&out);CHECK(out.lane==6&&out.helper450ad0_events==1);
}

static void test_wave219_commentary_command_loops(void){
 gpm2_commentary_command_loop_out_t out;
 gpm2_commentary_command_loop_4e82b0(&out);CHECK(out.dispatch_events==55&&out.dispatch[0][0]==4&&out.dispatch[0][1]==4&&out.dispatch[0][2]==1&&out.dispatch[1][0]==4&&out.dispatch[1][1]==0&&out.dispatch[34][1]==33&&out.dispatch[35][1]==35&&out.dispatch[53][1]==53&&out.dispatch[54][0]==0x2b&&out.dispatch[54][1]==10&&out.dispatch[54][2]==1&&out.byte_5b7980==10);
 memset(&out,0,sizeof(out));gpm2_commentary_command_loop_4e8320(&out);CHECK(out.dispatch_events==26&&out.formatter_events==13&&out.dispatch[0][0]==0x23&&out.dispatch[0][1]==0&&out.dispatch[0][2]==0&&out.dispatch[1][0]==0x24&&out.dispatch[24][0]==0x23&&out.dispatch[24][1]==12&&out.dispatch[25][0]==0x24&&out.dispatch[25][1]==12&&out.formatter[0][0]==0x5b4300&&out.formatter[0][1]==0x13&&out.formatter[0][2]==0&&out.formatter[0][3]==0&&out.formatter[12][2]==12);
 memset(&out,0,sizeof(out));gpm2_commentary_command_loop_4e8390(&out);CHECK(out.dispatch_events==0&&out.formatter_events==54&&out.formatter[0][0]==0x5b4300&&out.formatter[0][1]==5&&out.formatter[0][2]==0&&out.formatter[0][3]==0&&out.formatter[53][2]==53);
}

static void test_wave218_commentary_command_callback(void){
 gpm2_commentary_command_in_t in;gpm2_commentary_command_out_t out;memset(&in,0,sizeof(in));gpm2_commentary_command_callback(&in,&out);CHECK(out.helper4e82b0_events==0&&out.helper4e8390_events==0&&out.helper4e8320_events==0&&out.dispatch_events==0);
 in.enable_6ba644=1;in.command_715078=0x61;memset(&out,0,sizeof(out));gpm2_commentary_command_callback(&in,&out);CHECK(out.helper4e82b0_events==1&&out.dispatch_events==0);
 in.command_715078=0x64;memset(&out,0,sizeof(out));gpm2_commentary_command_callback(&in,&out);CHECK(out.helper4e8390_events==1);
 in.command_715078=0x74;memset(&out,0,sizeof(out));gpm2_commentary_command_callback(&in,&out);CHECK(out.helper4e8320_events==1);
 in.command_715078=0x63;memset(&out,0,sizeof(out));gpm2_commentary_command_callback(&in,&out);CHECK(out.dispatch_events==1&&out.dispatch_args[0]==0&&out.dispatch_args[1]==0&&out.dispatch_args[2]==0);
}

static void test_wave217_commentary_mode_entry(void){
 gpm2_commentary_mode_entry_in_t in;gpm2_commentary_mode_entry_out_t out;memset(&in,0,sizeof(in));in.arg=0;in.table=0x5b4300;in.word_645d02=5;in.table_count=3;in.value_6e8ed0=0x777;gpm2_commentary_mode_entry(&in,&out);CHECK(out.stored_table==0x5b4300&&out.stored_arg==0&&out.copied_value==0x777&&out.grid_events==1&&out.final_grid_events==1&&out.loader_args[0]==0x71af80&&out.loader_args[1]==0x777&&out.loader_args[2]==0x3de0&&out.callbacks[0]==0x4e7af0&&out.callbacks[1]==0x4e7d60&&out.callbacks[2]==0x4e7a80&&out.ui4240_events==3&&out.ui4240_args[0][0]==1&&out.ui4240_args[0][1]==0x71af8c&&out.ui4240_args[0][2]==0x23a&&out.ui4240_args[0][3]==0x199&&out.ui4240_args[0][5]==0x400d&&out.ui4240_args[0][7]==1&&out.ui4240_args[1][0]==2&&out.ui4240_args[1][1]==0x71af90&&out.ui4240_args[1][2]==0x1f4&&out.ui4240_args[1][5]==0x4027&&out.ui4240_args[1][7]==5&&out.ui4240_args[2][0]==3&&out.ui4240_args[2][1]==0x71af94&&out.ui4240_args[2][2]==0x1ae&&out.ui4240_args[2][5]==0x4025&&out.ui4240_args[2][7]==3&&out.ui4800_events==2&&out.ui4800_args[0][0]==4&&out.ui4800_args[0][1]==0x82&&out.ui4800_args[0][2]==0x28&&out.ui4800_args[0][3]==10&&out.ui4800_args[0][4]==10&&out.ui4800_args[1][0]==5&&out.ui4800_args[1][1]==10&&out.ui4800_args[1][2]==0x1b8&&out.mode_events==1&&out.mode_args[0]==3&&out.mode_args[1]==0&&out.close450010_events==1&&out.close44ead0_events==1);
 memset(&in,0,sizeof(in));in.arg=2;in.table=0x5b7ae0;in.word_645d02=10;in.table_count=2;in.value_6e8ed0=0x888;memset(&out,0,sizeof(out));gpm2_commentary_mode_entry(&in,&out);CHECK(out.grid_events==0&&out.final_grid_events==0&&out.mode_events==1&&out.mode_args[0]==2&&out.mode_args[1]==0);
 memset(&in,0,sizeof(in));in.arg=0;in.table=0x5b7ae0;in.word_645d02=10;in.table_count=1;memset(&out,0,sizeof(out));gpm2_commentary_mode_entry(&in,&out);CHECK(out.ui4240_events==1&&out.ui4800_events==1&&out.mode_events==0);
}

static void test_wave216_commentary_predicate_wrappers(void){
 CHECK(gpm2_commentary_word_5b7960(-12)==-12);
 {gpm2_commentary_predicate_in_t in;gpm2_commentary_predicate_out_t out;memset(&in,0,sizeof(in));in.count=2;in.key=7;in.values[0]=1;in.values[1]=2;CHECK(gpm2_commentary_predicate_4e7850(&in,&out)==1&&out.scanned==2&&out.match_index==-1&&out.result==1);in.values[1]=7;memset(&out,0,sizeof(out));CHECK(gpm2_commentary_predicate_4e7850(&in,&out)==0&&out.scanned==2&&out.match_index==1&&out.match_offset==240&&out.result==0);}
 {gpm2_commentary_mode_in_t in;gpm2_commentary_mode_out_t out;memset(&in,0,sizeof(in));in.arg=55;in.helper_result=77;CHECK(gpm2_commentary_mode_zero(&in,&out)==77&&out.call_args[0]==0&&out.call_args[1]==0x5b7ae0);memset(&out,0,sizeof(out));CHECK(gpm2_commentary_mode_table(&in,&out)==77&&out.call_args[0]==55&&out.call_args[1]==0x5b4300);}
}

static void test_wave215_commentary_event_helpers(void){
 gpm2_commentary_dispatch_in_t in;gpm2_commentary_dispatch_out_t out;memset(&in,0,sizeof(in));
 gpm2_commentary_event_dispatch(&in,&out);CHECK(out.lane==0&&out.reset_writes==7&&out.write_events==0);
 memset(&out,0,sizeof(out));in.type=34;in.arg1=11;in.arg2=22;gpm2_commentary_event_dispatch(&in,&out);CHECK(out.lane==1&&out.write_events==1&&out.table==0x5b7ae0&&out.args[0]==34&&out.args[1]==11&&out.args[2]==22);
 memset(&out,0,sizeof(out));in.type=35;gpm2_commentary_event_dispatch(&in,&out);CHECK(out.lane==2&&out.write_events==1&&out.table==0x5b4300&&out.predicate_events==0);
 memset(&out,0,sizeof(out));in.type=1;in.predicate_result=0;gpm2_commentary_event_dispatch(&in,&out);CHECK(out.lane==3&&out.predicate_events==1&&out.write_events==0);
 memset(&out,0,sizeof(out));in.predicate_result=1;gpm2_commentary_event_dispatch(&in,&out);CHECK(out.lane==3&&out.predicate_events==1&&out.write_events==1&&out.table==0x5b4300);
 {gpm2_commentary_event_write_in_t win;gpm2_commentary_event_write_out_t wout;memset(&win,0,sizeof(win));win.gate_byte=1;win.record_index=2;win.first=3;win.second=4;win.third=5;win.trailing[0]=77;win.trailing[1]=-1;gpm2_commentary_event_write(&win,&wout);CHECK(wout.accepted==1&&wout.record_offset==88&&wout.bytes[0]==3&&wout.bytes[1]==4&&wout.bytes[2]==5&&wout.stored_count==2&&wout.trailing[0]==77&&wout.trailing[1]==-1&&wout.next_index==3&&wout.dword_increment_events==1);win.gate_byte=0;memset(&wout,0,sizeof(wout));gpm2_commentary_event_write(&win,&wout);CHECK(wout.accepted==0&&wout.stored_count==0&&wout.next_index==2&&wout.dword_increment_events==0);}
}

static void test_wave214_commentary_lookup_helpers(void){
 gpm2_table_lookup_in_t in;gpm2_table_lookup_out_t out;int i;memset(&in,0,sizeof(in));in.key=-3;for(i=0;i<78;i++)in.values[i]=1;in.values[5]=-3;
 CHECK(gpm2_lookup_6b3d31(&in,&out)==5&&out.scanned==6&&out.match_index==5&&out.table_base==0x6b3d31&&out.stride==76);
 CHECK(gpm2_lookup_6ac4e1(&in,&out)==5&&out.table_base==0x6ac4e1&&out.stride==76);
 CHECK(gpm2_lookup_6ad151(&in,&out)==5&&out.table_base==0x6ad151&&out.stride==76);
 CHECK(gpm2_lookup_69d241(&in,&out)==5&&out.table_base==0x69d241&&out.stride==78);
 in.key=2;memset(&out,0,sizeof(out));CHECK(gpm2_lookup_6b3d31(&in,&out)==14&&out.scanned==32&&out.match_index==-1);
 {gpm2_pair_lookup_in_t pin;gpm2_pair_lookup_out_t pout;memset(&pin,0,sizeof(pin));pin.key1=7;pin.key2=9;pin.first[4]=7;pin.second[4]=9;CHECK(gpm2_lookup_pair_6adb21(&pin,&pout)==5&&pout.scanned==5&&pout.match_index==4&&pout.table_base==0x6adb21&&pout.stride==174);pin.key2=8;memset(&pout,0,sizeof(pout));CHECK(gpm2_lookup_pair_6adb21(&pin,&pout)==0&&pout.scanned==78&&pout.match_index==-1);}
 {gpm2_commentary_reset_out_t rout;memset(&rout,0xff,sizeof(rout));gpm2_commentary_reset(&rout);CHECK(rout.byte_5ca008==0&&rout.dword_5ca098==0&&rout.byte_5ca182==1);}
}

static void test_wave213_save_write_load_table(void){
 gpm2_save_write_load_table_in_t in;gpm2_save_write_load_table_out_t out;int i;memset(&in,0,sizeof(in));in.dynamic_len1=5;in.dynamic_destination=0x123456;for(i=0;i<128;i++)in.write_results[i]=1;CHECK(gpm2_save_write_load_table(9,&in,&out)==1&&out.write_events==121&&out.types[0]==1&&out.lens[0]==2&&out.header_values[0]==1&&out.types[1]==1&&out.header_values[1]==0&&out.helper539c78_events==1&&out.helper_after_index==1&&out.types[2]==2&&out.types[3]==3&&out.lens[3]==5&&out.addrs[3]==0x123456&&out.types[4]==1&&out.fixed_len2==0x55c&&out.types[5]==3&&out.lens[5]==0x55c&&out.addrs[5]==0x6515b0&&out.types[6]==0&&out.lens[6]==0x1f8&&out.addrs[6]==0x6907e0&&out.types[120]==0&&out.lens[120]==2&&out.addrs[120]==0x61b262&&out.failure_index==-1&&out.result==1);
 memset(&in,0,sizeof(in));for(i=0;i<128;i++)in.write_results[i]=1;in.write_results[10]=-1;memset(&out,0,sizeof(out));CHECK(gpm2_save_write_load_table(9,&in,&out)==0&&out.write_events==11&&out.failure_index==10&&out.result==0);
}

static void test_wave212_save_write_table(void){
 gpm2_save_write_table_in_t in;gpm2_save_write_table_out_t out;int i;memset(&in,0,sizeof(in));for(i=0;i<40;i++)in.write_results[i]=1;CHECK(gpm2_save_write_table(9,&in,&out)==1&&out.write_events==35&&out.types[0]==1&&out.lens[0]==2&&out.header_values[0]==1&&out.types[1]==1&&out.header_values[1]==3&&out.types[2]==0&&out.lens[2]==0x132&&out.addrs[2]==0x716118&&out.types[34]==0&&out.lens[34]==1&&out.addrs[34]==0x66dc37&&out.failure_index==-1&&out.result==1);
 memset(&in,0,sizeof(in));for(i=0;i<40;i++)in.write_results[i]=1;in.write_results[10]=-1;memset(&out,0,sizeof(out));CHECK(gpm2_save_write_table(9,&in,&out)==0&&out.write_events==11&&out.failure_index==10&&out.result==0);
}

static void test_wave211_save_conditional_read(void){
 gpm2_save_conditional_read_in_t in;gpm2_save_conditional_read_out_t out;memset(&in,0,sizeof(in));in.key1=0x1111;in.key2=0x22;in.current_index=0;in.base_638ba8=0x1000;in.count_66d26a=3;in.current_field24=0x1110;in.current_field22=4;in.current_table_byte=0x22;CHECK(gpm2_save_conditional_read(9,&in,&out)==1&&out.read_events==2&&out.dialog_events==1&&out.gettext_events==2&&out.gettext_controls[0]==0x17b6&&out.gettext_controls[1]==0x17b5&&out.scan_count==0&&out.result==1);
 memset(&out,0,sizeof(out));in.current_field24=0x1111;in.record_field24[0]=1;in.record_field24[1]=2;in.record_field24[2]=0x1111;in.record_field22[2]=4;in.record_table_byte[2]=0x22;CHECK(gpm2_save_conditional_read(9,&in,&out)==1&&out.dialog_events==0&&out.scan_count==3&&out.match_index==2&&out.match_record_base==0x1000+2*1542&&out.match_table_addr==0x6adb22+4*174&&out.read_events==4&&out.read_lens[2]==0x118&&out.read_addrs[2]==0x1000+2*1542+0x19a&&out.read_lens[3]==0x118&&out.read_addrs[3]==0x1000+2*1542+0x3ca&&out.result==1);
}

static void test_wave210_save_indexed_lookup(void){
 gpm2_save_indexed_lookup_in_t in;gpm2_save_indexed_lookup_out_t out;memset(&in,0,sizeof(in));in.index_645d00=2;in.base_638ba8=0x1000;in.record_value=5;in.table_byte=0x9a;CHECK(gpm2_save_indexed_lookup(&in,&out)==0x9a&&out.record_offset==0xc0c&&out.record_addr==0x1c2e&&out.table_offset==0x366&&out.table_addr==0x6ade88&&out.result==0x9a);
}

static void test_wave209_save_load_table(void){
 gpm2_save_load_in_t in;gpm2_save_load_out_t out;memset(&in,0,sizeof(in));in.len1=5;in.len2=7;in.dynamic_destination=0x123456;CHECK(gpm2_save_load_table(9,&in,&out)==1&&out.read_events==121&&out.types[0]==1&&out.lens[0]==2&&out.types[1]==1&&out.helper4a7780_events==1&&out.helper_after_index==1&&out.types[2]==2&&out.types[3]==3&&out.lens[3]==5&&out.addrs[3]==0x123456&&out.types[4]==2&&out.types[5]==3&&out.lens[5]==7&&out.addrs[5]==0x6515b0&&out.types[6]==0&&out.lens[6]==0x1f8&&out.addrs[6]==0x6907e0&&out.lens[7]==0x1f8&&out.addrs[7]==0x680f90&&out.types[120]==0&&out.lens[120]==2&&out.addrs[120]==0x61b262&&out.byte_64604e==0&&out.word_645d02==0);
}

static void test_wave208_save_migrate(void){
 gpm2_save_migrate_in_t in;gpm2_save_migrate_out_t out;memset(&in,0,sizeof(in));in.index_69c994=2;in.index_69c998=3;in.table_values[0]=11;in.table_values[1]=22;in.table_values[2]=33;in.table_values[3]=44;test_put_s16(in.loaded_record,0x2a,3);test_put_s16(in.loaded_record,0x16,7);test_put_s16(in.loaded_record,0x18,9);test_put_s16(in.loaded_record,0x1a,11);test_put_s16(in.loaded_record,0x2c,13);test_put_s16(in.loaded_record,0x1c,1);test_put_s16(in.loaded_record,0x72,15);test_put_s16(in.loaded_record,0x76,17);in.loaded_record[0x89]=21;test_put_s16(in.current_record,0x2a,3);in.helper4c1760_result=1;in.helper459eb0_result=77;
 CHECK(gpm2_save_migrate(9,&in,&out)==1&&out.read_events==1&&out.read_args[0]==9&&out.read_args[1]==0x6b5f20&&out.read_args[2]==0x90&&out.backup_copy_events==1&&out.diffscore_events==1&&out.helper4c1760_events==1&&out.helper4c17b0_events==1&&out.helper459eb0_events==2&&out.helper46ee00_events==1&&out.dialog_events==1&&out.dialog_resource==0x3b96&&out.restore_copy_events==1&&test_s16_at(out.migrated,0x2a)==3&&test_s16_at(out.migrated,0x16)==7&&test_s16_at(out.migrated,0x18)==9&&test_s16_at(out.migrated,0x1a)==11&&test_s16_at(out.migrated,0x2c)==13&&test_s16_at(out.migrated,0x1c)==1&&test_s16_at(out.migrated,0x72)==15&&test_s16_at(out.migrated,0x74)==77&&test_s16_at(out.migrated,0x76)==17&&out.migrated[0x89]==21);
 memset(&out,0,sizeof(out));in.helper4c1760_result=0;CHECK(gpm2_save_migrate(9,&in,&out)==1&&out.helper4c17b0_events==0&&out.helper459eb0_events==0&&out.dialog_resource==0x3b87&&test_s16_at(out.migrated,0x16)==0);
}

static void test_wave207_save_compression_helpers(void){
 gpm2_save_write_in_t wi;gpm2_save_write_out_t wo;gpm2_save_diff_in_t di;gpm2_save_diff_out_t dout;char path[80],fixed[80];gpm2_save_compress_in_t ci;gpm2_save_compress_out_t co;static uint8_t raw[50000];
 memset(&wi,0,sizeof(wi));wi.index_69c994=2;wi.index_69c998=3;wi.write_result=1;CHECK(gpm2_save_write_current(9,&wi,&wo)==1&&wo.write_events==1&&wo.write_args[0]==9&&wo.write_args[1]==0x6b4780+2*384+3*144&&wo.write_args[2]==0x90);wi.write_result=-1;memset(&wo,0,sizeof(wo));CHECK(gpm2_save_write_current(9,&wi,&wo)==0);wi.write_result=0;memset(&wo,0,sizeof(wo));CHECK(gpm2_save_write_current(9,&wi,&wo)==1);
 memset(&di,0,sizeof(di));CHECK(gpm2_save_diff_score(&di,&dout)==0);di.old_record[0x2a]=1;di.new_record[0x2a]=1;di.old_record[0x1c]=4;di.new_record[0x1c]=5;di.new_record[0x16]=2;di.new_record[0x18]=7;di.old_record[0x18]=3;di.new_record[0x2c]=1;di.new_record[0x89]=1;di.new_record[0x72]=1;di.new_record[0x76]=1;CHECK(gpm2_save_diff_score(&di,&dout)==1+4+4+5+10+5+5);di.new_record[0x2a]=2;CHECK(gpm2_save_diff_score(&di,&dout)==25+4+4+5+10+5+5);
 memcpy(path,"abc\\name",9);CHECK(gpm2_save_extension_gps(path,fixed,sizeof(fixed))==1&&strcmp(fixed,"abc\\name.GPS")==0);memcpy(path,"abc\\longfilename",17);CHECK(gpm2_save_extension_gps(path,fixed,sizeof(fixed))==1&&strcmp(fixed,"abc\\longfile.GPS")==0);memcpy(path,"abc\\name.x",11);CHECK(gpm2_save_extension_gps(path,fixed,sizeof(fixed))==1&&strcmp(fixed,"abc\\name.GPS")==0);memcpy(path,"no_separator",13);CHECK(gpm2_save_extension_gps(path,fixed,sizeof(fixed))==0&&strcmp(fixed,"no_separator")==0);
 memset(raw,0,sizeof(raw));memset(&ci,0,sizeof(ci));ci.input_handle=10;ci.output_handle=20;ci.read_len=1;ci.raw=raw;for(path[0]=0;path[0]<8;path[0]++)ci.write_results[path[0]]=1;memset(&co,0,sizeof(co));CHECK(gpm2_save_compress_write(&ci,&co)==1&&co.open_events==2&&co.read_events==1&&co.encode_events==1&&co.encoded_len==790&&co.write_events==4&&co.write_lens[0]==1&&co.write_heads[0][0]=='X'&&co.write_lens[1]==2&&co.write_heads[1][0]==0x16&&co.write_heads[1][1]==3&&co.write_lens[2]==790&&co.write_heads[2][0]==254&&co.write_lens[3]==1&&co.write_heads[3][0]=='Z'&&co.close_events==2&&co.delete_events==0);
 memset(&co,0,sizeof(co));ci.write_results[0]=0;CHECK(gpm2_save_compress_write(&ci,&co)==0&&co.write_events==1&&co.delete_events==1);
}

static void test_wave206_sound_codec_media(void){
 static uint8_t compressed[900],raw[50000];gpm2_race_sound_decode_in_t di;gpm2_race_sound_encode_in_t ei;gpm2_race_sound_codec_out_t out;gpm2_race_sound_media_in_t mi;gpm2_race_sound_media_out_t mo;int i,p;
 memset(compressed,0,sizeof(compressed));compressed[0]=0x82;compressed[1]=7;compressed[2]=2;compressed[3]=8;compressed[4]=9;p=5;for(i=0;i<393;i++){compressed[p++]=0xfe;compressed[p++]=0;}compressed[p++]=0xd3;compressed[p++]=0;memset(&di,0,sizeof(di));di.compressed=compressed;di.compressed_len=sizeof(compressed);memset(&out,0,sizeof(out));CHECK(gpm2_race_sound_decode(&di,&out)==1&&out.output_len==50000&&out.output[0]==7&&out.output[1]==7&&out.output[2]==7&&out.output[3]==8&&out.output[4]==9&&out.output[5]==0);
 memset(raw,0,sizeof(raw));memset(&ei,0,sizeof(ei));ei.raw=raw;memset(&out,0,sizeof(out));CHECK(gpm2_race_sound_encode(&ei,&out)==1&&out.output_len==790&&out.output[0]==254&&out.output[1]==0&&out.output[786]==216&&out.output[787]==0);
 raw[0]=1;raw[1]=2;raw[2]=3;raw[3]=4;memset(&out,0,sizeof(out));CHECK(gpm2_race_sound_encode(&ei,&out)==1&&out.output_len==795&&out.output[0]==4&&out.output[1]==1&&out.output[2]==2&&out.output[3]==3&&out.output[4]==4&&out.output[5]==254&&out.output[6]==0);
 memset(&mi,0,sizeof(mi));mi.window_6e932c=0x100;mi.media_result=0x22;memset(&mo,0,sizeof(mo));CHECK(gpm2_race_media_initialize(&mi,&mo)==0x22&&mo.media539a80_events==1&&mo.media539a80_args[0]==0x61b238&&mo.media539a80_args[2]==0x5caf50&&mo.media539a80_args[3]==0x100&&mo.media539a80_args[5]==0x10000);
 memset(&mo,0,sizeof(mo));CHECK(gpm2_race_media_command3(0x77,&mi,&mo)==0x22&&mo.media539a86_events==1&&mo.media539a86_args[0]==0x77&&mo.media539a86_args[1]==3);
 memset(&mi,0,sizeof(mi));memset(&mo,0,sizeof(mo));mi.mode_6b4754=2;mi.device_61b23c=1;mi.device_7191f4=0x44;mi.media_result=9;CHECK(gpm2_race_sound_start(0x55,0x66,&mi,&mo)==1&&mo.second_arg_after==1&&mo.media539a8c_events==1&&mo.media539a8c_args[0]==0x44&&mo.media539a8c_args[1]==0x814&&mo.media539a8c_args[2]==2&&mo.playback_61b258==1&&mo.helper4b81e0_events==1&&mo.helper4b81e0_args[0]==0x7193b0&&mo.helper4b3690_events==1&&mo.helper4b3690_args[0]==1&&mo.helper4b3690_args[1]==0x55);
 memset(&mo,0,sizeof(mo));mi.mode_6b4754=0;CHECK(gpm2_race_sound_start(0x55,0x66,&mi,&mo)==0&&mo.media539a8c_events==0&&mo.helper4b3690_events==0);
}

static void test_wave149_sound_loader(void){
 uint8_t first[128],extra[128],fade[128],buffer[1024],mix[256];gpm2_race_sound_loader_in_t in;gpm2_race_sound_loader_out_t out;
 memset(first,0,sizeof(first));first[4]=0x3b;first[0x2c]=3;memcpy(first+0x38,"\x01\x03\x05",3);
 memset(extra,0,sizeof(extra));extra[4]=0x3c;extra[0x2c]=4;memcpy(extra+0x38,"\x02\x04\x06\x08",4);
 memset(fade,0,sizeof(fade));fade[4]=0x3a;fade[0x2c]=2;memcpy(fade+0x38,"\x10\x20",2);
 memset(buffer,0,sizeof(buffer));memset(mix,0,sizeof(mix));memcpy(mix,"\x01\x01\x01\x01\x01\x01\x01\x01\x01\x01",10);
 memset(&in,0,sizeof(in));in.mode_7191f0=1;in.buffer_5cb0e0=buffer;in.buffer_size=sizeof(buffer);in.mix_5f3190=mix;in.mix_size=sizeof(mix);
 in.files[0].image=first;in.files[0].size=sizeof(first);in.files[0].open_result=1;
 in.files[1].image=extra;in.files[1].size=sizeof(extra);in.files[1].open_result=1;
 in.files[2].image=fade;in.files[2].size=sizeof(fade);in.files[2].open_result=1;
 CHECK(gpm2_race_sound_load(7,"one.wav!two.wav!",3,&in,&out)==1);
 CHECK(out.open_events==3&&out.close_events==3&&out.concat_calls==2&&out.concat_results[0]==1&&out.concat_results[1]==1&&out.concat_rates[0]==4&&out.concat_rates[1]==2);
 CHECK(out.final_total==0x41&&out.duration_61b248==((0x41*5-0x118)*2)/0x2b11);
 CHECK(out.mixed[0]==1&&out.mixed[1]==2&&out.mixed[2]==3);
 in.files[1].open_result=-1;memset(&out,0,sizeof(out));CHECK(gpm2_race_sound_load(7,"one.wav!two.wav!",3,&in,&out)==0&&out.concat_results[0]==0);
 in.files[1].open_result=1;in.files[0].open_result=-1;memset(&out,0,sizeof(out));CHECK(gpm2_race_sound_load(7,"one.wav!two.wav!",3,&in,&out)==0&&out.open_events==1&&out.close_events==0);
 first[4]=0;in.files[0].open_result=1;memset(&out,0,sizeof(out));CHECK(gpm2_race_sound_load(7,"one.wav!two.wav!",3,&in,&out)==0);
}

static void test_wave148_sound_concat_file(void){
 uint8_t buffer[256],file[128],flag;uint32_t total;gpm2_race_sound_concat_in_t in;gpm2_race_sound_concat_out_t out;
 memset(buffer,0,sizeof(buffer));memset(file,0,sizeof(file));file[4]=100;file[0x28]=7;file[0x2c]=5;memcpy(file+0x38,"abcde",5);flag=0;total=0x38;
 memset(&in,0,sizeof(in));in.total_61b234=&total;in.buffer_5cb0e0=buffer;in.buffer_size=sizeof(buffer);in.flag_5cafd4=&flag;in.file_image=file;in.file_size=sizeof(file);in.open_result=3;
 CHECK(gpm2_race_sound_concat_file(1,"x.wav",2,&in,&out)==1);CHECK(out.open_events==1&&out.header_read_events==1&&out.payload_read_events==1&&out.close_events==1&&out.rate==5&&out.final_total==0x3d&&out.base_field04==5&&out.base_field2c==5&&out.base_field34==5&&memcmp(out.payload,"abcde",5)==0);
 file[0x2c]=0;memset(buffer,0,sizeof(buffer));total=0x38;CHECK(gpm2_race_sound_concat_file(1,"x.wav",2,&in,&out)==1);CHECK(out.rate==7&&out.final_total==0x3f);
 file[0x2c]=5;flag=1;memset(buffer,0,sizeof(buffer));total=0x38;CHECK(gpm2_race_sound_concat_file(1,"x.wav",2,&in,&out)==1);CHECK(out.base_field28==5&&out.base_field04==0);
 total=0;CHECK(gpm2_race_sound_concat_file(1,"x.wav",2,&in,&out)==0&&out.open_events==0);
 total=0x38;in.open_result=-1;CHECK(gpm2_race_sound_concat_file(1,"x.wav",2,&in,&out)==0&&out.header_read_events==0);
}

static void test_wave114_commentary_title_helpers(void) {
 gpm2_race_commentary_title_in_t in;gpm2_race_commentary_title_out_t out;
 memset(&in,0,sizeof(in));in.restart_sound_5caf60=7;in.last_music_index_61b258=9;in.window_6e932c=0xabcd;
 CHECK(gpm2_race_commentary_sleep_tick(&in,&out)==1&&out.sleep_events==1&&out.sleep_arg==3);
 CHECK(gpm2_race_commentary_sound_on_title(&in,&out)==1&&out.sprintf_events==1&&out.setwindowtext_events==1&&out.setwindowtext_args[0]==0xabcd&&strcmp(out.title,"S-ON:restart_sound=7    last_music_index=9")==0);
 CHECK(gpm2_race_commentary_sound_off_title(4,&in,&out)==1&&strcmp(out.title,"S-OFF:restart_sound=7    last_music_index=9  index=4")==0);
 CHECK(gpm2_race_commentary_sound_on_title(0,&out)==-1&&gpm2_race_commentary_sound_on_title(&in,0)==-1);
}

static void test_wave110_commentary_digit_sound(void) {
 uint8_t sound[128];gpm2_race_commentary_digit_sound_in_t in;gpm2_race_commentary_digit_sound_out_t out;
 memset(sound,0,sizeof(sound));in.sound_5caf70=sound;
 CHECK(gpm2_race_commentary_digit_sound(123,0,&in,&out)==1);
 CHECK(out.itoa_events==1&&out.strcpy_events==2&&out.strcat_events==2&&out.append_mode==0);
 CHECK(strcmp(out.filename,"d123.wav!")==0&&memcmp(sound,"d123.wav!",10)==0);
 memset(sound,0,sizeof(sound));memcpy(sound,"pre:",4);
 CHECK(gpm2_race_commentary_digit_sound(-7,1,&in,&out)==1&&out.append_mode==1&&strcmp(out.sound_result,"pre:d-7.wav!")==0);
 CHECK(gpm2_race_commentary_digit_sound(1,0,0,&out)==-1);
 CHECK(gpm2_race_commentary_digit_sound(1,0,&in,0)==-1);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_and_sound(45,0,&in,&out)==1&&strcmp(out.filename,"and45.wav!")==0);
 memset(sound,0,sizeof(sound));memcpy(sound,"x",2);CHECK(gpm2_race_commentary_t_sound(6,1,&in,&out)==1&&strcmp(out.sound_result,"xt6.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_cost_sound(14,0,&in,&out)==1&&strcmp(out.filename,"c14.wav!")==0);
 CHECK(gpm2_race_commentary_cost_sound(15,0,&in,&out)==1&&strcmp(out.filename,"cceuro.wav!")==0);
 CHECK(gpm2_race_commentary_cost_sound(20,0,&in,&out)==1&&strcmp(out.filename,"c20.wav!")==0);
 CHECK(gpm2_race_commentary_cost_sound(-1,0,&in,&out)==1&&strcmp(out.filename,"cceuro.wav!")==0);
 memset(sound,0,sizeof(sound));CHECK(gpm2_race_commentary_g_sound(1,0,&in,&out)==1&&strcmp(out.filename,"g0.wav!")==0);
 CHECK(gpm2_race_commentary_g_sound(22,0,&in,&out)==1&&strcmp(out.filename,"g21.wav!")==0);
 CHECK(gpm2_race_commentary_lap_sound(7,0,1,&in,&out)==1&&strcmp(out.filename,"lap7a.wav!")==0);
 CHECK(gpm2_race_commentary_lap_sound(7,0,4,&in,&out)==1&&strcmp(out.filename,"lap7d.wav!")==0);
 CHECK(gpm2_race_commentary_lap_sound(7,0,5,&in,&out)==1&&strcmp(out.filename,"lap7.wav!")==0);
 CHECK(gpm2_race_commentary_fpits_sound(2,0,1,&in,&out)==1&&strcmp(out.filename,"fpits2a.wav!")==0);
 CHECK(gpm2_race_commentary_pit_sound(3,0,4,&in,&out)==1&&strcmp(out.filename,"pit3d.wav!")==0);
 CHECK(gpm2_race_commentary_fover_sound(4,0,2,&in,&out)==1&&strcmp(out.filename,"fover4b.wav!")==0);
 CHECK(gpm2_race_commentary_ftyre_sound(5,0,3,&in,&out)==1&&strcmp(out.filename,"ftyre5c.wav!")==0);
 CHECK(gpm2_race_commentary_fpits_sound(2,0,5,&in,&out)==1&&strcmp(out.filename,"fpits2.wav!")==0);
 CHECK(gpm2_race_commentary_fspin_sound(2,0,&in,&out)==1&&strcmp(out.filename,"fspin2.wav!")==0);
 CHECK(gpm2_race_commentary_fblow_sound(3,0,&in,&out)==1&&strcmp(out.filename,"fblow3.wav!")==0);
 CHECK(gpm2_race_commentary_ftwoc_sound(4,0,&in,&out)==1&&strcmp(out.filename,"ftwoc4.wav!")==0);
 CHECK(gpm2_race_commentary_ftens_sound(5,0,&in,&out)==1&&strcmp(out.filename,"ftens5.wav!")==0);
 CHECK(gpm2_race_commentary_fcheq_sound(6,0,&in,&out)==1&&strcmp(out.filename,"fcheq6.wav!")==0);
 CHECK(gpm2_race_commentary_false_sound(7,0,&in,&out)==1&&strcmp(out.filename,"false7.wav!")==0);
 CHECK(gpm2_race_commentary_stall_sound(8,0,&in,&out)==1&&strcmp(out.filename,"stall8.wav!")==0);
 CHECK(gpm2_race_commentary_pass_sound(9,0,&in,&out)==1&&strcmp(out.filename,"pass9.wav!")==0);
 CHECK(gpm2_race_commentary_weat_sound(10,0,&in,&out)==1&&strcmp(out.filename,"weat10.wav!")==0);
 CHECK(gpm2_race_commentary_form_sound(11,0,&in,&out)==1&&strcmp(out.filename,"form11.wav!")==0);
 CHECK(gpm2_race_commentary_intro_sound(12,0,&in,&out)==1&&strcmp(out.filename,"intro12.wav!")==0);
 CHECK(gpm2_race_commentary_ord_sound(13,0,&in,&out)==1&&strcmp(out.filename,"ord13.wav!")==0);
 CHECK(gpm2_race_commentary_reti_sound(1,0,1,&in,&out)==1&&strcmp(out.filename,"reti1a.wav!")==0);
 CHECK(gpm2_race_commentary_early_sound(2,0,2,&in,&out)==1&&strcmp(out.filename,"early2b.wav!")==0);
 CHECK(gpm2_race_commentary_midd_sound(3,0,3,&in,&out)==1&&strcmp(out.filename,"midd3c.wav!")==0);
 CHECK(gpm2_race_commentary_endd_sound(4,0,4,&in,&out)==1&&strcmp(out.filename,"endd4d.wav!")==0);
 CHECK(gpm2_race_commentary_send_sound(5,0,1,&in,&out)==1&&strcmp(out.filename,"send5a.wav!")==0);
 CHECK(gpm2_race_commentary_rend_sound(6,0,2,&in,&out)==1&&strcmp(out.filename,"rend6b.wav!")==0);
 CHECK(gpm2_race_commentary_time_sound(7,0,3,&in,&out)==1&&strcmp(out.filename,"time7c.wav!")==0);
 CHECK(gpm2_race_commentary_qual_sound(8,0,1,&in,&out)==1&&strcmp(out.filename,"qual8a.wav!")==0);
 CHECK(gpm2_race_commentary_seas_sound(9,0,2,&in,&out)==1&&strcmp(out.filename,"seas9b.wav!")==0);
 CHECK(gpm2_race_commentary_qual_sound(8,0,3,&in,&out)==1&&strcmp(out.filename,"qual8.wav!")==0);
 CHECK(gpm2_race_commentary_race_sound(10,0,4,&in,&out)==1&&strcmp(out.filename,"race10d.wav!")==0);
 CHECK(gpm2_race_commentary_race_sound(0,0,1,&in,&out)==1&&strcmp(out.filename,"racea.wav!")==0);
 CHECK(gpm2_race_commentary_number_sound(0,0,&in,&out)==1&&strcmp(out.filename,"0.wav!")==0);
 CHECK(gpm2_race_commentary_number_sound(-12,0,&in,&out)==1&&strcmp(out.filename,"-12.wav!")==0);
 {uint8_t overflow=0;in.overflow_61b260=&overflow;CHECK(gpm2_race_commentary_th_sound(15,0,&in,&out)==1&&strcmp(out.filename,"th16.wav!")==0&&overflow==0);CHECK(gpm2_race_commentary_th_sound(16,0,&in,&out)==1&&strcmp(out.filename,"th17.wav!")==0&&overflow==1);overflow=0;CHECK(gpm2_race_commentary_pos_sound(2,0,&in,&out)==1&&strcmp(out.filename,"pos3.wav!")==0&&overflow==0);in.overflow_61b260=0;}
}

static void test_wave109_command_processor(void) {
 static uint8_t entries[4*16],cars[6*1542],teams[8*3704],drivers[80*174],normal_names[80*21],special_names[20*20];
 gpm2_race_command_processor_in_t in;gpm2_race_command_processor_out_t out;uint32_t index;uint8_t command;uint8_t color;int32_t cmd;int32_t lane_result;
 memset(entries,0,sizeof(entries));memset(cars,0,sizeof(cars));memset(teams,0,sizeof(teams));memset(drivers,0,sizeof(drivers));memset(normal_names,0,sizeof(normal_names));memset(special_names,0,sizeof(special_names));
 entries[0]=6;test_put_u32(entries,4,2);test_put_u32(entries,8,5);
 test_put_s16(cars,2*1542+0x22,3);test_put_s16(cars,2*1542+0x24,1);
 test_put_s16(cars,5*1542+0x22,4);test_put_s16(cars,5*1542+0x24,2);
 teams[1*3704+3]=4;teams[1*3704]=9;teams[2*3704+3]=5;teams[2*3704]=8;
 drivers[3*174]=1;drivers[4*174]=2;memcpy((char *)normal_names+21,"Alpha",6);memcpy((char *)normal_names+42,"Beta",5);
 index=0;command=0;color=0;memset(&in,0,sizeof(in));in.command_index_647488=&index;in.command_6510d0=&command;in.color_6dd4f8=&color;in.command_entries=entries;in.command_entry_count=1;in.command_entry_capacity=4;in.car_records=cars;in.team_records=teams;in.driver_records=drivers;in.normal_driver_names=normal_names;in.special_driver_names=special_names;in.strcmp_result=1;in.fli_result=1;in.hinstance_6f7348=0x1234;in.wing_source_6f7380=0x2222;in.wing_dest_6dacd0=0x1111;
 CHECK(gpm2_race_command_processor(&in,&out)==1);
 CHECK(index==1&&command==6&&out.command==6&&out.command_args[0]==2&&out.command_args[1]==5);
 CHECK(out.first_team==1&&out.second_team==2&&out.filename_events==1&&strcmp(out.filename,"flis\\tyreEpal.fli")==0);
 CHECK(out.strcmp_events==1&&out.fli_events==1&&out.fli_args[1]==0x71c08c&&out.fli_args[2]==10&&out.fli_args[3]==0x9b&&out.fli_args[4]==0x53&&out.fli_args[6]==0x5181a0);
 CHECK(out.strcpy_events==1&&out.loadstring_events==1&&out.resource_id==0x2420&&out.driver_name_events==2&&out.driver_name_order[0]==4&&out.driver_name_order[1]==3);
 CHECK(out.message_format_events==1&&out.color_writes==1&&out.palette_fill_events==1&&out.palette_fill_args[0]==0x9e&&out.palette_fill_args[4]==0xe);
 CHECK(out.centered_text_events==1&&out.centered_text_args[0]==0x140&&out.centered_text_args[2]==0);
 CHECK(out.bitblt_events==1&&out.bitblt_args[0]==0x1111&&out.bitblt_args[5]==0x2222&&out.bitblt_args[7]==0x15e);
 CHECK(out.commentary_events==1&&out.commentary_args[0]==0x3c&&out.commentary_args[3]==1&&out.commentary_args[4]==2);
 entries[0]=1;index=0;memset(&out,0,sizeof(out));
 CHECK(gpm2_race_command_processor(&in,&out)==1&&strcmp(out.filename,"flis\\EFpal.fli")==0&&out.resource_id==0x241e&&out.driver_name_events==1&&out.driver_name_order[0]==4&&out.commentary_args[0]==0x37&&out.commentary_args[3]==2);
 for(cmd=2;cmd<=10;cmd++){
  static const uint32_t resources[11]={0,0,0x241f,0x241e,0x241f,0x241f,0x2420,0x2421,0x2422,0x2423,0x2424};
  static const int32_t types[11]={0,0,0x39,0x37,0x3a,0x3b,0x3c,0x34,0x35,0x36,0x38};
  entries[0]=(uint8_t)cmd;index=0;memset(&out,0,sizeof(out));
  lane_result=gpm2_race_command_processor(&in,&out);if(lane_result!=1||out.resource_id!=resources[cmd]||out.commentary_args[0]!=types[cmd]||index!=1)printf("cmd %d result %d resource %lx type %d index %u\n",cmd,lane_result,(unsigned long)out.resource_id,out.commentary_args[0],index);CHECK(lane_result==1&&out.resource_id==resources[cmd]&&out.commentary_args[0]==types[cmd]&&index==1);
 }
 entries[0]=3;index=0;memset(&out,0,sizeof(out));
 CHECK(gpm2_race_command_processor(&in,&out)==1&&command==1&&out.command==1&&strcmp(out.filename,"flis\\EFpal.fli")==0&&out.resource_id==0x241e);
 entries[0]=6;index=0;in.strcmp_result=0;memset(&out,0,sizeof(out));
 CHECK(gpm2_race_command_processor(&in,&out)==0&&index==0&&out.strcmp_events==1&&out.fli_events==0);
 in.strcmp_result=1;in.fli_result=0;memset(&out,0,sizeof(out));
 CHECK(gpm2_race_command_processor(&in,&out)==0&&index==0&&out.fli_events==1&&out.strcpy_events==0);
 memcpy(entries+16,entries,12);index=1;in.fli_result=1;memset(&out,0,sizeof(out));
 CHECK(gpm2_race_command_processor(&in,&out)==0&&index==2&&out.duplicate_scan_events==1&&out.duplicate_skips==1);
 CHECK(gpm2_race_command_processor(0,&out)==-1);
 CHECK(gpm2_race_command_processor(&in,0)==-1);
}

static void test_wave108_command_processor_wrapper(void) {
 gpm2_race_command_processor_wrapper_in_t in;gpm2_race_command_processor_wrapper_out_t out;uint8_t command=0;
 memset(&in,0,sizeof(in));in.command_6510d0=&command;in.processor_result=1;
 CHECK(gpm2_race_command_processor_wrapper(&in,&out)==1);
 CHECK(out.processor_events==1&&out.processor_result==1&&out.cleanup_events==0&&command==0);
 memset(&out,0,sizeof(out));in.processor_result=0;
 CHECK(gpm2_race_command_processor_wrapper(&in,&out)==1);
 CHECK(out.cleanup_events==1&&command==1&&out.command_writes==1);
 memset(&out,0,sizeof(out));command=0;in.network_57b2ee=1;in.callback_58abe0=0x481250;in.gate_71be78=1;
 CHECK(gpm2_race_command_processor_wrapper(&in,&out)==1&&out.processor_events==1);
 memset(&out,0,sizeof(out));in.gate_71be78=0;
 CHECK(gpm2_race_command_processor_wrapper(&in,&out)==1&&out.processor_events==0);
 CHECK(gpm2_race_command_processor_wrapper(0,&out)==-1);
 CHECK(gpm2_race_command_processor_wrapper(&in,0)==-1);
}

static void test_wave107_command_weather_redraw(void) {
 gpm2_race_command_weather_redraw_in_t in;gpm2_race_command_weather_redraw_out_t out;uint8_t color=0;
 memset(&in,0,sizeof(in));in.command_6510d0=0x14;in.target_weather_66d3b6=1;in.current_weather_645fca=2;in.color_6dd4f8=&color;in.hinstance_6f7348=0x1234;
 CHECK(gpm2_race_command_weather_redraw(&in,&out)==1);
 CHECK(out.close_events==1&&out.close_arg==0&&out.weather_command==1);
 CHECK(out.sprintf_events==1&&strcmp(out.filename,"weat2.pcx")==0);
 CHECK(out.window_region_update_events==1&&out.window_region_update_args[1]==0x34);
 CHECK(out.strip_result==1&&out.strip.line_calls==17&&out.strip.line_args[0][0]==0x9d&&out.strip.line_args[0][1]==0x102&&out.strip.line_args[0][2]==0x13d&&out.strip.line_args[0][4]==0x19);
 CHECK(out.border_result==1&&out.border.line_calls==4&&out.border.line_args[1][3]==0x113);
 CHECK(out.loadstring_events==1&&out.resource_id==0x26b7&&out.loadstring_args[0]==0x1234&&out.loadstring_args[2]==0x6dace0&&out.loadstring_args[3]==0xff);
 CHECK(out.text_render_events==1&&out.text_render_args[0]==0x6dace0&&out.text_render_args[1]==0xa0&&out.text_render_args[2]==0x103&&out.text_render_args[3]==0);
 CHECK(out.color_writes==2&&color==0x0b);
 memset(&out,0,sizeof(out));in.command_6510d0=3;
 CHECK(gpm2_race_command_weather_redraw(&in,&out)==1&&out.close_events==1&&out.weather_command==0&&out.sprintf_events==0);
 memset(&out,0,sizeof(out));in.command_6510d0=0x14;in.current_weather_645fca=5;
 CHECK(gpm2_race_command_weather_redraw(&in,&out)==-2);
 CHECK(gpm2_race_command_weather_redraw(0,&out)==-1);
 CHECK(gpm2_race_command_weather_redraw(&in,0)==-1);
}

static void test_wave106_record_show_window(void) {
 enum { stride=21850 };
 uint8_t records[3*stride];
 uint32_t handle=0;
 int32_t base=stride;
 memset(records,0,sizeof(records));
 test_put_u32(records,base+0,2);
 test_put_u32(records,base+8,1);
 test_put_u32(records,base+0x0c,0xabcdu);
 CHECK(gpm2_ui_record_show_window(1,records,3,0,0,&handle)==1&&handle==0xabcdu);
 handle=0;test_put_u32(records,base+0,1);
 CHECK(gpm2_ui_record_show_window(1,records,3,0x0b,0x00481250u,&handle)==1&&handle==0xabcdu);
 handle=0;CHECK(gpm2_ui_record_show_window(1,records,3,0x0a,0x00481250u,&handle)==0&&handle==0u);
 handle=0;CHECK(gpm2_ui_record_show_window(1,records,3,0x0b,0x00481251u,&handle)==0&&handle==0u);
 test_put_u32(records,base+8,0);handle=0;
 CHECK(gpm2_ui_record_show_window(1,records,3,0x0b,0x00481250u,&handle)==0&&handle==0u);
 test_put_u32(records,base+8,1);test_put_u32(records,base+0x0c,0);handle=0;
 CHECK(gpm2_ui_record_show_window(1,records,3,0x0b,0x00481250u,&handle)==0&&handle==0u);
 CHECK(gpm2_ui_record_show_window(-1,records,3,0x0b,0x00481250u,&handle)==0);
 CHECK(gpm2_ui_record_show_window(3,records,3,0x0b,0x00481250u,&handle)==-1);
 CHECK(gpm2_ui_record_show_window(1,0,3,0x0b,0x00481250u,&handle)==-1);
 CHECK(gpm2_ui_record_show_window(1,records,3,0x0b,0x00481250u,0)==-1);
}

static void test_wave103_mode_refresh(void) {
 static uint8_t records[7*21850];
 uint8_t en=1;gpm2_race_mode_refresh_in_t in;gpm2_race_mode_refresh_out_t out;int32_t i;
 memset(&in,0,sizeof(in));in.enabled_71b320=&en;in.value_71b324=9;
 CHECK(gpm2_race_mode_refresh(&in,&out)==1);CHECK(out.loop_calls==6&&out.loop_args[0]==1&&out.loop_args[5]==6&&out.final_calls==1&&out.final_arg==9);
 en=0;CHECK(gpm2_race_mode_refresh(&in,&out)==1&&out.loop_calls==0&&out.final_calls==1);
 memset(records,0,sizeof(records));
 for(i=1;i<7;i++){test_put_u32(records,i*21850+0,(uint32_t)i);test_put_u32(records,i*21850+8,1);test_put_u32(records,i*21850+0x0c,(uint32_t)(0x1000+i));}
 en=1;in.ui_records=records;in.ui_record_count=7;in.mode_6e8ef0=0x0b;in.field_695f00=0x00481250u;
 CHECK(gpm2_race_mode_refresh(&in,&out)==1);
 CHECK(out.show_window_calls==6&&out.show_window_results[0]==1&&out.show_window_handles[0]==0x1001u&&out.show_window_results[5]==1&&out.show_window_handles[5]==0x1006u);
 in.mode_6e8ef0=0x0a;memset(&out,0,sizeof(out));
 CHECK(gpm2_race_mode_refresh(&in,&out)==1);
 CHECK(out.show_window_results[0]==0&&out.show_window_handles[0]==0u&&out.show_window_results[1]==1&&out.show_window_handles[1]==0x1002u);
}

static void test_wave102_horizontal_line_strip(void) {
 gpm2_ui_line_strip_in_t in;gpm2_ui_line_strip_out_t out;memset(&in,0,sizeof(in));
 CHECK(gpm2_ui_horizontal_line_strip(2,3,9,5,7,&in,&out)==1);
 CHECK(out.line_calls==3&&out.line_args[0][0]==2&&out.line_args[0][1]==3&&out.line_args[0][2]==9&&out.line_args[0][4]==7);
 CHECK(out.line_args[2][1]==5);
 memset(&out,0xff,sizeof(out));CHECK(gpm2_ui_horizontal_line_strip(2,6,9,5,7,&in,&out)==1&&out.line_calls==0);
}

static void test_wave101_mode1_forward(void) {
 gpm2_race_mode1_forward_in_t in;gpm2_race_mode1_forward_out_t out;memset(&in,0,sizeof(in));
 CHECK(gpm2_race_mode1_forward(7,&in,&out)==1);
 CHECK(out.helper52c510_calls==1&&out.helper52c510_args[0]==1&&out.helper52c510_args[1]==7);
}

static void test_wave100_command_cleanup(void) {
 uint8_t busy=0,cmd=1;uint32_t gate=1,dword=9;gpm2_race_command_cleanup_in_t in;gpm2_race_command_cleanup_out_t out;
 memset(&in,0,sizeof(in));in.busy_71be94=&busy;in.gate_57b2ee=&gate;in.command_6510d0=&cmd;in.dword_5caf60=&dword;
 CHECK(gpm2_race_command_cleanup(&in,&out)==1);CHECK(out.entered==1&&out.delay_calls==1&&out.command_range_calls[0]==1&&out.tail_calls[2]==1&&dword==0&&busy==0);
 cmd=0x14;CHECK(gpm2_race_command_cleanup(&in,&out)==1&&out.command14_calls[0]==1&&out.command14_calls[1]==1&&out.command_range_calls[0]==0);
 cmd=11;CHECK(gpm2_race_command_cleanup(&in,&out)==1&&out.command14_calls[0]==0&&out.command_range_calls[0]==0&&out.tail_calls[0]==1);
 busy=1;CHECK(gpm2_race_command_cleanup(&in,&out)==0&&out.entered==0&&out.tail_calls[0]==0);
}

static void test_wave99_fill_helpers(void) {
    static uint8_t screen[640*480];static uint8_t dest[640*480];static uint8_t remap[4096];
    gpm2_ui_fill_blit_in_t in;gpm2_ui_fill_blit_out_t out;int i;
    memset(screen,0,sizeof(screen));memset(dest,0,sizeof(dest));memset(remap,0,sizeof(remap));
    memset(&in,0,sizeof(in));in.screen_6b75f0=screen;in.screen_size=sizeof(screen);in.dest_6dd4f4=dest;in.dest_size=sizeof(dest);in.remap_6bd6e0=remap;in.remap_size=sizeof(remap);
    for(i=0;i<6;i++)screen[642+(i%3)+(i/3)*640]=(uint8_t)(i+1);
    for(i=0;i<256;i++)remap[i+0x10]=(uint8_t)(i+100);
    CHECK(gpm2_ui_remap_fill(2,1,3,2,0x10,&in,&out)==1);
    CHECK(out.rows==2&&out.columns==3&&out.bytes_written==6);
    CHECK(dest[642]==101&&dest[643]==102&&dest[1282]==104);
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_ui_remap_fill(2,1,0,2,0x10,&in,&out)==1&&out.bytes_written==0);
    memset(dest,0,sizeof(dest));
    CHECK(gpm2_ui_framebuffer_copy(2,1,2,1,&in,&out)==1);
    CHECK(out.rows==2&&out.columns==3&&out.bytes_written==6);
    CHECK(dest[642]==1&&dest[644]==3&&dest[1282]==4&&dest[1284]==6);
    CHECK(gpm2_ui_framebuffer_copy(2,1,-1,1,&in,&out)==1&&out.bytes_written==0);
    CHECK(gpm2_ui_framebuffer_copy(2,1,2,-1,&in,&out)==1&&out.bytes_written==0);
}

static void test_wave98_type3_text_draw(void) {
    gpm2_ui_type3_draw_state_t st;gpm2_ui_type3_text_draw_in_t in;gpm2_ui_type3_text_draw_out_t out;gpm2_ui_text_render_in_t text_in;uint8_t color=0;
    memset(&st,0,sizeof(st));memset(&in,0,sizeof(in));memset(&text_in,0,sizeof(text_in));memset(&out,0xff,sizeof(out));in.draw_state=&st;in.color_6dd4f8=&color;in.text_render=&text_in;
    st.field_6803a0=10;st.field_6803a4=20;st.field_6803a8=50;st.field_6803ac=40;st.field_6803b0=15;st.field_6803b4=5;st.field_68039c=0;
    CHECK(gpm2_ui_type3_text_draw("abc",4,&in,&out)==1);
    CHECK(out.unused_height==14&&out.fill40_calls==2);
    CHECK(out.fill40_args[0][0]==11&&out.fill40_args[0][2]==40&&out.fill40_args[0][3]==20&&out.fill40_args[0][4]==0x700);
    CHECK(out.fill40_args[1][0]==15&&out.fill40_args[1][1]==5&&out.fill40_args[1][2]==35&&out.fill40_args[1][3]==1);
    CHECK(out.line_calls==5&&out.width_calls==1&&out.width_args[0]=='a');
    CHECK(out.strlen_result==3&&out.extra_width==gpm2_ui_font_width_404210('a'));
    CHECK(out.color_writes==1&&color==0xb&&out.text_render_result==15);
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_ui_type3_text_draw("abc",0x103,&in,&out)==1);
    CHECK(out.unused_height==14&&out.fill49_calls==2&&out.line_calls==4&&out.width_calls==0&&out.rectangle_calls==1);
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_ui_type3_text_draw("abc",0x200,&in,&out)==1);
    CHECK(out.unused_height==28);
    st.field_68039c=4;
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_ui_type3_text_draw("abc",4,&in,&out)==1);
    CHECK(out.width_calls==4&&out.width_args[3]==0&&out.extra_width==5);
}

static void test_wave97_window_type3_draw(void) {
    uint8_t records[128];gpm2_ui_type3_draw_in_t in;gpm2_ui_type3_draw_state_t st;gpm2_ui_type3_draw_out_t out;
    memset(records,0,sizeof(records));memset(&in,0,sizeof(in));memset(&st,0,sizeof(st));memset(&out,0xff,sizeof(out));in.draw_state=&st;
    test_put_u32(records,4,10);test_put_u32(records,8,20);test_put_u32(records,0xc,30);test_put_u32(records,0x10,40);test_put_u32(records,0x24,7);
    CHECK(gpm2_ui_window_type3_draw(0,0x111,0x222,0x333,records,2,&in,&out)==1);
    CHECK(st.field_6803a0==10u&&st.field_6803a4==20u&&st.field_6803a8==30u&&st.field_6803ac==40u);
    CHECK(st.field_6803b0==15u&&st.field_6803b4==7u&&st.field_6803bc==0x111u&&st.field_6803c8==0u);
    CHECK(out.helper470430_calls==1&&out.helper470430_args[0]==0x222u&&out.helper470430_args[1]==0x333u);
}

static void test_wave91_control_draw(void) {
    gpm2_ui_state_t state;
    gpm2_ui_control_draw_in_t in;
    gpm2_ui_control_draw_out_t out;
    uint8_t *record;
    uint8_t color;
    gpm2_ui_text_render_in_t text_in;
    static uint8_t draw_screen[640 * 100];
    static uint8_t draw_sprites[53000];
    static uint8_t draw_remap[0x1000];
    static uint8_t draw_staging[3000];
    gpm2_ui_sprite_draw_in_t sprite_in;
    gpm2_ui_type3_draw_in_t type3_in;
    gpm2_ui_type3_draw_state_t type3_state;
    gpm2_ui_type3_draw_out_t type3_out;
    gpm2_ui_type3_text_draw_in_t type3_text_in;
    gpm2_ui_text_render_in_t type3_text_render_in;
    gpm2_ui_fill_blit_in_t type3_fill_in;
    static uint8_t type3_fill_screen[640*480];
    static uint8_t type3_fill_dest[640*480];
    static uint8_t type3_fill_remap[4096];

    memset(&state, 0, sizeof(state));
    memset(&in, 0, sizeof(in));
    memset(&text_in, 0, sizeof(text_in));
    memset(&sprite_in, 0, sizeof(sprite_in));
    memset(&type3_in, 0, sizeof(type3_in));
    memset(&type3_state, 0, sizeof(type3_state));
    memset(&type3_text_in, 0, sizeof(type3_text_in));
    memset(&type3_text_render_in, 0, sizeof(type3_text_render_in));
    memset(&type3_fill_in, 0, sizeof(type3_fill_in));
    memset(type3_fill_screen, 0, sizeof(type3_fill_screen));
    memset(type3_fill_dest, 0, sizeof(type3_fill_dest));
    memset(type3_fill_remap, 0, sizeof(type3_fill_remap));
    type3_fill_in.screen_6b75f0 = type3_fill_screen;
    type3_fill_in.screen_size = sizeof(type3_fill_screen);
    type3_fill_in.dest_6dd4f4 = type3_fill_dest;
    type3_fill_in.dest_size = sizeof(type3_fill_dest);
    type3_fill_in.remap_6bd6e0 = type3_fill_remap;
    type3_fill_in.remap_size = sizeof(type3_fill_remap);
    type3_text_in.fill_blit = &type3_fill_in;
    type3_text_in.draw_state = &type3_state;
    type3_text_in.color_6dd4f8 = &color;
    type3_text_in.text_render = &type3_text_render_in;
    type3_in.draw_state = &type3_state;
    type3_in.text_draw = &type3_text_in;
    in.type3_draw = &type3_in;
    memset(draw_screen, 0, sizeof(draw_screen));
    memset(draw_sprites, 0, sizeof(draw_sprites));
    memset(draw_remap, 0, sizeof(draw_remap));
    memset(draw_staging, 0, sizeof(draw_staging));
    sprite_in.screen_base_6b75f0 = draw_screen;
    sprite_in.screen_size = sizeof(draw_screen);
    sprite_in.sprite_base = draw_sprites;
    sprite_in.sprite_size = sizeof(draw_sprites);
    sprite_in.remap_6bd6e0 = draw_remap;
    sprite_in.remap_size = sizeof(draw_remap);
    sprite_in.staging_6ba800 = draw_staging;
    sprite_in.staging_size = sizeof(draw_staging);
    color = 0;
    in.color_6dd4f8 = &color;
    in.text_render = &text_in;
    in.sprite_draw = &sprite_in;
    in.image_6f7350 = 0xaaa0;
    in.image_6f7374 = 0xbbb0;
    record = state.control_records;
#define W91W(offset,value) do { uint32_t v=(uint32_t)(value); memcpy(record+(offset),&v,4); } while (0)
    W91W(0x20, 1);
    W91W(0x24, 20);
    W91W(0x28, 30);
    W91W(0x2c, 80);
    W91W(0x30, 56);
    W91W(0x34, 0);
    W91W(0x3c, 24);
    W91W(0x40, 12);
    W91W(0x44, 9);
    W91W(0x48, 1);
    W91W(0x58, 100);
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_control_draw(0, 0, &state, &in, &out) == 1);
    CHECK(out.sprite_call_count == 3);
    CHECK(out.sprite_args[0][0] == 9u && out.sprite_args[0][1] == 20u);
    CHECK(out.sprite_args[0][2] == 30u && out.sprite_args[0][5] == 0x6dfb10u);
    CHECK(out.sprite_args[1][0] == 10u && out.sprite_args[1][1] == 52u);
    CHECK(out.sprite_args[2][0] == 11u && out.sprite_args[2][1] == 84u);
    CHECK(out.color_write_count == 1 && color == 0xb);
    CHECK(out.text_render_calls == 1 && out.text_render_result == 24);
    CHECK(out.rectangle_calls == 1);
    CHECK(out.rectangle_args[0] == 20 && out.rectangle_args[1] == 30);
    CHECK(out.rectangle_args[2] == 100 && out.rectangle_args[3] == 57);

    W91W(0x20, 8);
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_control_draw(0, 4, &state, &in, &out) == 1);
    CHECK(out.sprite_call_count == 1);
    CHECK(out.sprite_args[0][3] == 0x14u && out.sprite_args[0][4] == 0x14u);
    CHECK(out.sprite_args[0][5] == 0x6db300u);
    CHECK(out.sprite_draw_reconstructed == 1 && out.last_sprite.blit_calls == 1);
    CHECK(out.rectangle_calls == 0 && out.text_render_calls == 0);

    W91W(0x20, 3);
    W91W(0x40, 8);
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_control_draw(0, 0, &state, &in, &out) == 1);
    CHECK(out.control3_call_count == 1);
    CHECK(out.control3_args[0] == 0u && out.control3_args[1] == 24u);
    CHECK(out.control3_args[3] == 10u);
    CHECK(out.type3_reconstructed == 1 && out.type3.state_writes == 8);
    CHECK(type3_state.field_6803a0 == 20u && type3_state.field_6803b0 == 25u);
    CHECK(type3_state.field_6803b4 == 9u && type3_state.field_6803bc == 24u);
    CHECK(out.type3.helper470430_calls == 1 && out.type3.helper470430_args[1] == 10u);
    CHECK(out.type3.type3_text_reconstructed == 1);
    CHECK(out.type3.type3_text.line_calls == 4);
    CHECK(out.type3.type3_text.rectangle_calls == 1);
    CHECK(out.type3.type3_text.remap_fill_reconstructed == 2);
    CHECK(out.type3.type3_text.fill_results[0].bytes_written == 60*26);
    CHECK(out.type3.type3_text.fill_results[1].bytes_written == 55);
    CHECK(gpm2_ui_type3_draw(0, 24, (uint32_t)(uintptr_t)state.control_text, 10, &state, &type3_in, &type3_out) == 1);
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_control_draw(0, 4, &state, &in, &out) == 1);
    CHECK(out.control3_args[3] == 8u);
#undef W91W

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_control_draw(-1, 0, &state, &in, &out) == 0);
    CHECK(out.skipped_negative_one == 1);

    {
        gpm2_ui_control_redraw_update_in_t update_in;
        gpm2_ui_control_redraw_update_out_t update_out;
        uint8_t redraw_mode = 0;
        uint32_t redraw_flags = 0x20;
        memset(&update_in, 0, sizeof(update_in));
        update_in.mode_6e8ef0 = &redraw_mode;
        update_in.field_71508c = &redraw_flags;
        update_in.callback_6be6f0 = 0x1234;
        update_in.control_count = 1;
        update_in.control_state = &state;
        update_in.control_draw = &in;
        memcpy(state.control_records + 0x20, (uint32_t[]){8}, 4);
        memset(&update_out, 0xff, sizeof(update_out));
        CHECK(gpm2_ui_control_redraw_update(4, &update_in, &update_out) == 1);
        CHECK(update_out.control_helper_calls == 1);
        CHECK(update_out.control_draw_reconstructed == 1);
        CHECK(update_out.last_control_draw.sprite_call_count == 1);
        CHECK(update_out.last_control_draw.rectangle_calls == 0);
    }
}

static void test_wave90_control_create(void) {
    gpm2_ui_state_t state;
    gpm2_ui_control_create_in_t in;
    gpm2_ui_control_create_out_t out;
    uint8_t *record;

    memset(&state, 0, sizeof(state));
    memset(&in, 0, sizeof(in));
    in.x_offset_6e8eec = 7;
    in.y_offset_6be744 = 11;
    in.screen_width_6f734c = 300;
    in.y_base_6e9330 = 100;
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_control_create(0x111, "Ab", 50, 60, 4, 0, 0, 0, 4,
                                 &state, &in, &out) == 1);
    record = state.control_records;
    CHECK(out.control_index == 0 && out.control_count_after == 1);
    CHECK(out.width == 128 && out.height == 26);
    CHECK(out.control_type == 4 && out.text_width == 14);
    CHECK(test_read_le32(record + 0x20) == 4u);
    CHECK(test_read_le32(record + 0x24) == 57u);
    CHECK(test_read_le32(record + 0x28) == 71u);
    CHECK(test_read_le32(record + 0x2c) == 185u);
    CHECK(test_read_le32(record + 0x30) == 97u);
    CHECK(test_read_le32(record + 0x3c) == 114u);
    CHECK(test_read_le32(record + 0x48) == 2u);
    CHECK(test_read_le32(record + 0x4c) == 0x111u);
    CHECK(memcmp(state.control_text, "Ab", 3) == 0);
    CHECK(state.control_count == 1u);

    memset(&state, 0, sizeof(state));
    in.tolower_result = 0x62;
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_control_create(0x222, "abc", 5, 6, 3, 9, 2, 0, 0,
                                 &state, &in, &out) == 1);
    record = state.control_records;
    CHECK(out.tolower_calls == 1 && out.tolower_arg == (uint32_t)'b');
    CHECK(test_read_le32(record + 0x38) == 0x62u);
    CHECK(test_read_le32(record + 0x50) == 5u);
    CHECK(test_read_le32(record + 0x54) == 6u);
    CHECK(out.text_width == 18);
    CHECK(test_read_le32(record + 0x20) == 1u);
    CHECK(test_read_le32(record + 0x40) == 12u);
    CHECK(test_read_le32(record + 0x44) == 9u);

    memset(&state, 0, sizeof(state));
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_control_create(0x333, "x", 5, 6, 3, 0, 0, 5, 0,
                                 &state, &in, &out) == 1);
    record = state.control_records;
    CHECK(test_read_le32(record + 0x34) == 1u);
    CHECK(test_read_le32(record + 0x40) == 4u);
    CHECK(test_read_le32(record + 0x44) == 5u);
    CHECK(test_read_le32(record + 0x2c) == test_read_le32(record + 0x24) + 60u);
    CHECK(test_read_le32(record + 0x30) == test_read_le32(record + 0x28) + 44u);
    CHECK(test_read_le32(record + 0x58) == test_read_le32(record + 0x24) + 60u);

    {
        gpm2_ui_control_create_wrapper_in_t wrapper_in;
        gpm2_ui_control_create_wrapper_out_t wrapper_out;
        memset(&state, 0, sizeof(state));
        memset(&wrapper_in, 0, sizeof(wrapper_in));
        wrapper_in.ui_state = &state;
        wrapper_in.create_text = "Hi";
        wrapper_in.create_input = &in;
        memset(&wrapper_out, 0xff, sizeof(wrapper_out));
        CHECK(gpm2_ui_control_create_wrapper(0x111, 50, 60, 7, 9,
                                             &wrapper_in, &wrapper_out) == 1);
        record = state.control_records;
        CHECK(wrapper_out.creation_reconstructed == 1);
        CHECK(state.control_count == 1u);
        CHECK(test_read_le32(record + 0x24) == 57u);
        CHECK(test_read_le32(record + 0x28) == 71u);
        CHECK(test_read_le32(record + 0x2c) == 64u);
        CHECK(test_read_le32(record + 0x30) == 80u);
        CHECK(memcmp(state.control_text, "Hi", 3) == 0);
    }
}

static void test_wave89_line_rasterizers(void) {
    static uint8_t framebuffer[GPM2_UI_FRAMEBUFFER_BYTES];
    gpm2_ui_raster_in_t in;
    gpm2_ui_raster_out_t out;
    uint32_t base = 2u * GPM2_UI_FRAMEBUFFER_WIDTH + 3u;

    memset(framebuffer, 0, sizeof(framebuffer));
    memset(&in, 0, sizeof(in));
    in.framebuffer = framebuffer;
    in.framebuffer_size = sizeof(framebuffer);
    in.color_6dfb08 = 0x5a;

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_pixel_plot(3, 2, &in, &out) == 1);
    CHECK(out.write_count == 1 && framebuffer[base] == 0x5a);

    memset(framebuffer, 0, sizeof(framebuffer));
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_line_horizontal(3, 2, 4, &in, &out) == 4);
    CHECK(out.write_count == 4);
    CHECK(framebuffer[base] == 0x5a && framebuffer[base + 3u] == 0x5a);
    CHECK(framebuffer[base + 4u] == 0u);
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_line_horizontal(3, 2, -3, &in, &out) == 1);
    CHECK(out.write_count == 1);

    memset(framebuffer, 0, sizeof(framebuffer));
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_line_vertical(3, 2, 3, &in, &out) == 3);
    CHECK(out.write_count == 3);
    CHECK(framebuffer[base] == 0x5a);
    CHECK(framebuffer[base + 2u * GPM2_UI_FRAMEBUFFER_WIDTH] == 0x5a);
    CHECK(framebuffer[base + 3u * GPM2_UI_FRAMEBUFFER_WIDTH] == 0u);

    memset(framebuffer, 0, sizeof(framebuffer));
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_line_shallow(1, 10, 4, 2, 1, &in, &out) == 5);
    CHECK(out.write_count == 5);
    CHECK(out.write_x[0] == 1 && out.write_y[0] == 10);
    CHECK(out.write_x[1] == 2 && out.write_y[1] == 11);
    CHECK(out.write_x[2] == 3 && out.write_y[2] == 11);
    CHECK(out.write_x[3] == 4 && out.write_y[3] == 12);
    CHECK(out.write_x[4] == 5 && out.write_y[4] == 12);

    memset(framebuffer, 0, sizeof(framebuffer));
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_line_steep(10, 1, 2, 4, -1, &in, &out) == 5);
    CHECK(out.write_count == 5);
    CHECK(out.write_x[0] == 10 && out.write_y[0] == 1);
    CHECK(out.write_x[1] == 9 && out.write_y[1] == 2);
    CHECK(out.write_x[2] == 9 && out.write_y[2] == 3);
    CHECK(out.write_x[3] == 8 && out.write_y[3] == 4);
    CHECK(out.write_x[4] == 8 && out.write_y[4] == 5);

    {
        gpm2_ui_line_draw_in_t line_in;
        gpm2_ui_line_draw_out_t line_out;
        memset(framebuffer, 0, sizeof(framebuffer));
        memset(&line_in, 0, sizeof(line_in));
        line_in.raster = &in;
        memset(&line_out, 0xff, sizeof(line_out));
        CHECK(gpm2_ui_line_draw(10, 20, 15, 20, 0x33,
                                &line_in, &line_out) == 5);
        CHECK(line_out.primitive_reconstructed == 1);
        CHECK(line_out.raster_write_count == 5);
        CHECK(framebuffer[20u * GPM2_UI_FRAMEBUFFER_WIDTH + 10u] == 0x33);
        CHECK(framebuffer[20u * GPM2_UI_FRAMEBUFFER_WIDTH + 14u] == 0x33);
        CHECK(framebuffer[20u * GPM2_UI_FRAMEBUFFER_WIDTH + 15u] == 0u);
    }

    {
        gpm2_ui_text_render_in_t render_in;
        gpm2_ui_text_render_out_t render_out;
        memset(framebuffer, 0, sizeof(framebuffer));
        memset(&render_in, 0, sizeof(render_in));
        render_in.color_6dd4f8 = 0x30;
        render_in.line_raster = &in;
        memset(&render_out, 0xff, sizeof(render_out));
        CHECK(gpm2_ui_text_render("\\&A", 100, 200, 2,
                                  &render_in, &render_out) == 110);
        CHECK(render_out.line_raster_write_count == 10);
        CHECK(framebuffer[212u * GPM2_UI_FRAMEBUFFER_WIDTH + 100u] == 0x30);
        CHECK(framebuffer[212u * GPM2_UI_FRAMEBUFFER_WIDTH + 109u] == 0x30);
        CHECK(framebuffer[212u * GPM2_UI_FRAMEBUFFER_WIDTH + 110u] == 0u);
    }
}

static void test_wave88_glyph_clip_blit(void) {
    static uint8_t framebuffer[GPM2_UI_FRAMEBUFFER_BYTES];
    static uint8_t font[24];
    gpm2_ui_glyph_clip_blit_in_t in;
    gpm2_ui_glyph_clip_blit_out_t out;
    uint32_t base = 2u * GPM2_UI_FRAMEBUFFER_WIDTH + 638u;

    memset(framebuffer, 0, sizeof(framebuffer));
    memset(font, 0, sizeof(font));
    font[12] = 0x0f;
    font[13] = 0xaa;
    memset(&in, 0, sizeof(in));
    in.x_6e5714 = 638;
    in.y_6e5718 = 2;
    in.character_index = 1;
    in.framebuffer = framebuffer;
    in.framebuffer_size = sizeof(framebuffer);
    in.font = font;
    in.font_size = sizeof(font);
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_glyph_clip_blit(0x44, 4, 3, &in, &out) == 3);
    CHECK(out.glyph_source_offset == 12);
    CHECK(out.framebuffer_offset == base);
    CHECK(out.initial_x_clipped == 0);
    CHECK(out.write_count == 2);
    CHECK(framebuffer[base] == 0x44);
    CHECK(framebuffer[base + 1u] == 0xaa);
    CHECK(framebuffer[base + 2u] == 0u);
    CHECK(framebuffer[base + 3u] == 0u);

    memset(framebuffer, 0, sizeof(framebuffer));
    in.x_6e5714 = 640;
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_glyph_clip_blit(0x44, 4, 3, &in, &out) == 3);
    CHECK(out.initial_x_clipped == 1);
    CHECK(out.write_count == 0);
    CHECK(framebuffer[base] == 0u);
}

static void test_wave87_glyph_blit_integration(void) {
    static uint8_t framebuffer[GPM2_UI_FRAMEBUFFER_BYTES];
    static uint8_t font2[512];
    static uint8_t default_font[8704];
    gpm2_ui_glyph_blit_in_t blit_in;
    gpm2_ui_glyph_effect_dispatch_in_t dispatch_in;
    gpm2_ui_glyph_effect_dispatch_out_t dispatch_out;
    gpm2_ui_text_render_in_t render_in;
    gpm2_ui_text_render_out_t render_out;
    uint32_t target = 20u * GPM2_UI_FRAMEBUFFER_WIDTH + 10u;

    memset(framebuffer, 0, sizeof(framebuffer));
    memset(font2, 0, sizeof(font2));
    memset(&blit_in, 0, sizeof(blit_in));
    blit_in.framebuffer = framebuffer;
    blit_in.framebuffer_size = sizeof(framebuffer);
    blit_in.font_sources[2] = font2;
    blit_in.font_source_sizes[2] = sizeof(font2);
    font2[256] = 0x0f;

    memset(&dispatch_in, 0, sizeof(dispatch_in));
    dispatch_in.character_index = 1;
    dispatch_in.x_6e5714 = 10;
    dispatch_in.y_6e5718 = 20;
    dispatch_in.glyph_blit = &blit_in;
    memset(&dispatch_out, 0xff, sizeof(dispatch_out));
    CHECK(gpm2_ui_glyph_effect_dispatch(0x78, 2, &dispatch_in, &dispatch_out) == 16);
    CHECK(dispatch_out.inner_reconstructed == 1);
    CHECK(dispatch_out.inner_args[2] == 0x10u && dispatch_out.inner_args[3] == 0x10u);
    CHECK(dispatch_out.blit_write_count == 1);
    CHECK(dispatch_out.blit_selected_font_id == 2);
    CHECK(framebuffer[target] == 0x78);

    memset(framebuffer, 0, sizeof(framebuffer));
    memset(default_font, 0, sizeof(default_font));
    default_font[33u * 256u] = 0x0f;
    memset(&blit_in, 0, sizeof(blit_in));
    blit_in.framebuffer = framebuffer;
    blit_in.framebuffer_size = sizeof(framebuffer);
    blit_in.font_sources[0] = default_font;
    blit_in.font_source_sizes[0] = sizeof(default_font);
    memset(&render_in, 0, sizeof(render_in));
    render_in.color_6dd4f8 = 0x30;
    render_in.glyph_blit = &blit_in;
    memset(&render_out, 0xff, sizeof(render_out));
    CHECK(gpm2_ui_text_render("A", 100, 200, 2, &render_in, &render_out) == 110);
    CHECK(render_out.glyph_blit_write_count == 1);
    CHECK(render_out.glyph_clip_call_count == 0);
    CHECK(render_out.glyph_inner_args[0][1] == 1u);
    CHECK(framebuffer[200u * GPM2_UI_FRAMEBUFFER_WIDTH + 100u] == 0x30);
}

static void test_wave86_glyph_blit(void) {
    static uint8_t framebuffer[GPM2_UI_FRAMEBUFFER_BYTES];
    static uint8_t font2[24];
    static uint8_t font9_high[6];
    gpm2_ui_glyph_blit_in_t in;
    gpm2_ui_glyph_blit_out_t out;
    uint32_t base_offset = 20u * GPM2_UI_FRAMEBUFFER_WIDTH + 10u;

    memset(framebuffer, 0, sizeof(framebuffer));
    memset(font2, 0, sizeof(font2));
    memset(&in, 0, sizeof(in));
    in.x_6e5714 = 10;
    in.y_6e5718 = 20;
    in.character_index = 1;
    in.framebuffer = framebuffer;
    in.framebuffer_size = sizeof(framebuffer);
    in.font_sources[2] = font2;
    in.font_source_sizes[2] = sizeof(font2);
    font2[12] = 0x0f;
    font2[13] = 7;
    font2[15] = 2;
    font2[20] = 0x0f;

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_glyph_blit(0x12345678, 2, 4, 3, &in, &out) == 3);
    CHECK(out.selected_font_id == 2 && out.final_character_index == 1);
    CHECK(out.glyph_source_offset == 12u);
    CHECK(out.framebuffer_offset == base_offset);
    CHECK(out.write_count == 4);
    CHECK(out.write_framebuffer_offsets[0] == base_offset);
    CHECK(out.write_values[0] == 0x78 && out.write_color_replacements[0] == 1);
    CHECK(out.write_framebuffer_offsets[1] == base_offset + 1u);
    CHECK(out.write_values[1] == 7 && out.write_color_replacements[1] == 0);
    CHECK(out.write_framebuffer_offsets[2] == base_offset + 3u);
    CHECK(out.write_values[2] == 2);
    CHECK(out.write_framebuffer_offsets[3] == base_offset + 2u * GPM2_UI_FRAMEBUFFER_WIDTH);
    CHECK(out.write_source_offsets[3] == 20u);
    CHECK(framebuffer[base_offset] == 0x78);
    CHECK(framebuffer[base_offset + 1u] == 7);
    CHECK(framebuffer[base_offset + 2u] == 0);
    CHECK(framebuffer[base_offset + 3u] == 2);
    CHECK(framebuffer[base_offset + 2u * GPM2_UI_FRAMEBUFFER_WIDTH] == 0x78);

    memset(framebuffer, 0, sizeof(framebuffer));
    memset(font9_high, 0, sizeof(font9_high));
    memset(&in, 0, sizeof(in));
    in.x_6e5714 = 0;
    in.y_6e5718 = 0;
    in.character_index = 0xa1;
    in.framebuffer = framebuffer;
    in.framebuffer_size = sizeof(framebuffer);
    in.font9_extended = font9_high;
    in.font9_extended_size = sizeof(font9_high);
    font9_high[4] = 0x0f;
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_glyph_blit(0x30, 9, 2, 1, &in, &out) == 1);
    CHECK(out.selected_font_id == 109 && out.final_character_index == 2);
    CHECK(out.write_count == 1 && framebuffer[0] == 0x30);

    in.character_index = 0;
    in.x_6e5714 = 638;
    in.font_sources[2] = font2;
    in.font_source_sizes[2] = sizeof(font2);
    font2[0] = 0x0f;
    memset(framebuffer, 0, sizeof(framebuffer));
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_glyph_blit(0x12345678, 2, 4, 3, &in, &out) == 3);
    CHECK(out.clip_call_count == 1);
    CHECK(out.clip_args[1] == 0x78u);
    CHECK(out.clip_args[2] == 4u && out.clip_args[3] == 3u);
    CHECK(out.write_count == 1);
    CHECK(framebuffer[638] == 0x78);

    in.x_6e5714 = -1;
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_glyph_blit(0x78, 2, 4, 3, &in, &out) == 0);
    CHECK(out.skipped_negative_position == 1 && out.clip_call_count == 0);
    in.x_6e5714 = 0;
    in.y_6e5718 = 458;
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_glyph_blit(0x78, 2, 4, 3, &in, &out) == 0);
    CHECK(out.skipped_bottom == 1);

    CHECK(gpm2_ui_glyph_blit(0x78, 2, 4, 3, 0, &out) == -1);
    CHECK(gpm2_ui_glyph_blit(0x78, 2, 4, 3, &in, 0) == -1);
    in.framebuffer_size = 100;
    CHECK(gpm2_ui_glyph_blit(0x78, 2, 4, 3, &in, &out) == -1);
}

static void test_wave84_line_draw_dispatch(void) {
    gpm2_ui_line_draw_in_t in;
    gpm2_ui_line_draw_out_t out;

    memset(&in, 0, sizeof(in));
    in.horizontal_result = 0x101;
    in.vertical_result = 0x202;
    in.diagonal_405410_result = 0x303;
    in.diagonal_4054a0_result = 0x404;

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_line_draw(50, 20, 10, 20, -1, &in, &out) == 0x101);
    CHECK(out.character_index_write == 0xffffffffu);
    CHECK(out.primitive_helper == 0x405230 && out.horizontal_lane == 1);
    CHECK(out.swapped_x == 1);
    CHECK(out.primitive_args[0] == 10 && out.primitive_args[1] == 20);
    CHECK(out.primitive_args[2] == 40);

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_line_draw(10, 30, 10, 5, 0x80, &in, &out) == 0x202);
    CHECK(out.primitive_helper == 0x405280 && out.vertical_lane == 1);
    CHECK(out.swapped_y == 1);
    CHECK(out.primitive_args[0] == 10 && out.primitive_args[1] == 5);
    CHECK(out.primitive_args[2] == 25);

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_line_draw(0, 0, 10, 3, 7, &in, &out) == 0x303);
    CHECK(out.primitive_helper == 0x405410 && out.diagonal_lane == 1);
    CHECK(out.primitive_args[0] == 0 && out.primitive_args[1] == 0);
    CHECK(out.primitive_args[2] == 10 && out.primitive_args[3] == 3);
    CHECK(out.primitive_args[4] == 1);

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_line_draw(10, 0, 0, 10, 7, &in, &out) == 0x404);
    CHECK(out.primitive_helper == 0x4054a0);
    CHECK(out.primitive_args[0] == 10 && out.primitive_args[1] == 0);
    CHECK(out.primitive_args[2] == 10 && out.primitive_args[3] == 10);
    CHECK(out.primitive_args[4] == -1);

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_line_draw(0, 10, 10, 0, 7, &in, &out) == 0x404);
    CHECK(out.swapped_points == 1);
    CHECK(out.primitive_args[0] == 10 && out.primitive_args[1] == 0);
    CHECK(out.primitive_args[2] == 10 && out.primitive_args[3] == 10);
    CHECK(out.primitive_args[4] == -1);

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_line_draw(4, 4, 4, 4, 7, &in, &out) == 0x101);
    CHECK(out.horizontal_lane == 1 && out.primitive_args[2] == 0);
    CHECK(gpm2_ui_line_draw(1, 2, 3, 4, 5, 0, &out) == -1);
    CHECK(gpm2_ui_line_draw(1, 2, 3, 4, 5, &in, 0) == -1);
}

static void test_wave82_glyph_effect_dispatch(void) {
    gpm2_ui_glyph_effect_dispatch_in_t in;
    gpm2_ui_glyph_effect_dispatch_out_t out;

    memset(&in, 0, sizeof(in));
    in.character_index = 0x41;
    in.inner_result = 0x1234;
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_glyph_effect_dispatch(0x12345678, 4, &in, &out) == 0x1234);
    CHECK(out.inner_calls == 1);
    CHECK(out.inner_args[0] == 0x78u);
    CHECK(out.inner_args[1] == 4u);
    CHECK(out.inner_args[2] == 0x10u && out.inner_args[3] == 0x18u);

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_glyph_effect_dispatch(0x78, 6, &in, &out) == 0x1234);
    CHECK(out.inner_args[2] == 0x14u && out.inner_args[3] == 0x10u);
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_glyph_effect_dispatch(0x78, 9, &in, &out) == 0x1234);
    CHECK(out.inner_args[2] == 0x1au && out.inner_args[3] == 0x1au);
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_glyph_effect_dispatch(0x78, 10, &in, &out) == 0x1234);
    CHECK(out.inner_args[2] == 0x1au && out.inner_args[3] == 0x1au);
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_glyph_effect_dispatch(0x78, 0, &in, &out) == 0x1234);
    CHECK(out.inner_args[2] == 0x10u && out.inner_args[3] == 0x10u);

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_glyph_effect_dispatch(0x78, 0x84, &in, &out) == 0x1234);

    CHECK(out.selected_mode == -124);
    CHECK(out.inner_args[0] == 0xffffff78u);
    CHECK(out.inner_args[1] == 0xffffff84u);

    in.framebuffer_6dd4f4 = 0x6dd400u;
    in.character_index = -1;
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_glyph_effect_dispatch(0x78, 4, &in, &out) == (int32_t)0x6dd400u);
    CHECK(out.inner_calls == 0 && out.skipped_negative_index == 1);
    in.character_index = 0x83;
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_glyph_effect_dispatch(0x78, 4, &in, &out) == (int32_t)0x6dd400u);
    CHECK(out.inner_calls == 0 && out.skipped_index_83 == 1);
    CHECK(gpm2_ui_glyph_effect_dispatch(0x78, 4, 0, &out) == -1);
    CHECK(gpm2_ui_glyph_effect_dispatch(0x78, 4, &in, 0) == -1);
}

static void test_wave80_text_renderer(void) {
    char basic[] = "abc";
    char shadow[] = "A";
    char underline[] = "a\\&bc~d";
    char unsafe_marker[] = "\\&";
    gpm2_ui_text_render_in_t in;
    gpm2_ui_text_render_out_t out;
    uint32_t encoded0;
    uint32_t encoded2;

    memset(&in, 0, sizeof(in));
    in.color_6dd4f8 = 0x30;
    in.effect_result = 0;
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_text_render(basic, 100, 200, 2, &in, &out) == 121);
    CHECK(out.character_count == 3 && out.width_call_count == 3);
    CHECK(out.effect_call_count == 3 && out.line_call_count == 0);
    CHECK(out.effect_args[0][0] == 0x30u && out.effect_args[0][1] == 1u);
    CHECK(out.effect_args[2][0] == 0x30u && out.effect_args[2][1] == 1u);
    CHECK(out.glyph_dispatch_calls == 3 && out.glyph_inner_call_count == 3);
    CHECK(out.glyph_inner_args[0][0] == 0x30u && out.glyph_inner_args[0][1] == 1u);
    CHECK(out.glyph_inner_args[0][2] == 0x10u && out.glyph_inner_args[0][3] == 0x10u);
    CHECK(out.effect_x[0] == 100 && out.effect_x[1] == 107 && out.effect_x[2] == 114);
    CHECK(out.effect_y[0] == 200 && out.effect_y[2] == 200);
    CHECK(out.effect_character_index[0] == 0x41u && out.effect_character_index[2] == 0x43u);
    CHECK(out.width_results[0] == 7 && out.width_results[2] == 7);
    encoded0 = ((uint32_t)(uintptr_t)basic & 0xffffff00u) | 0x61u;
    encoded2 = ((uint32_t)(uintptr_t)(basic + 2) & 0xffffff00u) | 0x63u;
    CHECK(out.width_encoded_args[0] == encoded0);
    CHECK(out.width_encoded_args[2] == encoded2);
    CHECK(out.final_x == 121 && out.final_y == 200);
    CHECK(out.final_global_x == 114 && out.final_global_y == 200);
    CHECK(out.final_character_index == 0x43u);

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_text_render("", 100, 200, 2, &in, &out) == 100);
    CHECK(out.character_count == 0 && out.effect_call_count == 0);
    CHECK(gpm2_ui_text_render(0, 100, 200, 2, &in, &out) == -1);
    CHECK(gpm2_ui_text_render(basic, 100, 200, 2, 0, &out) == -1);
    CHECK(gpm2_ui_text_render(basic, 100, 200, 2, &in, 0) == -1);

    in.effect_result = 0x11223344u;
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_text_render(shadow, 100, 200, 3, &in, &out) == 108);
    CHECK(out.effect_call_count == 2);
    CHECK(out.effect_args[0][0] == 10u && out.effect_args[0][1] == 0u);
    CHECK(out.effect_args[1][0] == 0x11223330u && out.effect_args[1][1] == 0u);
    CHECK(out.effect_x[0] == 101 && out.effect_y[0] == 201);
    CHECK(out.effect_x[1] == 102 && out.effect_y[1] == 202);
    CHECK(out.width_results[0] == 8);
    CHECK(out.final_global_x == 102 && out.final_global_y == 202);

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_text_render(shadow, 100, 200, 11, &in, &out) == 100);
    CHECK(out.effect_call_count == 8);
    CHECK(out.effect_x[0] == 99 && out.effect_y[0] == 199);
    CHECK(out.effect_x[1] == 101 && out.effect_y[1] == 199);
    CHECK(out.effect_x[2] == 101 && out.effect_y[2] == 201);
    CHECK(out.effect_x[3] == 100 && out.effect_y[3] == 201);
    CHECK(out.effect_x[4] == 100 && out.effect_y[4] == 201);
    CHECK(out.effect_x[5] == 100 && out.effect_y[5] == 200);
    CHECK(out.effect_x[6] == 100 && out.effect_y[6] == 199);
    CHECK(out.effect_x[7] == 100 && out.effect_y[7] == 200);
    CHECK(out.effect_args[6][0] == 10u);
    CHECK(out.effect_args[7][0] == 0x11223330u && out.effect_args[7][1] == 0u);
    CHECK(out.width_results[0] == 0);

    in.effect_result = 0;
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_text_render(underline, 100, 200, 2, &in, &out) == 107);
    CHECK(out.newline_count == 1 && out.marker_count == 1);
    CHECK(out.character_count == 4 && out.effect_call_count == 4);
    CHECK(out.line_call_count == 3);
    CHECK(out.line_args[0][0] == 100 && out.line_args[0][1] == 212);
    CHECK(out.line_args[0][2] == 114 && out.line_args[0][3] == 212);
    CHECK(out.line_args[0][4] == 0x30);
    CHECK(out.line_args[1][2] == 121);
    CHECK(out.line_args[2][1] == 227 && out.line_args[2][2] == 107);
    CHECK(out.line_dispatch_calls == 3 && out.line_primitive_call_count == 3);
    CHECK(out.line_primitive_helpers[0] == 0x405230);
    CHECK(out.line_primitive_args[0][0] == 100 && out.line_primitive_args[0][1] == 212);
    CHECK(out.line_primitive_args[0][2] == 14);
    CHECK(out.line_primitive_args[1][2] == 21);
    CHECK(out.line_primitive_args[2][1] == 227 && out.line_primitive_args[2][2] == 7);
    CHECK(out.final_y == 215);

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_text_render(unsafe_marker, 100, 200, 2, &in, &out) == -1);
    CHECK(out.unsafe_marker_at_end == 1);

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_text_render(shadow, 100, 200, 1, &in, &out) == 100);
    CHECK(out.effect_call_count == 2);
    CHECK(out.effect_args[0][1] == 0u && out.effect_args[1][1] == 0u);
    CHECK(out.effect_x[0] == 100 && out.effect_x[1] == 101);

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_text_render(shadow, 100, 200, 4, &in, &out) == 111);
    CHECK(out.effect_call_count == 2);
    CHECK(out.effect_args[0][1] == 5u && out.effect_args[1][1] == 5u);
    CHECK(out.effect_x[0] == 100 && out.effect_x[1] == 101);
    CHECK(out.effect_y[0] == 200 && out.effect_y[1] == 200);

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_text_render(shadow, 100, 200, 5, &in, &out) == 110);
    CHECK(out.effect_call_count == 2);
    CHECK(out.effect_args[0][0] == 10u && out.effect_args[0][1] == 5u);
    CHECK(out.effect_args[1][0] == 0x30u && out.effect_args[1][1] == 5u);
    CHECK(out.effect_x[0] == 99 && out.effect_y[0] == 199);
    CHECK(out.effect_x[1] == 100 && out.effect_y[1] == 200);

    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_text_render(shadow, 100, 200, 6, &in, &out) == 110);
    CHECK(out.effect_call_count == 1 && out.effect_args[0][1] == 5u);
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_text_render(shadow, 100, 200, 7, &in, &out) == 109);
    CHECK(out.effect_call_count == 1 && out.effect_args[0][1] == 2u);
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_text_render(shadow, 100, 200, 8, &in, &out) == 109);
    CHECK(out.effect_call_count == 1 && out.effect_args[0][1] == 7u);
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_text_render(shadow, 100, 200, 9, &in, &out) == 120);
    CHECK(out.effect_call_count == 1 && out.effect_args[0][1] == 9u);
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_text_render(shadow, 100, 200, 10, &in, &out) == 120);
    CHECK(out.effect_call_count == 1 && out.effect_args[0][1] == 10u);
    memset(&out, 0xff, sizeof(out));
    CHECK(gpm2_ui_text_render(shadow, 100, 200, 12, &in, &out) == 100);
    CHECK(out.effect_call_count == 1 && out.effect_args[0][1] == 0u);

    {
        char newline_escape[] = "~\\&a";
        memset(&out, 0xff, sizeof(out));
        CHECK(gpm2_ui_text_render(newline_escape, 100, 200, 2, &in, &out) == 122);
        CHECK(out.newline_count == 1 && out.marker_count == 0);
        CHECK(out.character_count == 3 && out.line_call_count == 0);
        CHECK(out.effect_character_index[0] == 0x3cu);
        CHECK(out.effect_character_index[1] == 0x06u);
        CHECK(out.effect_character_index[2] == 0x41u);
    }
}

static void test_wave81_centered_text_render_integration(void) {
    char text[] = "abc";
    gpm2_ui_text_render_in_t render_in;
    gpm2_ui_centered_text_draw_in_t centered_in;
    gpm2_ui_centered_text_draw_out_t centered_out;

    memset(&render_in, 0, sizeof(render_in));
    render_in.color_6dd4f8 = 0x30;
    memset(&centered_in, 0, sizeof(centered_in));
    centered_in.measure_text = text;
    centered_in.draw_text = text;
    centered_in.text_render = &render_in;
    centered_in.draw_result = 0x2468;
    memset(&centered_out, 0xff, sizeof(centered_out));
    CHECK(gpm2_ui_centered_text_draw(0x1111, 100, 200, 2,
                                     &centered_in, &centered_out) == 111);
    CHECK(centered_out.measure_reconstructed == 1);
    CHECK(centered_out.center_adjustment == 10);
    CHECK(centered_out.draw_reconstructed == 1);
    CHECK(centered_out.draw_args[0] == 0x1111);
    CHECK(centered_out.draw_args[1] == 90);
    CHECK(centered_out.draw_args[2] == 200 && centered_out.draw_args[3] == 2);
    CHECK(centered_out.text_render.final_x == 111);
    CHECK(centered_out.text_render.effect_call_count == 3);
    CHECK(centered_out.text_render.effect_x[0] == 90);
    CHECK(centered_out.text_render.effect_x[1] == 97);
    CHECK(centered_out.text_render.effect_x[2] == 104);
    CHECK(centered_out.text_render.effect_args[0][0] == 0x30u);
    CHECK(centered_out.text_render.effect_args[0][1] == 1u);

    centered_in.text_render = 0;
    memset(&centered_out, 0xff, sizeof(centered_out));
    CHECK(gpm2_ui_centered_text_draw(0x1111, 100, 200, 2,
                                     &centered_in, &centered_out) == -1);

    centered_in.draw_text = 0;
    memset(&centered_out, 0xff, sizeof(centered_out));
    CHECK(gpm2_ui_centered_text_draw(0x1111, 100, 200, 2,
                                     &centered_in, &centered_out) == 0x2468);
    CHECK(centered_out.draw_reconstructed == 0);
}

static void test_wave78_font_width_leaves(void) {
    CHECK(gpm2_ui_font_width_403e30(0x20)==13);
    CHECK(gpm2_ui_font_width_403e30(0x41)==20);
    CHECK(gpm2_ui_font_width_403e30(0x61)==15);
    CHECK(gpm2_ui_font_width_403e30(0x7a)==14);
    CHECK(gpm2_ui_font_width_403e30(0xff)==16);
    CHECK(gpm2_ui_font_width_403e30(0x141)==20);

    CHECK(gpm2_ui_font_width_404210(0x20)==4);
    CHECK(gpm2_ui_font_width_404210(0x41)==8);
    CHECK(gpm2_ui_font_width_404210(0x61)==6);
    CHECK(gpm2_ui_font_width_404210(0x7a)==6);
    CHECK(gpm2_ui_font_width_404210(0xff)==6);
    CHECK(gpm2_ui_font_width_404210(0x141)==8);

    CHECK(gpm2_ui_font_width_404530(0x20)==5);
    CHECK(gpm2_ui_font_width_404530(0x41)==10);
    CHECK(gpm2_ui_font_width_404530(0x61)==7);
    CHECK(gpm2_ui_font_width_404530(0x7a)==7);
    CHECK(gpm2_ui_font_width_404530(0xff)==9);
    CHECK(gpm2_ui_font_width_404530(0x141)==10);

    CHECK(gpm2_ui_font_width_404890(0x20)==5);
    CHECK(gpm2_ui_font_width_404890(0x41)==9);
    CHECK(gpm2_ui_font_width_404890(0x61)==7);
    CHECK(gpm2_ui_font_width_404890(0x7a)==7);
    CHECK(gpm2_ui_font_width_404890(0xff)==9);
    CHECK(gpm2_ui_font_width_404890(0x141)==9);

    CHECK(gpm2_ui_font_width_404ba0(0x20)==5);
    CHECK(gpm2_ui_font_width_404ba0(0x41)==9);
    CHECK(gpm2_ui_font_width_404ba0(0x61)==8);
    CHECK(gpm2_ui_font_width_404ba0(0x7a)==7);
    CHECK(gpm2_ui_font_width_404ba0(0xff)==8);
    CHECK(gpm2_ui_font_width_404ba0(0x141)==9);
}

static void test_wave77_text_width_helpers(void) {
    gpm2_ui_character_width_in_t width_in;
    gpm2_ui_character_width_out_t width_out;
    gpm2_ui_text_width_out_t text_width_out;
    gpm2_ui_centered_text_draw_in_t centered_in;
    gpm2_ui_centered_text_draw_out_t centered_out;

    memset(&width_in,0,sizeof(width_in));
    width_in.helper404530_result=10;
    width_in.helper404210_result=20;
    width_in.helper404890_result=30;
    width_in.helper404ba0_result=40;
    width_in.helper403e30_result=50;

    memset(&width_out,0xff,sizeof(width_out));
    CHECK(gpm2_ui_character_width(0x41,2,&width_in,&width_out)==10);
    CHECK(width_out.selected_helper==0x404530 && width_out.pre_increment==0);
    CHECK(width_out.helper_arg==0x41 && width_out.helper_result==10);

    memset(&width_out,0xff,sizeof(width_out));
    CHECK(gpm2_ui_character_width(0x41,4,&width_in,&width_out)==11);
    CHECK(width_out.selected_helper==0x404530 && width_out.pre_increment==1);

    memset(&width_out,0xff,sizeof(width_out));
    CHECK(gpm2_ui_character_width(0x41,3,&width_in,&width_out)==8);
    CHECK(width_out.selected_helper==0x404210);
    memset(&width_out,0xff,sizeof(width_out));
    CHECK(gpm2_ui_character_width(0x41,7,&width_in,&width_out)==9);
    CHECK(width_out.selected_helper==0x404890);
    memset(&width_out,0xff,sizeof(width_out));
    CHECK(gpm2_ui_character_width(0x41,8,&width_in,&width_out)==9);
    CHECK(width_out.selected_helper==0x404ba0);
    memset(&width_out,0xff,sizeof(width_out));
    CHECK(gpm2_ui_character_width(0x41,9,&width_in,&width_out)==20);
    CHECK(width_out.selected_helper==0x403e30);
    memset(&width_out,0xff,sizeof(width_out));
    CHECK(gpm2_ui_character_width(0x41,10,&width_in,&width_out)==20);
    CHECK(width_out.selected_helper==0x403e30);
    memset(&width_out,0xff,sizeof(width_out));
    CHECK(gpm2_ui_character_width(0x41,11,&width_in,&width_out)==0);
    CHECK(width_out.selected_helper==0 && width_out.helper_calls==0);
    CHECK(gpm2_ui_character_width(0x41,2,0,&width_out)==10);
    CHECK(gpm2_ui_character_width(0x41,2,&width_in,0)==-1);

    memset(&text_width_out,0xff,sizeof(text_width_out));
    CHECK(gpm2_ui_text_width("abc",2,&width_in,&text_width_out)==21);
    CHECK(text_width_out.character_count==3 && text_width_out.width_call_count==3);
    CHECK(text_width_out.width_sum==21);
    CHECK(text_width_out.encoded_args[0]==0x61 && text_width_out.encoded_args[1]==0x62);
    CHECK(text_width_out.encoded_args[2]==0x63);
    CHECK(text_width_out.fonts[0]==2 && text_width_out.fonts[2]==2);
    CHECK(text_width_out.width_results[0]==7 && text_width_out.width_results[2]==7);

    memset(&text_width_out,0xff,sizeof(text_width_out));
    CHECK(gpm2_ui_text_width("",2,&width_in,&text_width_out)==0);
    CHECK(text_width_out.character_count==0 && text_width_out.width_call_count==0);
    CHECK(gpm2_ui_text_width(0,2,&width_in,&text_width_out)==-1);
    CHECK(gpm2_ui_text_width("abc",2,0,&text_width_out)==21);
    CHECK(gpm2_ui_text_width("abc",2,&width_in,0)==-1);

    memset(&centered_in,0,sizeof(centered_in)); memset(&centered_out,0xff,sizeof(centered_out));
    centered_in.measure_text="abc";
    centered_in.character_width=&width_in;
    centered_in.draw_result=0x2468;
    CHECK(gpm2_ui_centered_text_draw(0x1111,100,200,2,&centered_in,&centered_out)==0x2468);
    CHECK(centered_out.measure_reconstructed==1);
    CHECK(centered_out.text_width.width_call_count==3);
    CHECK(centered_out.center_adjustment==10);
    CHECK(centered_out.draw_args[1]==90);

    centered_in.character_width=0;
    memset(&centered_out,0xff,sizeof(centered_out));
    CHECK(gpm2_ui_centered_text_draw(0x1111,100,200,2,&centered_in,&centered_out)==0x2468);
    CHECK(centered_out.measure_reconstructed==1);
    CHECK(centered_out.center_adjustment==10 && centered_out.draw_args[1]==90);
}

static void test_wave76_command_processor_small_helpers(void) {
    uint8_t palette_entries[1024];
    gpm2_ui_centered_text_draw_in_t text_in;
    gpm2_ui_centered_text_draw_out_t text_out;
    gpm2_ui_palette_rect_fill_in_t rect_in;
    gpm2_ui_palette_rect_fill_out_t rect_out;

    memset(&text_in,0,sizeof(text_in)); memset(&text_out,0xff,sizeof(text_out));
    text_in.measure_result=9;
    text_in.draw_result=0x2468;
    CHECK(gpm2_ui_centered_text_draw(0x1111,100,200,0x3333,&text_in,&text_out)==0x2468);
    CHECK(text_out.measure_calls==1);
    CHECK(text_out.measure_args[0]==0x1111 && text_out.measure_args[1]==0x3333);
    CHECK(text_out.center_adjustment==4);
    CHECK(text_out.draw_calls==1);
    CHECK(text_out.draw_args[0]==0x1111);
    CHECK(text_out.draw_args[1]==96);
    CHECK(text_out.draw_args[2]==200 && text_out.draw_args[3]==0x3333);

    memset(&text_out,0xff,sizeof(text_out));
    text_in.measure_result=-3;
    CHECK(gpm2_ui_centered_text_draw(1,10,2,3,&text_in,&text_out)==0x2468);
    CHECK(text_out.center_adjustment==-2 && text_out.draw_args[1]==12);
    CHECK(gpm2_ui_centered_text_draw(1,10,2,3,0,&text_out)==-1);
    CHECK(gpm2_ui_centered_text_draw(1,10,2,3,&text_in,0)==-1);

    memset(palette_entries,0,sizeof(palette_entries));
    palette_entries[7*4+0]=0x12;
    palette_entries[7*4+1]=0x34;
    palette_entries[7*4+2]=0x56;
    memset(&rect_in,0,sizeof(rect_in)); memset(&rect_out,0xff,sizeof(rect_out));
    rect_in.system_palette_entries=palette_entries;
    rect_in.field_713cf4=0xaaaa;
    rect_in.wing_target_6f7380=0xbbbb;
    rect_in.create_brush_result=0xcccc;
    rect_in.delete_object_result=0x1357;
    CHECK(gpm2_ui_palette_rect_fill(10,20,30,40,7,&rect_in,&rect_out)==0x1357);
    CHECK(rect_out.get_system_palette_entries_calls==1);
    CHECK(rect_out.get_system_palette_entries_args[0]==0xaaaau);
    CHECK(rect_out.get_system_palette_entries_args[1]==0u);
    CHECK(rect_out.get_system_palette_entries_args[2]==0x100u);
    CHECK(rect_out.colorref==0x563412u);
    CHECK(rect_out.create_solid_brush_calls==1 && rect_out.create_solid_brush_arg==0x563412u);
    CHECK(rect_out.rect[0]==10 && rect_out.rect[1]==20);
    CHECK(rect_out.rect[2]==40 && rect_out.rect[3]==60);
    CHECK(rect_out.fill_rect_calls==1);
    CHECK(rect_out.fill_rect_target==0xbbbbu && rect_out.fill_rect_brush==0xccccu);
    CHECK(rect_out.delete_object_calls==1 && rect_out.delete_object_arg==0xccccu);

    CHECK(gpm2_ui_palette_rect_fill(10,20,30,40,-1,&rect_in,&rect_out)==-1);
    CHECK(gpm2_ui_palette_rect_fill(10,20,30,40,256,&rect_in,&rect_out)==-1);
    rect_in.system_palette_entries=0;
    CHECK(gpm2_ui_palette_rect_fill(10,20,30,40,7,&rect_in,&rect_out)==-1);
    CHECK(gpm2_ui_palette_rect_fill(10,20,30,40,7,0,&rect_out)==-1);
    CHECK(gpm2_ui_palette_rect_fill(10,20,30,40,7,&rect_in,0)==-1);
}

static void test_wave74_palette_select(void) {
    gpm2_ui_palette_select_in_t in;
    gpm2_ui_palette_select_out_t out;

    memset(&in,0,sizeof(in)); memset(&out,0xff,sizeof(out));
    in.select_palette_result=0x999u;
    in.realize_palette_result=3;
    CHECK(gpm2_ui_palette_select(0xdc00,0x5555,0,&in,&out)==3);
    CHECK(out.main_entered==1);
    CHECK(out.select_palette_calls==1);
    CHECK(out.select_palette_args[0]==0xdc00);
    CHECK(out.select_palette_args[1]==0x5555);
    CHECK(out.select_palette_args[2]==0);
    CHECK(out.select_palette_result==0x999u);
    CHECK(out.delete_object_calls==1 && out.delete_object_arg==0x999u);
    CHECK(out.realize_palette_calls==1 && out.realize_palette_arg==0xdc00u);

    memset(&out,0xff,sizeof(out));
    in.select_palette_result=0x5555u;
    CHECK(gpm2_ui_palette_select(0xdc00,0x5555,1,&in,&out)==3);
    CHECK(out.delete_object_calls==0);
    CHECK(out.select_palette_args[2]==1);

    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_ui_palette_select(0,0x5555,0,&in,&out)==0);
    CHECK(out.main_entered==0 && out.select_palette_calls==0);
    CHECK(gpm2_ui_palette_select(0xdc00,0,0,&in,&out)==0);
    CHECK(gpm2_ui_palette_select(0xdc00,0x5555,0,0,&out)==-1);
    CHECK(gpm2_ui_palette_select(0xdc00,0x5555,0,&in,0)==-1);
}

static void test_wave72_rectangle_blit_chain(void) {
    static uint8_t records[GPM2_UI_RECORD_STRIDE * 2u];
    gpm2_ui_rectangle_blit_forward_out_t forward_out;
    gpm2_ui_palette_select_in_t palette_in;
    gpm2_ui_window_blit_in_t blit_in;
    gpm2_ui_window_blit_out_t blit_out;

    memset(&forward_out,0xff,sizeof(forward_out));
    CHECK(gpm2_ui_rectangle_blit_forward(1,2,3,4,&forward_out)==1);
    CHECK(forward_out.helper4f8630_calls==1);
    CHECK(forward_out.helper4f8630_args[0]==1 && forward_out.helper4f8630_args[1]==2);
    CHECK(forward_out.helper4f8630_args[2]==3 && forward_out.helper4f8630_args[3]==4);
    CHECK(gpm2_ui_rectangle_blit_forward(1,2,3,4,0)==-1);

    memset(records,0,sizeof(records));
    memset(&palette_in,0,sizeof(palette_in));
    palette_in.select_palette_result=0x999u;
    palette_in.realize_palette_result=3;
    memset(&blit_in,0,sizeof(blit_in)); memset(&blit_out,0xff,sizeof(blit_out));
    blit_in.palette_select=&palette_in;
    test_put_u32(records,GPM2_UI_RECORD_STRIDE+0xc,0xabcdu);
    blit_in.selected_window_index=1;
    blit_in.ui_records=records;
    blit_in.ui_record_count=2;
    blit_in.field_713cf4=0x5555u;
    blit_in.wing_source_6f7380=0x6666u;
    blit_in.getdc_result=0xdc00u;
    CHECK(gpm2_ui_window_blit(1,2,3,4,&blit_in,&blit_out)==1);
    CHECK(blit_out.entered==1 && blit_out.record_handle==0xabcdu);
    CHECK(blit_out.getdc_calls==1 && blit_out.getdc_arg==0xabcdu);
    CHECK(blit_out.getdc_result==0xdc00u);
    CHECK(blit_out.helper408740_calls==1);
    CHECK(blit_out.helper408740_args[0]==0xdc00);
    CHECK(blit_out.helper408740_args[1]==0x5555);
    CHECK(blit_out.helper408740_args[2]==0);
    CHECK(blit_out.palette_select_result==3);
    CHECK(blit_out.palette_select.select_palette_calls==1);
    CHECK(blit_out.palette_select.delete_object_calls==1);
    CHECK(blit_out.palette_select.realize_palette_arg==0xdc00u);
    CHECK(blit_out.bitblt_calls==1);
    CHECK(blit_out.bitblt_args[0]==0xdc00);
    CHECK(blit_out.bitblt_args[1]==1 && blit_out.bitblt_args[2]==2);
    CHECK(blit_out.bitblt_args[3]==3 && blit_out.bitblt_args[4]==4);
    CHECK(blit_out.bitblt_args[5]==0x6666);
    CHECK(blit_out.bitblt_args[6]==1 && blit_out.bitblt_args[7]==2);
    CHECK(blit_out.releasedc_calls==1);
    CHECK(blit_out.releasedc_args[0]==0xabcdu);
    CHECK(blit_out.releasedc_args[1]==0xdc00u);

    memset(&blit_out,0xff,sizeof(blit_out));
    blit_in.selected_window_index=-1;
    CHECK(gpm2_ui_window_blit(1,2,3,4,&blit_in,&blit_out)==1);
    CHECK(blit_out.entered==0 && blit_out.getdc_calls==0 && blit_out.bitblt_calls==0);
    blit_in.selected_window_index=2;
    CHECK(gpm2_ui_window_blit(1,2,3,4,&blit_in,&blit_out)==-1);
    CHECK(gpm2_ui_window_blit(1,2,3,4,0,&blit_out)==-1);
    CHECK(gpm2_ui_window_blit(1,2,3,4,&blit_in,0)==-1);
}

static void test_wave70_redraw_small_helpers(void) {
    gpm2_ui_rectangle_forward_out_t rect_out;
    gpm2_ui_callback_mode_dispatch_in_t dispatch_in;
    gpm2_ui_callback_mode_dispatch_out_t dispatch_out;

    memset(&rect_out,0xff,sizeof(rect_out));
    CHECK(gpm2_ui_rectangle_forward(1,2,3,4,0,&rect_out)==1);
    CHECK(rect_out.helper44d6a0_calls==1);
    CHECK(rect_out.helper44d6a0_args[0]==1 && rect_out.helper44d6a0_args[1]==2);
    CHECK(rect_out.helper44d6a0_args[2]==3 && rect_out.helper44d6a0_args[3]==4);
    CHECK(rect_out.helper4f8630_calls==1);
    CHECK(rect_out.helper4f8630_args[0]==1 && rect_out.helper4f8630_args[1]==2);
    CHECK(rect_out.helper4f8630_args[2]==3 && rect_out.helper4f8630_args[3]==4);
    CHECK(gpm2_ui_rectangle_forward(1,2,3,4,0,0)==-1);

    memset(&dispatch_in,0,sizeof(dispatch_in));
    memset(&dispatch_out,0xff,sizeof(dispatch_out));
    dispatch_in.enable_715068=1;
    dispatch_in.enable_71506c=1;
    dispatch_in.callback_713d38=0x1111u;
    dispatch_in.callback_713d3c=0x2222u;
    CHECK(gpm2_ui_callback_mode_dispatch(2,&dispatch_in,&dispatch_out)==1);
    CHECK(dispatch_out.local_mode==2);
    CHECK(dispatch_out.first_callback_calls==1 && dispatch_out.first_callback_arg==2);
    CHECK(dispatch_out.first_callback_value==0x1111u);
    CHECK(dispatch_out.second_callback_calls==0);

    memset(&dispatch_out,0xff,sizeof(dispatch_out));
    CHECK(gpm2_ui_callback_mode_dispatch(3,&dispatch_in,&dispatch_out)==1);
    CHECK(dispatch_out.local_mode==2);
    CHECK(dispatch_out.first_callback_calls==0);
    CHECK(dispatch_out.second_callback_calls==1 && dispatch_out.second_callback_arg==2);
    CHECK(dispatch_out.second_callback_value==0x2222u);

    memset(&dispatch_out,0xff,sizeof(dispatch_out));
    CHECK(gpm2_ui_callback_mode_dispatch(0,&dispatch_in,&dispatch_out)==1);
    CHECK(dispatch_out.local_mode==4 && dispatch_out.first_callback_arg==4);
    memset(&dispatch_out,0xff,sizeof(dispatch_out));
    CHECK(gpm2_ui_callback_mode_dispatch(1,&dispatch_in,&dispatch_out)==1);
    CHECK(dispatch_out.local_mode==4 && dispatch_out.second_callback_arg==4);
    memset(&dispatch_out,0xff,sizeof(dispatch_out));
    CHECK(gpm2_ui_callback_mode_dispatch(5,&dispatch_in,&dispatch_out)==1);
    CHECK(dispatch_out.first_callback_calls==0 && dispatch_out.second_callback_calls==0);

    dispatch_in.enable_715068=0;
    CHECK(gpm2_ui_callback_mode_dispatch(2,&dispatch_in,&dispatch_out)==1);
    CHECK(dispatch_out.first_callback_calls==0);
    dispatch_in.enable_715068=1; dispatch_in.enable_71506c=0;
    CHECK(gpm2_ui_callback_mode_dispatch(3,&dispatch_in,&dispatch_out)==1);
    CHECK(dispatch_out.second_callback_calls==0);
    CHECK(gpm2_ui_callback_mode_dispatch(2,0,&dispatch_out)==-1);
    CHECK(gpm2_ui_callback_mode_dispatch(2,&dispatch_in,0)==-1);
}

static void test_wave68_control_create_wrapper(void) {
    static gpm2_ui_state_t state;
    gpm2_ui_control_create_wrapper_in_t in;
    gpm2_ui_control_create_wrapper_out_t out;

    memset(&state,0,sizeof(state));
    memset(&in,0,sizeof(in)); memset(&out,0xff,sizeof(out));
    in.ui_state=&state;
    in.control_count_after_create=1;
    test_put_u32(state.control_records,0x24,7u);
    test_put_u32(state.control_records,0x28,9u);

    CHECK(gpm2_ui_control_create_wrapper(0x71bfc8,1,0x517fd0,1,0,&in,&out)==1);
    CHECK(out.helper405f00_calls==1);
    CHECK(out.helper405f00_args[0]==0x71bfc8);
    CHECK(out.helper405f00_args[1]==0x7152c8);
    CHECK(out.helper405f00_args[2]==1);
    CHECK(out.helper405f00_args[3]==0x517fd0);
    CHECK(out.helper405f00_args[4]==0 && out.helper405f00_args[5]==0);
    CHECK(out.helper405f00_args[6]==0 && out.helper405f00_args[7]==0);
    CHECK(out.helper405f00_args[8]==4);
    CHECK(out.control_index==0);
    CHECK(out.position_sources[0]==7u && out.position_sources[1]==9u);
    CHECK(test_u32_at(state.control_records,0x2c)==8u);
    CHECK(test_u32_at(state.control_records,0x30)==9u);
    CHECK(out.position_write_offsets[0]==0x2c && out.position_write_offsets[1]==0x30);

    memset(&out,0xff,sizeof(out));
    in.control_count_after_create=2;
    test_put_u32(state.control_records,0x64,10u);
    test_put_u32(state.control_records,0x68,20u);
    CHECK(gpm2_ui_control_create_wrapper(0x71bfc8,1,0x518200,3,4,&in,&out)==1);
    CHECK(out.control_index==1);
    CHECK(test_u32_at(state.control_records,0x6c)==13u);
    CHECK(test_u32_at(state.control_records,0x70)==24u);

    in.control_count_after_create=0;
    CHECK(gpm2_ui_control_create_wrapper(0x71bfc8,1,0x518200,3,4,&in,&out)==-1);
    in.control_count_after_create=191;
    CHECK(gpm2_ui_control_create_wrapper(0x71bfc8,1,0x518200,3,4,&in,&out)==-1);
    CHECK(gpm2_ui_control_create_wrapper(0x71bfc8,1,0x518200,3,4,0,&out)==-1);
    CHECK(gpm2_ui_control_create_wrapper(0x71bfc8,1,0x518200,3,4,&in,0)==-1);
}

static void test_wave66_control_redraw_update(void) {
    static uint8_t blit_records[GPM2_UI_RECORD_STRIDE];
    uint8_t mode=0;
    uint32_t field71508c=0;
    gpm2_ui_control_redraw_update_in_t in;
    gpm2_ui_callback_mode_dispatch_in_t dispatch_in;
    gpm2_ui_window_blit_in_t blit_in;
    gpm2_ui_control_redraw_update_out_t out;

    memset(blit_records,0,sizeof(blit_records));
    test_put_u32(blit_records,0xc,0xabcdu);
    memset(&blit_in,0,sizeof(blit_in));
    blit_in.selected_window_index=0;
    blit_in.ui_records=blit_records;
    blit_in.ui_record_count=1;
    blit_in.field_713cf4=0x5555u;
    blit_in.wing_source_6f7380=0x6666u;
    blit_in.getdc_result=0xdc00u;
    memset(&in,0,sizeof(in)); memset(&dispatch_in,0,sizeof(dispatch_in)); memset(&out,0xff,sizeof(out));
    in.window_blit=&blit_in;
    dispatch_in.enable_715068=1u;
    dispatch_in.enable_71506c=1u;
    dispatch_in.callback_713d38=0x1111u;
    dispatch_in.callback_713d3c=0x2222u;
    in.mode_dispatch=&dispatch_in;
    in.mode_6e8ef0=&mode;
    in.field_71508c=&field71508c;
    in.field_6e8eec=0x1111u;
    in.field_6be744=0x2222u;
    in.field_6f734c=0x200u;
    in.field_6e9330=0x400u;
    in.callback_6be6f0=0x3333u;
    in.control_count=3;

    CHECK(gpm2_ui_control_redraw_update(0,&in,&out)==1);
    CHECK(mode==0xa && out.mode_writes==2);
    CHECK(out.helper405830_calls==1);
    CHECK(out.helper405830_args[0]==0x1111);
    CHECK(out.helper405830_args[1]==0x2222);
    CHECK(out.helper405830_args[2]==0x10);
    CHECK(out.helper405830_args[3]==0x20);
    CHECK(out.helper405830_args[4]==0x713d00);
    CHECK(out.callback_calls==1 && out.callback_value==0x3333u);
    CHECK(out.control_helper_calls==3);
    CHECK(out.control_indexes[0]==0 && out.control_indexes[1]==1 && out.control_indexes[2]==2);
    CHECK(out.control_modes[0]==4 && out.control_modes[2]==4);
    CHECK(out.helper4079d0_calls==1 && out.helper4079d0_arg==5);
    CHECK(out.callback_mode_dispatch.local_mode==4);
    CHECK(out.callback_mode_dispatch.first_callback_calls==0);
    CHECK(out.callback_mode_dispatch.second_callback_calls==0);
    CHECK(out.helper44d670_calls==1);
    CHECK(out.rectangle_forward.helper44d6a0_calls==1);
    CHECK(out.helper44d670_args[0]==0 && out.helper44d670_args[1]==0);
    CHECK(out.helper44d670_args[2]==0x280 && out.helper44d670_args[3]==0x1cb);
    CHECK(out.rectangle_forward.helper44d6a0_args[2]==0x280);
    CHECK(out.rectangle_forward.helper44d6a0_args[3]==0x1cb);
    CHECK(out.rectangle_forward.helper4f8630_args[2]==0x280);
    CHECK(out.rectangle_forward.window_blit.bitblt_calls==1);
    CHECK(out.rectangle_forward.window_blit.bitblt_args[3]==0x280);
    CHECK(out.rectangle_forward.window_blit.bitblt_args[4]==0x1cb);
    CHECK(out.rectangle_forward.window_blit.releasedc_args[0]==0xabcdu);

    memset(&out,0xff,sizeof(out));
    field71508c=0x20u;
    CHECK(gpm2_ui_control_redraw_update(4,&in,&out)==1);
    CHECK(out.helper405830_calls==0);
    CHECK(out.helper44d670_calls==0);
    CHECK(out.control_helper_calls==3);

    memset(&out,0xff,sizeof(out));
    in.control_count=0;
    CHECK(gpm2_ui_control_redraw_update(0,&in,&out)==1);
    CHECK(out.control_helper_calls==0);
    in.control_count=-1;
    CHECK(gpm2_ui_control_redraw_update(0,&in,&out)==1);
    CHECK(out.control_helper_calls==0);
    in.control_count=3;
    in.callback_6be6f0=0;
    CHECK(gpm2_ui_control_redraw_update(0,&in,&out)==-1);
    in.callback_6be6f0=0x3333u; in.control_count=191;
    CHECK(gpm2_ui_control_redraw_update(0,&in,&out)==-1);
    CHECK(gpm2_ui_control_redraw_update(0,0,&out)==-1);
    CHECK(gpm2_ui_control_redraw_update(0,&in,0)==-1);
}

static void test_wave64_command_body_wrappers(void) {
    uint8_t field7153fc=7;
    gpm2_ui_715a28_update_out_t update_out;
    gpm2_ui_window_region_update_in_t region_in;
    gpm2_ui_window_region_update_out_t region_out;

    memset(&update_out,0xff,sizeof(update_out));
    CHECK(gpm2_ui_715a28_update(1,&update_out)==1);
    CHECK(update_out.helper40fae0_calls==1);
    CHECK(update_out.helper40fae0_args[0]==0x715a28);
    CHECK(update_out.helper40fae0_args[1]==1);
    CHECK(gpm2_ui_715a28_update(1,0)==-1);

    memset(&region_in,0,sizeof(region_in));
    memset(&region_out,0xff,sizeof(region_out));
    region_in.mode_6e9328=0xb;
    region_in.strncmp_result=1;
    region_in.field_7153fc=&field7153fc;
    CHECK(gpm2_ui_window_region_update(0x71bfcc,0x20,&region_in,&region_out)==1);
    CHECK(region_out.strncmp_calls==1);
    CHECK(region_out.strncmp_args[0]==0x71bfcc);
    CHECK(region_out.strncmp_args[1]==0x715c44);
    CHECK(region_out.strncmp_args[2]==3);
    CHECK(field7153fc==0u && region_out.field7153fc_writes==1);
    CHECK(region_out.helper411de0_calls==1);
    CHECK(region_out.helper411de0_args[0]==0x71bfcc);
    CHECK(region_out.helper411de0_args[1]==0 && region_out.helper411de0_args[2]==0);
    CHECK(region_out.helper411de0_args[3]==0x280);
    CHECK(region_out.helper411de0_args[4]==0x1cc);
    CHECK(region_out.helper411de0_args[5]==0x20);

    field7153fc=6; region_in.strncmp_result=0;
    CHECK(gpm2_ui_window_region_update(0x71bfcc,0x20,&region_in,&region_out)==1);
    CHECK(region_out.strncmp_calls==1 && region_out.field7153fc_writes==0);
    CHECK(field7153fc==6u);
    region_in.mode_6e9328=0xa;
    CHECK(gpm2_ui_window_region_update(0x71bfcc,0x20,&region_in,&region_out)==1);
    CHECK(region_out.strncmp_calls==0 && region_out.helper411de0_calls==1);
    CHECK(gpm2_ui_window_region_update(0x71bfcc,0x20,0,&region_out)==-1);
    CHECK(gpm2_ui_window_region_update(0x71bfcc,0x20,&region_in,0)==-1);
}

static void test_wave62_media_stop_close(void) {
    uint16_t device=0x1234;
    uint32_t field61b23c=9;
    gpm2_media_stop_in_t stop_in;
    gpm2_media_stop_out_t stop_out;
    gpm2_media_close_in_t close_in;
    gpm2_media_close_out_t close_out;

    memset(&stop_in,0,sizeof(stop_in)); memset(&stop_out,0xff,sizeof(stop_out));
    stop_in.device_id_7191f4=&device;
    stop_in.field_61b23c=&field61b23c;
    CHECK(gpm2_media_playback_stop(&stop_in,&stop_out)==1);
    CHECK(stop_out.mci_calls==1);
    CHECK(stop_out.mci_args[0]==0x1234u && stop_out.mci_args[1]==0x808u);
    CHECK(stop_out.mci_args[2]==2u && stop_out.mci_args[3]==0u);
    CHECK(field61b23c==0u && stop_out.field61b23c_writes==1);
    CHECK(device==0x1234u);

    field61b23c=8; device=0;
    CHECK(gpm2_media_playback_stop(&stop_in,&stop_out)==1);
    CHECK(stop_out.mci_calls==0 && field61b23c==0u);

    device=0x2345; field61b23c=7;
    memset(&close_in,0,sizeof(close_in)); memset(&close_out,0xff,sizeof(close_out));
    close_in.device_id_7191f4=&device;
    close_in.field_61b23c=&field61b23c;
    CHECK(gpm2_media_device_close(&close_in,&close_out)==1);
    CHECK(close_out.stop_calls==1 && close_out.stop.mci_calls==1);
    CHECK(close_out.close_mci_calls==1);
    CHECK(close_out.close_mci_args[0]==0x2345u && close_out.close_mci_args[1]==0x804u);
    CHECK(close_out.close_mci_args[2]==2u && close_out.close_mci_args[3]==0u);
    CHECK(device==0u && close_out.device_id_writes==1);
    CHECK(field61b23c==0u);

    device=0; field61b23c=3;
    CHECK(gpm2_media_device_close(&close_in,&close_out)==1);
    CHECK(close_out.close_mci_calls==0 && device==0u && field61b23c==0u);
    CHECK(gpm2_media_playback_stop(0,&stop_out)==-1);
    CHECK(gpm2_media_device_close(0,&close_out)==-1);
}

static void test_wave60_command_queue_broadcast(void) {
    static uint8_t queue[2][16];
    int32_t count;
    gpm2_race_command_queue_broadcast_in_t in;
    gpm2_race_command_queue_broadcast_out_t out;

    memset(queue,0,sizeof(queue));
    memset(&in,0,sizeof(in));
    memset(&out,0xff,sizeof(out));
    count=2;
    test_put_u32(queue[0],0,0x11); test_put_u32(queue[0],4,0x22); test_put_u32(queue[0],8,0x33);
    test_put_u32(queue[0],12,0xdead);
    test_put_u32(queue[1],0,0x44); test_put_u32(queue[1],4,0x55); test_put_u32(queue[1],8,0x66);
    test_put_u32(queue[1],12,0xbeef);
    in.network_mode=1;
    in.network_secondary=0;
    in.command_queue_count=&count;
    in.command_queue=&queue[0][0];
    in.command_queue_capacity=2;

    CHECK(gpm2_race_command_queue_broadcast(&in,&out)==1);
    CHECK(out.count==2 && out.entries_copied==2);
    CHECK(out.send_calls==1 && out.payload_size==28);
    CHECK(out.lead==0x42 && out.arg2==0 && out.message_id==0xfd && out.arg4==0);
    CHECK(test_u32_at(out.payload,0)==2u);
    CHECK(test_u32_at(out.payload,4)==0x11u);
    CHECK(test_u32_at(out.payload,8)==0x22u);
    CHECK(test_u32_at(out.payload,12)==0x33u);
    CHECK(test_u32_at(out.payload,16)==0x44u);
    CHECK(test_u32_at(out.payload,20)==0x55u);
    CHECK(test_u32_at(out.payload,24)==0x66u);

    memset(&out,0xff,sizeof(out));
    in.network_mode=0;
    CHECK(gpm2_race_command_queue_broadcast(&in,&out)==1);
    CHECK(out.send_calls==0 && out.entries_copied==0);
    in.network_mode=1; in.network_secondary=1;
    CHECK(gpm2_race_command_queue_broadcast(&in,&out)==1);
    CHECK(out.send_calls==0 && out.entries_copied==0);
    in.network_secondary=0;

    memset(&out,0xff,sizeof(out));
    count=0;
    CHECK(gpm2_race_command_queue_broadcast(&in,&out)==1);
    CHECK(out.send_calls==1 && out.payload_size==4 && out.entries_copied==0);
    CHECK(test_u32_at(out.payload,0)==0u);

    memset(&out,0xff,sizeof(out));
    count=-1;
    CHECK(gpm2_race_command_queue_broadcast(&in,&out)==1);
    CHECK(out.send_calls==1 && out.payload_size==4 && out.entries_copied==0);
    CHECK(test_u32_at(out.payload,0)==0xffffffffu);

    count=84; in.command_queue_capacity=84;
    CHECK(gpm2_race_command_queue_broadcast(&in,&out)==-1);
    count=2; in.command_queue_capacity=1;
    CHECK(gpm2_race_command_queue_broadcast(&in,&out)==-1);
    CHECK(gpm2_race_command_queue_broadcast(0,&out)==-1);
    CHECK(gpm2_race_command_queue_broadcast(&in,0)==-1);
}

static void test_wave58_zero_event_queue_handler(void) {
    static uint8_t ui_records[GPM2_UI_RECORD_STRIDE * 7u];
    static gpm2_ui_state_t ui_state;
    static uint8_t command_queue[16];
    uint16_t flags;
    int32_t command_count;
    uint32_t busy;
    uint32_t deferred;
    uint32_t field66d3b8;
    uint32_t field638cf4;
    gpm2_race_frame_timer_stop_in_t timer_in;
    gpm2_race_command_queue_broadcast_in_t broadcast_in;
    uint8_t field54df40;
    uint8_t command_code;
    uint32_t field647488;
    uint32_t field71508c;
    uint32_t field61b250;
    uint32_t field61b258;
    uint16_t media_device;
    uint32_t media_field61b23c;
    gpm2_media_close_in_t media_close_in;
    uint8_t region_field7153fc;
    gpm2_ui_window_region_update_in_t region_in;
    uint8_t redraw_mode;
    gpm2_ui_control_redraw_update_in_t redraw_in;
    gpm2_ui_control_create_wrapper_in_t create_first_in;
    gpm2_ui_control_create_wrapper_in_t create_second_in;
    gpm2_ui_control_create_in_t create_control_in;
    gpm2_ui_control_draw_in_t draw_control_in;
    gpm2_ui_text_render_in_t draw_text_in;
    uint8_t draw_color;
    gpm2_race_zero_event_queue_handler_in_t in;
    gpm2_race_zero_event_queue_handler_out_t out;

    memset(ui_records,0,sizeof(ui_records));
    memset(&ui_state,0,sizeof(ui_state));
    memset(command_queue,0,sizeof(command_queue));
    memset(&timer_in,0,sizeof(timer_in));
    memset(&broadcast_in,0,sizeof(broadcast_in));
    memset(&media_close_in,0,sizeof(media_close_in));
    memset(&region_in,0,sizeof(region_in));
    memset(&redraw_in,0,sizeof(redraw_in));
    memset(&create_first_in,0,sizeof(create_first_in));
    memset(&create_second_in,0,sizeof(create_second_in));
    memset(&create_control_in,0,sizeof(create_control_in));
    memset(&draw_control_in,0,sizeof(draw_control_in));
    memset(&draw_text_in,0,sizeof(draw_text_in));
    draw_color=0;
    memset(&in,0,sizeof(in));
    memset(&out,0xff,sizeof(out));
    flags=0;
    command_count=1;
    busy=7; deferred=9;
    field66d3b8=1; field638cf4=0;
    field54df40=8; command_code=0xaa;
    field647488=9; field71508c=0;
    field61b250=1; field61b258=2;
    media_device=0x3456; media_field61b23c=5;
    region_field7153fc=9;
    redraw_mode=0;
    command_queue[0]=9;
    ui_state.field_695f00=0x1111u;
    ui_state.screen_callback=0x2222u;
    ui_state.control_count=1u;
    ui_state.zero_field_6e932c=0x7777u;
    test_put_u32(ui_records,0x20,0x3333u);

    timer_in.flags_66e508=&flags;
    timer_in.field_66d3b8=&field66d3b8;
    timer_in.field_638cf4=&field638cf4;
    timer_in.redraw_callback_695f00=0x1111u;

    broadcast_in.network_mode=1;
    broadcast_in.network_secondary=0;
    broadcast_in.command_queue_count=&command_count;
    broadcast_in.command_queue=command_queue;
    broadcast_in.command_queue_capacity=1;
    in.command_queue_broadcast=&broadcast_in;
    in.flags_66e508=&flags;
    in.command_queue_count=&command_count;
    in.freeze_word_66d40a=1;
    in.busy_651108=&busy;
    in.deferred_66d1a8=&deferred;
    in.timer_stop=&timer_in;
    in.field_54df40=&field54df40;
    in.ui_records=ui_records;
    in.ui_record_count=7;
    in.ui_state=&ui_state;
    in.command_queue=command_queue;
    in.command_queue_capacity=1;
    in.command_code_6510d0=&command_code;
    in.field_647488=&field647488;
    in.field_71508c=&field71508c;
    in.control_count_after_first_create=2u;
    in.capture_value_6e932c=0x7777u;
    media_close_in.device_id_7191f4=&media_device;
    media_close_in.field_61b23c=&media_field61b23c;
    region_in.mode_6e9328=0xb;
    region_in.strncmp_result=1;
    region_in.field_7153fc=&region_field7153fc;
    redraw_in.mode_6e8ef0=&redraw_mode;
    redraw_in.field_71508c=&field71508c;
    redraw_in.field_6e8eec=0x1111u;
    redraw_in.field_6be744=0x2222u;
    redraw_in.field_6f734c=0x200u;
    redraw_in.field_6e9330=0x400u;
    redraw_in.callback_6be6f0=0x3333u;
    redraw_in.control_count=2;
    create_first_in.ui_state=&ui_state;
    create_first_in.control_count_after_create=2u;
    create_first_in.create_text="A";
    create_first_in.create_input=&create_control_in;
    create_second_in.ui_state=&ui_state;
    create_second_in.control_count_after_create=3u;
    create_second_in.create_text="B";
    create_second_in.create_input=&create_control_in;
    draw_control_in.color_6dd4f8=&draw_color;
    draw_control_in.text_render=&draw_text_in;
    redraw_in.control_state=&ui_state;
    redraw_in.control_draw=&draw_control_in;
    in.control_create_first=&create_first_in;
    in.control_create_second=&create_second_in;
    in.control_redraw_update=&redraw_in;
    in.window_region_update=&region_in;
    in.media_close=&media_close_in;
    in.field_61b250=&field61b250;
    in.field_61b258=&field61b258;
    in.helper517340_result=0;

    CHECK(gpm2_race_zero_event_queue_handler(&in,&out)==1);
    CHECK(out.command_count_calls==1 && out.command_count==1);
    CHECK(out.main_entered==1);
    CHECK(out.busy_enter_calls==1 && out.busy_enter_result==1);
    CHECK(busy==1u && deferred==0u);
    CHECK(out.helper520e70_calls==1);
    CHECK(out.command_queue_broadcast.send_calls==1);
    CHECK(out.command_queue_broadcast.entries_copied==1);
    CHECK(out.command_queue_broadcast.payload_size==16);
    CHECK(out.command_queue_broadcast.message_id==0xfd);
    CHECK(test_u32_at(out.command_queue_broadcast.payload,4)==9u);
    CHECK(out.timer_stop_calls==1 && out.timer_stop_result==1);
    CHECK(out.timer_stop.timer_stop_calls==1);
    CHECK((flags&0x100u)==0u && field66d3b8==0u);
    CHECK(field54df40==0u && out.field54df40_writes==1);
    CHECK(out.group_update_calls==1 && out.group_update_result==1);
    CHECK(command_code==9u && out.command_code==9u);
    CHECK(field647488==0u && out.field647488_writes==1);
    CHECK(out.helper405b30_calls==1);
    CHECK(out.helper405b30_args[0]==0x71bfc8 && out.helper405b30_args[1]==0);
    CHECK(out.helper405b30_args[2]==0 && out.helper405b30_args[3]==1);
    CHECK(out.helper405b30_args[4]==0x517fd0 && out.helper405b30_args[5]==0x518200);
    CHECK((field71508c&0x20u)!=0u && out.field71508c_or_writes==1);
    CHECK(out.helper406630_calls==2);
    CHECK(out.helper406630_args[0][0]==0x71bfc8 && out.helper406630_args[0][1]==1);
    CHECK(out.helper406630_args[0][2]==0x517fd0 && out.helper406630_args[0][3]==1);
    CHECK(out.helper406630_args[0][4]==0);
    CHECK(out.helper406630_args[1][0]==0x71bfc8 && out.helper406630_args[1][1]==1);
    CHECK(out.helper406630_args[1][2]==0x518200 && out.helper406630_args[1][3]==1);
    CHECK(out.helper406630_args[1][4]==0);
    CHECK(out.control_create_results[0]==1 && out.control_create_results[1]==1);
    CHECK(out.control_create[0].creation_reconstructed==1);
    CHECK(out.control_create[1].creation_reconstructed==1);
    CHECK(out.control_create[0].creation.control_index==1);
    CHECK(out.control_create[1].creation.control_index==2);
    CHECK(ui_state.control_count==3u);
    CHECK(memcmp(ui_state.control_text+50,"A",2)==0);
    CHECK(memcmp(ui_state.control_text+100,"B",2)==0);
    CHECK(out.control_create[0].helper405f00_args[1]==0x7152c8);
    CHECK(out.control_create[0].helper405f00_args[3]==0x517fd0);
    CHECK(out.control_create[1].helper405f00_args[3]==0x518200);
    CHECK(out.control_create[0].control_index==1);
    CHECK(out.control_create[1].control_index==2);
    CHECK(test_u32_at(ui_state.control_records,0x6c)==test_u32_at(ui_state.control_records,0x64)+1u);
    CHECK(test_u32_at(ui_state.control_records,0xac)==test_u32_at(ui_state.control_records,0xa4)+1u);
    CHECK(out.control_type_write_indexes[0]==14 && out.control_type_write_indexes[1]==30);
    CHECK(out.control_type_write_values[0]==0x400du && out.control_type_write_values[1]==0x4020u);
    CHECK(test_u32_at(ui_state.control_records,0x38)==0x400du);
    CHECK(test_u32_at(ui_state.control_records,0x78)==0x4020u);
    CHECK(out.capture_calls==1 && out.capture_result==1);
    CHECK(out.helper406770_calls==1 && out.helper406770_arg==0);
    CHECK(out.control_redraw_update.mode_writes==2);
    CHECK(out.control_redraw_update.helper405830_calls==0);
    CHECK(out.control_redraw_update.callback_calls==1);
    CHECK(out.control_redraw_update.control_helper_calls==2);
    CHECK(out.control_redraw_update.control_draw_reconstructed==1);
    CHECK(out.control_redraw_update.last_control_draw.text_render_calls==0);
    CHECK(draw_color==0xb);
    CHECK(out.control_redraw_update.control_indexes[1]==1);
    CHECK(out.control_redraw_update.helper4079d0_arg==5);
    CHECK(out.control_redraw_update.helper44d670_calls==1);
    CHECK(redraw_mode==0xa);
    CHECK(out.command_body_entered==1);
    CHECK(out.helper4b38b0_calls==1);
    CHECK(out.media_close.close_mci_calls==1);
    CHECK(out.media_close.close_mci_args[0]==0x3456u);
    CHECK(out.media_close.close_mci_args[1]==0x804u);
    CHECK(media_device==0u && media_field61b23c==0u);
    CHECK(field61b250==0u && field61b258==0u);
    CHECK(out.field61b250_writes==1 && out.field61b258_writes==1);
    CHECK(out.helper40faa0_calls==1 && out.helper40faa0_arg==1);
    CHECK(out.ui_715a28_update.helper40fae0_args[0]==0x715a28);
    CHECK(out.ui_715a28_update.helper40fae0_args[1]==1);
    CHECK(out.helper411d80_calls==1 && out.helper411d80_args[0]==0x71bfcc);
    CHECK(out.helper411d80_args[1]==0x20);
    CHECK(out.window_region_update.strncmp_calls==1);
    CHECK(out.window_region_update.helper411de0_args[3]==0x280);
    CHECK(out.window_region_update.helper411de0_args[4]==0x1cc);
    CHECK(region_field7153fc==0u);
    CHECK(out.helper517340_calls==1 && out.helper517340_result==0);
    CHECK(out.helper518200_calls==1);

    memset(&out,0xff,sizeof(out));
    command_queue[0]=0x14; in.helper517340_result=1;
    test_put_u32(ui_records,0x20,0x3333u);
    CHECK(gpm2_race_zero_event_queue_handler(&in,&out)==1);
    CHECK(out.command_body_entered==0 && out.helper517340_calls==0 && out.helper518200_calls==0);

    memset(&out,0xff,sizeof(out));
    flags=8;
    CHECK(gpm2_race_zero_event_queue_handler(&in,&out)==0);
    CHECK(out.command_count_calls==0 && out.main_entered==0);
    flags=0; command_count=0;
    CHECK(gpm2_race_zero_event_queue_handler(&in,&out)==0);
    CHECK(out.command_count_calls==1 && out.main_entered==0);
    command_count=1; in.freeze_word_66d40a=0;
    CHECK(gpm2_race_zero_event_queue_handler(&in,&out)==0);
    in.freeze_word_66d40a=1;
    test_put_u32(ui_records,0x20,0x1111u);
    CHECK(gpm2_race_zero_event_queue_handler(&in,&out)==0);
    test_put_u32(ui_records,0x20,0x2222u);
    CHECK(gpm2_race_zero_event_queue_handler(&in,&out)==0);
    test_put_u32(ui_records,0x20,0x3333u);
    CHECK(gpm2_race_zero_event_queue_handler(0,&out)==-1);
    CHECK(gpm2_race_zero_event_queue_handler(&in,0)==-1);
}

static void test_wave55_event_queue_sync(void) {
    enum { stride=1542, UI_RECORD_STRIDE=21850 };
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    static uint8_t ui_records[UI_RECORD_STRIDE];
    static gpm2_ui_state_t ui_state;
    uint32_t queue[9];
    int32_t count;
    uint32_t field66d3ac;
    gpm2_race_event_queue_sync_in_t in;
    gpm2_race_event_queue_sync_out_t out;
    uint8_t expected_first[12];
    uint8_t expected_second[12];

    memset(cars,0,sizeof(cars));
    memset(ui_records,0,sizeof(ui_records));
    memset(&ui_state,0,sizeof(ui_state));
    memset(queue,0,sizeof(queue));
    memset(&in,0,sizeof(in));
    memset(&out,0xff,sizeof(out));
    count=3;
    field66d3ac=99;
    queue[0]=1; queue[1]=0x1c; queue[2]=10;
    queue[3]=2; queue[4]=5; queue[5]=11;
    queue[6]=1; queue[7]=0x1b; queue[8]=12;
    test_put_s16(cars[1],0x24,1);
    test_put_s16(cars[2],0x24,2);
    memcpy(expected_first,queue,12);
    memcpy(expected_second,queue+6,12);

    in.event_queue_count=&count;
    in.freeze_word=1;
    in.redraw_callback_695f00=0x1234u;
    in.network_mode=1;
    in.network_secondary=0;
    in.network_player_count=3;
    in.event_queue=queue;
    in.event_queue_capacity=3;
    in.cars=&cars[0][0];
    in.car_count=GPM2_RACE_CAR_COUNT;
    in.suffix_661140="xy";
    in.ui_records=ui_records;
    in.ui_record_count=1;
    in.ui_state=&ui_state;
    in.field_66d3ac=&field66d3ac;

    CHECK(gpm2_race_event_queue_sync(&in,&out)==1);
    CHECK(out.count==3 && out.tail_entered==1 && out.network_loop_entered==1);
    CHECK(out.players_scanned==2 && out.event_reads==6 && out.matched_events==3);
    CHECK(out.send_calls==2);
    CHECK(out.send_players[0]==1 && out.send_players[1]==2);
    CHECK(out.send_matches[0]==2 && out.send_matches[1]==1);
    CHECK(out.send_payload_sizes[0]==28 && out.send_payload_sizes[1]==16);
    CHECK(out.send_leads[0]==0x3c && out.send_message_ids[0]==0xfd);
    CHECK(out.send_payloads[0][0]==3);
    CHECK(memcmp(out.send_payloads[0]+1,expected_first,12)==0);
    CHECK(memcmp(out.send_payloads[0]+13,expected_second,12)==0);
    CHECK(out.send_payloads[0][25]=='x' && out.send_payloads[0][26]=='y');
    CHECK(out.send_payloads[0][27]==0);
    CHECK(out.restore_calls==1 && out.restore_result==1);
    CHECK(ui_state.window_index==0);
    CHECK(field66d3ac==0 && out.field66d3ac_writes==1);
    CHECK(out.helper5274b0_calls==1);

    count=0x102;
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_event_queue_sync(&in,&out)==1);
    CHECK(out.count==0x102 && out.send_payloads[0][0]==2);
    CHECK(out.event_reads==4);

    count=3;
    in.network_mode=0;
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_event_queue_sync(&in,&out)==1);
    CHECK(out.network_loop_entered==0 && out.send_calls==0);
    CHECK(out.restore_calls==1 && out.helper5274b0_calls==1);

    count=0;
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_event_queue_sync(&in,&out)==0);
    CHECK(out.count==0 && out.restore_calls==0 && out.helper5274b0_calls==0);

    count=3;
    in.freeze_word=0;
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_event_queue_sync(&in,&out)==0);
    CHECK(out.restore_calls==0);

    in.freeze_word=1;
    in.redraw_callback_695f00=0x513da0u;
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_event_queue_sync(&in,&out)==0);
    CHECK(out.restore_calls==0);

    in.redraw_callback_695f00=0x1234u;
    test_put_u32(ui_records,0x20,0x513da0u);
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_event_queue_sync(&in,&out)==0);
    CHECK(out.restore_calls==0);
    test_put_u32(ui_records,0x20,0);

    in.network_mode=1;
    queue[0]=GPM2_RACE_CAR_COUNT;
    memset(&out,0xff,sizeof(out));
    CHECK(gpm2_race_event_queue_sync(&in,&out)==-1);
    queue[0]=1;
    CHECK(gpm2_race_event_queue_sync(0,&out)==-1);
    CHECK(gpm2_race_event_queue_sync(&in,0)==-1);
}

static void test_wave54_event_queue_count(void) {
    int32_t count=0;
    CHECK(gpm2_race_event_queue_count(&count)==0);
    count=1;
    CHECK(gpm2_race_event_queue_count(&count)==1);
    count=-1;
    CHECK(gpm2_race_event_queue_count(&count)==-1);
    CHECK(gpm2_race_event_queue_count(0)==-1);
}

static void test_wave40_frame_focus_order(void) {
    enum { UI_RECORD_STRIDE = 21850, UI_RECORD_COUNT = 7 };
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t ui_records[UI_RECORD_STRIDE * UI_RECORD_COUNT];
    gpm2_track_geometry_row_t track_rows[20];
    int16_t order[3] = {1, 0, 2};
    uint8_t visited[GPM2_RACE_CAR_COUNT];
    gpm2_race_frame_tick_in_t frame_in;
    gpm2_race_focus_marker_state_t marker;
    gpm2_race_focus_marker_in_t marker_in;
    gpm2_race_focus_marker_window_in_t window_in;
    gpm2_race_frame_focus_in_t focus_in;
    gpm2_race_frame_focus_out_t out;
    gpm2_race_screen_update_in_t screen_update;
    gpm2_ui_state_t ui_state;
    gpm2_ui_client_update_input_t client_input;
    gpm2_race_frame_ui_cycle_in_t ui_cycle;
    gpm2_race_frame_timer_stop_in_t positive_timer;
    gpm2_race_player_message_notice_in_t positive_notice;
    gpm2_race_player_message_in_t positive_message;
    gpm2_race_positive_queue_branch_in_t positive_in;
    gpm2_race_positive_queue_branch_out_t positive_out;
    gpm2_race_event_queue_sync_in_t event_sync_in;
    gpm2_race_zero_event_queue_handler_in_t zero_in;
    gpm2_race_frame_timer_stop_in_t zero_timer;
    gpm2_race_command_queue_broadcast_in_t zero_broadcast_in;
    gpm2_rng_t rng;
    uint32_t one = 1;
    uint8_t car_index_queue_count = 0;
    int32_t event_queue_count = 0;
    uint32_t event_queue_entries[3] = {1, 0x1c, 10};
    uint32_t event_field66d3ac = 9;
    uint8_t zero_command_queue[16] = {9, 0};
    uint16_t zero_flags = 0;
    int32_t zero_command_count = 1;
    uint32_t zero_busy = 7;
    uint32_t zero_deferred = 9;
    uint32_t zero_field66d3b8 = 1;
    uint32_t zero_field638cf4 = 0;
    uint8_t zero_field54df40 = 8;
    uint8_t zero_command_code = 0;
    uint32_t zero_field647488 = 9;
    uint32_t zero_field71508c = 0;
    uint32_t zero_field61b250 = 1;
    uint32_t zero_field61b258 = 2;
    uint8_t positive_queue[4] = {1, 3, 0, 0};
    uint8_t positive_slots[3] = {9, 8, 7};
    uint16_t positive_timer_flags = 0x100;
    uint32_t positive_field66d3b8 = 7;
    uint32_t positive_field638cf4 = 0;
    int32_t index;

    memset(cars, 0, sizeof(cars));
    memset(ui_records, 0, sizeof(ui_records));
    memset(track_rows, 0, sizeof(track_rows));
    memset(visited, 0, sizeof(visited));
    memset(&frame_in, 0, sizeof(frame_in));
    memset(&marker, 0, sizeof(marker));
    memset(&marker_in, 0, sizeof(marker_in));
    memset(&window_in, 0, sizeof(window_in));
    memset(&focus_in, 0, sizeof(focus_in));
    memset(&out, 0, sizeof(out));
    memset(&ui_state, 0, sizeof(ui_state));
    memset(&screen_update, 0, sizeof(screen_update));
    memset(&client_input, 0, sizeof(client_input));
    memset(&ui_cycle, 0, sizeof(ui_cycle));
    memset(&positive_timer, 0, sizeof(positive_timer));
    memset(&positive_notice, 0, sizeof(positive_notice));
    memset(&positive_message, 0, sizeof(positive_message));
    memset(&positive_in, 0, sizeof(positive_in));
    memset(&positive_out, 0, sizeof(positive_out));
    memset(&event_sync_in, 0, sizeof(event_sync_in));
    memset(&zero_in, 0, sizeof(zero_in));
    memset(&zero_timer, 0, sizeof(zero_timer));
    memset(&zero_broadcast_in, 0, sizeof(zero_broadcast_in));

    for (index = 0; index < 20; index++) {
        track_rows[index].x = (int16_t)(100 + index);
        track_rows[index].y = (int16_t)(200 + index);
    }
    track_rows[6].x = 200;
    track_rows[6].y = 100;
    memcpy(ui_records + UI_RECORD_STRIDE * 2, &one, sizeof(one));
    memcpy(ui_records + UI_RECORD_STRIDE * 2 + 4, &one, sizeof(one));
    memcpy(ui_records + UI_RECORD_STRIDE * 2 + 8, &one, sizeof(one));
    test_put_u32(ui_records,0xc,0x1111u); test_put_u32(ui_records,0x20,0x5151u);
    test_put_u32(ui_records,0x5546,0x2222u);
    test_put_u32(ui_records,0x5542,0x3333u); test_put_u32(ui_records,0x554a,0x4444u);
    test_put_u32(ui_records,UI_RECORD_STRIDE*2+0xc,0xabcdu);
    test_put_u32(ui_records,UI_RECORD_STRIDE*2+0x5546,0xaaaa0002u);
    test_put_u32(ui_records,UI_RECORD_STRIDE*2+0x5542,0xaaaa0003u);
    test_put_u32(ui_records,UI_RECORD_STRIDE*2+0x554a,0xaaaa0004u);

    test_put_s16(cars[0], 0x06, 0x83);
    test_put_s16(cars[1], 0x06, 0x83);
    test_put_s16(cars[1], 0x04, 12);
    test_put_s16(cars[2], 0x06, 0x87);

    frame_in.order_words = order;
    frame_in.visited_bytes = visited;
    marker_in.track_rows = track_rows;
    marker_in.track_row_count = 20;
    window_in.window_index = 5;
    window_in.ui_records = ui_records;
    window_in.ui_record_count = UI_RECORD_COUNT;
    window_in.ui_record_index = 2;
    window_in.freeze_word = 1;
    window_in.session_kind = 4;
    window_in.marker_in = &marker_in;

    ui_state.window_index=0; ui_state.field_695f00=0x5151u; ui_state.field_713d40=0x1111u; ui_state.wing_memory_context=0x2222u;
    ui_state.wing_framebuffer=0x3333u; ui_state.background_buffer=0x4444u;
    client_input.rect_left=10; client_input.rect_top=20; client_input.rect_right=110; client_input.rect_bottom=70;
    client_input.callback_present=0u;
    ui_cycle.state=&ui_state; ui_cycle.window_visible=1u; ui_cycle.client_input=&client_input;
    focus_in.ui_cycle=&ui_cycle;
    screen_update.flags_66e508=0; screen_update.ui_state=&ui_state;
    focus_in.screen_update=&screen_update;

    focus_in.focus_car_index = 1;
    focus_in.marker = &marker;
    focus_in.window_in = &window_in;
    focus_in.helper_4816f0_result = 99;
    focus_in.car_index_queue_count_byte = &car_index_queue_count;
    focus_in.helper_528050_result = 0;
    focus_in.field_67d9d6 = 0;
    gpm2_msvc_srand(&rng, 1u);

    CHECK(gpm2_race_frame_focus_ordered_tick(cars, 3, 4, &frame_in,
                                             &focus_in, &rng, &out) == 1);
    CHECK(out.erase_calls == 1 && out.erase_result == 1);
    CHECK(out.erase.marker_calls == 1);
    CHECK(out.erase.marker.erase_calls == 0);
    CHECK(out.frame_result == 2);
    CHECK(out.frame.scanned_slots == 3 && out.frame.selected_cars == 2);
    CHECK(out.helper_4816f0_calls == 1 && out.helper_4816f0_result == 0);
    CHECK(out.helper_528050_calls == 1);
    CHECK(out.helper_517190_calls == 1 && out.helper_5272f0_calls == 0);
    CHECK(out.helper_494020_calls == 0);
    CHECK(out.record_lookup_calls == 1 && out.record_lookup_result == 2);
    CHECK(out.record_group_calls == 1 && out.record_group_index == 2);
    CHECK(out.record_group_result == 1 && out.record_group_activation_result == 2);
    CHECK(out.record_group_draw_calls == 1 && out.record_group_close_calls == 1);
    CHECK(out.record_group_client_events.get_client_rect_calls == 1u);
    CHECK(out.record_group_client_events.region_helper_calls == 1u);
    CHECK(out.record_group_client_events.region_args[0] == 2);
    CHECK(out.record_group_client_events.region_args[3] == 100);
    CHECK(out.redraw_calls == 1 && out.redraw_result == 1);
    CHECK(out.redraw.marker.line_calls == 4);
    CHECK(out.redraw.post_draw_helper_calls == 2);
    CHECK(marker.valid == 1 && marker.color == 220);

    memset(&out, 0, sizeof(out));
    window_in.freeze_word = 0;
    CHECK(gpm2_race_frame_focus_ordered_tick(cars, 3, 4, &frame_in,
                                             &focus_in, &rng, &out) == 1);
    CHECK(out.helper_494020_calls == 1 && out.helper_494020_result == 1);
    CHECK(out.helper_494020.helper_4877e0_calls == 1);
    CHECK(out.helper_494020.screen_refresh.redraw_callback_calls == 1u);
    CHECK(out.helper_494020.screen_refresh.region_helper_calls == 1u);
    CHECK(out.record_lookup_calls == 0 && out.record_group_calls == 0);
    CHECK(out.redraw_calls == 0);

    memset(&out, 0, sizeof(out));
    focus_in.field_67d9d6 = 1;
    CHECK(gpm2_race_frame_focus_ordered_tick(cars, 3, 4, &frame_in,
                                             &focus_in, &rng, &out) == 1);
    CHECK(out.helper_494020_calls == 0 && out.redraw_calls == 0);

    memset(&out, 0, sizeof(out));
    focus_in.field_67d9d6 = 0x100;
    CHECK(gpm2_race_frame_focus_ordered_tick(cars, 3, 4, &frame_in,
                                             &focus_in, &rng, &out) == 1);
    CHECK(out.helper_494020_calls == 0 && out.redraw_calls == 0);

    memset(&out, 0, sizeof(out));
    focus_in.field_67d9d6 = 0;
    screen_update.flags_66e508 = 8;
    CHECK(gpm2_race_frame_focus_ordered_tick(cars, 3, 4, &frame_in,
                                             &focus_in, &rng, &out) == 1);
    CHECK(out.helper_494020_calls == 1 && out.helper_494020_result == 0);
    CHECK(out.helper_494020.helper_4877e0_calls == 0);

    memset(&out, 0, sizeof(out));
    focus_in.helper_528050_result = 1;
    window_in.freeze_word = 1;
    CHECK(gpm2_race_frame_focus_ordered_tick(cars, 3, 4, &frame_in,
                                             &focus_in, &rng, &out) == 1);
    CHECK(out.helper_517190_calls == 0 && out.helper_5272f0_calls == 1);
    CHECK(out.redraw_calls == 1);

    memset(&out, 0, sizeof(out));
    car_index_queue_count = 1;
    CHECK(gpm2_race_frame_focus_ordered_tick(cars, 3, 4, &frame_in,
                                             &focus_in, &rng, &out) == 1);
    CHECK(out.helper_4816f0_result == 1);
    CHECK(out.helper_528050_calls == 0);
    CHECK(out.helper_517190_calls == 0 && out.helper_5272f0_calls == 0);
    CHECK(out.redraw_calls == 0);

    memset(&out, 0, sizeof(out));
    car_index_queue_count = 0;
    event_queue_count = 1;
    test_put_s16(cars[1], 0x24, 1);
    event_sync_in.event_queue_count = &event_queue_count;
    event_sync_in.freeze_word = 1;
    event_sync_in.redraw_callback_695f00 = 0x1234u;
    event_sync_in.network_mode = 1;
    event_sync_in.network_secondary = 0;
    event_sync_in.network_player_count = 2;
    event_sync_in.event_queue = event_queue_entries;
    event_sync_in.event_queue_capacity = 1;
    event_sync_in.cars = &cars[0][0];
    event_sync_in.car_count = GPM2_RACE_CAR_COUNT;
    event_sync_in.suffix_661140 = "xy";
    event_sync_in.ui_records = ui_records;
    event_sync_in.ui_record_count = UI_RECORD_COUNT;
    event_sync_in.ui_state = &ui_state;
    event_sync_in.field_66d3ac = &event_field66d3ac;
    focus_in.event_queue_count = &event_queue_count;
    focus_in.event_queue_sync = &event_sync_in;
    focus_in.helper_528050_result = 0;
    CHECK(gpm2_race_frame_focus_ordered_tick(cars, 3, 4, &frame_in,
                                             &focus_in, &rng, &out) == 1);
    CHECK(out.helper_528050_calls == 1 && out.helper_528050_result == 1);
    CHECK(out.helper_517190_calls == 0 && out.helper_5272f0_calls == 1);
    CHECK(out.helper_5272f0_result == 1);
    CHECK(out.event_queue_sync.network_loop_entered == 1);
    CHECK(out.event_queue_sync.players_scanned == 1);
    CHECK(out.event_queue_sync.send_calls == 1);
    CHECK(out.event_queue_sync.send_payload_sizes[0] == 16);
    CHECK(out.event_queue_sync.send_payloads[0][0] == 1);
    CHECK(out.event_queue_sync.restore_calls == 1);
    CHECK(out.event_queue_sync.helper5274b0_calls == 1);
    CHECK(event_field66d3ac == 0);
    CHECK(out.redraw_calls == 1);

    zero_timer.flags_66e508 = &zero_flags;
    zero_timer.field_66d3b8 = &zero_field66d3b8;
    zero_timer.field_638cf4 = &zero_field638cf4;
    zero_timer.redraw_callback_695f00 = 0x5150u;
    zero_broadcast_in.network_mode = 1;
    zero_broadcast_in.network_secondary = 0;
    zero_broadcast_in.command_queue_count = &zero_command_count;
    zero_broadcast_in.command_queue = zero_command_queue;
    zero_broadcast_in.command_queue_capacity = 1;
    zero_in.command_queue_broadcast = &zero_broadcast_in;
    zero_in.flags_66e508 = &zero_flags;
    zero_in.command_queue_count = &zero_command_count;
    zero_in.freeze_word_66d40a = 1;
    zero_in.busy_651108 = &zero_busy;
    zero_in.deferred_66d1a8 = &zero_deferred;
    zero_in.timer_stop = &zero_timer;
    zero_in.field_54df40 = &zero_field54df40;
    zero_in.ui_records = ui_records;
    zero_in.ui_record_count = UI_RECORD_COUNT;
    zero_in.ui_state = &ui_state;
    zero_in.command_queue = zero_command_queue;
    zero_in.command_queue_capacity = 1;
    zero_in.command_code_6510d0 = &zero_command_code;
    zero_in.field_647488 = &zero_field647488;
    zero_in.field_71508c = &zero_field71508c;
    zero_in.control_count_after_first_create = 2u;
    zero_in.capture_value_6e932c = 0x7777u;
    zero_in.field_61b250 = &zero_field61b250;
    zero_in.field_61b258 = &zero_field61b258;
    zero_in.helper517340_result = 1;
    ui_state.field_695f00 = 0x5150u;
    ui_state.control_count = 1u;
    event_queue_count = 0;
    focus_in.zero_event_handler = &zero_in;

    memset(&out, 0, sizeof(out));
    CHECK(gpm2_race_frame_focus_ordered_tick(cars, 3, 4, &frame_in,
                                             &focus_in, &rng, &out) == 1);
    CHECK(out.helper_528050_calls == 1 && out.helper_528050_result == 0);
    CHECK(out.helper_517190_calls == 1 && out.helper_517190_result == 1);
    CHECK(out.zero_event_handler.main_entered == 1);
    CHECK(out.zero_event_handler.busy_enter_calls == 1);
    CHECK(out.zero_event_handler.timer_stop_calls == 1);
    CHECK(out.zero_event_handler.group_update_calls == 1);
    CHECK(out.zero_event_handler.command_queue_broadcast.send_calls == 1);
    CHECK(out.zero_event_handler.command_queue_broadcast.entries_copied == 1);
    CHECK(out.zero_event_handler.command_body_entered == 1);
    CHECK(out.zero_event_handler.helper517340_calls == 1);
    CHECK(zero_busy == 1u && zero_deferred == 0u);
    CHECK(zero_field54df40 == 0u && zero_command_code == 9u);
    CHECK(zero_field647488 == 0u && (zero_field71508c&0x20u) != 0u);
    CHECK(zero_field61b250 == 0u && zero_field61b258 == 0u);
    CHECK(out.redraw_calls == 1);
    focus_in.zero_event_handler = 0;

    test_put_s16(cars[1], 0x24, 2);
    test_put_s16(cars[1], 0x24, 2);
    cars[1][0x26] = 0x9c;
    test_put_s16(cars[6], 0x06, 0x8d);
    test_put_s16(cars[7], 0x06, 0x8e);
    test_put_s16(cars[8], 0x06, 0x8f);
    cars[6][0x21] = 0x91;
    cars[7][0x21] = 0x92;
    cars[8][0x21] = 0x93;
    positive_timer.flags_66e508 = &positive_timer_flags;
    positive_timer.field_66d3b8 = &positive_field66d3b8;
    positive_timer.field_638cf4 = &positive_field638cf4;
    positive_timer.redraw_callback_695f00 = 0x1234u;
    positive_notice.network_mode = 1;
    positive_message.network_mode = 1;
    positive_message.network_secondary = 1;
    positive_message.network_slot_bytes = positive_slots;
    positive_message.network_slot_byte_count = 3;
    positive_message.session_kind = 2;
    positive_message.flags_66e508 = 0x1234;
    positive_message.field_718758_initial = 0x55;
    positive_message.field_718758_before_send = 0x55;
    positive_message.cars = &cars[0][0];
    positive_message.car_count = GPM2_RACE_CAR_COUNT;
    positive_in.queue = positive_queue;
    positive_in.queue_capacity = 4;
    positive_in.count_byte = &car_index_queue_count;
    positive_in.cars = &cars[0][0];
    positive_in.car_count = GPM2_RACE_CAR_COUNT;
    positive_in.freeze_word = 1;
    positive_in.network_mode = 1;
    positive_in.timer_stop = &positive_timer;
    positive_in.notice = &positive_notice;
    positive_in.message = &positive_message;
    focus_in.positive_branch = &positive_in;
    focus_in.positive_branch_out = &positive_out;

    memset(&out, 0, sizeof(out));
    memset(&positive_out, 0, sizeof(positive_out));
    car_index_queue_count = 2;
    CHECK(gpm2_race_frame_focus_ordered_tick(cars, 3, 4, &frame_in,
                                             &focus_in, &rng, &out) == 1);
    CHECK(out.helper_4816f0_result == 2);
    CHECK(out.positive_branch_calls == 1 && out.positive_branch_result == 1);
    CHECK(out.helper_528050_calls == 0 && out.redraw_calls == 0);
    CHECK(positive_out.initial_count == 2 && positive_out.branch_entered == 1);
    CHECK(positive_out.timer_stop_result == 1 && positive_field66d3b8 == 0);
    CHECK(positive_timer_flags == 0 && positive_field638cf4 == 1);
    CHECK(positive_out.second_count == 2 && positive_out.queued_car_index == 1);
    CHECK(positive_out.player_index == 2 && positive_out.duplicate_seen == 0);
    CHECK(positive_out.notice_result == 1 && positive_out.notice.payload[1] == 2);
    CHECK(positive_out.message_result == 1 && positive_out.message.message_id == 2);
    CHECK(positive_out.message.payload[6] == 0x9c && positive_out.message.payload[7] == 1);
    CHECK(positive_out.message.payload[10] == 0x8d && positive_out.message.payload[15] == 0x93);
    CHECK(positive_out.message.send_calls == 1 && positive_out.seen_write_index == 1);
    CHECK(positive_out.queue_process_calls == 0 && car_index_queue_count == 2);

    memset(&out, 0, sizeof(out));
    memset(&positive_out, 0, sizeof(positive_out));
    positive_in.network_mode = 0;
    CHECK(gpm2_race_frame_focus_ordered_tick(cars, 3, 4, &frame_in,
                                             &focus_in, &rng, &out) == 1);
    CHECK(out.positive_branch_calls == 1 && out.positive_branch_result == 1);
    CHECK(positive_out.timer_stop_result == 1);
    CHECK(positive_out.notice_calls == 0 && positive_out.message_calls == 0);
    CHECK(positive_out.queue_process_calls == 1 && positive_out.queue_process_result == 1);
    CHECK(positive_out.queue_process.helper_5131c0_args[0] == 2);
    CHECK(positive_out.queue_process.helper_5131c0_args[1] == 0x9c);
    CHECK(car_index_queue_count == 1 && positive_queue[0] == 3);
}

static void test_wave41_session_minute_weather_tail(void) {
    uint16_t tick;
    uint16_t de62;
    uint16_t minute;
    uint8_t d1cc;
    uint8_t current;
    uint8_t target;
    uint8_t weather_minute;
    uint32_t mirror;
    gpm2_race_session_minute_weather_tail_in_t in;
    gpm2_race_session_minute_weather_tail_out_t out;
    gpm2_rng_t rng;
    gpm2_rng_t replay;

    tick = 550;
    de62 = 7;
    minute = 4;
    d1cc = 2;
    current = 0;
    target = 2;
    weather_minute = 0;
    mirror = 99;
    memset(&in, 0, sizeof(in));
    memset(&out, 0, sizeof(out));
    in.tick_counter = &tick;
    in.de62_word = &de62;
    in.minute_counter = &minute;
    in.session_kind = 5;
    in.network_mode = 1;
    in.network_secondary = 0;
    in.network_flags = 0;
    in.d1cc = &d1cc;
    in.current_weather = &current;
    in.target_weather = &target;
    in.weather_minute_counter = &weather_minute;
    in.weather_volatility = 1;
    in.weather_mirror = &mirror;
    gpm2_msvc_srand(&rng, 3334u);

    CHECK(gpm2_race_session_minute_weather_tail(&in, &rng, &out) == 1);
    CHECK(out.periodic_helper_calls == 1);
    CHECK(out.minute_rollovers == 0 && out.backup_calls == 0);
    CHECK(out.weather_drift_steps == 0 && out.weather_change_attempts == 0);
    CHECK(tick == 550 && minute == 4 && de62 == 7);

    tick = 600;
    memset(&out, 0, sizeof(out));
    gpm2_msvc_srand(&rng, 3334u);
    CHECK(gpm2_race_session_minute_weather_tail(&in, &rng, &out) == 1);
    CHECK(out.periodic_helper_calls == 1);
    CHECK(out.minute_rollovers == 1);
    CHECK(out.backup_calls == 1 && out.d1cc_clears == 1);
    CHECK(out.weather_drift_steps == 1);
    CHECK(out.refresh_helper_calls == 2);
    CHECK(out.action066_calls == 2);
    CHECK(out.action066[0].send_calls == 1);
    CHECK(out.action066[0].sends[0].first_arg == 0x89);
    CHECK(out.action066[0].sends[0].message_id == 0xfd);
    CHECK(out.action066[0].sends[0].payload_size == 0x10);
    CHECK(out.action066[0].payload[1] == 0x66);
    CHECK(out.action066[0].payload[2] == 2 && out.action066[0].payload[3] == 1);
    CHECK(out.action066[1].payload[2] == 3 && out.action066[1].payload[3] == 1);
    CHECK(out.weather_change_attempts == 1 && out.weather_changes == 1);
    CHECK(out.weather_mirror_writes == 1 && mirror == 3);
    CHECK(out.region_helper_calls == 1);
    CHECK(out.message47_count == 1 && out.message47_codes[0] == 1);
    CHECK(tick == 0 && minute == 5 && de62 == 0 && d1cc == 0);
    CHECK(current == 1 && target == 3 && weather_minute == 0);

    tick = 600;
    de62 = 7;
    minute = 0;
    d1cc = 0;
    current = 2;
    target = 2;
    weather_minute = 0;
    mirror = 99;
    in.network_mode = 0;
    memset(&out, 0, sizeof(out));
    gpm2_msvc_srand(&rng, 2u);
    gpm2_msvc_srand(&replay, 2u);
    CHECK(gpm2_race_session_minute_weather_tail(&in, &rng, &out) == 1);
    (void)gpm2_msvc_rand(&replay);
    (void)gpm2_msvc_rand(&replay);
    CHECK(rng.seed == replay.seed);
    CHECK(out.backup_calls == 0 && out.weather_drift_steps == 0);
    CHECK(out.weather_change_attempts == 1 && out.weather_changes == 0);
    CHECK(out.action066_calls == 0 && out.refresh_helper_calls == 0);
    CHECK(out.weather_mirror_writes == 0 && mirror == 99);
    CHECK(out.region_helper_calls == 0 && out.message47_count == 0);
    CHECK(target == 2 && weather_minute == 0);

    tick = 600;
    minute = 4;
    d1cc = 0;
    current = 3;
    target = 1;
    weather_minute = 0;
    in.network_mode = 0;
    in.network_secondary = 0;
    in.weather_volatility = 2;
    memset(&out, 0, sizeof(out));
    CHECK(gpm2_race_session_minute_weather_tail(&in, &rng, &out) == 1);
    CHECK(out.weather_drift_steps == 1);
    CHECK(out.message47_count == 0);
    CHECK(current == 2 && target == 1);

    tick = 600;
    minute = 0;
    current = 0;
    target = 4;
    weather_minute = 0;
    in.weather_volatility = 1;
    memset(&out, 0, sizeof(out));
    gpm2_msvc_srand(&rng, 3334u);
    CHECK(gpm2_race_session_minute_weather_tail(&in, &rng, &out) == 1);
    CHECK(out.weather_changes == 1 && target == 1);
    CHECK(out.message47_count == 1 && out.message47_codes[0] == 2);

    tick = 600;
    minute = 0;
    current = 4;
    target = 2;
    weather_minute = 0;
    memset(&out, 0, sizeof(out));
    gpm2_msvc_srand(&rng, 3334u);
    CHECK(gpm2_race_session_minute_weather_tail(&in, &rng, &out) == 1);
    CHECK(out.weather_changes == 1 && target == 3);
    CHECK(out.message47_count == 1 && out.message47_codes[0] == 4);

    tick = 600;
    minute = 0;
    current = 3;
    target = 2;
    weather_minute = 0;
    memset(&out, 0, sizeof(out));
    gpm2_msvc_srand(&rng, 3334u);
    CHECK(gpm2_race_session_minute_weather_tail(&in, &rng, &out) == 1);
    CHECK(out.weather_changes == 1 && target == 3);
    CHECK(out.message47_count == 1 && out.message47_codes[0] == 3);

    tick = 600;
    minute = 4;
    d1cc = 2;
    current = 0;
    target = 2;
    weather_minute = 0;
    in.network_mode = 1;
    in.network_secondary = 1;
    memset(&out, 0, sizeof(out));
    CHECK(gpm2_race_session_minute_weather_tail(&in, &rng, &out) == 1);
    CHECK(out.minute_rollovers == 1 && out.d1cc_clears == 1);
    CHECK(out.backup_calls == 0);
    CHECK(out.weather_drift_steps == 0 && out.weather_change_attempts == 0);
    CHECK(out.action066_calls == 0 && out.refresh_helper_calls == 0);
    CHECK(current == 0 && target == 2 && weather_minute == 0);

    tick = 600;
    minute = 4;
    d1cc = 0;
    current = 3;
    target = 4;
    weather_minute = 0;
    in.network_mode = 0;
    in.network_secondary = 0;
    in.weather_volatility = 2;
    memset(&out, 0, sizeof(out));
    CHECK(gpm2_race_session_minute_weather_tail(&in, &rng, &out) == 1);
    CHECK(out.weather_drift_steps == 1);
    CHECK(out.message47_count == 1 && out.message47_codes[0] == 5);
    CHECK(out.refresh_helper_calls == 1);
    CHECK(out.weather_change_attempts == 0);
    CHECK(current == 4 && target == 4 && weather_minute == 1);
}

static void test_wave41_frame_focus_weather_integration(void) {
    enum { UI_RECORD_STRIDE = 21850, UI_RECORD_COUNT = 7 };
    static uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t ui_records[UI_RECORD_STRIDE * UI_RECORD_COUNT];
    gpm2_track_geometry_row_t track_rows[20];
    int16_t order[3] = {1, 0, 2};
    uint8_t visited[GPM2_RACE_CAR_COUNT];
    gpm2_race_frame_tick_in_t frame_in;
    gpm2_race_focus_marker_state_t marker;
    gpm2_race_focus_marker_in_t marker_in;
    gpm2_race_focus_marker_window_in_t window_in;
    gpm2_race_frame_focus_in_t focus_in;
    gpm2_race_session_minute_weather_tail_in_t tail_in;
    gpm2_race_frame_focus_out_t out;
    gpm2_rng_t rng;
    uint32_t one = 1;
    uint16_t tick = 600;
    uint16_t de62 = 7;
    uint16_t minute = 4;
    uint8_t d1cc = 0;
    uint8_t current = 0;
    uint8_t target = 1;
    uint8_t weather_minute = 0;
    uint32_t mirror = 99;
    int32_t index;

    memset(cars, 0, sizeof(cars));
    memset(ui_records, 0, sizeof(ui_records));
    memset(track_rows, 0, sizeof(track_rows));
    memset(visited, 0, sizeof(visited));
    memset(&frame_in, 0, sizeof(frame_in));
    memset(&marker, 0, sizeof(marker));
    memset(&marker_in, 0, sizeof(marker_in));
    memset(&window_in, 0, sizeof(window_in));
    memset(&focus_in, 0, sizeof(focus_in));
    memset(&tail_in, 0, sizeof(tail_in));
    memset(&out, 0, sizeof(out));

    for (index = 0; index < 20; index++) {
        track_rows[index].x = (int16_t)(100 + index);
        track_rows[index].y = (int16_t)(200 + index);
    }
    track_rows[6].x = 200;
    track_rows[6].y = 100;
    memcpy(ui_records + UI_RECORD_STRIDE * 2, &one, sizeof(one));
    memcpy(ui_records + UI_RECORD_STRIDE * 2 + 4, &one, sizeof(one));
    memcpy(ui_records + UI_RECORD_STRIDE * 2 + 8, &one, sizeof(one));

    test_put_s16(cars[0], 0x06, 0x83);
    test_put_s16(cars[1], 0x06, 0x83);
    test_put_s16(cars[1], 0x04, 12);
    test_put_s16(cars[2], 0x06, 0x87);

    frame_in.order_words = order;
    frame_in.visited_bytes = visited;
    marker_in.track_rows = track_rows;
    marker_in.track_row_count = 20;
    window_in.window_index = 5;
    window_in.ui_records = ui_records;
    window_in.ui_record_count = UI_RECORD_COUNT;
    window_in.ui_record_index = 2;
    window_in.freeze_word = 1;
    window_in.session_kind = 4;
    window_in.marker_in = &marker_in;

    tail_in.tick_counter = &tick;
    tail_in.de62_word = &de62;
    tail_in.minute_counter = &minute;
    tail_in.session_kind = 4;
    tail_in.network_mode = 0;
    tail_in.network_secondary = 0;
    tail_in.network_flags = 0;
    tail_in.d1cc = &d1cc;
    tail_in.current_weather = &current;
    tail_in.target_weather = &target;
    tail_in.weather_minute_counter = &weather_minute;
    tail_in.weather_volatility = 2;
    tail_in.weather_mirror = &mirror;

    focus_in.focus_car_index = 1;
    focus_in.marker = &marker;
    focus_in.window_in = &window_in;
    focus_in.helper_4816f0_result = 0;
    focus_in.helper_528050_result = 0;
    focus_in.field_67d9d6 = 0;
    focus_in.session_tail = &tail_in;
    gpm2_msvc_srand(&rng, 1u);

    CHECK(gpm2_race_frame_focus_ordered_tick(cars, 3, 4, &frame_in,
                                             &focus_in, &rng, &out) == 1);
    CHECK(out.session_tail_calls == 1);
    CHECK(out.session_tail.periodic_helper_calls == 1);
    CHECK(out.session_tail.minute_rollovers == 1);
    CHECK(out.session_tail.weather_drift_steps == 1);
    CHECK(out.session_tail.refresh_helper_calls == 1);
    CHECK(out.session_tail.action066_calls == 0);
    CHECK(out.session_tail.weather_change_attempts == 0);
    CHECK(out.redraw_calls == 1 && out.redraw_result == 1);
    CHECK(tick == 0 && minute == 5 && de62 == 0);
    CHECK(current == 1 && target == 1 && weather_minute == 1);
    CHECK(mirror == 99);
}

static void test_wave17_action_forward_gate(void) {
    enum { stride=0x606 };
    uint8_t cars[stride];
    gpm2_race_action_forward_in_t in;
    gpm2_race_action_forward_out_t out;

    memset(cars,0,sizeof(cars));
    memset(&in, 0, sizeof(in));
    in.network_mode = 2;
    in.freeze_word = 0;
    in.session_kind = 5;
    in.network_flags = 0;
    CHECK(gpm2_race_action_forward(1, 7, 0x70, 0x82, 0x17, &in, &out) == 1);
    CHECK(out.inner_calls == 1);
    CHECK(out.args[0] == 1 && out.args[1] == 7 && out.args[2] == 0x70);
    CHECK(out.args[3] == 0x82 && out.args[4] == 0x17);
    CHECK(out.message.send_calls == 1 && out.message.sends[0].message_id == 0xfd);
    CHECK(out.message.payload[0] == 7 && out.message.payload[1] == 0x70);
    CHECK(out.message.payload[2] == 0x82 && out.message.payload[3] == 0x17);

    cars[0x16] = 9;
    in.car_records = cars;
    in.car_count = 1;
    memset(&out,0,sizeof(out));
    CHECK(gpm2_race_action_forward(1, 0, 4, 99, 88, &in, &out) == 1);
    CHECK(out.message.send_calls == 1 && out.message.sends[0].message_id == 0xfc);
    CHECK(out.message.payload_size == 0x18 && out.message.payload[2] == 9);
    in.car_records = 0;
    in.car_count = 0;

    in.session_kind = 4;
    CHECK(gpm2_race_action_forward(-1, 2, 3, 4, 5, &in, &out) == 0);
    CHECK(out.inner_calls == 0);
    in.freeze_word = -1;
    CHECK(gpm2_race_action_forward(-1, 2, 3, 4, 5, &in, &out) == 1);
    CHECK(out.args[0] == -1 && out.args[4] == 5);
    CHECK(out.message.send_calls == 1 && out.message.sends[0].message_id == 0xfc);

    in.freeze_word = 0;
    in.session_kind = 5;
    in.network_flags = 8;
    CHECK(gpm2_race_action_forward(1, 2, 3, 4, 5, &in, &out) == 0);
    CHECK(out.inner_calls == 0);
    in.network_flags = 0;
    in.network_mode = 0;
    CHECK(gpm2_race_action_forward(1, 2, 3, 4, 5, &in, &out) == 0);
    CHECK(out.inner_calls == 0);
}

static void test_wave18_key_one_icon_cycle(void) {
    uint8_t cycle;
    uint32_t control_flag;
    gpm2_race_key_one_icon_cycle_in_t in;
    gpm2_race_key_one_icon_cycle_out_t out;

    memset(&in,0,sizeof(in));
    cycle=0;
    control_flag=0;
    in.window_state_result=0;
    CHECK(gpm2_race_key_one_icon_cycle(&cycle,&control_flag,&in,&out)==1);
    CHECK(control_flag==1 && out.window_lookup_calls==1);
    CHECK(out.icon_calls==1 && out.icon_code==0x27 && out.icon_second_arg==0);
    CHECK(cycle==1 && out.next_cycle_index==1);

    cycle=2;
    in.window_state_result=1;
    CHECK(gpm2_race_key_one_icon_cycle(&cycle,&control_flag,&in,&out)==1);
    CHECK(out.icon_code==0x2d && cycle==3);

    cycle=3;
    in.window_state_result=0;
    CHECK(gpm2_race_key_one_icon_cycle(&cycle,&control_flag,&in,&out)==1);
    CHECK(out.icon_code==0x2a && cycle==0 && out.next_cycle_index==0);

    cycle=255;
    CHECK(gpm2_race_key_one_icon_cycle(&cycle,&control_flag,&in,&out)==1);
    CHECK(out.icon_code==0x2a && cycle==0);
}

static void test_wave18_control_strip_redraw(void) {
    uint8_t records[16 * 64];
    uint32_t deferred;
    gpm2_race_control_strip_redraw_in_t in;
    gpm2_race_control_strip_redraw_out_t out;
    int32_t i;

    memset(records,0,sizeof(records));
    memset(&in,0,sizeof(in));
    for (i=2; i<=7; i++) {
        test_put_u32(records,i*64,(uint32_t)(100+i));
        test_put_u32(records,i*64+4,(uint32_t)(200+i));
    }
    records[3*64+0x38]=1;
    in.freeze_word=1;
    in.network_mode=1;
    in.network_secondary=0;
    in.network_flags=0x110;
    in.control_records=records;
    in.control_record_count=16;
    for (i=0; i<6; i++) {
        in.lookup_results[i]=i+2;
    }
    in.activation_results[0]=1;
    in.activation_results[1]=1;
    in.activation_results[2]=1;
    in.activation_results[3]=0;

    deferred=0;
    CHECK(gpm2_race_control_strip_redraw(0x55aa,1,&deferred,&in,&out)==1);
    CHECK(out.lookup_calls==6);
    CHECK(out.lookup_ids[0]==0x0b && out.lookup_ids[1]==0x0a);
    CHECK(out.lookup_ids[2]==0x0c && out.lookup_ids[3]==0x1b);
    CHECK(out.lookup_ids[4]==0x10 && out.lookup_ids[5]==0x1d);
    CHECK(out.activation_calls==3);
    CHECK(out.activation_ids[0]==3 && out.activation_ids[1]==6 && out.activation_ids[2]==1);
    CHECK(out.draw_calls==5 && out.repaint_calls==5);
    CHECK(out.draws[0].control_id==0x0b && out.draws[0].record_index==2);
    CHECK(out.draws[0].cell_index==0x0c && out.draws[0].x==102 && out.draws[0].y==202);
    CHECK(out.draws[0].width==30 && out.draws[0].height==28);
    CHECK(out.draws[0].sprite_base==0x651b80 && out.draws[0].repaint==1);
    CHECK(out.draws[1].control_id==0x0c && out.draws[1].cell_index==0x0e);
    CHECK(out.draws[2].control_id==0x1b && out.draws[2].cell_index==0x2f);
    CHECK(out.draws[3].control_id==0x10 && out.draws[3].cell_index==0x10);
    CHECK(out.draws[4].control_id==0x1d && out.draws[4].cell_index==0x25);
    CHECK(out.final_network_suppressed==0 && deferred==0);

    in.network_secondary=1;
    CHECK(gpm2_race_control_strip_redraw(0,0,&deferred,&in,&out)==1);
    CHECK(out.lookup_calls==6 && out.draw_calls==4);
    CHECK(out.repaint_calls==0 && out.final_network_suppressed==1);
    CHECK(out.draws[3].control_id==0x10);

    in.network_secondary=0;
    in.freeze_word=0;
    CHECK(gpm2_race_control_strip_redraw(0,1,&deferred,&in,&out)==0);
    CHECK(out.lookup_calls==0 && out.draw_calls==0 && deferred==0);

    in.freeze_word=1;
    in.busy_dword=1;
    CHECK(gpm2_race_control_strip_redraw(0,1,&deferred,&in,&out)==0);
    CHECK(out.lookup_calls==0 && out.deferred_writes==1 && deferred==1);
}

static void test_wave19_ui_record_restore(void) {
    enum { stride=21850 };
    uint8_t records[2 * stride];
    gpm2_ui_state_t state;
    int32_t base=stride;
    int32_t i;

    memset(records,0,sizeof(records));
    memset(&state,0,sizeof(state));
    test_put_u32(records,base+0x000c,0x11111111u);
    test_put_u32(records,base+0x5542,0x22222222u);
    test_put_u32(records,base+0x5546,0x33333333u);
    test_put_u32(records,base+0x554a,0x44444444u);
    test_put_u32(records,base+0x0018,0x55555555u);
    test_put_u32(records,base+0x001c,0x66666666u);
    test_put_u32(records,base+0x0020,0x77777777u);
    test_put_u32(records,base+0x0024,0x88888888u);
    test_put_u32(records,base+0x0028,0x99999999u);
    test_put_u32(records,base+0x002c,0xaaaaaaaau);
    test_put_u32(records,base+0x0030,0xbbbbbbbbu);
    test_put_u32(records,base+0x0034,0xccccccccu);
    test_put_u32(records,base+0x0038,39u);
    test_put_u32(records,base+0x003c,7u);
    test_put_u32(records,base+0x0044,0xddddddddu);
    test_put_u32(records,base+0x0048,0xeeeeeeeeu);
    test_put_u32(records,base+0x004c,0x12345678u);
    test_put_u32(records,base+0x0050,0x23456789u);
    test_put_u32(records,base+0x0054,0x3456789au);
    test_put_u32(records,base+0x0058,0x456789abu);
    test_put_u32(records,base+0x552a,0x56789abcu);
    for (i=0; i<0x2f80; i++) {
        records[base+0x5c+i]=(uint8_t)(i*7+3);
    }
    for (i=0; i<0x32; i++) {
        records[base+0x2fdc+i]=(uint8_t)(0xc0+i);
    }
    for (i=0; i<0x251c; i++) {
        records[base+0x300e+i]=(uint8_t)(i*5+1);
    }

    CHECK(gpm2_ui_record_restore(1,records,2,&state)==1);
    CHECK(state.window_index==1);
    CHECK(state.field_713d40==0x11111111u);
    CHECK(state.wing_framebuffer==0x22222222u);
    CHECK(state.wing_memory_context==0x33333333u);
    CHECK(state.background_buffer==0x44444444u);
    CHECK(state.field_6909fc==0x55555555u);
    CHECK(state.field_6b741c==0x66666666u);
    CHECK(state.field_695f00==0x77777777u);
    CHECK(state.screen_callback==0x88888888u);
    CHECK(state.field_695f08==0x99999999u);
    CHECK(state.field_6be6f0==0xaaaaaaaau);
    CHECK(state.field_6be6f4==0xbbbbbbbbu);
    CHECK(state.field_6be6f8==0xccccccccu);
    CHECK(state.control_count==39u && state.focused_control==7u);
    CHECK(state.field_690a00==0xddddddddu);
    CHECK(state.input_state==0xeeeeeeeeu);
    CHECK(state.field_695f10==0x12345678u);
    CHECK(state.field_695f18==0x23456789u);
    CHECK(state.field_690a08==0x3456789au);
    CHECK(state.field_695ef0==0x456789abu);
    CHECK(state.field_692f6c==0x56789abcu);
    CHECK(memcmp(state.control_records,records+base+0x5c,0x2f80)==0);
    CHECK(memcmp(state.table_692f30,records+base+0x2fdc,0x32)==0);
    CHECK(memcmp(state.control_text,records+base+0x300e,0x251c)==0);

    memset(&state,0,sizeof(state));
    CHECK(gpm2_ui_record_restore(2,records,2,&state)==-1);
    CHECK(state.window_index==0);
}

static void test_wave20_ui_record_capture(void) {
    enum { stride=21850 };
    uint8_t records[2 * stride];
    gpm2_ui_state_t state;
    int32_t base=stride;
    int32_t i;

    memset(records,0,sizeof(records));
    memset(&state,0,sizeof(state));
    state.zero_field_6e932c=0x01010101u;
    state.zero_wing_framebuffer=0x02020202u;
    state.zero_wing_memory_context=0x03030303u;
    state.zero_background_buffer=0x04040404u;
    state.wing_framebuffer=0x22222222u;
    state.wing_memory_context=0x33333333u;
    state.background_buffer=0x44444444u;
    state.field_6909fc=0x55555555u;
    state.field_6b741c=0x66666666u;
    state.field_695f00=0x77777777u;
    state.screen_callback=0x88888888u;
    state.field_695f08=0x99999999u;
    state.field_6be6f0=0xaaaaaaaau;
    state.field_6be6f4=0xbbbbbbbbu;
    state.field_6be6f8=0xccccccccu;
    state.control_count=39u;
    state.focused_control=7u;
    state.field_717610=0x13572468u;
    state.field_690a00=0xddddddddu;
    state.input_state=0xeeeeeeeeu;
    state.field_695f10=0x12345678u;
    state.field_695f18=0x23456789u;
    state.field_690a08=0x3456789au;
    state.field_695ef0=0x456789abu;
    state.field_692f6c=0x56789abcu;
    state.field_6e8ef0=(int8_t)-2;
    for (i=0; i<0x2f80; i++) {
        state.control_records[i]=(uint8_t)(i*7+3);
    }
    for (i=0; i<0x32; i++) {
        state.table_692f30[i]=(uint8_t)(0xc0+i);
    }
    for (i=0; i<0x251c; i++) {
        state.control_text[i]=(uint8_t)(i*5+1);
    }

    CHECK(gpm2_ui_record_capture(1,0xfeedfaceu,records,2,&state)==1);
    CHECK(test_u32_at(records,base+0x0008)==1u);
    CHECK(test_u32_at(records,base+0x000c)==0xfeedfaceu);
    CHECK(test_u32_at(records,base+0x5542)==0x22222222u);
    CHECK(test_u32_at(records,base+0x5546)==0x33333333u);
    CHECK(test_u32_at(records,base+0x554a)==0x44444444u);
    CHECK(test_u32_at(records,base+0x0018)==0x55555555u);
    CHECK(test_u32_at(records,base+0x001c)==0x66666666u);
    CHECK(test_u32_at(records,base+0x0020)==0x77777777u);
    CHECK(test_u32_at(records,base+0x0024)==0x88888888u);
    CHECK(test_u32_at(records,base+0x0028)==0x99999999u);
    CHECK(test_u32_at(records,base+0x002c)==0xaaaaaaaau);
    CHECK(test_u32_at(records,base+0x0030)==0xbbbbbbbbu);
    CHECK(test_u32_at(records,base+0x0034)==0xccccccccu);
    CHECK(test_u32_at(records,base+0x0038)==39u);
    CHECK(test_u32_at(records,base+0x003c)==7u);
    CHECK(test_u32_at(records,base+0x0040)==0x13572468u);
    CHECK(test_u32_at(records,base+0x0044)==0xddddddddu);
    CHECK(test_u32_at(records,base+0x0048)==0xeeeeeeeeu);
    CHECK(test_u32_at(records,base+0x004c)==0x12345678u);
    CHECK(test_u32_at(records,base+0x0050)==0x23456789u);
    CHECK(test_u32_at(records,base+0x0054)==0x3456789au);
    CHECK(test_u32_at(records,base+0x0058)==0x456789abu);
    CHECK(test_u32_at(records,base+0x552a)==0x56789abcu);
    CHECK(test_u32_at(records,base+0x553e)==0xfffffffeu);
    CHECK(memcmp(records+base+0x5c,state.control_records,0x2f80)==0);
    CHECK(memcmp(records+base+0x2fdc,state.table_692f30,0x32)==0);
    CHECK(memcmp(records+base+0x300e,state.control_text,0x251c)==0);

    memset(records,0,stride);
    CHECK(gpm2_ui_record_capture(0,0xdeadbeefu,records,2,&state)==1);
    CHECK(test_u32_at(records,0x0008)==1u);
    CHECK(test_u32_at(records,0x000c)==0x01010101u);
    CHECK(test_u32_at(records,0x5542)==0x02020202u);
    CHECK(test_u32_at(records,0x5546)==0x03030303u);
    CHECK(test_u32_at(records,0x554a)==0x04040404u);

    test_put_u32(records,stride,0x5a5a5a5au);
    CHECK(gpm2_ui_record_capture(2,0xdeadbeefu,records,2,&state)==-1);
    CHECK(test_u32_at(records,stride)==0x5a5a5a5au);
}

static void test_wave21_root_record_capture(void) {
    enum { stride=21850 };
    uint8_t records[stride];
    gpm2_ui_state_t state;
    memset(records,0x5a,sizeof(records));
    memset(&state,0,sizeof(state));
    state.zero_field_6e932c=0x11223344u;
    state.wing_framebuffer=0x22222222u;
    CHECK(gpm2_ui_root_record_capture(records,1,&state)==1);
    CHECK(test_u32_at(records,0)==0xffffffffu);
    CHECK(test_u32_at(records,4)==0u);
    CHECK(test_u32_at(records,0x10)==0u);
    CHECK(test_u32_at(records,0x14)==0u);
    CHECK(test_u32_at(records,8)==1u);
    CHECK(test_u32_at(records,0x0c)==0x11223344u);
    memset(records,0x5a,16);
    CHECK(gpm2_ui_root_record_capture(records,0,&state)==-1);
    CHECK(test_u32_at(records,0)==0x5a5a5a5au);
}

static void test_wave22_record_group_update(void) {
    enum { stride=21850 };
    uint8_t records[7*stride];
    gpm2_ui_state_t state;
    uint32_t hidden[6];
    memset(records,0,sizeof(records)); memset(&state,0,sizeof(state)); memset(hidden,0,sizeof(hidden));
    state.window_index=5; state.zero_field_6e932c=0x11223344u; state.field_713d40=0x11223344u;
    test_put_u32(records,stride+8,1u); test_put_u32(records,stride+0xc,0x101u);
    test_put_u32(records,3*stride+8,1u); test_put_u32(records,3*stride+0xc,0x303u);
    test_put_u32(records,4*stride+8,1u);
    CHECK(gpm2_ui_record_group_update(records,7,&state,hidden)==1);
    CHECK(state.field_71b324==5);
    CHECK(hidden[0]==0x101u && hidden[1]==0u && hidden[2]==0x303u);
    CHECK(hidden[3]==0u && hidden[4]==0u && hidden[5]==0u);
    CHECK(test_u32_at(records,0xc)==0x11223344u);
    state.field_713d40=0; memset(records,0,sizeof(records)); memset(hidden,0,sizeof(hidden));
    CHECK(gpm2_ui_record_group_update(records,7,&state,hidden)==1);
    CHECK(test_u32_at(records,0xc)==0u && hidden[5]==0u);
    CHECK(gpm2_ui_record_group_update(records,1,&state,hidden)==-1);
}

static void test_wave23_record_hide_window(void) {
    enum { stride=21850 };
    uint8_t records[2*stride];
    uint32_t handle=0;
    memset(records,0,sizeof(records));
    test_put_u32(records,stride+8,1u);
    test_put_u32(records,stride+0xc,0xabcdu);
    CHECK(gpm2_ui_record_hide_window(1,records,2,&handle)==1 && handle==0xabcdu);
    handle=0; test_put_u32(records,stride+8,0u);
    CHECK(gpm2_ui_record_hide_window(1,records,2,&handle)==0 && handle==0u);
    test_put_u32(records,stride+8,1u); test_put_u32(records,stride+0xc,0u);
    CHECK(gpm2_ui_record_hide_window(1,records,2,&handle)==0 && handle==0u);
    CHECK(gpm2_ui_record_hide_window(-1,records,2,&handle)==0 && handle==0u);
    CHECK(gpm2_ui_record_hide_window(2,records,2,&handle)==-1);
}

static void test_wave25_window_activate(void) {
    enum { stride=21850 };
    uint8_t records[2*stride];
    gpm2_ui_state_t state;
    uint32_t beep=99; int32_t result=0;
    memset(records,0,sizeof(records)); memset(&state,0,sizeof(state));
    state.window_index=4; state.field_713d40=0x1111u; state.wing_memory_context=0x2222u;
    state.wing_framebuffer=0x3333u; state.background_buffer=0x4444u;
    test_put_u32(records,stride+0xc,0xaaaa0001u); test_put_u32(records,stride+0x5546,0xaaaa0002u);
    test_put_u32(records,stride+0x5542,0xaaaa0003u); test_put_u32(records,stride+0x554a,0xaaaa0004u);
    CHECK(gpm2_ui_window_activate(1,records,2,&state,&beep,&result)==1);
    CHECK(result==1 && beep==0u && state.window_stack_depth==1u);
    CHECK(state.window_stack_field_713d40[0]==0x1111u && state.window_stack_wing_memory[0]==0x2222u);
    CHECK(state.window_stack_wing_framebuffer[0]==0x3333u && state.window_stack_background[0]==0x4444u);
    CHECK(state.window_stack_window_index[0]==4);
    CHECK(state.window_index==1 && state.field_713d40==0xaaaa0001u);
    CHECK(state.wing_memory_context==0xaaaa0002u && state.wing_framebuffer==0xaaaa0003u);
    CHECK(state.background_buffer==0xaaaa0004u);
    beep=99; CHECK(gpm2_ui_window_activate(-1,records,2,&state,&beep,&result)==1);
    CHECK(result==-1 && beep==0u && state.window_stack_depth==1u);
    state.window_stack_depth=10; CHECK(gpm2_ui_window_activate(1,records,2,&state,&beep,&result)==1);
    CHECK(result==-1 && beep==0x10u && state.window_stack_depth==10u);
    state.window_stack_depth=9;
    CHECK(gpm2_ui_window_activate(2,records,2,&state,&beep,&result)==-1);
}

static void test_wave26_window_close(void) {
    enum { stride=21850 };
    uint8_t records[3*stride];
    gpm2_ui_state_t state;
    int32_t beep,focus,result;
    gpm2_ui_window_focus_events_t focus_events;
    memset(records,0,sizeof(records)); memset(&state,0,sizeof(state));
    state.window_index=5; state.window_stack_depth=1;
    state.window_stack_window_index[0]=2; state.window_stack_background[0]=0x4444u;
    test_put_u32(records,8,1u); test_put_u32(records,0xc,0x9001u);
    test_put_u32(records,2*stride+0xc,0xaaaa0001u);
    test_put_u32(records,2*stride+0x5546,0xaaaa0002u);
    test_put_u32(records,2*stride+0x5542,0xaaaa0003u);
    test_put_u32(records,2*stride+0x554a,0xaaaa0004u);
    beep=-2; focus=0;
    CHECK(gpm2_ui_window_close(records,3,&state,1u,&beep,&focus,&focus_events,&result)==1);
    CHECK(result==2 && beep==-1 && focus==0 && state.window_stack_depth==0u);
    CHECK(state.window_index==2 && state.field_713d40==0xaaaa0001u);
    CHECK(state.wing_memory_context==0xaaaa0002u && state.wing_framebuffer==0xaaaa0003u);
    CHECK(state.background_buffer==0xaaaa0004u);
    state.window_stack_depth=1; state.window_index=5; beep=-2; focus=0;
    CHECK(gpm2_ui_window_close(records,3,&state,0u,&beep,&focus,&focus_events,&result)==1);
    CHECK(result==0 && beep==-1 && focus==1 && state.window_index==0);
    CHECK(focus_events.bring_to_top_calls==1u && focus_events.bring_to_top_hwnd==0x9001u);
    CHECK(focus_events.set_active_calls==1u && focus_events.set_active_hwnd==0x9001u);
    state.window_stack_depth=1; state.window_stack_background[0]=0; beep=-2;
    CHECK(gpm2_ui_window_close(records,3,&state,1u,&beep,&focus,&focus_events,&result)==1);
    CHECK(beep==0 && state.window_stack_depth==0u);
    state.window_stack_depth=0; beep=-2;
    CHECK(gpm2_ui_window_close(records,3,&state,1u,&beep,&focus,&focus_events,&result)==1);
    CHECK(beep==0x30 && result==state.window_index);
}

static void test_wave27_record_focus_window(void) {
    enum { stride=21850 };
    uint8_t records[2*stride];
    gpm2_ui_state_t state;
    gpm2_ui_window_focus_events_t events;
    memset(records,0,sizeof(records)); memset(&state,0,sizeof(state)); memset(&events,0,sizeof(events));
    test_put_u32(records,stride+8,1u); test_put_u32(records,stride+0xc,0xabcdu);
    test_put_u32(records,stride+0x5546,0xaaaa0002u);
    state.field_715000=0x7777u; state.field_6e5710=1u; state.field_6973d4=0x5555u;
    CHECK(gpm2_ui_record_focus_window(1,records,2,&state,&events)==1);
    CHECK(events.set_window_long_calls==1u && events.set_window_long_hwnd==0x7777u);
    CHECK(events.set_window_long_index==0xfffffffcu && events.set_window_long_value==0x5555u);
    CHECK(events.send_message_calls==1u && events.send_message_hwnd==0x7777u);
    CHECK(events.send_message_message==0x112u && events.send_message_wparam==0xf060u);
    CHECK(events.bring_to_top_calls==1u && events.bring_to_top_hwnd==0xabcdu);
    CHECK(events.set_active_calls==1u && events.set_active_hwnd==0xabcdu);
    CHECK(state.field_715000==0u && state.wing_memory_context==0xaaaa0002u && state.window_index==1);
    memset(&events,0xff,sizeof(events)); test_put_u32(records,stride+8,0u);
    CHECK(gpm2_ui_record_focus_window(1,records,2,&state,&events)==0);
    CHECK(events.set_window_long_calls==0u && events.bring_to_top_calls==0u);
    CHECK(gpm2_ui_record_focus_window(2,records,2,&state,&events)==-1);
}

static void test_wave30_record_window_cycle(void) {
    enum { stride=21850 };
    uint8_t records[2*stride];
    gpm2_ui_state_t state;
    gpm2_ui_client_update_input_t client_input;
    gpm2_ui_client_update_events_t client_events;
    int32_t activation_result=99,draw_calls=99,close_calls=99;
    memset(records,0,sizeof(records)); memset(&state,0,sizeof(state));
    client_input.rect_left=10; client_input.rect_top=20; client_input.rect_right=110; client_input.rect_bottom=70;
    client_input.callback_present=0u; memset(&client_events,0,sizeof(client_events));
    state.window_index=0; state.field_713d40=0x1111u; state.wing_memory_context=0x2222u;
    state.wing_framebuffer=0x3333u; state.background_buffer=0x4444u;
    /* The close helper restores record zero after popping the stack, so the
       realistic prior state must also be present in that saved record. */
    test_put_u32(records,0xc,0x1111u); test_put_u32(records,0x5546,0x2222u);
    test_put_u32(records,0x5542,0x3333u); test_put_u32(records,0x554a,0x4444u);
    test_put_u32(records,stride+8,1u); test_put_u32(records,stride+0xc,0xabcdu);
    test_put_u32(records,stride+0x5546,0xaaaa0002u);
    test_put_u32(records,stride+0x5542,0xaaaa0003u);
    test_put_u32(records,stride+0x554a,0xaaaa0004u);
    CHECK(gpm2_ui_record_window_cycle(1,records,2,&state,1u,&client_input,
          &activation_result,&draw_calls,&client_events,&close_calls)==1);
    CHECK(activation_result==1 && draw_calls==1 && close_calls==1);
    CHECK(client_events.get_client_rect_calls==1u && client_events.region_helper_calls==1u);
    CHECK(client_events.region_args[0]==1 && client_events.region_args[3]==100 && client_events.region_args[4]==50);
    CHECK(state.window_stack_depth==0u && state.window_index==0);
    CHECK(state.field_713d40==0x1111u && state.wing_memory_context==0x2222u);
    CHECK(state.wing_framebuffer==0x3333u && state.background_buffer==0x4444u);
    activation_result=draw_calls=close_calls=99;
    test_put_u32(records,stride+8,0u);
    CHECK(gpm2_ui_record_window_cycle(1,records,2,&state,1u,&client_input,
          &activation_result,&draw_calls,&client_events,&close_calls)==0);
    CHECK(activation_result==0 && draw_calls==0 && close_calls==0);
    test_put_u32(records,stride+8,1u);
    state.window_stack_depth=10;
    CHECK(gpm2_ui_record_window_cycle(1,records,2,&state,1u,&client_input,
          &activation_result,&draw_calls,&client_events,&close_calls)==1);
    CHECK(activation_result==-1 && draw_calls==1 && close_calls==0);
    state.window_stack_depth=0;
    CHECK(gpm2_ui_record_window_cycle(-1,records,2,&state,1u,&client_input,
          &activation_result,&draw_calls,&client_events,&close_calls)==0);
    CHECK(gpm2_ui_record_window_cycle(2,records,2,&state,1u,&client_input,
          &activation_result,&draw_calls,&client_events,&close_calls)==-1);
}

static void test_wave42_record_window_cycle_forwarder(void) {
    enum { stride=21850 };
    uint8_t records[2*stride];
    gpm2_ui_state_t state;
    gpm2_ui_client_update_input_t client_input;
    gpm2_ui_client_update_events_t client_events;
    int32_t activation_result=99,draw_calls=99,close_calls=99;
    memset(records,0,sizeof(records)); memset(&state,0,sizeof(state)); memset(&client_events,0,sizeof(client_events));
    client_input.rect_left=10; client_input.rect_top=20; client_input.rect_right=110; client_input.rect_bottom=70;
    client_input.callback_present=0u;
    state.window_index=0; state.field_713d40=0x1111u; state.wing_memory_context=0x2222u;
    state.wing_framebuffer=0x3333u; state.background_buffer=0x4444u;
    test_put_u32(records,0xc,0x1111u); test_put_u32(records,0x5546,0x2222u);
    test_put_u32(records,0x5542,0x3333u); test_put_u32(records,0x554a,0x4444u);
    test_put_u32(records,stride+8,1u); test_put_u32(records,stride+0xc,0xabcdu);
    test_put_u32(records,stride+0x5546,0xaaaa0002u);
    test_put_u32(records,stride+0x5542,0xaaaa0003u);
    test_put_u32(records,stride+0x554a,0xaaaa0004u);
    CHECK(gpm2_ui_record_window_cycle_forward(1,records,2,&state,1u,&client_input,
          &activation_result,&draw_calls,&client_events,&close_calls)==1);
    CHECK(activation_result==1 && draw_calls==1 && close_calls==1);
    CHECK(client_events.get_client_rect_calls==1u && client_events.region_helper_calls==1u);
    CHECK(client_events.region_args[0]==1 && client_events.region_args[3]==100 && client_events.region_args[4]==50);
    CHECK(state.window_stack_depth==0u && state.window_index==0);
    CHECK(gpm2_ui_record_window_cycle_forward(-1,records,2,&state,1u,&client_input,
          &activation_result,&draw_calls,&client_events,&close_calls)==0);
    CHECK(gpm2_ui_record_window_cycle_forward(2,records,2,&state,1u,&client_input,
          &activation_result,&draw_calls,&client_events,&close_calls)==-1);
}

static void test_wave31_record_window_cycle_group(void) {
    enum { stride=21850 };
    uint8_t records[7*stride];
    gpm2_ui_state_t state;
    gpm2_ui_window_cycle_group_events_t events;
    gpm2_ui_client_update_input_t client_input;
    int32_t index;
    memset(records,0,sizeof(records)); memset(&state,0,sizeof(state)); memset(&events,0xff,sizeof(events));
    client_input.rect_left=0; client_input.rect_top=0; client_input.rect_right=640; client_input.rect_bottom=480;
    client_input.callback_present=0u;
    state.window_index=0; state.field_713d40=0x1111u; state.wing_memory_context=0x2222u;
    state.wing_framebuffer=0x3333u; state.background_buffer=0x4444u;
    test_put_u32(records,0xc,0x1111u); test_put_u32(records,0x5546,0x2222u);
    test_put_u32(records,0x5542,0x3333u); test_put_u32(records,0x554a,0x4444u);
    for(index=1;index<7;index++) {
        test_put_u32(records,index*stride+8,1u);
        test_put_u32(records,index*stride+0xc,(uint32_t)(0xabc0u+index));
    }
    test_put_u32(records,4*stride+8,0u);
    CHECK(gpm2_ui_record_window_cycle_group(records,7,&state,1u,&client_input,&events)==1);
    CHECK(events.draw_count==5u);
    CHECK(events.draw_order[0]==1 && events.draw_order[1]==2 && events.draw_order[2]==3);
    CHECK(events.draw_order[3]==5 && events.draw_order[4]==6);
    CHECK(events.activation_results[0]==1 && events.activation_results[3]==0 && events.activation_results[5]==6);
    CHECK(events.draw_calls[0]==1 && events.draw_calls[3]==0 && events.close_calls[0]==1 && events.close_calls[3]==0);
    CHECK(state.window_stack_depth==0u && state.window_index==0);
    CHECK(gpm2_ui_record_window_cycle_group(records,6,&state,1u,&client_input,&events)==-1);
}

static void test_wave32_record_one_title_update(void) {
    enum { stride=21850 };
    uint8_t records[7*stride];
    gpm2_ui_window_title_events_t events;
    memset(records,0,sizeof(records)); memset(&events,0,sizeof(events));
    test_put_u32(records,2*stride+0,1u);
    test_put_u32(records,2*stride+8,1u);
    test_put_u32(records,2*stride+0xc,0xabcdu);
    CHECK(gpm2_ui_record_one_title_update("controlled title",records,7,&events)==1);
    CHECK(events.formatter_calls==1u && events.set_window_text_calls==1u);
    CHECK(events.set_window_text_hwnd==0xabcdu);
    CHECK(strcmp(events.set_window_text_text,"controlled title")==0);
    memset(&events,0,sizeof(events));
    test_put_u32(records,2*stride+0,9u);
    CHECK(gpm2_ui_record_one_title_update("missing",records,7,&events)==1);
    CHECK(events.formatter_calls==1u && events.set_window_text_calls==0u);
    CHECK(gpm2_ui_record_one_title_update("x",records,6,&events)==-1);
}

static void test_wave33_window_batch_update(void) {
    enum { stride=21850 };
    uint8_t records[7*stride];
    gpm2_ui_state_t state;
    gpm2_ui_window_batch_events_t events;
    gpm2_ui_client_update_input_t client_input;
    int32_t index;
    memset(records,0,sizeof(records)); memset(&state,0,sizeof(state)); memset(&events,0,sizeof(events));
    client_input.rect_left=0; client_input.rect_top=0; client_input.rect_right=640; client_input.rect_bottom=480;
    client_input.callback_present=0u;
    state.window_index=0; state.field_713d40=0x1111u; state.wing_memory_context=0x2222u;
    state.wing_framebuffer=0x3333u; state.background_buffer=0x4444u;
    test_put_u32(records,0xc,0x1111u); test_put_u32(records,0x5546,0x2222u);
    test_put_u32(records,0x5542,0x3333u); test_put_u32(records,0x554a,0x4444u);
    for(index=1;index<7;index++) {
        test_put_u32(records,index*stride+8,1u);
        test_put_u32(records,index*stride+0xc,(uint32_t)(0xabc0u+index));
    }
    test_put_u32(records,2*stride+0,1u);
    CHECK(gpm2_ui_window_batch_update("batch title",records,7,&state,1u,&client_input,&events)==1);
    CHECK(events.title_events.formatter_calls==1u && events.title_events.set_window_text_calls==1u);
    CHECK(events.title_events.set_window_text_hwnd==0xabc2u);
    CHECK(events.cycle_events.draw_count==6u && events.cycle_events.draw_order[0]==1 && events.cycle_events.draw_order[5]==6);
    CHECK(events.restore_result==1);
    CHECK(state.window_stack_depth==0u && state.window_index==0);
    CHECK(state.field_713d40==0x1111u && state.wing_memory_context==0x2222u);
    CHECK(gpm2_ui_window_batch_update("x",records,6,&state,1u,&client_input,&events)==-1);
}

static void test_wave34_current_record_client_update(void) {
    enum { stride=21850 };
    uint8_t records[7*stride];
    gpm2_ui_state_t state;
    gpm2_ui_client_update_events_t events;
    memset(records,0,sizeof(records)); memset(&state,0,sizeof(state)); memset(&events,0,sizeof(events));
    state.window_index=1; state.field_713d40=0xabcdu; state.field_695f00=0x1111u;
    CHECK(gpm2_ui_current_record_client_update(records,7,&state,
          10,20,110,70,0u,&events)==1);
    CHECK(events.get_client_rect_calls==1u && events.get_client_rect_hwnd==0xabcdu);
    CHECK(events.region_helper_calls==1u && events.region_args[0]==1);
    CHECK(events.region_args[3]==100 && events.region_args[4]==50 && events.region_args[5]==0);
    CHECK(events.callback_calls==0u && events.helper_44ead0_calls==0u);
    memset(&events,0,sizeof(events)); records[1*stride+0x14]=1u;
    CHECK(gpm2_ui_current_record_client_update(records,7,&state,
          10,20,110,70,1u,&events)==1);
    CHECK(events.callback_calls==1u && events.region_helper_calls==0u);
    memset(&events,0,sizeof(events)); records[1*stride+0x14]=9u;
    CHECK(gpm2_ui_current_record_client_update(records,7,&state,
          10,20,110,70,1u,&events)==1);
    CHECK(events.callback_calls==1u && events.region_helper_calls==1u);
    memset(&events,0,sizeof(events)); records[1*stride+0x14]=0xfu;
    CHECK(gpm2_ui_current_record_client_update(records,7,&state,
          10,20,110,70,1u,&events)==1);
    CHECK(events.helper_44ead0_calls==1u && events.callback_calls==0u && events.region_helper_calls==0u);
    CHECK(events.screen_refresh_events.redraw_callback_calls==1u && events.screen_refresh_events.region_helper_calls==1u);
    CHECK(gpm2_ui_current_record_client_update(records,1,&state,
          10,20,110,70,1u,&events)==-1);
}

static void test_wave36_screen_refresh(void) {
    gpm2_ui_state_t state;
    gpm2_ui_screen_refresh_events_t events;
    memset(&state,0,sizeof(state)); memset(&events,0,sizeof(events));
    state.field_695f00=0x1111u; state.field_690a04=1u; state.control_count=3u;
    state.field_6b741c=0x2222u; state.field_717608=99u;
    CHECK(gpm2_ui_screen_refresh(0u,&state,&events)==1);
    CHECK(events.redraw_callback_calls==1u && events.helper451140_calls==1u);
    CHECK(events.control_redraw_calls==3u && events.control_redraw_first==0 && events.control_redraw_last==2);
    CHECK(events.helper4079d0_calls==1u && events.post_callback_calls==1u);
    CHECK(events.region_helper_calls==1u && events.region_args[0]==0 && events.region_args[1]==0);
    CHECK(events.region_args[2]==640 && events.region_args[3]==459);
    CHECK(state.field_717608==0u);
    memset(&events,0,sizeof(events)); state.field_717608=88u;
    CHECK(gpm2_ui_screen_refresh(4u,&state,&events)==1);
    CHECK(events.region_helper_calls==0u && state.field_717608==0u);
    memset(&events,0,sizeof(events)); state.control_count=0u; state.field_690a04=0u; state.field_6b741c=0u;
    CHECK(gpm2_ui_screen_refresh(0u,&state,&events)==1);
    CHECK(events.control_redraw_calls==0u && events.helper451140_calls==0u && events.post_callback_calls==0u);
    state.field_695f00=0u;
    CHECK(gpm2_ui_screen_refresh(0u,&state,&events)==-1);
}

static void test_wave37_screen_refresh_entry(void) {
    gpm2_ui_state_t state;
    gpm2_ui_screen_refresh_events_t events;
    memset(&state,0,sizeof(state)); memset(&events,0,sizeof(events));
    state.field_695f00=0x1111u; state.control_count=0u;
    CHECK(gpm2_ui_screen_refresh_entry(4u,&state,&events)==1);
    CHECK(events.redraw_callback_calls==1u && events.region_helper_calls==0u);
    memset(&events,0,sizeof(events));
    CHECK(gpm2_ui_screen_refresh_entry(0u,&state,&events)==1);
    CHECK(events.redraw_callback_calls==1u && events.region_helper_calls==1u);
}

static void test_wave38_action_message(void) {
    enum { stride=0x606 };
    uint8_t cars[2*stride];
    uint8_t table[2*14];
    gpm2_race_action_message_in_t in;
    gpm2_race_action_message_out_t out;
    memset(cars,0,sizeof(cars)); memset(table,0,sizeof(table));
    memset(&in,0,sizeof(in)); memset(&out,0,sizeof(out));
    in.car_records=cars; in.car_count=2; in.action107_table=table; in.action107_entry_count=2;
    cars[stride+0x16]=7u;
    test_put_s16(cars+stride,0x6e,-2); test_put_s16(cars+stride,0x70,300); test_put_s16(cars+stride,0x72,400);
    CHECK(gpm2_race_action_message(0,1,4,99,88,&in,&out)==1);
    CHECK(out.send_calls==1 && out.sends[0].first_arg==0x33 && out.sends[0].message_id==0xfc);
    CHECK(out.payload_size==0x18 && out.sends[0].payload_size==0x18);
    CHECK(out.payload[0]==1 && out.payload[1]==4 && out.payload[2]==7);
    CHECK(out.payload[3]==-2 && out.payload[4]==300 && out.payload[5]==400);
    memset(&out,0,sizeof(out)); in.network_value=0u;
    cars[stride+0x5e]=1u; cars[stride+0x5f]=2u; cars[stride+0x60]=3u; cars[stride+0x61]=4u;
    CHECK(gpm2_race_action_message(1,1,11,99,88,&in,&out)==1);
    CHECK(out.sends[0].first_arg==0x89 && out.payload[2]==1 && out.payload[3]==2);
    CHECK(out.payload[4]==3 && out.payload[5]==4 && out.payload_size==0x18);
    memset(&out,0,sizeof(out));
    cars[stride+0x7e]=0xfeu; cars[stride+0x21]=9u; cars[stride+0x511]=2u; cars[stride+0x519+6]=0xfau;
    CHECK(gpm2_race_action_message(1,1,105,99,88,&in,&out)==1);
    CHECK(out.payload_size==0x14 && out.payload[2]==-2 && out.payload[3]==9 && out.payload[4]==-6);
    memset(&out,0,sizeof(out));
    test_put_s16(cars+stride,0x80,2); cars[stride+0x19c]=55u; cars[stride+0x84]=56u;
    test_put_s16(cars+stride,4,-100);
    CHECK(gpm2_race_action_message(1,1,106,99,88,&in,&out)==1);
    CHECK(out.payload[2]==2 && out.payload[3]==55 && out.payload[4]==56 && out.payload[5]==-100);
    memset(&out,0,sizeof(out));
    test_put_s16(cars+stride,0x0c,77);
    test_put_s16(table,14,11); test_put_s16(table,16,12); test_put_s16(table,18,13);
    CHECK(gpm2_race_action_message(1,1,107,99,88,&in,&out)==1);
    CHECK(out.payload[2]==77 && out.payload[3]==11 && out.payload[4]==12 && out.payload[5]==13);
    memset(&out,0,sizeof(out)); in.network_value=0x1234u;
    CHECK(gpm2_race_action_message(1,1,12,99,88,&in,&out)==1);
    CHECK(out.payload_size==0x10 && out.payload[2]==99 && out.payload[3]==0x1234);
    CHECK(out.send_calls==1 && out.sends[0].message_id==0xfc);
    memset(&out,0,sizeof(out)); in.network_value=0u;
    CHECK(gpm2_race_action_message(1,1,200,99,88,&in,&out)==1);
    CHECK(out.send_calls==2 && out.sends[0].message_id==0xfe && out.sends[1].message_id==0xfd);
    memset(&out,0,sizeof(out));
    CHECK(gpm2_race_action_message(1,1,101,99,88,&in,&out)==1);
    CHECK(out.send_calls==1 && out.sends[0].message_id==0xfd);
    CHECK(gpm2_race_action_message(1,2,4,99,88,&in,&out)==-1);
}

static void test_wave29_record_lookup_validation(void) {
    enum { stride=21850 };
    uint8_t records[7*stride];
    memset(records,0,sizeof(records));
    test_put_u32(records,2*stride+0,0x7788u);
    test_put_u32(records,2*stride+8,1u);
    test_put_u32(records,2*stride+0xc,0xabcdu);
    test_put_u32(records,5*stride+0,0x7788u);
    CHECK(gpm2_ui_record_index_from_id(0x7788u,records,7)==2);
    CHECK(gpm2_ui_record_index_from_id(0x7799u,records,7)==-1);
    CHECK(gpm2_ui_record_index_from_id(0x7788u,records,6)==-2);
    CHECK(gpm2_ui_record_index_active(2,records,7)==1);
    CHECK(gpm2_ui_record_index_active(5,records,7)==0);
    CHECK(gpm2_ui_record_index_active(-1,records,7)==0);
    CHECK(gpm2_ui_record_index_active(7,records,7)==0);
    CHECK(gpm2_ui_record_id_active(0x7788u,records,7)==1);
    CHECK(gpm2_ui_record_id_active(0x7799u,records,7)==0);
    CHECK(gpm2_ui_record_id_active(0x7788u,records,6)==-1);
}

static void test_wave133_directplay_send_retry(void) {
 uint8_t payload[4]={9,0,0,0};gpm2_network_directplay_send_in_t in;gpm2_network_directplay_send_out_t out;int32_t r;
 memset(&in,0,sizeof(in));in.dplay_71eaa4=0xabc;in.send_results[0]=-1;in.send_results[1]=0;in.send_result_count=2;
 r=gpm2_network_directplay_send(1,2,3,payload,0x40,&in,&out);CHECK(r==0);
 CHECK(out.send_calls==2&&out.send_args[0][0]==0xabc&&out.send_args[0][1]==1&&out.send_args[0][5]==0x40);
 CHECK(out.sleep_calls==1&&out.sleep_milliseconds[0]==200&&out.diagnostic_calls==1&&out.attempts_remaining==8);
 payload[0]=3;memset(&out,0,sizeof(out));memset(&in,0,sizeof(in));
 CHECK(gpm2_network_directplay_send(1,2,3,payload,0x40,&in,&out)==(int32_t)0x80004006u);
 CHECK(out.send_calls==0&&out.diagnostic_calls==1&&out.status_initial==(int32_t)0x80004006u);
 memset(&out,0,sizeof(out));memset(&in,0,sizeof(in));in.dplay_71eaa4=0xabc;in.send_results[0]=-1;in.send_results[1]=-1;in.send_result_count=2;
 r=gpm2_network_directplay_send(1,2,3,payload,0x40,&in,&out);CHECK(r==0);CHECK(out.send_calls==3);CHECK(out.sleep_calls==2);CHECK(out.diagnostic_calls==3);
 CHECK(gpm2_network_directplay_send(1,2,3,0,0x40,&in,&out)==-1);
}

static void test_wave151_network_system_message_send(void) {
 uint8_t message[2]={0x34,0x12},netpayload[1],queue[160],copy[160];uint32_t reentry=0,state=0,limit=0;gpm2_network_send_in_t net;gpm2_network_system_message_in_t in;gpm2_network_system_message_out_t out;
 memset(netpayload,0,sizeof(netpayload));memset(queue,0,sizeof(queue));memset(copy,0,sizeof(copy));memset(&net,0,sizeof(net));net.mode_57b2ee=2;net.player_count_57b2ea=3;net.own_player_57b2e6=0;net.reentry_71b9e0=&reentry;net.send_state_55dc00=&state;net.payload=netpayload;net.player_id_count=3;net.player_ids[0]=100;net.player_ids[1]=200;net.player_ids[2]=300;net.limit_55d548=&limit;net.queue_55d530=queue;net.queue_capacity=sizeof(queue);net.type3copy_56c6b0=copy;net.type3copy_capacity=sizeof(copy);net.callback_57b2f6=1;net.directplay.dplay_71eaa4=1;
 memset(&in,0,sizeof(in));in.message_6dc7e0=message;in.network_send=&net;
 CHECK(gpm2_network_system_message_fa(&in,&out)==1);
 CHECK(out.network_send_calls==1&&out.type==0xfa&&out.priority==0&&out.target==0xfd&&out.flags==0&&out.payload_size==2);
 CHECK(out.network_reconstructed==1&&out.network.remote_send_calls==2);
 CHECK(gpm2_network_system_message_fb(&in,&out)==1&&out.type==0xfb);
}

static void test_wave171_network_message_worker_callback(void) {
 gpm2_network_message_worker_callback_in_t in;gpm2_network_message_worker_callback_out_t out;memset(&in,0,sizeof(in));in.close.network_mode_57b2ee=1;in.close.thread_71b9f4=0x99;in.close.close_result=1;
 CHECK(gpm2_network_message_worker_callback(1,2,3,4,&in,&out)==1);CHECK(out.close_reconstructed==1&&out.close.thread_after==0&&out.pending_after==1);
 CHECK(out.helper_533c90_calls==1&&out.helper_533c90_arg==1&&out.cursor_override_calls==1&&out.cursor_override_arg==0x7f02&&out.state_flag_set_calls==1);
 in.mode_byte_6e8ef0=0xa;in.value_6be6f0=0x51e690;CHECK(gpm2_network_message_worker_callback(1,2,3,4,&in,&out)==1);CHECK(out.helper_533c90_calls==0&&out.cursor_override_calls==0&&out.state_flag_set_calls==0);
}

static void test_wave202_network_game_state_reset(void) {
 uint8_t recs[2*0x606];gpm2_network_game_state_reset_in_t in;gpm2_network_game_state_reset_out_t out;memset(recs,1,sizeof(recs));memset(&in,0,sizeof(in));in.state_66dc37=5;in.state_copy_66d188=0x1234;in.records_638ba8=recs;in.record_capacity=sizeof(recs);in.record_count_66d26a=1;
 CHECK(gpm2_network_game_state_reset(1,&in,&out)==1);CHECK(out.worker_close_calls==1&&out.helper_50b040_calls==1&&out.mode_value==0&&out.ui_flag_661137==1&&out.helper_51f7a0_calls==0&&out.helper_487f10_calls==1&&out.record_clear_calls==0&&out.final_helper_calls==1);
 memset(recs,1,sizeof(recs));memset(&in,0,sizeof(in));in.state_66dc37=1;in.records_638ba8=recs;in.record_capacity=sizeof(recs);in.record_count_66d26a=2;CHECK(gpm2_network_game_state_reset(0,&in,&out)==1);CHECK(out.mode_value==3&&out.network_helper_calls==1&&out.record_clear_calls==2&&recs[0x16]==0&&recs[0x606+0x16]==0&&out.state1_reset==1);
 memset(&in,0,sizeof(in));in.state_66dc37=4;in.flags_6b4756=0x14;CHECK(gpm2_network_game_state_reset(0,&in,&out)==1);CHECK(out.special_transition==1&&out.state_after==4&&out.flag_67d9c6==1&&out.helper_5191d0_calls==1);
}

static void test_wave203_small_state_forwarders(void) {
 gpm2_small_state_forwarders_out_t out;CHECK(gpm2_ui_helper40b0a0_forward_a(&out)==1&&out.helper_calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_ui_helper40b0a0_forward_b(&out)==1&&out.helper_calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_state_flag_715084_clear(&out)==1&&out.flag_after==0);
}

static void test_wave204_compiled_out_noop_helpers(void) {
 gpm2_compiled_out_noop_out_t out;memset(&out,0,sizeof(out));CHECK(gpm2_noop_407550(&out)==1&&out.calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_409c40(&out)==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_410f40(&out)==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_4127a0(&out)==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_4148b0(&out)==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_430ce0(&out)==1);
}

static void test_wave205_compiled_out_noop_helpers(void) {
 gpm2_compiled_out_noop_out_t out;memset(&out,0,sizeof(out));CHECK(gpm2_noop_431870(&out)==1&&out.calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_43bc70(&out)==1&&out.calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_4a1430(&out)==1&&out.calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_4a1440(&out)==1&&out.calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_4a1840(&out)==1&&out.calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_4b3600(&out)==1&&out.calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_4b3610(&out)==1&&out.calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_4b3640(&out)==1&&out.calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_4b3650(&out)==1&&out.calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_4b3660(&out)==1&&out.calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_4b3ba0(&out)==1&&out.calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_4ccce0(&out)==1&&out.calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_4ee6c0(&out)==1&&out.calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_4f8620(&out)==1&&out.calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_4fbcb0(&out)==1&&out.calls==1);
}

static void test_wave206_compiled_out_noop_helpers(void) {
 gpm2_compiled_out_noop_out_t out;memset(&out,0,sizeof(out));CHECK(gpm2_noop_536cd0(&out)==1&&out.calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_noop_537950(&out)==1&&out.calls==1);
}

static void test_wave207_small_forwarders(void) {
 gpm2_small_state_forwarders_out_t out;memset(&out,0,sizeof(out));CHECK(gpm2_forward_4757b0(&out)==1&&out.helper_calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_forward_4d71a0(&out)==1&&out.helper_calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_forward_4e8400(&out)==1&&out.helper_calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_forward_4eea60(&out)==1&&out.helper_calls==1);
}

static void test_wave208_small_forwarders(void) {
 gpm2_small_state_forwarders_out_t out;memset(&out,0,sizeof(out));CHECK(gpm2_forward_4ef280(&out)==1&&out.helper_calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_forward_4ef350(&out)==1&&out.helper_calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_forward_50c5f0(&out)==1&&out.helper_calls==1);memset(&out,0,sizeof(out));CHECK(gpm2_forward_514a40(&out)==1&&out.helper_calls==1);
}

static void test_wave209_ui_small_wrappers(void) {
 gpm2_ui_small_wrappers_out_t out;memset(&out,0,sizeof(out));CHECK(gpm2_ui_itoa_decimal(123,&out)==1&&out.itoa_calls==1&&out.itoa_value==123&&out.itoa_radix==10&&out.itoa_buffer==0x6dbc60);
 memset(&out,0,sizeof(out));CHECK(gpm2_ui_main_window_show3(0x111,&out)==1&&out.show_calls==1&&out.show_args[0]==0x111&&out.show_args[1]==3);
 memset(&out,0,sizeof(out));CHECK(gpm2_ui_helper407700_one(5,6,&out)==1&&out.helper407700_calls==1&&out.helper407700_args[0]==5&&out.helper407700_args[1]==6&&out.helper407700_args[2]==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_ui_helper407700_zero(5,6,&out)==1&&out.helper407700_args[2]==0);
 memset(&out,0,sizeof(out));CHECK(gpm2_ui_helper4077d0_zero(5,6,&out)==1&&out.helper4077d0_calls==1&&out.helper4077d0_args[2]==0);
 memset(&out,0,sizeof(out));CHECK(gpm2_ui_helper4077d0_one(5,6,&out)==1&&out.helper4077d0_args[2]==1);
}

static void test_wave210_lookup_and_helper_wrappers(void) {
 uint8_t table[32];gpm2_lookup_wrapper_in_t in;gpm2_lookup_wrapper_out_t out;memset(table,0,sizeof(table));table[8]=0xfe;table[9]=0xff;memset(&in,0,sizeof(in));in.table=table;in.table_capacity=sizeof(table);in.counter_715ca4=4;
 CHECK(gpm2_ui_helper40fae0_table(7,&out)==1&&out.helper40fae0_calls==1&&out.helper40fae0_args[0]==0x715a38&&out.helper40fae0_args[1]==7);
 CHECK(gpm2_lookup_word_71615a(4,&in,&out)==-2&&out.lookup_index==4);
 CHECK(gpm2_lookup_word_7161fa(4,&in,&out)==-2&&out.lookup_index==4);
 memset(&out,0,sizeof(out));CHECK(gpm2_helper42a090_counter_increment(&in,&out)==1&&out.helper42a090_calls==1&&out.counter_after==5);
 memset(&out,0,sizeof(out));CHECK(gpm2_helper443f50_one(&out)==1&&out.helper443f50_calls==1&&out.helper443f50_arg==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_helper443f50_zero(&out)==1&&out.helper443f50_arg==0);
}

static void test_wave211_more_small_wrappers(void) {
 gpm2_more_small_wrappers_out_t out;memset(&out,0,sizeof(out));CHECK(gpm2_ui_main_window_show6(0x111,&out)==1&&out.show_args[0]==0x111&&out.show_args[1]==6);
 memset(&out,0,sizeof(out));CHECK(gpm2_local_constant5(&out)==1&&out.local_value==5);
 memset(&out,0,sizeof(out));CHECK(gpm2_large_stack_noop(&out)==1&&out.calls==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_helper44eaf0_forward(9,&out)==1&&out.helper44eaf0_arg==9);
 memset(&out,0,sizeof(out));CHECK(gpm2_helper4508f0_type21_enable(&out)==1&&out.helper4508f0_args[0]==0x15&&out.helper4508f0_args[1]==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_helper4508f0_type21_disable(&out)==1&&out.helper4508f0_args[1]==0);
 memset(&out,0,sizeof(out));CHECK(gpm2_helper4508f0_zero_or_flag(&out)==1&&out.flags_after==1&&out.helper4508f0_args[0]==0&&out.helper4508f0_args[1]==0);
 memset(&out,0,sizeof(out));CHECK(gpm2_helper406e20_zero(&out)==1&&out.helper406e20_arg==0);
}

static void test_wave212_stateful_small_wrappers(void) {
 gpm2_stateful_small_wrappers_in_t in;gpm2_stateful_small_wrappers_out_t out;memset(&in,0,sizeof(in));
 memset(&out,0,sizeof(out));CHECK(gpm2_word645d02_clear_helper40b0a0(&out)==1&&out.word645d02==0&&out.helper40b0a0_calls==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_byte6909da_set_helper462e80(7,&out)==1&&out.byte6909da==7&&out.helper462e80_calls==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_helper40b0a0_forward_475710(&out)==1&&out.helper40b0a0_calls==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_cleanup475730_476b50(&out)==1&&out.word645d02==0&&out.helper475730_calls==1&&out.helper476b50_calls==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_helper481270_one(&out)==1&&out.helper481270_arg==1);
 in.flag_638cf4=1;memset(&out,0,sizeof(out));CHECK(gpm2_helper4875c0_if_flag(&in,&out)==1&&out.helper4875c0_calls==1);in.flag_638cf4=0;memset(&out,0,sizeof(out));CHECK(gpm2_helper4875c0_if_flag(&in,&out)==1&&out.helper4875c0_calls==0);
 memset(&out,0,sizeof(out));CHECK(gpm2_state69c994_one_helper4a3e80(&out)==1&&out.state69c994==1&&out.helper4a3e80_calls==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_close_helper4a3e30(&out)==1&&out.network_close_calls==1&&out.helper4a3e30_calls==1);
}

static void test_wave213_media_and_compare_wrappers(void) {
 uint8_t a[8],b[8];gpm2_media_wrapper_in_t in;gpm2_media_wrapper_out_t out;memset(a,0,sizeof(a));memset(b,0,sizeof(b));test_put_u32(a,4,20);test_put_u32(b,4,7);memset(&in,0,sizeof(in));in.wave_handle_61b238=0x123;
 memset(&out,0,sizeof(out));CHECK(gpm2_chdir_game_data(&out)==1&&out.chdir_calls==1&&out.chdir_path==0x6dd3f0);
 memset(&out,0,sizeof(out));CHECK(gpm2_sound_play_flags3(0x456,&out)==1&&out.sound_args[0]==0x456&&out.sound_args[1]==3);
 memset(&out,0,sizeof(out));CHECK(gpm2_sound_stop_flags3(&out)==1&&out.sound_args[0]==0&&out.sound_args[1]==3);
 memset(&out,0,sizeof(out));CHECK(gpm2_waveout_close(&in,&out)==1&&out.wave_close_calls==1&&out.wave_handle==0x123);
 memset(&out,0,sizeof(out));CHECK(gpm2_dword4_difference(a,b,&out)==13);
 memset(&out,0,sizeof(out));CHECK(gpm2_helper40b0a0_forward_4d7160(&out)==1&&out.helper40b0a0_calls==1);
}

static void test_wave222_network_mode_small_helpers(void) {
 gpm2_network_mode_misc_in_t in;gpm2_network_mode_misc_out_t out;memset(&in,0,sizeof(in));in.args[0]=1;in.args[1]=15;in.args[2]=3;in.args[3]=4;CHECK(gpm2_network_dialog_misc_proc(&in,&out)==1&&out.pre_text_calls==2&&out.forward_calls==1&&out.forward_args[1]==15);
 memset(&in,0,sizeof(in));in.mode_57b2ee=1;in.own_player_57b2e6=0;in.current_67db2b=3;in.word_66e508=0;in.argument=9;CHECK(gpm2_network_mode_byte_update(&in,&out)==1&&out.network_type==0x88&&out.network_size==4&&out.stored_67db2b==9);in.word_66e508=8;CHECK(gpm2_network_mode_byte_update(&in,&out)==1&&out.network_send_calls==0);
 memset(&in,0,sizeof(in));CHECK(gpm2_network_mode12_enter(&in,&out)==1&&out.word_645d02==0&&out.state_69c994==12&&out.word_66d40a==1&&out.word_61b262==4&&out.helper5191d0==1);
 memset(&in,0,sizeof(in));CHECK(gpm2_network_mode_two_calls(&in,&out)==1&&out.helper480420==1&&out.helper4875a0==1);
 memset(&in,0,sizeof(in));in.argument=5;in.helper50bb50_result=7;in.helper4a1f20_result=0x12345;CHECK(gpm2_network_mode_state_calculate(&in,&out)==1&&out.helper50bb50_args[0]==5&&out.helper50bb50_args[1]==2&&out.result_69c998==7&&out.word_67db2c==7&&out.state_69c994==5&&out.word_638cf0==5&&out.helper4a1f20_args[0]==7&&out.helper4a1f20_args[1]==5&&out.word_645d00==0x2345);
 memset(&in,0,sizeof(in));in.byte_66dc37=2;CHECK(gpm2_network_mode_counter_step(&in,&out)==1&&out.helper4f4b30==1&&out.byte_66dc37==3&&out.reset50add0==1&&out.register50bf00==0);in.byte_66dc37=5;CHECK(gpm2_network_mode_counter_step(&in,&out)==1&&out.byte_66dc37==6&&out.reset50add0==0&&out.register50bf00==1);
 memset(&in,0,sizeof(in));CHECK(gpm2_network_mode_register_callback(&in,&out)==1&&out.register_args[0]==0x50bf20&&out.register_args[1]==0);
}

static void test_wave223_network_mode_rotation(void) {
 gpm2_network_mode_rotation_in_t in;gpm2_network_mode_rotation_out_t out;memset(&in,0,sizeof(in));in.argument=4;in.start=0;in.helper4a1f20_results[0]=1;in.helper4a1f20_results[1]=2;in.helper4a1f20_results[2]=3;in.table_byte=7;in.initial_word_645d00=0x55;CHECK(gpm2_network_mode_candidate_scan(&in,&out)==0);CHECK(out.helper4a1f20_calls==1&&out.candidate_args[0]==0&&out.candidate_args[1]==4&&out.word_645d00==0x55);
 memset(&in,0,sizeof(in));in.argument=4;in.start=0;in.helper4a1f20_results[0]=-1;in.helper4a1f20_results[1]=-1;in.helper4a1f20_results[2]=-1;in.initial_word_645d00=0x55;CHECK(gpm2_network_mode_candidate_scan(&in,&out)==0&&out.helper4a1f20_calls==3&&out.word_645d00==0x55);
 memset(&in,0,sizeof(in));in.argument=4;in.start=2;in.scan_results[0]=0;in.scan_results[1]=1;in.scan_results[2]=2;CHECK(gpm2_network_mode_rotation_scan(&in,&out)==0);CHECK(out.scan_calls==1&&out.scan_args[0]==4&&out.scan_args[1]==0);
 memset(&in,0,sizeof(in));in.argument=4;in.start=2;in.scan_results[0]=2;in.scan_results[1]=2;in.scan_results[2]=1;CHECK(gpm2_network_mode_rotation_scan(&in,&out)==1&&out.scan_calls==3);
}

static void test_wave224_network_mode_orchestrators(void) {
 uint8_t vals[8];gpm2_network_mode_orchestrator_in_t in;gpm2_network_mode_orchestrator_out_t out;memset(vals,0,sizeof(vals));memset(&in,0,sizeof(in));in.dword_717610=1;in.byte_66dc37=5;CHECK(gpm2_network_mode_periodic_tick(&in,&out)==1&&out.helper4b3530==1&&out.helper450010_calls==2&&out.helper407920==1&&out.register_callback==0x50b920&&out.wait1500==0);in.byte_66dc37=1;in.mode_57b2ee=2;CHECK(gpm2_network_mode_periodic_tick(&in,&out)==1&&out.helper50bca0==1&&out.wait1500==1&&out.helper523150==1);
 memset(&in,0,sizeof(in));memset(vals,0xff,sizeof(vals));in.mode_57b2ee=1;in.own_player_57b2e6=0;in.count_57b2ea=3;in.calculate_results[0]=0x11;in.calculate_results[1]=0x22;in.calculate_results[2]=0x33;in.result_bytes_646057=vals;in.result_bytes_capacity=sizeof(vals);CHECK(gpm2_network_mode_recalculate_all(&in,&out)==1&&out.calculate_calls==4&&(uint8_t)vals[0]==0x11&&(uint8_t)vals[1]==0x22&&(uint8_t)vals[2]==0x33&&out.word_638cf0==0);in.mode_57b2ee=0;in.word_6dc7e0=(uint16_t)-3;CHECK(gpm2_network_mode_recalculate_all(&in,&out)==1&&out.calculate_calls==1&&out.last_calculate_arg==-3&&out.word_638cf0==(uint16_t)-3);
 memset(&in,0,sizeof(in));in.word_66e508=8;CHECK(gpm2_network_mode_screen_enter(&in,&out)==1&&out.region411d80==1&&out.helper42bf40==1&&out.helper50bfa0==1&&out.helper50cd80==0&&out.byte_715080==0xff&&out.getdc_calls==1&&out.helper51fc00==1);in.word_66e508=0;CHECK(gpm2_network_mode_screen_enter(&in,&out)==1&&out.helper50bfa0==0&&out.helper50cd80==1&&out.helper4a77e0==1&&out.getdc_calls==0);
}

static void test_wave225_network_mode_animation_and_random_update(void) {
 gpm2_network_mode_anim_in_t in;gpm2_network_mode_anim_out_t out;memset(&in,0,sizeof(in));in.counter_6610fc=0;CHECK(gpm2_network_mode_animation_tick(&in,&out)==1&&out.counter==1&&out.blit_calls==1&&out.rect_calls==1&&out.blit_x==4);
 memset(&in,0,sizeof(in));in.counter_6610fc=5;in.helper450060_result=1;CHECK(gpm2_network_mode_animation_tick(&in,&out)==1&&out.counter==6&&out.helper450060==1&&out.helper407920==1&&out.blit_calls==5&&out.rect_calls==1&&out.register_mode12==0x50bcc0);
 memset(&in,0,sizeof(in));in.counter_6610fc=5;in.helper450060_result=1;in.mode_57b2ee=1;in.own_player_57b2e6=1;CHECK(gpm2_network_mode_animation_tick(&in,&out)==1&&out.blit_calls==0&&out.rect_calls==0&&out.register_mode12==0);
 memset(&in,0,sizeof(in));in.random_raw=10;in.word_6dc7e0=2;in.lookup441650_result=1;in.lookup441710_result=2;in.lookup4416b0_result=3;in.lookup4417d0_results[0]=1;in.lookup4417d0_results[1]=2;in.lookup4417d0_results[2]=3;in.values441650[1]=3;in.values441710[2]=4;in.values4416b0[3]=0;in.byte_table[0]=3;in.byte_table[1]=4;in.byte_table[2]=0;CHECK(gpm2_network_mode_random_development_tick(&in,&out)==1&&out.increment441650==1&&out.increment441710==0&&out.increment4416b0==1&&out.byte_increments[0]==1&&out.byte_increments[1]==0&&out.byte_increments[2]==1);
 memset(&in,0,sizeof(in));in.random_raw=20000;CHECK(gpm2_network_mode_random_development_tick(&in,&out)==1&&out.increment441650==0&&out.byte_increments[0]==0);
}

static void test_wave226_race_small_helpers(void) {
 uint8_t recs[256];uint32_t x,y;gpm2_race_small_helpers_in_t in;gpm2_race_small_helpers_out_t out;memset(recs,0,sizeof(recs));test_put_u32(recs,64,77);x=9;y=8;memset(&in,0,sizeof(in));in.args[0]=1;in.args[1]=2;in.args[2]=7;in.forward_result=44;CHECK(gpm2_race_command_filter_forward(&in,&out)==44&&out.forward4ce400==1);in.args[2]=9;CHECK(gpm2_race_command_filter_forward(&in,&out)==0&&out.forward4ce400==0);
 memset(&in,0,sizeof(in));in.left=&x;in.right=&y;CHECK(gpm2_race_dword_compare(&in,&out)==1);x=8;CHECK(gpm2_race_dword_compare(&in,&out)==0);x=7;CHECK(gpm2_race_dword_compare(&in,&out)==-1);
 memset(&in,0,sizeof(in));CHECK(gpm2_race_cleanup_chain_extra(&in,&out)==1&&out.ui406e20==1&&out.helper5270a0==1&&out.helper4875a0==1&&out.helper523390==1&&out.helper50abc0==1);memset(&in,0,sizeof(in));CHECK(gpm2_race_cleanup_chain_a(&in,&out)==1&&out.helper50abc0==0&&out.helper523390==1);memset(&in,0,sizeof(in));CHECK(gpm2_race_cleanup_chain_b(&in,&out)==1&&out.helper50abc0==0&&out.helper523390==1);
 memset(&in,0,sizeof(in));in.args[0]=3;in.args[1]=0;in.word_66e508=0x100;CHECK(gpm2_race_odd_lane_call(&in,&out)==1&&out.odd_value==8&&out.helper511b00_arg==8);in.word_66e508=0;CHECK(gpm2_race_odd_lane_call(&in,&out)==1&&out.helper511b00_arg==0);
 memset(&in,0,sizeof(in));in.count_71760c=2;in.records_692f9c=recs;in.records_capacity=sizeof(recs);in.argument=77;CHECK(gpm2_race_record64_find(&in,&out)==1);in.argument=78;CHECK(gpm2_race_record64_find(&in,&out)==2);
 memset(&in,0,sizeof(in));in.args[0]=1;in.args[1]=2;in.args[2]=3;CHECK(gpm2_race_forward_then_helper(&in,&out)==1&&out.forward513600==1&&out.forward_args[2]==3&&out.helper513690==1);
 memset(&in,0,sizeof(in));in.dword_715078=0x20;in.helper450060_result=0;CHECK(gpm2_race_timeout_state_check(&in,&out)==1&&out.state_717610==2&&out.helper514fd0==1&&out.dword_715078==0);in.helper450060_result=1;CHECK(gpm2_race_timeout_state_check(&in,&out)==1&&out.state_717610==0&&out.helper514fd0==0);
 memset(&in,0,sizeof(in));in.argument=2;in.selector_byte=7;in.random_raw=1000;CHECK(gpm2_race_random_table_write(&in,&out)==1&&out.table_offset==4408&&out.value1==3&&out.value2==35);
}

static void test_wave227_race_screen_helpers(void) {
 uint8_t recs[1600];gpm2_race_screen_helpers_in_t in;gpm2_race_screen_helpers_out_t out;int i;for(i=0;i<1600;i++)recs[i]=(uint8_t)i;memset(&in,0,sizeof(in));CHECK(gpm2_race_grid_rows_draw(&in,&out)==1&&out.row_calls==10&&out.row_y[0]==32&&out.row_y[9]==176&&out.row_stride==151);
 memset(&in,0,sizeof(in));in.dword_695f00=0x481250;in.byte_6e8ef0=0xb;in.byte_66dc37=2;in.argument=0x1234;CHECK(gpm2_race_special_status_draw(&in,&out)==1&&out.fill_calls==1&&out.helper482840==1&&out.text_render_calls==1&&out.text_arg==0x1234&&out.rect_calls==1);in.byte_6e8ef0=1;CHECK(gpm2_race_special_status_draw(&in,&out)==1&&out.fill_calls==0&&out.text_render_calls==0);
 memset(&in,0,sizeof(in));in.records_646080=recs;in.records_capacity=sizeof(recs);in.text="z";CHECK(gpm2_race_string_records_shift(&in,&out)==1&&out.copy_calls==10&&recs[0]==151&&recs[151]==46&&recs[0x54f]==(uint8_t)'z'&&out.word_67dbd4==9&&out.helper512530_args[0]==0&&out.helper512530_args[1]==9);
 memset(&in,0,sizeof(in));in.word_645d00=3;in.byte_a=4;in.byte_b=5;in.table_byte=7;CHECK(gpm2_race_indexed_status_update(&in,&out)==1&&out.helper512530_calls==1&&out.helper512530_args[0]==1&&out.helper512530_args[1]==1007);in.byte_b=4;CHECK(gpm2_race_indexed_status_update(&in,&out)==1&&out.helper512530_calls==0);
}

static void test_wave228_race_control_helpers(void) {
 uint8_t table[5000];gpm2_race_control_helpers_in_t in;gpm2_race_control_helpers_out_t out;int i;for(i=0;i<13;i++)in.slot_values[i]=(uint8_t)(i+1);memset(&in,0,sizeof(in));for(i=0;i<13;i++)in.slot_values[i]=(uint8_t)(i+1);CHECK(gpm2_race_slot_values_assign(&in,&out)==1&&out.helper511670==1&&out.writes==13&&out.write_offsets[0]==87&&out.write_offsets[12]==87*13&&out.write_values[12]==12);
 memset(&in,0,sizeof(in));memset(table,0,sizeof(table));in.arg0=3;in.arg1=4;in.arg2=5;in.result50bbd0=7;in.result4a1f20=2;in.records_638ba8=table;table[2*1542+0x511]=0x5a;CHECK(gpm2_race_control_state_set(&in,&out)==1&&out.dword_69c994==3&&out.result50bbd0==7&&out.call50bbd0_args[0]==3&&out.call50bbd0_args[1]==4&&out.result4a1f20==2&&out.call4a1f20_args[0]==4&&out.call4a1f20_args[1]==3&&out.helper489940==1&&out.dword_54dfcc==3&&out.dword_54dfc4==4&&out.dword_54dfc0==5&&out.dword_54dfa4==0x5a);
 memset(&in,0,sizeof(in));in.arg0=1;in.dword_69c99c=9;in.helper514530_result=42;CHECK(gpm2_race_numeric_status_draw(&in,&out)==1&&out.fill_calls==1&&out.rect_calls==1&&out.helper514530_arg==9&&out.text_render_calls==1&&strcmp(out.formatted,"42")==0);
 memset(&in,0,sizeof(in));CHECK(gpm2_race_control_id_lookup(&in,&out)==0x1dc9);in.arg0=6;CHECK(gpm2_race_control_id_lookup(&in,&out)==0x1dc9);in.arg0=1;CHECK(gpm2_race_control_id_lookup(&in,&out)==0x1dc4);
}

static void test_wave229_race_screen_orchestration(void) {
 gpm2_race_screen_orchestration_in_t in;gpm2_race_screen_orchestration_out_t out;memset(&in,0,sizeof(in));in.dword_6e932c=0x55;CHECK(gpm2_race_screen_open_a(&in,&out)==1&&out.prep_calls==3&&out.resource_ids[0]==0x23a7&&out.registrations==1&&out.register_args[0]==0x140&&out.register_args[1]==0x100&&out.register_args[4]==0x5121a0&&out.register_args[5]==0x512230&&out.helper405c90==1&&out.helper406770==1&&out.final_args[0]==0&&out.final_args[1]==0x55);CHECK(gpm2_race_screen_open_b(&in,&out)==1&&out.resource_ids[0]==0x2425&&out.register_args[0]==0x1e2&&out.register_args[1]==0x170&&out.register_args[4]==0x5122f0&&out.register_args[5]==0x512500);
 memset(&in,0,sizeof(in));in.arg0=8;in.byte_66dc37=2;CHECK(gpm2_race_object_status_draw(&in,&out)==1&&out.resource_ids[0]==8+0x44c&&out.mode_byte==0xb&&out.helper482840==1&&out.text_variant==2&&out.rect_calls==1);in.byte_66dc37=1;CHECK(gpm2_race_object_status_draw(&in,&out)==1&&out.helper482840==0&&out.text_variant==1);
 memset(&in,0,sizeof(in));in.word_66d40a=1;in.arg0=3;in.arg1=4;in.arg2=5;in.table_word=0;CHECK(gpm2_race_control_transition(&in,&out)==1&&out.resets==3&&out.control_calls==1&&out.control_args[0]==3&&out.control_args[1]==4&&out.control_args[2]==5&&out.helper513690_direct==1);in.table_word=1;CHECK(gpm2_race_control_transition(&in,&out)==1&&out.helper516460==1&&out.control_calls==0);memset(&in,0,sizeof(in));CHECK(gpm2_race_control_transition(&in,&out)==1&&out.resets==0);
 memset(&in,0,sizeof(in));in.dword_57b2ee=1;in.dword_57b2ea=3;CHECK(gpm2_race_control_dispatch(&in,&out)==1&&out.lock_sets==2&&out.item_calls==3&&out.item_ids[2]==2&&out.item_helper_calls==3&&out.item_helper_args[0]==0);memset(&in,0,sizeof(in));CHECK(gpm2_race_control_dispatch(&in,&out)==1&&out.transition_calls==1&&out.transition_args[0]==0&&out.transition_args[1]==0&&out.transition_args[2]==1);
}

static void test_wave230_race_table_helpers(void) {
 gpm2_race_table_helpers_in_t in;gpm2_race_table_helpers_out_t out;memset(&in,0,sizeof(in));CHECK(gpm2_race_tables_reset(&in,&out)==1&&out.clears==39*6+1510&&out.word_67dbd4==9);
 memset(&in,0,sizeof(in));in.byte_a=5;in.byte_b=2;in.current=1;in.byte_b=3;in.word_67dbd4=3;in.table_byte=7;CHECK(gpm2_race_table_value_previous(&in,&out)==1&&out.word_67dbd4==2&&out.helper512530_args[0]==0&&out.helper512530_args[1]==2&&out.current==2&&out.helper512530_args2[0]==1&&out.helper512530_args2[1]==1007);in.current=1;in.byte_b=2;CHECK(gpm2_race_table_value_previous(&in,&out)==1&&out.current==1&&out.helper512530_args2[1]==0);in.current=9;in.byte_b=0;CHECK(gpm2_race_table_value_previous(&in,&out)==1&&out.current==9);
 memset(&in,0,sizeof(in));in.byte_a=5;in.byte_b=2;in.current=0;in.word_67dbd4=8;in.table_byte=7;CHECK(gpm2_race_table_value_next(&in,&out)==1&&out.word_67dbd4==9&&out.current==9&&out.helper512530_args2[1]==1007);in.current=4;CHECK(gpm2_race_table_value_next(&in,&out)==1&&out.current==3);in.byte_a=2;in.byte_b=0;CHECK(gpm2_race_table_value_next(&in,&out)==1&&out.current==3);
 memset(&in,0,sizeof(in));in.dword_6e932c=0x66;CHECK(gpm2_race_screen_open_c(&in,&out)==1&&out.close_calls==1&&out.prep_calls==3&&out.resource_ids[0]==0x23a7&&out.register_args[4]==0x511ec0&&out.register_args[5]==0x5120e0&&out.or_flag==0x20&&out.placement_calls==1&&out.final_args[1]==0x66);
}

static void test_wave231_race_small_state_helpers(void) {
 uint8_t table[24000];gpm2_race_small_state_in_t in;gpm2_race_small_state_out_t out;memset(&in,0,sizeof(in));CHECK(gpm2_race_auxiliary_reset(&in,&out)==1&&out.helper4823f0==0&&out.clears==2);in.dword_66d1a8=1;CHECK(gpm2_race_auxiliary_reset(&in,&out)==1&&out.helper4823f0==1);
 memset(&in,0,sizeof(in));CHECK(gpm2_race_shutdown_chain(&in,&out)==1&&out.calls==8);CHECK(gpm2_race_data_tables_load(&in,&out)==1&&out.loads==3&&out.load_sizes[0]==0xd000&&out.load_sizes[1]==0x36b0&&out.load_sizes[2]==0xf578);in.dword_713cf0=0x1000;CHECK(gpm2_race_data_block_load(&in,&out)==1&&out.loads==1&&out.load_sizes[0]==0xae&&out.load_addrs[0]==0x1000+0x61a8);
 memset(&in,0,sizeof(in));CHECK(gpm2_race_ui_element_create(&in,&out)==1&&out.ui_args[0]==0&&out.ui_args[1]==6&&out.ui_args[2]==0x37&&out.ui_args[3]==0x40&&out.ui_args[4]==0x20&&out.ui_args[5]==0x66d410);CHECK(gpm2_race_helper40bd30_55(&in,&out)==1&&out.helper40bd30_args[0]==0x55);
 memset(&in,0,sizeof(in));in.dword_57b2ee=1;in.byte_66dc37=5;in.byte_67db2b=1;CHECK(gpm2_race_tick_gate(&in,&out)==1&&out.byte_715080==0xff&&out.helper480420==1&&out.helper4875a0==1);in.byte_67db2b=0;CHECK(gpm2_race_tick_gate(&in,&out)==1&&out.helper4875a0==0);
 memset(table,8,sizeof(table));memset(&in,0,sizeof(in));in.records_638ba8=table;in.arg0=4;table[(4*3+1)*1542+0x514]=7;CHECK(gpm2_race_low_control_slot_scan(&in,&out)==1);table[(4*3+1)*1542+0x514]=8;CHECK(gpm2_race_low_control_slot_scan(&in,&out)==0);
 memset(&in,0,sizeof(in));in.dword_6e8ed0=0x77;CHECK(gpm2_race_state_initialize51df(&in,&out)==1&&out.dword_6dc704==0x77&&out.byte_67db2a==0&&out.loads==1&&out.helper525ac0==1);CHECK(gpm2_race_control_bytes_reset(&in,&out)==1&&out.clears==40);
}

static void test_wave232_race_utility_helpers(void) {
 uint8_t record[800];gpm2_race_utility_in_t in;gpm2_race_utility_out_t out;memset(&in,0,sizeof(in));CHECK(gpm2_race_mode_cleanup_gate(&in,&out)==1&&out.cleanup_calls==0);in.dword_717610=1;CHECK(gpm2_race_mode_cleanup_gate(&in,&out)==1&&out.cleanup_calls==3);
 memset(&in,0,sizeof(in));in.arg0=0x1234;in.result539c30=0;CHECK(gpm2_race_text_position_after_space(&in,&out)==0x1234);in.result539c30=0x1200;CHECK(gpm2_race_text_position_after_space(&in,&out)==0x1201);
 memset(&in,0,sizeof(in));CHECK(gpm2_race_dword66e50c_clear(&in,&out)==1&&out.clears==1);CHECK(gpm2_race_mode_helper_gate(&in,&out)==1&&out.helper4e8650==0);in.dword_717610=1;CHECK(gpm2_race_mode_helper_gate(&in,&out)==1&&out.helper4e8650==1);
 memset(record,0xff,sizeof(record));memset(&in,0,sizeof(in));in.record=record;CHECK(gpm2_race_record_word30c_reset(&in,&out)==1&&record[0x30c]==0&&record[0x30d]==0);in.dword_6e932c=0x77;CHECK(gpm2_race_window_show_one(&in,&out)==1&&out.window_args[0]==0x77&&out.window_args[1]==1);
 memset(&in,0,sizeof(in));CHECK(gpm2_race_zero_helper524cf0(&in,&out)==1&&out.helper_args[0]==0);CHECK(gpm2_race_one_helper524f00(&in,&out)==1&&out.helper_args[0]==1);in.arg0=9;CHECK(gpm2_race_wrapped_helper5250f0(&in,&out)==1&&out.helper4f86d0_args[0]==1&&out.helper5250f0_args[0]==9&&out.helper4f8830==1);CHECK(gpm2_race_state10_enter(&in,&out)==1&&out.dword_69c994==10&&out.helper532820==1);
 memset(&in,0,sizeof(in));in.byte_66dc37=1;in.dword_57b2ee=1;in.word_645d02=4;in.dword_57b2e6=8;CHECK(gpm2_race_session_close_gate(&in,&out)==1&&out.fixed_calls==3&&out.helper533ba0_args[0]==8);CHECK(gpm2_race_session_open_gate(&in,&out)==1&&out.fixed_calls==2&&out.helper533b50==1);in.byte_66dc37=0;CHECK(gpm2_race_session_close_gate(&in,&out)==1&&out.fixed_calls==0);
}

static void test_wave233_race_forwarding_helpers(void) {
 gpm2_race_forwarding_in_t in;gpm2_race_forwarding_out_t out;memset(&in,0,sizeof(in));CHECK(gpm2_race_dword66d3a8_clear(&in,&out)==1&&out.clears==1);in.byte_66d3b6=5;CHECK(gpm2_race_doubled_byte_plus51(&in,&out)==0x3d);in.byte_66d3b6=-1;CHECK(gpm2_race_doubled_byte_plus51(&in,&out)==0x31);
 memset(&in,0,sizeof(in));in.dword_717610=1;CHECK(gpm2_race_mode_tick_forward(&in,&out)==1&&out.helper533b50==1&&out.helper519760==1);in.word_67d9d6=1;CHECK(gpm2_race_mode_tick_forward(&in,&out)==1&&out.helper52bcb0==1&&out.helper519760==0);in.arg0=900;CHECK(gpm2_race_signed_div300_plus150(&in,&out)==153);in.arg0=-900;CHECK(gpm2_race_signed_div300_plus150(&in,&out)==147);
 memset(&in,0,sizeof(in));CHECK(gpm2_race_network_setup_chain(&in,&out)==1&&out.resource_ids[0]==0x3b21&&out.session_args[0]==0&&out.session_args[1]==1&&out.tail_calls==2);in.arg0=2;in.arg1=3;CHECK(gpm2_race_record_type30_send(&in,&out)==1&&out.record_index==3&&out.send_args[0]==30&&out.send_args[1]==0&&out.send_args[2]==2&&out.send_args[5]==0x17);
 memset(&in,0,sizeof(in));in.args[0]=1;in.args[1]=2;in.args[2]=3;in.args[3]=4;CHECK(gpm2_race_draw_and_forward(&in,&out)==1&&out.forward_type==0xfe&&out.draw_args[3]==4);CHECK(gpm2_race_forward6_zero(&in,&out)==1&&out.forward6_args[0]==0&&out.forward6_args[1]==0xfe&&out.forward6_args[5]==4);
 memset(&in,0,sizeof(in));in.arg0=9;in.timer_result=0x77;in.dword_57b2e6=8;CHECK(gpm2_race_timer_start(&in,&out)==1&&out.dword_54dfa8==9&&out.kill_timer==1&&out.timer_args[2]==10000&&out.timer_args[3]==0x532930&&out.dword_54e128==0x77);in.dword_54e128=0x55;CHECK(gpm2_race_timer_stop(&in,&out)==1&&out.kill_args[1]==0x55);CHECK(gpm2_race_timer_callback(&in,&out)==1&&out.dword_589fa4==8&&out.dword_717610==1&&out.helper519670==1);in.dword_57b2ee=1;CHECK(gpm2_race_network_type29_send(&in,&out)==1&&out.send_args[0]==0x1d&&out.send_args[5]==8&&out.payload[0]==6&&out.payload[1]==0);
}

static void test_wave234_media_utility_helpers(void) {
 uint32_t cell;gpm2_media_utility_in_t in;gpm2_media_utility_out_t out;memset(&in,0,sizeof(in));in.dword_57b2ee=1;in.arg0=7;CHECK(gpm2_network_type29_arg_send(&in,&out)==1&&out.payload[0]==10&&out.payload[1]==7&&out.send_args[2]==0xfb);CHECK(gpm2_network_type29_nine_send(&in,&out)==1&&out.payload[0]==9&&out.payload[1]==0&&out.send_args[2]==0xfe);
 memset(&in,0,sizeof(in));in.dword_5424ec=3;in.dword_54b97c=4;CHECK(gpm2_media_stream_close(&in,&out)==1&&out.helper5352d0_args[0]==3&&out.helper5352d0_args[1]==0x465&&out.close_calls==1);in.byte_54cc30=9;CHECK(gpm2_media_stream_callback_install(&in,&out)==0x09&&out.dword_54cc2c==0x5361a0&&out.install_args[1]==0x66);
 memset(&in,0,sizeof(in));in.arg1=0x44;in.result539c00=0x1234;cell=0;in.out_cell=&cell;CHECK(gpm2_media_allocate_cell(&in,&out)==0&&cell==0x1234&&out.count_delta==1);in.result539c00=0;CHECK(gpm2_media_allocate_cell(&in,&out)==8);cell=0x1234;in.out_cell=&cell;CHECK(gpm2_media_free_cell(&in,&out)==1&&cell==0&&out.count_delta==-1&&out.free_arg==0x1234);
 memset(&in,0,sizeof(in));in.arg1=1;in.arg2=2;in.dword_54cca4=3;in.dword_71c8e4=4;CHECK(gpm2_media_stream_write_gate(&in,&out)==1&&out.write_args[0]==1&&out.write_args[1]==2&&out.write_args[2]==4&&out.write_args[7]==0&&out.dword_71c7f8==1);in.dword_54cb58=9;CHECK(gpm2_media_stream_event_callback(&in,&out)==1&&out.format_arg==9&&out.byte_71c800==1);in.dword_71c808=5;in.kill_result=1;CHECK(gpm2_media_timer_cleanup(&in,&out)==1&&out.dword_71c804==0&&out.kill_args[1]==5&&out.dword_71c808==0);
}

static void test_wave235_stream_scan_helpers(void) {
 gpm2_stream_scan_in_t in;gpm2_stream_scan_out_t out;memset(&in,0,sizeof(in));in.args[0]=1;in.args[1]=2;in.args[2]=3;in.byte_71c800=1;in.dword_71c8dc=4;in.dword_5498e4=5;in.dword_54cca4=6;CHECK(gpm2_stream_write_forward(&in,&out)==1&&out.forward_args[2]==3&&out.tail_args[0]==4&&out.tail_args[2]==6);in.byte_71c800=0;CHECK(gpm2_stream_write_forward(&in,&out)==1&&out.tail_args[0]==0);
 memset(&in,0,sizeof(in));in.statuses[0]=1;in.statuses[1]=1;CHECK(gpm2_stream_free_slot_scan(&in,&out)==2);in.statuses[2]=1;in.statuses[3]=1;CHECK(gpm2_stream_free_slot_scan(&in,&out)==4);
 memset(&in,0,sizeof(in));in.values[0]=1;in.values[1]=7;in.arg0=7;CHECK(gpm2_stream_value_slot_scan(&in,&out)==1);in.values[1]=1;in.values[2]=1;CHECK(gpm2_stream_value_slot_scan(&in,&out)==3);
 memset(&in,0,sizeof(in));in.compare_results[0]=1;in.compare_results[1]=0;in.arg0=1;CHECK(gpm2_stream_name_slot_scan(&in,&out)==1);CHECK(gpm2_stream_value_slot_forward(&in,&out)==3);
 memset(&in,0,sizeof(in));CHECK(gpm2_stream_flag_callback(&in,&out)==1&&out.dword_5498b8==1);
}

static void test_wave236_directplay_wrappers(void) {
 gpm2_directplay_wrapper_in_t in;gpm2_directplay_wrapper_out_t out;memset(&in,0,sizeof(in));CHECK(gpm2_dplay_method10(&in,&out)==(int32_t)0x80004005&&out.method_calls==0);in.object=1;in.method_result=5;CHECK(gpm2_dplay_method10(&in,&out)==5&&out.method_offsets[0]==0x10);
 memset(&in,0,sizeof(in));in.object=1;in.args[0]=2;in.method_result=6;CHECK(gpm2_dplay_method24(&in,&out)==6&&out.method_offsets[0]==0x24&&out.method_args[0]==2);CHECK(gpm2_dplay_method30(&in,&out)==6&&out.method_offsets[0]==0x30);CHECK(gpm2_dplay_method50(&in,&out)==6&&out.method_offsets[0]==0x50);
 memset(&in,0,sizeof(in));in.object=1;in.caps_field8=0x99;CHECK(gpm2_dplay_caps_field8(&in,&out)==0x99&&out.method_offsets[0]==0x38&&out.method_args[1]==1);in.object=0;CHECK(gpm2_dplay_available(&in,&out)==0);in.object=1;CHECK(gpm2_dplay_available(&in,&out)==1);
 memset(&in,0,sizeof(in));in.object=1;in.method_result=7;CHECK(gpm2_dplay_method64(&in,&out)==7&&out.method_offsets[0]==0x64);CHECK(gpm2_dplay_method74(&in,&out)==7&&out.method_offsets[0]==0x74);in.method_result=-1;CHECK(gpm2_dplay_close_and_probe(&in,&out)==0&&out.helper538a00==1);in.method_result=0;CHECK(gpm2_dplay_close_and_probe(&in,&out)==1);
 memset(&in,0,sizeof(in));in.arg0=1;in.dword_57b2c0=8;CHECK(gpm2_dplay_timer_reset(&in,&out)==1&&out.helper538a00==1&&out.timer_args[0]==8&&out.timer_args[1]==0x11&&out.timer_args[2]==60&&out.diagnostic_calls==1);in.arg0=0;CHECK(gpm2_dplay_timer_reset(&in,&out)==1&&out.timer_args[2]==1000);
}

static void test_wave237_network_small_helpers(void) {
 gpm2_network_small2_in_t in;gpm2_network_small2_out_t out;memset(&in,0,sizeof(in));CHECK(gpm2_network_idle_loop(&in,&out)==1&&out.idle_calls==1&&out.infinite_loop==1);in.dword_57b2c0=3;in.dword_71eaa8=4;CHECK(gpm2_network_timer_object_close(&in,&out)==1&&out.kill_args[0]==3&&out.kill_args[1]==0x11&&out.object_close==1&&out.diagnostics==2);in.dword_6be6fc=5;in.timer_result=6;CHECK(gpm2_network_callback_install(&in,&out)==6&&out.install_args[0]==5&&out.install_args[1]==0x8c&&out.install_args[3]==0x538a90);in.byte_57b2ea=7;CHECK(gpm2_network_player_count_read(&in,&out)==7);
}

static void test_wave238_import_thunks(void) {
 CHECK(gpm2_import_thunk_count()==110);CHECK(gpm2_import_thunk_target(0x539888)==0x7208cc);CHECK(gpm2_import_thunk_target(0x539a3e)==0x720838);CHECK(gpm2_import_thunk_target(0x539b8e)==0x720754);CHECK(gpm2_import_thunk_target(0x539bfa)==0x72071c);CHECK(gpm2_import_thunk_target(0x539c00)==0x72070c);CHECK(gpm2_import_thunk_target(0x53db44)==0x720724);CHECK(gpm2_import_thunk_target(0x500000)==0);
}

static void test_wave240_runtime_small_helpers(void){gpm2_runtime_small_in_t in;gpm2_runtime_small_out_t out;memset(&in,0,sizeof(in));CHECK(gpm2_runtime_heap_constants(&in,&out)==1&&out.call_args[0]==0x10000&&out.call_args[1]==0x30000);CHECK(gpm2_runtime_naked_ret(&in,&out)==1);in.ecx=9;CHECK(gpm2_runtime_ecx_store(&in,&out)==1&&out.dword_71ed88==9);CHECK(gpm2_runtime_jump53daf0(&in,&out)==1);in.result=0x80;CHECK(gpm2_runtime_method68_mask(&in,&out)==0x80);in.result=0xff;CHECK(gpm2_runtime_method68_mask(&in,&out)==0x80);in.result=-1;CHECK(gpm2_runtime_method68_mask(&in,&out)==-1);in.result=7;CHECK(gpm2_runtime_alloc_forward(&in,&out)==7&&out.call_args[0]==9&&out.call_args[1]==1);CHECK(gpm2_runtime_free_forward(&in,&out)==7&&out.call_args[0]==9);in.result=-2;CHECK(gpm2_runtime_method50_normalize(&in,&out)==-2);in.result=0;CHECK(gpm2_runtime_method50_normalize(&in,&out)==1);in.result=5;CHECK(gpm2_runtime_method50_normalize(&in,&out)==0);}

static void test_wave241_runtime_crc(void){uint32_t q[256];int i;for(i=0;i<256;i++)q[i]=(uint32_t)i*17u;CHECK(gpm2_runtime_crc32c_step(0x12345678,0x9a,q)==(q[(0x9a^0x78)&0xff]^0x123456));}

static void test_wave242_runtime_forward(void){uint32_t a,b;CHECK(gpm2_runtime_forward53da50(2,3,&a,&b)==0x539c1e&&a==2&&b==3);}

static void test_wave243_empty_jump(void){CHECK(gpm2_empty_jump40f750()==1);}

static void test_wave244_empty_jump(void){CHECK(gpm2_empty_jump428040()==1);}

static void test_wave245_empty_helpers(void){CHECK(gpm2_empty_helper_wave245()==1);}

static void test_wave246_empty_jump_entries(void){CHECK(gpm2_empty_helper_wave245()==1);}

static void test_wave247_tiny_wrappers(void){CHECK(gpm2_zero_return447e90()==0);CHECK(gpm2_helper40bd30_arg(0x1e)==0x1e);CHECK(gpm2_helper40bd30_arg(0x50)==0x50);CHECK(gpm2_zero_helper406e20()==0);CHECK(gpm2_word5b7960_read(-2)==-2);}

static void test_wave249_tiny_wrappers(void){CHECK(gpm2_forward4f51e0(7)==7);CHECK(gpm2_flag717608_set()==1);CHECK(gpm2_zero537ac0()==0);}

static void test_wave250_ui_small_helpers(void) {
 gpm2_ui_small_in_t in;gpm2_ui_small_out_t out;memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.dword_6dc714=1;in.result4ac150=0;CHECK(gpm2_ui_data_dir_commit(&in,&out)==1&&out.clear_count==1&&out.helper4ac150_args[0]==8);memset(&out,0,sizeof(out));in.result4ac150=1;CHECK(gpm2_ui_data_dir_commit(&in,&out)==0);memset(&out,0,sizeof(out));in.dword_6dc714=0;CHECK(gpm2_ui_data_dir_commit(&in,&out)==0&&out.clear_count==0);CHECK(gpm2_ui_constant_one4015f0(&in,&out)==1);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.window=3;CHECK(gpm2_ui_message_box_format(&in,&out)==0&&out.format_calls==1&&out.message_args[0]==3&&out.message_args[3]==0x2030);in.args[0]=5;in.args[1]=6;in.args[2]=7;CHECK(gpm2_ui_path_load_join(&in,&out)==9&&out.copy_calls==1&&out.cat_arg==5&&out.load_args[1]==6&&out.load_args[2]==7);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.args[0]=12;in.args[1]=1;in.args[2]=2;in.args[3]=3;CHECK(gpm2_ui_render_signed_number(&in,&out)==1&&out.convert_args[0]==12&&out.convert_args[2]==10&&out.render_args[1]==1);CHECK(gpm2_ui_render_unsigned_number(&in,&out)==1&&out.convert_variant==1);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.text="abc";in.args[1]=5;CHECK(gpm2_ui_render_vertical_text(&in,&out)==1&&out.text_chars==3&&out.render_calls==3&&out.y_values[0]==5&&out.y_values[1]==15&&out.y_values[2]==25);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.dword_6dd4f4=0x1000;in.args[0]=0x5a;CHECK(gpm2_ui_fill_47b80(&in,&out)==1&&out.fill_count==0x47b80&&out.fill_byte==0x5a&&out.final_ptr==0x1000+0x47b80);in.byte_6e8ef0=-3;in.args[0]=8;CHECK(gpm2_ui_mode11_scoped_call(&in,&out)==1&&out.old_mode==-3&&out.active_mode==0xb&&out.restored_mode==-3&&out.helper_arg==8);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));for(int i=0;i<6;i++)in.args[i]=(uint32_t)(i+1);in.dword_715088=3;CHECK(gpm2_ui_forward_and_store(&in,&out)==1&&out.forward_count==5&&out.forward_args[4]==5&&out.stored_value==6&&out.store_slot==2);
}

static void test_wave251_ui_control_helpers(void) {
 gpm2_ui_control_in_t in;gpm2_ui_control_out_t out;memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.args[0]=2;in.args[1]=77;CHECK(gpm2_ui_copy_slot_and_update(&in,&out)==1&&out.copy_slot==2&&out.copy_source==77&&out.update_args[0]==2&&out.update_args[1]==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));for(int i=0;i<5;i++)in.args[i]=(uint32_t)(10+i);in.dword_6be744=100;in.dword_6e8eec=200;CHECK(gpm2_ui_render_offset_text(&in,&out)==1&&out.stored_byte==14&&out.render_args[0]==10&&out.render_args[1]==211&&out.render_args[2]==112&&out.render_args[3]==13);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.dword_715078=1;in.dword_715090=4;CHECK(gpm2_ui_update_finish(&in,&out)==1&&out.update_args[0]==4&&out.indirect_calls==1&&out.final_715090==0x270f&&out.final_715078==0);in.dword_715090=0x270f;CHECK(gpm2_ui_update_finish(&in,&out)==1&&out.update_count==1);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));for(int i=0;i<5;i++)in.args[i]=(uint32_t)(i+1);in.dword_715088=2;CHECK(gpm2_ui_forward_type9(&in,&out)==1&&out.forward_args[4]==5&&out.table_value==9&&out.table_slot==1);CHECK(gpm2_ui_forward_type10(&in,&out)==1&&out.table_value==10&&out.flags_or==0x10);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.dword_6be744=7;in.dword_6e8eec=8;in.dword_6e9330=9;in.dword_6f734c=10;CHECK(gpm2_ui_draw_frame407470(&in,&out)==1&&out.frame_args[0]==8&&out.frame_args[1]==7&&out.frame_args[2]==18&&out.frame_args[3]==16);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.args[0]=0x4005;in.args[1]=5;in.imported_key=5;CHECK(gpm2_ui_key_match(&in,&out)==1&&out.key_import_calls==0);in.args[0]=0x4005;in.args[1]=0x4005;CHECK(gpm2_ui_key_match(&in,&out)==0&&out.key_import_calls==0);in.args[0]=5;in.args[1]=5;in.imported_key=5;CHECK(gpm2_ui_key_match(&in,&out)==1);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.word_6adb1c=49;CHECK(gpm2_ui_counter50_tick(&in,&out)==0&&out.final_word==0&&out.reset_count==1);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));for(int i=0;i<4;i++)in.args[i]=(uint32_t)(20+i);in.dword_6e932c=99;CHECK(gpm2_ui_message_and_store(&in,&out)==1&&out.message_args[0]==99&&out.message_args[1]==3&&out.message_args[2]==21&&out.stored_value==20&&out.store_index==23);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.dword_6e932c=5;in.byte_6e8ef0=10;CHECK(gpm2_ui_timer_close_mode(&in,&out)==1&&out.kill_timer_args[0]==5&&out.helper980_calls==1&&out.indirect_e4_calls==1);in.byte_6e8ef0=2;CHECK(gpm2_ui_timer_close_mode(&in,&out)==1&&out.helpera840_calls==1);in.byte_6e8ef0=1;memset(&out,0,sizeof(out));CHECK(gpm2_ui_timer_close_mode(&in,&out)==1&&out.helper920_calls==1&&out.indirect_e0_calls==1);
}

static void test_wave252_ui_timer_helpers(void) {
 gpm2_ui_timer_in_t in;gpm2_ui_timer_out_t out;memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.args[0]=7;in.args[1]=4;in.args[2]=2;CHECK(gpm2_ui_timer_install(&in,&out)==1&&out.stored_a==7&&out.quotient==250&&out.index==2&&out.update_args[0]==2);in.args[0]=8;in.args[1]=9;CHECK(gpm2_ui_timer_install_fixed(&in,&out)==1&&out.global_a==8&&out.global_b==9);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.dword_6e932c=5;in.table715068[1]=33;in.import_result=1;CHECK(gpm2_ui_timer_update(&in,&out,1)==1&&out.message_args[0]==5&&out.message_args[1]==1&&out.message_args[2]==33&&out.final_status==1);in.import_result=0;memset(&out,0,sizeof(out));CHECK(gpm2_ui_timer_update(&in,&out,1)==1&&out.final_status==0&&out.cleared_index==1);memset(&out,0,sizeof(out));CHECK(gpm2_ui_timer_stop80(&in,&out)==1&&out.final_status==0x80&&out.kill_timer_args[0]==5);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.dword_71506c=1;CHECK(gpm2_ui_timer_refresh(&in,&out)==1&&out.update_args[0]==1);memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.table715068[0]=2;CHECK(gpm2_ui_timer_refresh(&in,&out)==1&&out.update_args[0]==0);memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));CHECK(gpm2_ui_timer_refresh(&in,&out)==1&&out.update_count==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.dword_6e932c=6;in.dword_71b1cc=1;in.dword_71506c=1;CHECK(gpm2_ui_timer_close0(&in,&out)==1&&out.helper_arg==1&&out.update_args[0]==1);memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.table715068[0]=3;CHECK(gpm2_ui_timer_close1(&in,&out)==1&&out.table_index==1&&out.update_args[0]==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.args[0]=2;CHECK(gpm2_ui_table_helper407c70(&in,&out)==1&&out.table_index==1852&&out.helper5_args[2]==500&&out.helper5_args[4]==7);for(int i=0;i<14;i++)in.handles[i]=(uint32_t)(i%3);CHECK(gpm2_ui_close_handles14(&in,&out)==1&&out.close_count==9);in.args[0]=44;memset(&out,0,sizeof(out));CHECK(gpm2_ui_region_forward408280(&in,&out)==1&&out.forward5_args[2]==0x280&&out.forward5_args[3]==0x1cc&&out.forward5_args[4]==44);
}

static void test_wave253_ui_misc_helpers(void) {
 gpm2_ui_misc_in_t in;gpm2_ui_misc_out_t out;memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));for(int i=0;i<4;i++)in.args[i]=(uint32_t)(i+2);in.byte_6dd4f8=9;CHECK(gpm2_ui_store3_and_mode_helper(&in,&out)==1&&out.globals[0]==2&&out.globals[2]==4&&out.helper_args[0]==9&&out.helper_args[1]==5);in.dword_6e932c=8;CHECK(gpm2_ui_system_parameters40a750(&in,&out)==1&&out.message_args[0]==8&&out.message_args[1]==0x715048);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.args[0]=2;in.args[1]=3;in.args[2]=8;in.args[3]=9;CHECK(gpm2_ui_region_store40ada0(&in,&out)==1&&out.region_args[2]==6&&out.region_args[3]==6&&out.region_args[4]==1&&out.rect[3]==9);for(int i=0;i<4;i++)in.rect[i]=(int16_t)(i+2);memset(&out,0,sizeof(out));CHECK(gpm2_ui_region_redraw40adf0(&in,&out)==1&&out.region_args[2]==2&&out.region_args[4]==2);in.rect[0]=-1;memset(&out,0,sizeof(out));CHECK(gpm2_ui_region_redraw40adf0(&in,&out)==1&&out.redraw_count==0);
 memset(&out,0,sizeof(out));CHECK(gpm2_ui_helper1_40b2f0(&in,&out)==1&&out.helper_args[0]==1);in.dword_715078=17;memset(&out,0,sizeof(out));CHECK(gpm2_ui_pending_clear40bd00(&in,&out)==1&&out.helper_args[0]==17&&out.globals[0]==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.byte_7153fc=1;in.word_6dc7e0=3;in.args[0]=0;CHECK(gpm2_ui_display_refresh40d630(&in,&out)==1&&out.fixed_args[2]==0x8b&&out.helper_args[1]==4);in.args[0]=1;memset(&out,0,sizeof(out));CHECK(gpm2_ui_display_refresh40d630(&in,&out)==1&&out.helper_args[1]==0);in.byte_7153fc=0;memset(&out,0,sizeof(out));CHECK(gpm2_ui_display_refresh40d630(&in,&out)==1&&out.helper_calls==0);
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));in.word_6dc7e0=2;CHECK(gpm2_ui_current_text40d760(&in,&out)==1&&out.table_index==1852&&out.fixed_args[2]==0x400);memset(&out,0,sizeof(out));CHECK(gpm2_ui_reset_records40d7b0(&in,&out)==1&&out.clear_count==14);memset(&out,0,sizeof(out));CHECK(gpm2_ui_mode11_loop40ee70(&in,&out)==1&&out.loop_calls==42&&out.last_loop_arg==41&&out.mode_end==10);
}

int main(void) {
    test_rng();
    test_balance_adjust();
    test_ledger_and_transaction();
    test_post_race_overheads();
    test_loan_step();
    test_pct_and_security_helpers();
    test_security_rolls();
    test_part_costs_and_score();
    test_lap_times();
    test_driver_performance();
    test_insurance_premiums();
    test_workforce_outputs();
    test_supplier_contract_step();
    test_part_performance_init();
    test_normalize_part_row();
    test_chassis_design_step();
    test_component_dev_step();
    test_wave10_race_states();
    test_staff_negotiation();
    test_driver_negotiation();
    test_season_end_drivers();
    test_calendar_queue();
    test_post_race_team_economy();
    test_timing_table_insertion();
    test_race_tyres_fuel_grid();
    test_car_pace();
    test_base_tyre_wear_calculation();
    test_raw_car_wear_view_roundtrip();
    test_component_wear_step();
    test_wear_service_tail();
    test_reliability_assessment();
    test_component_table_view();
    test_component_quality_availability();
    test_incident_apply();
    test_race_event_queue_push();
    test_late_failure_rolls();
    test_lap_wear_step();
    test_fastest_lap_persistence();
    test_race_results();
    test_wave8_timer_step();
    test_wave8_weather_step();
    test_race_frame_clock_weather_tail();
    test_race_frame_clock_weather_network_block();
    test_race_frame_screen_count();
    test_race_screen_redraw_step();
    test_race_inactive_gate_and_ui_forward();
    test_race_player_disconnect_packet();
    test_race_ui_record_lookup();
    test_race_ui_activate_step();
    test_race_screen_slot_remove();
    test_race_inactive_screen_step();
    test_race_player_message_step();
    test_race_player_message_prepare();
    test_callback_query();
    test_callback_scheduler();
    test_race_bit_blocked_screen_step();
    test_race_network_alternate_screen();
    test_race_ui_middle_step();
    test_race_ui_activation_step();
    test_race_ui_validation_step();
    test_race_ui_final_step();
    test_race_ui_repaint_step();
    test_display_pair_helper();
    test_race_display_status_step();
    test_race_ui_record_close_step();
    test_race_ui_record_gate_step();
    test_race_ui_record_action_step();
    test_race_ui_zero_display_step();
    test_reset_byte_715084();
    test_empty_00407550();
    test_empty_00409c40();
    test_empty_00410f40();
    test_race_frame_presenter_step();
    test_race_frame_shutdown_tail();
    test_wave8_retirement_severity();
    test_wave11_movement_integration();
    test_wave11_overtake_and_pitdecide();
    test_wave12_proximity_lateral_and_inverse();
    test_wave12_collision_helpers();
    test_wave13_collision_scan_integration();
    test_wave13_normal_driving_tick_prefix();
    test_post_wear_score_update();
    test_best_lap_sample_update();
    test_wave14_lap_completion_core();
    test_wave14_raw_wear_world_components();
    test_wave14_fastest_lap_update();
    test_wave14_lap_completion_compose();
    test_wave14_lap_finish_check();
    test_wave14_post_lap_ordinary_tail();
    test_wave15_pit_swerve_check();
    test_wave15_pitlane_movement_prefix();
    test_wave15_pit_service_countdown();
    test_wave15_player_pit_arrival_branch();
    test_wave15_ai_pit_service_setup();
    test_wave15_pit_service_positioning();
    test_wave15_pit_exit_tail();
    test_wave15_pit_arrival_check();
    test_wave15_pit_state_dispatch();
    test_race_driver_name_table_select();
    test_race_driver_name_resolve_and_message_format();
    test_race_radio_name_and_car_number_helpers();
    test_race_ordering_message_info();
    test_race_radio_trouble_prefix_step();
    test_race_radio_reason_resource();
    test_race_ordering_message_compose();
    test_race_fia_network_packet();
    test_race_fia_message_step();
    test_race_radio_redraw_text();
    test_race_radio_redraw_step();
    test_race_radio_log_append();
    test_race_driver_value_adjustment_projection();
    test_race_frame_pre_scan_index_writes();
    test_race_replacement_seat_scan();
    test_race_state8c_replacement_random_gate();
    test_race_state8c_replacement_scan_integration();
    test_race_state8c_missing_replacement_message_tail();
    test_race_state8c_no_spare_message_tail();
    test_race_state_tick_mode4_state85_skip();
    test_race_mode4_predispatch_maneuver();
    test_race_state8c_injury_severity();
    test_race_state_tick_state8c_dispatch();
    test_race_state8c_timeout_step();
    test_race_state_tick_pit_swerve_then_offline();
    test_race_state_tick_session_time_up_freeze();
    test_race_state_tick_session_jitter_after_rollover();
    test_race_frame_tick();
    test_race_frame_prefix_not_reapplied();
    test_race_driver_speed_step();
    test_race_safety_commentary_tick();
    test_race_network_mode_signal();
    test_race_menu_shutdown_step();
    test_race_network_close_dispatch();
    test_race_shutdown_dispatchers();
    test_race_car_reposition();
    test_race_display_car_select();
    test_race_frame_preflight_resets();
    test_race_safety_car_step();
    test_race_frame_order_sort();
    test_race_order0_active_car();
    test_race_zero_roll_helper();
    test_race_frame_select_car();
    test_race_state_tick_lap_clock_prefix();
    test_race_state_tick_lap_clock_action_forward();
    test_race_seed_frame_car_order();
    test_race_count_active_cars();
    test_wave15_state80_tick();
    test_wave15_spin_recovery_tick();
    test_wave14_surface_tile_tail();
    test_wave13_probe_collision_scan();
    test_wave13_post_collision_resolution();
    test_wave12_lap_clock_step();
    test_wave9_sponsor_negotiation();
    test_m6_grid_seed_positions();
    test_m6_track_movement_position_step();
    test_m6_pcx_rle_decoder();
    test_m6_pcx_loads_real_track_image();
    test_m6_track_graphics_load_real_assets();
    test_m6_initial_tyre_set_write();
    test_m6_grid_level_initialization_order();
    test_m6_grid_car_initialization_tail_order();
    test_m6_pit_schedule_and_fuel_seed();
    test_m6_track_init_scan_real_assets();
    test_m6_movement_xy_step();
    test_m6_track_loads_real_assets();
    test_wave16_focus_marker_update();
    test_wave16_focus_marker_window_wrapper();
    test_wave46_queue_first_process();
    test_wave47_frame_timer_stop();
    test_wave48_player_message_notice();
    test_wave49_player_slot_flag();
    test_wave50_player_message();
    test_wave57_zero_count_prerequisites();
    test_wave64_command_body_wrappers();
    test_wave68_control_create_wrapper();
    test_wave70_redraw_small_helpers();
    test_wave72_rectangle_blit_chain();
    test_wave95_palette_entry_probe();
    test_wave94_blit();
    test_wave93_sprite_draw();
    test_wave205_network_progress_paint();
    test_wave204_network_timer_chain();
    test_wave203_network_setup_helpers();
    test_wave202_network_retry_watch();
    test_wave201_network_player_broadcast();
    test_wave200_network_flag_helpers();
    test_wave199_network_timer_dialog_chain();
    test_wave198_network_player_add();
    test_wave197_network_misc_helpers();
    test_wave196_network_shutdown_notify();
    test_wave195_network_confirm_proc();
    test_wave194_network_file_copy();
    test_wave193_network_confirm_dialog();
    test_wave192_network_queue_purge();
    test_wave191_network_mode_wrappers();
    test_wave190_network_transfer_receive();
    test_wave189_network_submit();
    test_wave188_network_end_dialog();
    test_wave187_network_status_dispatch();
    test_wave186_network_reliable_handler();
    test_wave185_network_retry_helpers();
    test_wave184_network_queue_process();
    test_wave183_network_queue_insert();
    test_wave182_network_receive_pump();
    test_wave181_network_log_helpers();
    test_wave180_network_watchdog();
    test_wave179_network_serializer();
    test_wave178_network_serialize_helpers();
    test_wave177_network_file_transfer();
    test_wave176_network_player_remove();
    test_wave175_network_root_dispatch();
    test_wave174_network_record_forward();
    test_wave173_network_ui_cleanup();
    test_wave172_network_packet_forward();
    test_wave171_network_join_dialog();
    test_wave170_network_session_dialog();
    test_wave169_network_session_cleanup();
    test_wave168_network_window_create();
    test_wave167_network_timeout_helpers();
    test_wave166_network_misc_helpers();
    test_wave165_network_cleanup_helpers();
    test_wave164_network_empty_509b10();
    test_wave163_network_sequence_reset();
    test_wave162_network_message_dispatch();
    test_wave161_network_dialog_proc();
    test_wave160_network_wrappers();
    test_wave159_network_dialog_forwarders();
    test_wave158_network_dialog_create();
    test_wave157_network_dialog_teardown();
    test_wave156_network_state_helpers();
    test_wave155_network_small_helpers();
    test_wave154_sound_initialize();
    test_wave153_mm_wrappers();
    test_wave152_music_sample_play();
    test_wave151_sound_file_play();
    test_wave150_speech_timer_helpers();
    test_wave357_small_frontier();
    test_wave356_small_runtime_frontier();
    test_wave355_table_state_wrappers();
    test_wave354_small_wrappers();
    test_wave353_scan_branch_helpers();
    test_wave352_small_state_helpers();
    test_wave351_controlled_state_chains();
    test_wave350_mixed_state_chains();
    test_wave349_ui_branches();
    test_wave348_loops_and_chains();
    test_wave347_pure_state_helpers();
    test_wave346_chains_and_state();
    test_wave345_small_wrappers();
    test_wave344_pure_mixed_accessors();
    test_wave343_state_loops();
    test_wave342_pure_state_helpers();
    test_wave341_pure_loops();
    test_wave340_pure_accessors();
    test_wave339_table_accessors();
    test_wave338_small_chains_frontier();
    test_wave337_exported_small_frontier();
    test_wave336_ui_small_frontier();
    test_wave335_small_frontier();
    test_wave334_packet_setup();
    test_wave333_player_table();
    test_wave332_comm_process();
    test_wave331_comm_dialog_proc();
    test_wave330_comm_window_proc();
    test_wave329_comm_subclass_proc();
    test_wave328_comm_main_proc();
    test_wave327_comm_class_proc();
    test_wave326_comm_windows();
    test_wave325_class_init();
    test_wave324_shutdown_cluster();
    test_wave323_comm_init();
    test_wave322_pack4_helpers();
    test_wave321_state_init();
    test_wave320_dead_copy();
    test_wave319_diag_export();
    test_wave318_diag_helpers();
    test_wave317_alt_dialog();
    test_wave316_center_dialog();
    test_wave315_dialogs();
    test_wave314_player_swap();
    test_wave313_small_wrappers();
    test_wave312_session_dispatch();
    test_wave311_small_callbacks();
    test_wave310_record_callback();
    test_wave309_record_loop();
    test_wave308_save_loader();
    test_wave307_post_commands();
    test_wave306_save_transition();
    test_wave305_big_list();
    test_wave304_grid_step();
    test_wave303_noise_step();
    test_wave302_save_callbacks();
    test_wave301_save_input_dispatch();
    test_wave300_palette_helpers();
    test_wave299_save_mode_input();
    test_wave298_save_list();
    test_wave297_save_children();
    test_wave296_save_paint();
    test_wave295_save_ui();
    test_wave294_selection_cycle();
    test_wave293_dialog_proc();
    test_wave292_crosshair_install();
    test_wave291_hook_cluster();
    test_wave290_dialog_support();
    test_wave289_state_callbacks();
    test_wave288_context_history();
    test_wave287_window_stack();
    test_wave286_window_dc();
    test_wave285_window_finalize();
    test_wave284_window_activate();
    test_wave283_window_create();
    test_wave282_type6_paint();
    test_wave281_type56();
    test_wave280_panel7();
    test_wave279_panels();
    test_wave278_record_layout();
    test_wave277_record_nav();
    test_wave276_record_text();
    test_wave275_window_rect();
    test_wave274_slot_query();
    test_wave273_slot_visibility();
    test_wave272_slot_loops();
    test_wave271_window_release();
    test_wave270_window_destroy();
    test_wave269_window_small();
    test_wave268_table_input();
    test_wave267_detail_dispatch();
    test_wave266_table_paint();
    test_wave265_table_dispatch();
    test_wave264_scaled_range_helpers();
    test_wave263_ranked_six_ui();
    test_wave262_scale_count_helpers();
    test_wave261_helper_variants();
    test_wave260_five_fixed_ui();
    test_wave259_scaled_table_call();
    test_wave258_participation_random();
    test_wave257_table_render();
    test_wave256_threshold_check();
    test_wave255_ranked_ui();
    test_wave254_mode_dispatch_ui();
    test_wave253_line_text_ui();
    test_wave252_marker_renderer();
    test_wave251_scroll_and_markers();
    test_wave250_ui_chain();
    test_wave249_bitmap_helpers();
    test_wave248_memory_file_helpers();
    test_wave247_draw_primitives();
    test_wave246_config_loader();
    test_wave245_frame_decode_and_timer();
    test_wave244_blit_and_offset();
    test_wave243_record_validate();
    test_wave242_rle_dispatch();
    test_wave241_rle_word_parser();
    test_wave240_rle_parsers();
    test_wave239_timer_wrapper_memory_cleanup();
    test_wave238_timer_control_helpers();
    test_wave237_commentary_timer2_cluster();
    test_wave236_commentary_driver_cluster();
    test_wave235_commentary_sort_build();
    test_wave234_commentary_small_initializers();
    test_wave233_commentary_compact_gates();
    test_wave232_commentary_dual_init();
    test_wave231_commentary_scroll_and_gate_helpers();
    test_wave230_commentary_toggle_and_paged_init();
    test_wave229_commentary_extended_init();
    test_wave228_commentary_initializers();
    test_wave227_commentary_group_counter();
    test_wave226_commentary_pager_callback();
    test_wave225_commentary_mode_dispatch();
    test_wave224_commentary_menu_helpers();
    test_wave223_commentary_wrap_draw();
    test_wave222_commentary_alt_mode_helpers();
    test_wave221_commentary_paint_callback();
    test_wave220_commentary_mode_callback();
    test_wave219_commentary_command_loops();
    test_wave218_commentary_command_callback();
    test_wave217_commentary_mode_entry();
    test_wave216_commentary_predicate_wrappers();
    test_wave215_commentary_event_helpers();
    test_wave214_commentary_lookup_helpers();
    test_wave213_save_write_load_table();
    test_wave212_save_write_table();
    test_wave211_save_conditional_read();
    test_wave210_save_indexed_lookup();
    test_wave209_save_load_table();
    test_wave208_save_migrate();
    test_wave207_save_compression_helpers();
    test_wave206_sound_codec_media();
    test_wave149_sound_loader();
    test_wave148_sound_concat_file();
    test_wave147_track_music_select();
    test_wave146_music_advance();
    test_wave145_music_select();
    test_wave144_wal_file_dispatch();
    test_wave143_speech_null_sound();
    test_wave142_speech_empty();
    test_wave141_speech_path_compose();
    test_wave140_speech_play();
    test_wave139_speech_control_helpers();
    test_wave138_speech_device_helpers();
    test_wave137_play_speech_wrapper();
    test_wave136_commentary_dispatch_type_33();
    test_wave135_commentary_dispatch_type_46();
    test_wave134_commentary_dispatch_type_41();
    test_wave133_commentary_dispatch_type_49();
    test_wave132_commentary_dispatch_type_42();
    test_wave131_commentary_dispatch_type_43();
    test_wave130_commentary_dispatch_type_45();
    test_wave129_commentary_dispatch_type_44();
    test_wave128_commentary_dispatch_type_4e();
    test_wave127_commentary_dispatch_type_4d();
    test_wave126_commentary_dispatch_type_4c();
    test_wave125_commentary_dispatch_type_4b();
    test_wave124_commentary_dispatch_type_48();
    test_wave123_commentary_dispatch_types_47_4a();
    test_wave122_commentary_dispatch_types_3d_to_40();
    test_wave121_commentary_dispatch_command_types();
    test_wave114_commentary_title_helpers();
    test_wave110_commentary_digit_sound();
    test_wave109_command_processor();
    test_wave108_command_processor_wrapper();
    test_wave107_command_weather_redraw();
    test_wave106_record_show_window();
    test_wave105_border_draw();
    test_wave104_mode_activate();
    test_wave103_mode_refresh();
    test_wave102_horizontal_line_strip();
    test_wave101_mode1_forward();
    test_wave100_command_cleanup();
    test_wave99_fill_helpers();
    test_wave98_type3_text_draw();
    test_wave97_window_type3_draw();
    test_wave91_control_draw();
    test_wave90_control_create();
    test_wave89_line_rasterizers();
    test_wave88_glyph_clip_blit();
    test_wave87_glyph_blit_integration();
    test_wave86_glyph_blit();
    test_wave84_line_draw_dispatch();
    test_wave82_glyph_effect_dispatch();
    test_wave80_text_renderer();
    test_wave81_centered_text_render_integration();
    test_wave78_font_width_leaves();
    test_wave77_text_width_helpers();
    test_wave76_command_processor_small_helpers();
    test_wave74_palette_select();
    test_wave66_control_redraw_update();
    test_wave62_media_stop_close();
    test_wave60_command_queue_broadcast();
    test_wave58_zero_event_queue_handler();
    test_wave55_event_queue_sync();
    test_wave54_event_queue_count();
    test_wave51_positive_queue_branch();
    test_wave45_car_index_queue_mutations();
    test_wave44_screen_update_gate();
    test_wave43_car_index_queue_count();
    test_wave40_frame_focus_order();
    test_wave41_session_minute_weather_tail();
    test_wave41_frame_focus_weather_integration();
    test_wave17_action_forward_gate();
    test_wave18_key_one_icon_cycle();
    test_wave18_control_strip_redraw();
    test_wave19_ui_record_restore();
    test_wave20_ui_record_capture();
    test_wave21_root_record_capture();
    test_wave22_record_group_update();
    test_wave23_record_hide_window();
    test_wave25_window_activate();
    test_wave26_window_close();
    test_wave27_record_focus_window();
    test_wave30_record_window_cycle();
    test_wave42_record_window_cycle_forwarder();
    test_wave31_record_window_cycle_group();
    test_wave32_record_one_title_update();
    test_wave33_window_batch_update();
    test_wave34_current_record_client_update();
    test_wave36_screen_refresh();
    test_wave37_screen_refresh_entry();
    test_wave38_action_message();
    test_wave29_record_lookup_validation();
    test_wave133_directplay_send_retry();
    test_wave151_network_system_message_send();
    test_wave171_network_message_worker_callback();
    test_wave202_network_game_state_reset();
    test_wave203_small_state_forwarders();
    test_wave204_compiled_out_noop_helpers();
    test_wave205_compiled_out_noop_helpers();
    test_wave206_compiled_out_noop_helpers();
    test_wave207_small_forwarders();
    test_wave208_small_forwarders();
    test_wave209_ui_small_wrappers();
    test_wave210_lookup_and_helper_wrappers();
    test_wave211_more_small_wrappers();
    test_wave212_stateful_small_wrappers();
    test_wave213_media_and_compare_wrappers();
    test_wave222_network_mode_small_helpers();
    test_wave223_network_mode_rotation();
    test_wave224_network_mode_orchestrators();
    test_wave225_network_mode_animation_and_random_update();
    test_wave226_race_small_helpers();
    test_wave227_race_screen_helpers();
    test_wave228_race_control_helpers();
    test_wave229_race_screen_orchestration();
    test_wave230_race_table_helpers();
    test_wave231_race_small_state_helpers();
    test_wave232_race_utility_helpers();
    test_wave233_race_forwarding_helpers();
    test_wave234_media_utility_helpers();
    test_wave235_stream_scan_helpers();
    test_wave236_directplay_wrappers();
    test_wave237_network_small_helpers();
    test_wave238_import_thunks();
    test_wave240_runtime_small_helpers();
    test_wave241_runtime_crc();
    test_wave242_runtime_forward();
    test_wave243_empty_jump();
    test_wave244_empty_jump();
    test_wave245_empty_helpers();
    test_wave246_empty_jump_entries();
    test_wave247_tiny_wrappers();
    test_wave249_tiny_wrappers();
    test_wave250_ui_small_helpers();
    test_wave251_ui_control_helpers();
    test_wave252_ui_timer_helpers();
    test_wave253_ui_misc_helpers();
    if (failures != 0) {
        printf("%d_failures\n", failures);
        return 1;
    }
    printf("ok\n");
    return 0;
}

