#include <stdio.h>
#include <string.h>

#include "m5_sim.h"
#include "m5_career.h"
#include "m5_race.h"
#include "m5_track.h"
#include "m5_pcx.h"

static int16_t test_s16_at(const uint8_t *bytes, int32_t offset);
static void test_put_s16(uint8_t *bytes, int32_t offset, int16_t value);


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
    in.order_words=order; in.visited_bytes=visited; in.pre_scan_stale_car_index=3;
    gpm2_msvc_srand(&rng,1u);
    (void)gpm2_race_frame_tick(cars,4,2,&in,&rng,&out);
    CHECK(out.pre_scan_index_writes==4 && test_s16_at(cars[3],0x0c)==3);

    {
        uint8_t stage=0;
        uint32_t clear=9;
        memset(&in,0,sizeof(in)); memset(&out,0,sizeof(out));
        memset(visited,0,sizeof(visited));
        in.order_words=order; in.visited_bytes=visited;
        in.active_car_count=6; in.safety_stage_byte=&stage; in.safety_clear_dword=&clear;
        gpm2_msvc_srand(&rng,3u);
        (void)gpm2_race_frame_tick(cars,4,5,&in,&rng,&out);
        CHECK(out.safety_random_rolls==1 && out.safety_stage_writes==1);
        CHECK(stage==1 && clear==0 && out.safety_helper_calls==0);
        memset(&out,0,sizeof(out)); memset(visited,0,sizeof(visited));
        (void)gpm2_race_frame_tick(cars,4,5,&in,&rng,&out);
        CHECK(out.safety_random_rolls==0 && out.safety_helper_calls==1);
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
    offset=base+0*144;
    replacement[offset]=0xff; replacement[offset+1]=0xff;
    offset=base+1*144;
    replacement[offset]=100; replacement[offset+1]=0;
    offset=base+2*144;
    replacement[offset]=20; replacement[offset+1]=0;

    CHECK(gpm2_race_replacement_seat_scan(cars,1,replacement,&out)==1);
    CHECK(out.scanned_seats==3 && out.selected_seat==2);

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
    in.session_mode=5;
    in.player_team=0;
    in.network_flags=0;
    in.replacement_table=replacement;
    gpm2_msvc_srand(&rng,3u);

    CHECK(gpm2_race_state8c_timeout_step(car,&in,&rng,&out)==2);
    CHECK(out.severe==0 && out.replacement_random_rolls==1 && out.replacement_roll==1);
    CHECK(out.replacement_triggered==1 && out.replacement_table_writes==1);
    offset=2*144+3*432;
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
    replacement[offset]=100;
    in.incident_byte=&incident;
    in.driver_records=drivers;
    in.driver_byte_0x12=6;
    in.car_check_result=1;
    in.session_mode=2;
    in.player_team=1;
    in.network_flags=0;
    memset(value_lookup,0,sizeof(value_lookup));
    memset(ui_queue,0,sizeof(ui_queue));
    memset(drivers,0,sizeof(drivers));
    memset(event_queue,0,sizeof(event_queue));
    ui_count=0;
    event_count=0;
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
    gpm2_msvc_srand(&rng,3u);

    CHECK(gpm2_race_state8c_timeout_step(cars[3],&in,&rng,&out)==2);
    CHECK(out.replacement_scan_runs==1 && out.replacement_selected_seat==1);
    CHECK(out.replacement_counter_writes==1 && counter_word==2);
    CHECK(out.replacement_missing_retirements==0);
    CHECK(out.substitution_copy_events==1 && out.substitution_table_writes==1);
    CHECK(out.substitution_fuel_writes==1 && cars[3][0x7e]==0);
    CHECK(cars[3][0x7f]==20);
    CHECK(out.substitution_format_events==1 && out.substitution_ordering_events==1);
    CHECK(out.substitution_name_table==0 && out.substitution_name_index==0 && out.substitution_name_stride==21);
    CHECK(out.substitution_queue18_events==1 && out.substitution_tail_events==1);
    CHECK(event_count==1 && event_queue[1]==0x18 && event_queue[2]==0);
    CHECK(ui_count==1 && ui_queue[0]==2 && ui_queue[1]==1 && ui_queue[2]==0 && ui_queue[3]==0);
    CHECK(replacement[1*432+1*144+0x7a]==0xff);
    CHECK(replacement[1*432+1*144+0x7b]==0xff);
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
    uint8_t car[GPM2_RACE_CAR_RECORD_SIZE];
    uint8_t drivers[174*2];
    uint8_t incident;
    gpm2_race_state8c_in_t in;
    gpm2_race_state8c_out_t out;
    gpm2_rng_t rng;

    memset(car,0,sizeof(car));
    memset(drivers,0,sizeof(drivers));
    memset(&in,0,sizeof(in));
    incident=0;
    test_put_s16(car,0x06,0x8c);
    test_put_s16(car,0x62,9);
    test_put_s16(car,0x22,1);
    car[0x514]=3;
    in.incident_byte=&incident;
    in.driver_records=drivers;
    in.car_check_result=1;
    in.session_mode=5;
    gpm2_msvc_srand(&rng,1u);

    CHECK(gpm2_race_state8c_timeout_step(car,&in,&rng,&out)==2);
    CHECK(out.severe==1 && out.severity_random_rolls==5);
    CHECK(out.severity_a==4 && out.severity_b==5 && out.catastrophic==0);
    CHECK(drivers[174+0x58]==4 && drivers[174+0x59]==5);
    CHECK(out.driver_injury_writes==2 && out.participation_retirements==1);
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
    int16_t order[3]={1,0,2};
    uint8_t visited[GPM2_RACE_CAR_COUNT];
    gpm2_race_frame_tick_in_t in;
    gpm2_race_frame_tick_out_t out;
    gpm2_rng_t rng;

    memset(cars,0,sizeof(cars));
    memset(&in,0,sizeof(in));
    memset(&out,0xff,sizeof(out));
    memset(visited,0xaa,sizeof(visited));
    test_put_s16(cars[0],0x06,0x83);
    test_put_s16(cars[1],0x06,0x83);
    test_put_s16(cars[2],0x06,0x87);
    in.order_words=order;
    in.visited_bytes=visited;
    gpm2_msvc_srand(&rng,1u);

    CHECK(gpm2_race_frame_tick(cars,3,4,&in,&rng,&out)==2);
    CHECK(out.scanned_slots==3 && out.selected_cars==2 && out.skipped_cars==1);
    CHECK(out.action_counts[GPM2_RACE_STATE_TICK_SPIN]==2);
    CHECK(out.select_zero_random_rolls==1 && out.driver_helper_calls==2);
    CHECK(visited[0]==1 && visited[1]==1 && visited[2]==1);
    CHECK(cars[1][0x6a]==1 && cars[0][0x6a]==1);
}

