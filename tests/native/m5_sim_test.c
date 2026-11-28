#include <stdio.h>
#include <string.h>

#include "m5_sim.h"
#include "m5_career.h"
#include "m5_race.h"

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
}

static void test_fastest_lap_persistence(void) {
    gpm2_fastest_lap_state_t st;
    gpm2_lap_time_t lap;
    memset(&st, 0, sizeof(st));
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
    test_wave12_lap_clock_step();
    test_wave9_sponsor_negotiation();
    if (failures != 0) {
        printf("%d_failures\n", failures);
        return 1;
    }
    printf("ok\n");
    return 0;
}