static void test_race_frame_select_car(void) {
    uint8_t cars[GPM2_RACE_CAR_COUNT][GPM2_RACE_CAR_RECORD_SIZE];
    int16_t order[3]={1,0,2};
    uint8_t visited[GPM2_RACE_CAR_COUNT];
    gpm2_race_frame_select_out_t out;
    gpm2_rng_t rng;

    memset(cars,0,sizeof(cars));
    memset(visited,0,sizeof(visited));
    test_put_s16(cars[0],0x06,8);
    test_put_s16(cars[1],0x06,8);
    test_put_s16(cars[2],0x06,0x87);
    gpm2_msvc_srand(&rng,1u);

    CHECK(gpm2_race_frame_select_car(cars,order,visited,0,3,&rng,&out)==1);
    CHECK(out.selected==1 && out.car_index==1 && out.visited_writes==1);
    CHECK(visited[1]==1 && rng.seed==1u);

    CHECK(gpm2_race_frame_select_car(cars,order,visited,1,3,&rng,&out)==1);
    CHECK(out.selected==1 && out.car_index==0 && out.zero_random_rolls==1);
    CHECK(out.zero_random_events==0 && out.driver_helper_calls==1);

    CHECK(gpm2_race_frame_select_car(cars,order,visited,2,3,&rng,&out)==0);
    CHECK(out.selected==0 && out.car_index==2 && out.visited_writes==1);
    CHECK(visited[2]==1);

    visited[1]=1;
    CHECK(gpm2_race_frame_select_car(cars,order,visited,0,3,&rng,&out)==0);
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
    test_race_driver_value_adjustment_projection();
    test_race_frame_pre_scan_index_writes();
    test_race_replacement_seat_scan();
    test_race_state8c_replacement_random_gate();
    test_race_state8c_replacement_scan_integration();
    test_race_state_tick_mode4_state85_skip();
    test_race_mode4_predispatch_maneuver();
    test_race_state8c_injury_severity();
    test_race_state_tick_state8c_dispatch();
    test_race_state8c_timeout_step();
    test_race_state_tick_pit_swerve_then_offline();
    test_race_state_tick_session_time_up_freeze();
    test_race_state_tick_session_jitter_after_rollover();
    test_race_frame_tick();
    test_race_frame_select_car();
    test_race_state_tick_lap_clock_prefix();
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
    if (failures != 0) {
        printf("%d_failures\n", failures);
        return 1;
    }
    printf("ok\n");
    return 0;
}

