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
    CHECK(gpm2_race_driver_name_table_select(0x4e,&index,&stride)==0 && index==0x4e && stride==21);
    CHECK(gpm2_race_driver_name_table_select(0x4f,&index,&stride)==1 && index==-80 && stride==20);
    CHECK(gpm2_race_driver_name_table_select(0x50,&index,&stride)==1 && index==-81 && stride==20);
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
    uint8_t drivers[79*174];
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
    test_put_s16(cars[3],0x22,5);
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
    drivers[5*174]=(uint8_t)-4;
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
    CHECK(out.substitution_name_table==1 && out.substitution_name_index==3 && out.substitution_name_stride==20);
    CHECK(out.substitution_name_driver_offset==5*174u);
    CHECK(out.substitution_queue18_events==1 && out.substitution_tail_events==1);
    CHECK(event_count==1 && event_queue[0]==5 && event_queue[1]==0x18 && event_queue[2]==0);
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

static void test_wave104_mode_activate(void) {
 int8_t mode=10;uint8_t color=0,src=7,dst=0;uint32_t a=1,b=2;gpm2_ui_mode_activate_in_t in;gpm2_ui_mode_activate_out_t out;
 memset(&in,0,sizeof(in));in.mode_6e8ef0=&mode;in.color_6dd4f8=&color;in.field_6e8eec=&a;in.field_6be744=&b;in.source_6e8b00=&src;in.dest_7153fc=&dst;
 CHECK(gpm2_ui_mode_activate(0,&in,&out)==1);CHECK(out.entered==1&&out.helper408280_calls==1&&out.helper407980_calls==1&&out.rectangle_calls==1&&mode==11&&color==10&&a==0&&b==0&&dst==7);
 mode=10;in.flags_71508c=8;CHECK(gpm2_ui_mode_activate(4,&in,&out)==1&&out.helper408280_calls==0&&out.rectangle_calls==0);
 mode=9;CHECK(gpm2_ui_mode_activate(0,&in,&out)==0&&out.entered==0);
}

static void test_wave103_mode_refresh(void) {
 enum { stride=21850 };
 static uint8_t records[7*stride];uint8_t en=1;gpm2_race_mode_refresh_in_t in;gpm2_race_mode_refresh_out_t out;int i;
 memset(records,0,sizeof(records));memset(&in,0,sizeof(in));
 in.enabled_71b320=&en;in.value_71b324=9;in.ui_records=records;in.ui_record_count=7;in.mode_6e8ef0=11;in.field_695f00=0x00481250u;
 for(i=1;i<7;i++){test_put_u32(records,i*stride+8,1u);test_put_u32(records,i*stride+0xc,(uint32_t)(0x100+i));}
 test_put_u32(records,1*stride+0,2u);test_put_u32(records,2*stride+0,1u);test_put_u32(records,5*stride+0,1u);test_put_u32(records,6*stride+0,2u);
 test_put_u32(records,3*stride+8,0u);test_put_u32(records,4*stride+0xc,0u);
 CHECK(gpm2_race_mode_refresh(&in,&out)==1);
 CHECK(out.loop_calls==6&&out.loop_args[0]==1&&out.loop_args[5]==6&&out.final_calls==1&&out.final_arg==9);
 CHECK(out.show_results[0]==1&&out.show_results[1]==1&&out.show_results[2]==0&&out.show_results[3]==0&&out.show_results[4]==1&&out.show_results[5]==1);
 CHECK(out.show_handles[0]==0x101u&&out.show_handles[1]==0x102u&&out.show_handles[4]==0x105u&&out.show_handles[5]==0x106u);
 en=0;in.ui_records=0;in.ui_record_count=0;CHECK(gpm2_race_mode_refresh(&in,&out)==1&&out.loop_calls==0&&out.final_calls==1);
 en=1;CHECK(gpm2_race_mode_refresh(&in,&out)==-1);
}

static void test_wave102_horizontal_line_strip(void) {
 gpm2_ui_line_strip_in_t in;gpm2_ui_line_strip_out_t out;memset(&in,0,sizeof(in));
 CHECK(gpm2_ui_horizontal_line_strip(2,3,9,5,7,&in,&out)==1);
 CHECK(out.line_calls==3&&out.line_args[0][0]==2&&out.line_args[0][1]==3&&out.line_args[0][2]==9&&out.line_args[0][4]==7);
 CHECK(out.line_args[2][1]==5);
 memset(&out,0xff,sizeof(out));CHECK(gpm2_ui_horizontal_line_strip(2,6,9,5,7,&in,&out)==1&&out.line_calls==0);
}

static void test_wave105_border_draw(void) {
 gpm2_ui_line_draw_in_t line_in;gpm2_ui_border_draw_in_t in;gpm2_ui_border_draw_out_t out;
 memset(&line_in,0,sizeof(line_in));memset(&in,0,sizeof(in));line_in.vertical_result=77;in.line_draw=&line_in;
 CHECK(gpm2_ui_border_draw(2,3,9,8,0x11,0x22,1,&in,&out)==1);
 CHECK(out.line_calls==4);
 CHECK(out.line_args[0][0]==2&&out.line_args[0][1]==3&&out.line_args[0][2]==9&&out.line_args[0][3]==3&&out.line_args[0][4]==0x11);
 CHECK(out.line_args[1][0]==9&&out.line_args[1][1]==3&&out.line_args[1][2]==9&&out.line_args[1][3]==9&&out.line_args[1][4]==0x22);
 CHECK(out.line_args[2][0]==9&&out.line_args[2][1]==8&&out.line_args[2][2]==2&&out.line_args[2][3]==8&&out.line_args[2][4]==0x22);
 CHECK(out.line_args[3][0]==2&&out.line_args[3][1]==8&&out.line_args[3][2]==2&&out.line_args[3][3]==3&&out.line_args[3][4]==0x11);
 CHECK(out.line_results[3]==77);
 CHECK(gpm2_ui_border_draw(2,3,9,8,0x11,0x22,0,&in,&out)==1);
 CHECK(out.line_args[0][4]==0x22&&out.line_args[1][4]==0x11&&out.line_args[2][4]==0x11&&out.line_args[3][4]==0x22);
 {
  static uint8_t framebuffer[640*480];gpm2_ui_raster_in_t raster;
  memset(framebuffer,0,sizeof(framebuffer));memset(&raster,0,sizeof(raster));raster.framebuffer=framebuffer;raster.framebuffer_size=sizeof(framebuffer);line_in.raster=&raster;
  memset(&out,0xff,sizeof(out));CHECK(gpm2_ui_border_draw(2,3,9,8,0x11,0x22,1,&in,&out)==1);
  CHECK(framebuffer[3*640+2]==0x11&&framebuffer[3*640+8]==0x11&&framebuffer[3*640+9]==0x22);
  CHECK(framebuffer[9*640+9]==0);
  CHECK(framebuffer[8*640+2]==0x22&&framebuffer[8*640+3]==0x22&&framebuffer[8*640+9]==0x22);
  CHECK(framebuffer[4*640+2]==0x11);
 }
}

static void test_wave106_driver_name_lookup(void) {
 static uint8_t drivers[79*174];gpm2_race_driver_name_lookup_out_t out;
 memset(drivers,0,sizeof(drivers));
 drivers[2*174]=3;
 CHECK(gpm2_race_driver_name_lookup(2,drivers,&out)==1);
 CHECK(out.driver_offset==2*174u&&out.encoded==3&&out.table==0&&out.name_index==3&&out.stride==21);
 CHECK(out.entry_va==0x006b1620u+3*21u);
 drivers[5*174]=(uint8_t)-4;
 CHECK(gpm2_race_driver_name_lookup(5,drivers,&out)==1);
 CHECK(out.driver_offset==5*174u&&out.encoded==-4&&out.table==1&&out.name_index==3&&out.stride==20);
 CHECK(out.entry_va==0x006b3940u+3*20u);
 drivers[7*174]=0x4f;
 CHECK(gpm2_race_driver_name_lookup(7,drivers,&out)==1);
 CHECK(out.encoded==0x4f&&out.table==1&&out.name_index==-80&&out.stride==20);
 CHECK(out.entry_va==0x006b3940u-80*20u);
 drivers[9*174]=(uint8_t)-128;
 CHECK(gpm2_race_driver_name_lookup(9,drivers,&out)==1);
 CHECK(out.encoded==-128&&out.table==1&&out.name_index==127&&out.stride==20);
 CHECK(out.entry_va==0x006b3940u+127*20u);
 drivers[78*174]=0x4e;
 CHECK(gpm2_race_driver_name_lookup(78,drivers,&out)==1&&out.table==0&&out.name_index==0x4e&&out.stride==21);
 CHECK(gpm2_race_driver_name_lookup(79,drivers,&out)==-1);
 CHECK(gpm2_race_driver_name_lookup(-1,drivers,&out)==-1);
 CHECK(gpm2_race_driver_name_lookup(2,0,&out)==-1);
 CHECK(gpm2_race_driver_name_lookup(2,drivers,0)==-1);
}

static void test_wave107_record_show_window(void) {
 enum { stride=21850 };
 uint8_t records[2*stride];uint32_t handle=0;
 memset(records,0,sizeof(records));
 test_put_u32(records,stride+8,1u);
 test_put_u32(records,stride+0xc,0xabcdu);
 test_put_u32(records,stride+0,2u);
 CHECK(gpm2_ui_record_show_window(1,records,2,0,0,&handle)==1&&handle==0xabcdu);
 handle=0;test_put_u32(records,stride+0,1u);
 CHECK(gpm2_ui_record_show_window(1,records,2,10,0x00481250u,&handle)==0&&handle==0u);
 CHECK(gpm2_ui_record_show_window(1,records,2,11,0,&handle)==0&&handle==0u);
 CHECK(gpm2_ui_record_show_window(1,records,2,11,0x00481250u,&handle)==1&&handle==0xabcdu);
 handle=0;test_put_u32(records,stride+8,0u);
 CHECK(gpm2_ui_record_show_window(1,records,2,11,0x00481250u,&handle)==0&&handle==0u);
 test_put_u32(records,stride+8,1u);test_put_u32(records,stride+0xc,0u);
 CHECK(gpm2_ui_record_show_window(1,records,2,11,0x00481250u,&handle)==0&&handle==0u);
 CHECK(gpm2_ui_record_show_window(-1,records,2,11,0x00481250u,&handle)==0&&handle==0u);
 CHECK(gpm2_ui_record_show_window(2,records,2,11,0x00481250u,&handle)==-1);
 CHECK(gpm2_ui_record_show_window(1,0,2,11,0x00481250u,&handle)==-1);
 CHECK(gpm2_ui_record_show_window(1,records,2,11,0x00481250u,0)==-1);
}

static void test_wave108_command_media_callback(void) {
 uint8_t busy=0,cmd=7;uint32_t gate=0,dword=9;gpm2_race_command_cleanup_in_t clean;gpm2_race_command_media_callback_in_t in;gpm2_race_command_media_callback_out_t out;
 memset(&clean,0,sizeof(clean));clean.busy_71be94=&busy;clean.gate_57b2ee=&gate;clean.command_6510d0=&cmd;clean.dword_5caf60=&dword;
 memset(&in,0,sizeof(in));in.command_6510d0=&cmd;in.command_cleanup=&clean;in.command_processor_result=1;
 CHECK(gpm2_race_command_media_callback(&in,&out)==1);
 CHECK(out.entered==1&&out.command_processor_calls==1&&out.command_processor_result==1&&out.command_write==0&&out.cleanup.entered==0);
 in.command_processor_result=0;cmd=7;
 CHECK(gpm2_race_command_media_callback(&in,&out)==1);
 CHECK(out.command_write==1&&cmd==1&&out.cleanup.entered==1&&out.cleanup.command_range_calls[0]==1&&dword==0);
 in.network_57b2ee=1;in.callback_58abe0=0;in.field_71be78=0;
 CHECK(gpm2_race_command_media_callback(&in,&out)==1&&out.entered==0&&out.command_processor_calls==0);
 in.callback_58abe0=0x00481250u;in.field_71be78=1;
 CHECK(gpm2_race_command_media_callback(&in,&out)==1&&out.entered==0);
 in.field_71be78=0;in.command_processor_result=1;
 CHECK(gpm2_race_command_media_callback(&in,&out)==1&&out.entered==1&&out.command_processor_calls==1);
 CHECK(gpm2_race_command_media_callback(0,&out)==-1);
 CHECK(gpm2_race_command_media_callback(&in,0)==-1);
}

static void test_wave109_weather_status_draw(void) {
 uint8_t color=0,field=1;gpm2_ui_window_region_update_in_t region;gpm2_ui_line_draw_in_t line;gpm2_ui_text_render_in_t text;gpm2_race_weather_status_draw_in_t in;gpm2_race_weather_status_draw_out_t out;
 memset(&region,0,sizeof(region));region.field_7153fc=&field;
 memset(&line,0,sizeof(line));memset(&text,0,sizeof(text));
 memset(&in,0,sizeof(in));in.command_6510d0=0x14;in.current_weather_645fca=1;in.target_weather_66d3b6=2;in.color_6dd4f8=&color;in.region_update=&region;in.line_draw=&line;in.text_render=&text;in.resource_instance_6f7348=0x1122u;
 in.weather_labels[0]="calm";in.weather_labels[1]="same";in.weather_labels[2]="worse";in.weather_labels[3]="better";
 CHECK(gpm2_race_weather_status_draw(&in,&out)==1);
 CHECK(out.entered==1&&out.focus_helper_calls==1&&out.focus_helper_arg==0);
 CHECK(strcmp(out.weather_file,"weat3.pcx")==0&&out.sprintf_arg==3);
 CHECK(out.region_update_result==1&&out.region_update.helper411de0_args[5]==0x34);
 CHECK(out.strip_result==1&&out.strip.line_calls==17&&out.strip.line_args[0][0]==0x9d&&out.strip.line_args[0][1]==0x102&&out.strip.line_args[0][2]==0x13d&&out.strip.line_args[0][4]==0x19);
 CHECK(out.border_result==1&&out.border.line_calls==4&&out.border.line_args[1][3]==0x113);
 CHECK(color==0xb&&out.color_writes==2);
 CHECK(out.weather_table_value==3&&out.resource_id==0x26b9&&out.loadstring_calls==1);
 CHECK(strcmp(out.weather_label,"better")==0);
 CHECK(out.text_result!=-1&&out.text_render.character_count==6);
 in.command_6510d0=1;
 CHECK(gpm2_race_weather_status_draw(&in,&out)==1);
 CHECK(out.focus_helper_calls==1&&out.entered==0&&out.strip_result==0);
 in.command_6510d0=0x14;in.current_weather_645fca=5;
 CHECK(gpm2_race_weather_status_draw(&in,&out)==-1);
 CHECK(gpm2_race_weather_status_draw(0,&out)==-1);
 CHECK(gpm2_race_weather_status_draw(&in,0)==-1);
}

static void test_wave110_media_play_open(void) {
 gpm2_media_state_t st;gpm2_media_play_open_in_t in;gpm2_media_play_open_out_t out;
 memset(&st,0xff,sizeof(st));memset(&in,0,sizeof(in));
 in.path="x.fli";in.type_arg=0x1111;in.divisor=10;in.width=0x9b;in.height=0x53;in.flags=0;in.callback=0x1234;in.state=&st;in.backbuffer_6dacd0=0x5678;
 in.open_result=0;in.decoder_result=1;in.palette_result=1;in.start_result=1;in.source_5b0480=0xaaaa;in.header_width=320;in.header_height=240;in.header_frame_count=39;
 CHECK(gpm2_media_play_open(&in,&out)==1);
 CHECK(out.reset_calls==1&&out.reset_args[0]==0&&out.open_calls==1&&out.decoder_calls==1&&out.palette_calls==1);
 CHECK(out.wing_color_table_calls==1&&out.wing_color_table_args[0]==0x5678&&out.wing_color_table_args[2]==0x100);
 CHECK(st.callback_5b047c==0x1234u&&st.flags_copy_5b04bc==0u&&st.field_5b04b4==0u&&st.field_5b03ec==0u);
 CHECK(st.pos_x_5b0478==0u&&st.pos_y_5b047a==0u&&st.width_5b04b8==0x9bu&&st.height_5b04c4==0x53u);
 CHECK(st.copy_5b03d8==0xaaaau&&st.header_width_5b08d0==320u&&st.header_height_5b0a84==240u);
 CHECK(st.header_pointer_71b1cc==0x005b03f0u&&st.frame_count_5b08dc==39u&&st.active_5b04ac==1u&&st.tick_5b03dc==100u);
 CHECK(out.prepare_calls==1&&out.start_calls==1&&out.start_result==1);
 in.path="FLISB.FLI";
 CHECK(gpm2_media_play_open(&in,&out)==1&&st.frame_count_5b08dc==0x27u);
 in.path="x.fli";in.flags=0x200;
 CHECK(gpm2_media_play_open(&in,&out)==1&&st.width_5b04b8==0xa0u&&st.height_5b04c4==0x82u);
 in.flags=0;in.palette_result=0;
 CHECK(gpm2_media_play_open(&in,&out)==0&&out.reset_calls==2&&out.reset_args[1]==1&&out.wing_color_table_calls==0);
 in.palette_result=1;in.open_result=-1;
 CHECK(gpm2_media_play_open(&in,&out)==0&&out.decoder_calls==0);
 in.open_result=0;in.decoder_result=0;
 CHECK(gpm2_media_play_open(&in,&out)==0&&out.palette_calls==0);
 in.decoder_result=1;in.start_result=0;
 CHECK(gpm2_media_play_open(&in,&out)==0&&out.start_calls==1&&out.reset_calls==1);
 in.start_result=1;in.divisor=0;
 CHECK(gpm2_media_play_open(&in,&out)==-1);
 CHECK(gpm2_media_play_open(0,&out)==-1);
 CHECK(gpm2_media_play_open(&in,0)==-1);
}

static void test_wave111_command_processor(void) {
 uint8_t queue[3*16],cars[40*0x606],teams[20*0xe78],drivers[79*174],normal[79*21],special[50*20],palette[1024],media_cur[256],color=0;
 int32_t count=1;uint32_t index=0;uint8_t mirror=0;gpm2_media_state_t media_state;gpm2_media_play_open_in_t media;gpm2_ui_palette_rect_fill_in_t rect;gpm2_ui_centered_text_draw_in_t text_in;gpm2_race_command_processor_in_t in;gpm2_race_command_processor_out_t out;
 memset(queue,0,sizeof(queue));memset(cars,0,sizeof(cars));memset(teams,0,sizeof(teams));memset(drivers,0,sizeof(drivers));memset(normal,0,sizeof(normal));memset(special,0,sizeof(special));memset(palette,0,sizeof(palette));memset(media_cur,0,sizeof(media_cur));
 cars[2*0x606+0x22]=5;cars[2*0x606+0x24]=2;cars[5*0x606+0x22]=5;cars[5*0x606+0x24]=1;
 teams[2*0xe78+3]=2;teams[1*0xe78+3]=1;teams[2*0xe78]=0x44;teams[1*0xe78]=0x44;drivers[5*174]=5;memcpy(normal+5*21,"N5",3);
 memset(&media_state,0,sizeof(media_state));memset(&media,0,sizeof(media));media.state=&media_state;media.open_result=0;media.decoder_result=1;media.palette_result=1;media.start_result=1;media.source_5b0480=0xaaaa;media.header_width=320;media.header_height=240;media.header_frame_count=39;
 memset(&rect,0,sizeof(rect));rect.system_palette_entries=palette;memset(&text_in,0,sizeof(text_in));
 memset(&in,0,sizeof(in));in.queue_count=&count;in.command_queue=queue;in.command_queue_capacity=3;in.index_647488=&index;in.command_6510d0=&mirror;in.cars=cars;in.car_count=40;in.team_records=teams;in.team_count=20;in.driver_records=drivers;in.normal_names=normal;in.special_names=special;in.current_media=(char*)media_cur;in.current_media_capacity=sizeof(media_cur);in.media_open=&media;in.resource_instance_6f7348=0x1122;in.color_6dd4f8=&color;in.palette_fill=&rect;in.centered_text=&text_in;in.backbuffer_6dacd0=0x5678;in.wing_target_6f7380=0x8765;
 in.message_formats[0]="%s has gained a place!";in.message_formats[1]="%s is out!";in.message_formats[2]="%s and %s have collided!";in.message_formats[3]="%s enters the pits!";in.message_formats[4]="Stop/Go penalty for %s!";in.message_formats[5]="%s has won the race!";in.message_formats[6]="%s has lost a place!";
 queue[0]=1;test_put_u32(queue,4,2);test_put_u32(queue,8,5);
 CHECK(gpm2_race_command_processor(&in,&out)==1);
 CHECK(out.count_calls==1&&out.duplicate_skips==0&&out.command==1&&out.param1==2&&out.param2==5);
 CHECK(strcmp(out.fli_path,"flis\\CBpal.fli")==0&&out.team1==2&&out.team2==1);
 CHECK(out.media_open_result==1&&out.media_open.start_calls==1&&media_state.active_5b04ac==1u);
 CHECK(strcmp((char*)media_cur,out.fli_path)==0);
 CHECK(out.loadstring_calls==1&&out.resource_id==0x241e&&out.driver_lookup_calls==1&&out.driver_ids[0]==5);
 CHECK(strcmp(out.message,"N5 has gained a place!")==0);
 CHECK(color==0xb&&out.palette_result==0&&out.text_result==0&&out.blit_calls==1&&out.blit_args[0]==0x5678u&&out.blit_args[5]==0x8765u);
 CHECK(out.commentary_calls==1&&out.commentary_args[0]==0x37&&out.commentary_args[3]==5&&out.commentary_args[4]==0);
 CHECK(index==1u&&out.queue_increment==1);
 memset(media_cur,0,sizeof(media_cur));memcpy(media_cur,"flis\\CBpal.fli",15);index=0;
 CHECK(gpm2_race_command_processor(&in,&out)==0&&out.media_duplicate==1&&out.media_open_result==0&&index==0u);
 memset(media_cur,0,sizeof(media_cur));count=3;index=1;queue[0]=7;test_put_u32(queue,4,2);test_put_u32(queue,8,2);queue[16]=7;test_put_u32(queue,20,2);test_put_u32(queue,24,2);queue[32]=7;test_put_u32(queue,36,2);test_put_u32(queue,40,5);
 CHECK(gpm2_race_command_processor(&in,&out)==1&&out.duplicate_skips==1&&strcmp(out.fli_path,"flis\\pitsCpal.fli")==0&&index==3u);
 CHECK(out.resource_id==0x2421&&strcmp(out.message,"N5 enters the pits!")==0&&out.commentary_args[0]==0x34&&out.commentary_args[4]==0x44);
 count=1;index=0;queue[0]=6;test_put_u32(queue,4,2);test_put_u32(queue,8,5);
 CHECK(gpm2_race_command_processor(&in,&out)==1&&out.driver_lookup_calls==2&&strcmp(out.message,"N5 and N5 have collided!")==0&&out.commentary_args[0]==0x3c&&out.commentary_args[3]==5&&out.commentary_args[4]==5);
 queue[0]=0;index=0;
 CHECK(gpm2_race_command_processor(&in,&out)==-1);
 CHECK(gpm2_race_command_processor(0,&out)==-1);
 CHECK(gpm2_race_command_processor(&in,0)==-1);
}

static void test_wave112_media_callback_processor_integration(void) {
 uint8_t queue[16],cars[40*0x606],teams[20*0xe78],drivers[79*174],normal[79*21],special[50*20],palette[1024],media_cur[256],mirror=7,busy=0;uint32_t gate=0,dword=9,index=0;int32_t count=1;
 gpm2_media_state_t media_state;gpm2_media_play_open_in_t media;gpm2_ui_palette_rect_fill_in_t rect;gpm2_ui_centered_text_draw_in_t text_in;gpm2_race_command_processor_in_t cp;gpm2_race_command_cleanup_in_t clean;gpm2_race_command_media_callback_in_t in;gpm2_race_command_media_callback_out_t out;
 memset(queue,0,sizeof(queue));memset(cars,0,sizeof(cars));memset(teams,0,sizeof(teams));memset(drivers,0,sizeof(drivers));memset(normal,0,sizeof(normal));memset(special,0,sizeof(special));memset(palette,0,sizeof(palette));memset(media_cur,0,sizeof(media_cur));
 queue[0]=1;test_put_u32(queue,4,2);test_put_u32(queue,8,5);cars[2*0x606+0x22]=5;cars[2*0x606+0x24]=2;cars[5*0x606+0x22]=5;cars[5*0x606+0x24]=1;teams[2*0xe78+3]=2;teams[1*0xe78+3]=1;drivers[5*174]=5;memcpy(normal+5*21,"N5",3);memcpy(media_cur,"flis\\CBpal.fli",15);
 memset(&media_state,0,sizeof(media_state));memset(&media,0,sizeof(media));media.state=&media_state;media.open_result=0;media.decoder_result=1;media.palette_result=1;media.start_result=1;
 memset(&rect,0,sizeof(rect));rect.system_palette_entries=palette;memset(&text_in,0,sizeof(text_in));
 memset(&cp,0,sizeof(cp));cp.queue_count=&count;cp.command_queue=queue;cp.command_queue_capacity=1;cp.index_647488=&index;cp.command_6510d0=&mirror;cp.cars=cars;cp.car_count=40;cp.team_records=teams;cp.team_count=20;cp.driver_records=drivers;cp.normal_names=normal;cp.special_names=special;cp.current_media=(char*)media_cur;cp.current_media_capacity=sizeof(media_cur);cp.media_open=&media;cp.color_6dd4f8=&media_cur[200];cp.palette_fill=&rect;cp.centered_text=&text_in;cp.message_formats[0]="%s has gained a place!";cp.message_formats[1]="%s is out!";cp.message_formats[2]="%s and %s have collided!";cp.message_formats[3]="%s enters the pits!";cp.message_formats[4]="Stop/Go penalty for %s!";cp.message_formats[5]="%s has won the race!";cp.message_formats[6]="%s has lost a place!";
 memset(&clean,0,sizeof(clean));clean.busy_71be94=&busy;clean.gate_57b2ee=&gate;clean.command_6510d0=&mirror;clean.dword_5caf60=&dword;
 memset(&in,0,sizeof(in));in.command_6510d0=&mirror;in.command_cleanup=&clean;in.command_processor_result=1;in.command_processor=&cp;
 CHECK(gpm2_race_command_media_callback(&in,&out)==1);
 CHECK(out.command_processor_reconstructed==1&&out.command_processor_result==0&&out.command_processor.media_duplicate==1);
 CHECK(out.command_write==1&&mirror==1&&out.cleanup.entered==1);
}

static void test_wave112_zero_event_processor_integration(void) {
 static uint8_t ui_records[GPM2_UI_RECORD_STRIDE*7u],queue[16],cars[40*0x606],teams[20*0xe78],drivers[79*174],normal[79*21],special[50*20],palette[1024],media_cur[256];
 static gpm2_ui_state_t ui_state;
 uint16_t flags=0;int32_t count=1;uint32_t busy=0,deferred=0,f66d3b8=1,f638cf4=0,f647488=9,f71508c=0,f61b250=1,f61b258=2;uint8_t f54df40=0,mirror=0;
 gpm2_race_frame_timer_stop_in_t timer;gpm2_media_state_t media_state;gpm2_media_play_open_in_t media;gpm2_ui_palette_rect_fill_in_t rect;gpm2_ui_centered_text_draw_in_t text_in;gpm2_race_command_processor_in_t cp;gpm2_race_zero_event_queue_handler_in_t in;gpm2_race_zero_event_queue_handler_out_t out;
 memset(ui_records,0,sizeof(ui_records));memset(&ui_state,0,sizeof(ui_state));memset(queue,0,sizeof(queue));memset(cars,0,sizeof(cars));memset(teams,0,sizeof(teams));memset(drivers,0,sizeof(drivers));memset(normal,0,sizeof(normal));memset(special,0,sizeof(special));memset(palette,0,sizeof(palette));memset(media_cur,0,sizeof(media_cur));
 ui_state.field_695f00=0x1111;ui_state.screen_callback=0x2222;ui_state.control_count=1;test_put_u32(ui_records,0x20,0x3333);queue[0]=1;test_put_u32(queue,4,2);test_put_u32(queue,8,5);cars[2*0x606+0x22]=5;cars[2*0x606+0x24]=2;cars[5*0x606+0x22]=5;cars[5*0x606+0x24]=1;teams[2*0xe78+3]=2;teams[1*0xe78+3]=1;drivers[5*174]=5;memcpy(normal+5*21,"N5",3);
 memset(&timer,0,sizeof(timer));timer.flags_66e508=&flags;timer.field_66d3b8=&f66d3b8;timer.field_638cf4=&f638cf4;timer.redraw_callback_695f00=0x1111;
 memset(&media_state,0,sizeof(media_state));memset(&media,0,sizeof(media));media.state=&media_state;media.open_result=0;media.decoder_result=1;media.palette_result=1;media.start_result=1;memset(&rect,0,sizeof(rect));rect.system_palette_entries=palette;memset(&text_in,0,sizeof(text_in));
 memset(&cp,0,sizeof(cp));cp.queue_count=&count;cp.command_queue=queue;cp.command_queue_capacity=1;cp.index_647488=&f647488;cp.command_6510d0=&mirror;cp.cars=cars;cp.car_count=40;cp.team_records=teams;cp.team_count=20;cp.driver_records=drivers;cp.normal_names=normal;cp.special_names=special;cp.current_media=(char*)media_cur;cp.current_media_capacity=sizeof(media_cur);cp.media_open=&media;cp.color_6dd4f8=&media_cur[200];cp.palette_fill=&rect;cp.centered_text=&text_in;cp.message_formats[0]="%s has gained a place!";cp.message_formats[1]="%s is out!";cp.message_formats[2]="%s and %s have collided!";cp.message_formats[3]="%s enters the pits!";cp.message_formats[4]="Stop/Go penalty for %s!";cp.message_formats[5]="%s has won the race!";cp.message_formats[6]="%s has lost a place!";
 memset(&in,0,sizeof(in));in.flags_66e508=&flags;in.command_queue_count=&count;in.freeze_word_66d40a=1;in.busy_651108=&busy;in.deferred_66d1a8=&deferred;in.timer_stop=&timer;in.field_54df40=&f54df40;in.ui_records=ui_records;in.ui_record_count=7;in.ui_state=&ui_state;in.command_queue=queue;in.command_queue_capacity=1;in.command_code_6510d0=&mirror;in.field_647488=&f647488;in.field_71508c=&f71508c;in.control_count_after_first_create=1;in.field_61b250=&f61b250;in.field_61b258=&f61b258;in.command_processor=&cp;in.helper517340_result=0;
 CHECK(gpm2_race_zero_event_queue_handler(&in,&out)==1);
 CHECK(out.command_processor_reconstructed==1&&out.helper517340_result==1&&out.command_processor.command==1);
 CHECK(out.command_processor.media_open_result==1&&out.command_processor.commentary_args[0]==0x37);
 CHECK(f647488==1u&&out.helper518200_calls==0);
}

static void test_wave113_speech_number_fragments(void) {
 char speech[64];
 memset(speech,0,sizeof(speech));
 CHECK(gpm2_race_speech_fragment_d(5,0,speech,sizeof(speech))==1);
 CHECK(strcmp(speech,"d5.wav!")==0);
 memcpy(speech,"x",2);
 CHECK(gpm2_race_speech_fragment_d(6,1,speech,sizeof(speech))==1);
 CHECK(strcmp(speech,"xd6.wav!")==0);
 CHECK(gpm2_race_speech_fragment_d(-12,0x100,speech,sizeof(speech))==1);
 CHECK(strcmp(speech,"d-12.wav!")==0);
 CHECK(gpm2_race_speech_fragment_and(7,0,speech,sizeof(speech))==1&&strcmp(speech,"and7.wav!")==0);
 CHECK(gpm2_race_speech_fragment_t(-3,0,speech,sizeof(speech))==1&&strcmp(speech,"t-3.wav!")==0);
 CHECK(gpm2_race_speech_fragment_plain(42,0,speech,sizeof(speech))==1&&strcmp(speech,"42.wav!")==0);
 memcpy(speech,"x",2);
 CHECK(gpm2_race_speech_fragment_plain(42,1,speech,sizeof(speech))==1&&strcmp(speech,"x42.wav!")==0);
 CHECK(gpm2_race_speech_fragment_d(5,0,speech,4)==-1);
 CHECK(gpm2_race_speech_fragment_d(5,0,0,64)==-1);
}

static void test_wave114_literal_speech_fragments(void) {
 char speech[160];
 struct { int32_t (*fn)(int32_t,int32_t,char*,int32_t); const char *prefix; } rows[] = {
  {gpm2_race_speech_fragment_ftwoc,"ftwoc"},{gpm2_race_speech_fragment_ftens,"ftens"},
  {gpm2_race_speech_fragment_fcheq,"fcheq"},{gpm2_race_speech_fragment_false,"false"},
  {gpm2_race_speech_fragment_stall,"stall"},{gpm2_race_speech_fragment_pass,"pass"},
  {gpm2_race_speech_fragment_weat,"weat"},{gpm2_race_speech_fragment_form,"form"},
  {gpm2_race_speech_fragment_intro,"intro"},{gpm2_race_speech_fragment_ord,"ord"}
 };
 size_t index;
 for (index=0;index<sizeof(rows)/sizeof(rows[0]);index++) {
  char expected[64];
  memset(speech,0,sizeof(speech));
  CHECK(rows[index].fn(12,0,speech,sizeof(speech))==1);
  memcpy(expected,rows[index].prefix,strlen(rows[index].prefix));
  memcpy(expected+strlen(rows[index].prefix),"12.wav!",8);
  CHECK(strcmp(speech,expected)==0);
 }
 memset(speech,0,sizeof(speech));
 CHECK(gpm2_race_speech_fragment_ftwoc(1,0,speech,sizeof(speech))==1);
 CHECK(gpm2_race_speech_fragment_ftens(2,1,speech,sizeof(speech))==1);
 CHECK(gpm2_race_speech_fragment_fcheq(3,1,speech,sizeof(speech))==1);
 CHECK(gpm2_race_speech_fragment_false(4,1,speech,sizeof(speech))==1);
 CHECK(gpm2_race_speech_fragment_stall(5,1,speech,sizeof(speech))==1);
 CHECK(gpm2_race_speech_fragment_pass(6,1,speech,sizeof(speech))==1);
 CHECK(gpm2_race_speech_fragment_weat(7,1,speech,sizeof(speech))==1);
 CHECK(gpm2_race_speech_fragment_form(8,1,speech,sizeof(speech))==1);
 CHECK(gpm2_race_speech_fragment_intro(9,1,speech,sizeof(speech))==1);
 CHECK(gpm2_race_speech_fragment_ord(10,1,speech,sizeof(speech))==1);
 CHECK(strcmp(speech,"ftwoc1.wav!ftens2.wav!fcheq3.wav!false4.wav!stall5.wav!pass6.wav!weat7.wav!form8.wav!intro9.wav!ord10.wav!")==0);
 memcpy(speech,"x",2);
 CHECK(gpm2_race_speech_fragment_ftwoc(-2,1,speech,sizeof(speech))==1);
 CHECK(strcmp(speech,"xftwoc-2.wav!")==0);
 CHECK(gpm2_race_speech_fragment_ftwoc(12,0x100,speech,sizeof(speech))==1);
 CHECK(strcmp(speech,"ftwoc12.wav!")==0);
 CHECK(gpm2_race_speech_fragment_intro(12,0,speech,12)==-1);
}

static void test_wave115_adjusted_speech_fragments(void) {
 char speech[96];uint8_t flag;
 memset(speech,0,sizeof(speech));flag=0;
 CHECK(gpm2_race_speech_fragment_th(4,0,speech,sizeof(speech),&flag)==1);
 CHECK(strcmp(speech,"th5.wav!")==0&&flag==0);
 CHECK(gpm2_race_speech_fragment_pos(16,1,speech,sizeof(speech),&flag)==1);
 CHECK(strcmp(speech,"th5.wav!pos17.wav!")==0&&flag==1);
 flag=0;
 CHECK(gpm2_race_speech_fragment_th(15,0,speech,sizeof(speech),&flag)==1);
 CHECK(strcmp(speech,"th16.wav!")==0&&flag==0);
 CHECK(gpm2_race_speech_fragment_th(0x7fffffff,0,speech,sizeof(speech),&flag)==1);
 CHECK(strcmp(speech,"th-2147483648.wav!")==0&&flag==0);
 CHECK(gpm2_race_speech_fragment_g(5,0,speech,sizeof(speech))==1);
 CHECK(strcmp(speech,"g4.wav!")==0);
 CHECK(gpm2_race_speech_fragment_g((int32_t)-2147483647-1,0,speech,sizeof(speech))==1);
 CHECK(strcmp(speech,"g2147483647.wav!")==0);
 CHECK(gpm2_race_speech_fragment_pos(4,0,speech,9,&flag)==-1);
 CHECK(gpm2_race_speech_fragment_pos(4,0,speech,sizeof(speech),0)==-1);
}

static void test_wave116_ceuro_speech_fragment(void) {
 char speech[96];
 memset(speech,0,sizeof(speech));
 CHECK(gpm2_race_speech_fragment_ceuro(0,0,speech,sizeof(speech))==1&&strcmp(speech,"c0.wav!")==0);
 CHECK(gpm2_race_speech_fragment_ceuro(14,0,speech,sizeof(speech))==1&&strcmp(speech,"c14.wav!")==0);
 CHECK(gpm2_race_speech_fragment_ceuro(15,0,speech,sizeof(speech))==1&&strcmp(speech,"cceuro.wav!")==0);
 CHECK(gpm2_race_speech_fragment_ceuro(19,0,speech,sizeof(speech))==1&&strcmp(speech,"cceuro.wav!")==0);
 CHECK(gpm2_race_speech_fragment_ceuro(20,0,speech,sizeof(speech))==1&&strcmp(speech,"c20.wav!")==0);
 CHECK(gpm2_race_speech_fragment_ceuro(21,0,speech,sizeof(speech))==1&&strcmp(speech,"cceuro.wav!")==0);
 CHECK(gpm2_race_speech_fragment_ceuro(-1,0,speech,sizeof(speech))==1&&strcmp(speech,"cceuro.wav!")==0);
 memcpy(speech,"x",2);
 CHECK(gpm2_race_speech_fragment_ceuro(3,1,speech,sizeof(speech))==1&&strcmp(speech,"xc3.wav!")==0);
 CHECK(gpm2_race_speech_fragment_ceuro(3,0x100,speech,sizeof(speech))==1&&strcmp(speech,"c3.wav!")==0);
 CHECK(gpm2_race_speech_fragment_ceuro(3,0,speech,7)==-1);
}

static void test_wave117_parted_speech_fragments(void) {
 char speech[96];
 memset(speech,0,sizeof(speech));
 CHECK(gpm2_race_speech_fragment_lap(5,0,1,speech,sizeof(speech))==1&&strcmp(speech,"lap5a.wav!")==0);
 CHECK(gpm2_race_speech_fragment_lap(5,0,4,speech,sizeof(speech))==1&&strcmp(speech,"lap5d.wav!")==0);
 CHECK(gpm2_race_speech_fragment_lap(5,0,0,speech,sizeof(speech))==1&&strcmp(speech,"lap5.wav!")==0);
 CHECK(gpm2_race_speech_fragment_lap(5,0,5,speech,sizeof(speech))==1&&strcmp(speech,"lap5.wav!")==0);
 CHECK(gpm2_race_speech_fragment_lap(5,0,-1,speech,sizeof(speech))==1&&strcmp(speech,"lap5.wav!")==0);
 CHECK(gpm2_race_speech_fragment_lap(5,0,0x101,speech,sizeof(speech))==1&&strcmp(speech,"lap5.wav!")==0);
 CHECK(gpm2_race_speech_fragment_fpits(7,0,1,speech,sizeof(speech))==1&&strcmp(speech,"fpits7a.wav!")==0);
 CHECK(gpm2_race_speech_fragment_fpits(7,0,0x101,speech,sizeof(speech))==1&&strcmp(speech,"fpits7a.wav!")==0);
 CHECK(gpm2_race_speech_fragment_fpits(7,0,0x100,speech,sizeof(speech))==1&&strcmp(speech,"fpits7.wav!")==0);
 CHECK(gpm2_race_speech_fragment_fpits(7,0,0x84,speech,sizeof(speech))==1&&strcmp(speech,"fpits7.wav!")==0);
 memcpy(speech,"x",2);
 CHECK(gpm2_race_speech_fragment_fpits(7,1,2,speech,sizeof(speech))==1&&strcmp(speech,"xfpits7b.wav!")==0);
 CHECK(gpm2_race_speech_fragment_fpits(7,0x100,2,speech,sizeof(speech))==1&&strcmp(speech,"fpits7b.wav!")==0);
 CHECK(gpm2_race_speech_fragment_lap(5,0,1,speech,9)==-1);
}

static void test_wave118_speech_pause(void) {
 gpm2_race_speech_pause_out_t out;memset(&out,0,sizeof(out));
 CHECK(gpm2_race_speech_pause(123,&out)==1);
 CHECK(out.sleep_calls==1&&out.sleep_milliseconds==3);
 CHECK(gpm2_race_speech_pause(123,0)==-1);
}

static void test_wave119_selector_speech_fragments(void) {
 char speech[160];
 memset(speech,0,sizeof(speech));
 CHECK(gpm2_race_speech_fragment_pit(1,0,1,speech,sizeof(speech))==1&&strcmp(speech,"pit1a.wav!")==0);
 CHECK(gpm2_race_speech_fragment_ftyre(2,0,2,speech,sizeof(speech))==1&&strcmp(speech,"ftyre2b.wav!")==0);
 CHECK(gpm2_race_speech_fragment_reti(3,0,3,speech,sizeof(speech))==1&&strcmp(speech,"reti3c.wav!")==0);
 CHECK(gpm2_race_speech_fragment_early(4,0,4,speech,sizeof(speech))==1&&strcmp(speech,"early4d.wav!")==0);
 CHECK(gpm2_race_speech_fragment_midd(5,0,0,speech,sizeof(speech))==1&&strcmp(speech,"midd5.wav!")==0);
 CHECK(gpm2_race_speech_fragment_endd(6,0,5,speech,sizeof(speech))==1&&strcmp(speech,"endd6.wav!")==0);
 CHECK(gpm2_race_speech_fragment_send(7,0,0x104,speech,sizeof(speech))==1&&strcmp(speech,"send7d.wav!")==0);
 CHECK(gpm2_race_speech_fragment_rend(8,0,0x100,speech,sizeof(speech))==1&&strcmp(speech,"rend8.wav!")==0);
 memcpy(speech,"x",2);
 CHECK(gpm2_race_speech_fragment_pit(-2,1,2,speech,sizeof(speech))==1&&strcmp(speech,"xpit-2b.wav!")==0);
 CHECK(gpm2_race_speech_fragment_pit(-2,0x100,2,speech,sizeof(speech))==1&&strcmp(speech,"pit-2b.wav!")==0);
 CHECK(gpm2_race_speech_fragment_pit(1,0,1,speech,9)==-1);
}

static void test_wave120_two_part_speech_fragments(void) {
 char speech[96];
 memset(speech,0,sizeof(speech));
 CHECK(gpm2_race_speech_fragment_qual(3,0,1,speech,sizeof(speech))==1&&strcmp(speech,"qual3a.wav!")==0);
 CHECK(gpm2_race_speech_fragment_qual(3,0,2,speech,sizeof(speech))==1&&strcmp(speech,"qual3b.wav!")==0);
 CHECK(gpm2_race_speech_fragment_qual(3,0,3,speech,sizeof(speech))==1&&strcmp(speech,"qual3.wav!")==0);
 CHECK(gpm2_race_speech_fragment_qual(3,0,0x102,speech,sizeof(speech))==1&&strcmp(speech,"qual3b.wav!")==0);
 CHECK(gpm2_race_speech_fragment_seas(4,0,1,speech,sizeof(speech))==1&&strcmp(speech,"seas4a.wav!")==0);
 CHECK(gpm2_race_speech_fragment_seas(4,0,2,speech,sizeof(speech))==1&&strcmp(speech,"seas4b.wav!")==0);
 CHECK(gpm2_race_speech_fragment_seas(4,0,0,speech,sizeof(speech))==1&&strcmp(speech,"seas4.wav!")==0);
 memcpy(speech,"x",2);
 CHECK(gpm2_race_speech_fragment_seas(4,1,2,speech,sizeof(speech))==1&&strcmp(speech,"xseas4b.wav!")==0);
 CHECK(gpm2_race_speech_fragment_qual(3,0,1,speech,9)==-1);
}

static void test_wave121_race_speech_fragment(void) {
 char speech[96];
 memset(speech,0,sizeof(speech));
 CHECK(gpm2_race_speech_fragment_race(3,0,1,speech,sizeof(speech))==1&&strcmp(speech,"race3a.wav!")==0);
 CHECK(gpm2_race_speech_fragment_race(3,0,0x104,speech,sizeof(speech))==1&&strcmp(speech,"race3d.wav!")==0);
 CHECK(gpm2_race_speech_fragment_race(0,0,1,speech,sizeof(speech))==1&&strcmp(speech,"racea.wav!")==0);
 CHECK(gpm2_race_speech_fragment_race(-2,0,2,speech,sizeof(speech))==1&&strcmp(speech,"raceb.wav!")==0);
 memcpy(speech,"x",2);
 CHECK(gpm2_race_speech_fragment_race(3,1,2,speech,sizeof(speech))==1&&strcmp(speech,"xrace3b.wav!")==0);
 CHECK(gpm2_race_speech_fragment_race(3,0,1,speech,9)==-1);
}

static void test_wave122_speech_status_window_text(void) {
 gpm2_race_speech_status_in_t in;gpm2_race_speech_status_out_t out;memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));
 in.restart_sound=7;in.last_music_index=-2;in.window=1234;
 CHECK(gpm2_race_speech_status_window_text(&in,&out)==1);
 CHECK(out.window==1234&&strcmp(out.text,"S-ON:restart_sound=7    last_music_index=-2")==0);
 CHECK(gpm2_race_speech_status_window_text(&in,0)==-1);
}

static void test_wave123_remaining_speech_fragments(void) {
 char speech[128];
 memset(speech,0,sizeof(speech));
 CHECK(gpm2_race_speech_fragment_fover(3,0,1,speech,sizeof(speech))==1&&strcmp(speech,"fover3a.wav!")==0);
 CHECK(gpm2_race_speech_fragment_fover(3,0,0x104,speech,sizeof(speech))==1&&strcmp(speech,"fover3d.wav!")==0);
 CHECK(gpm2_race_speech_fragment_time(4,0,2,speech,sizeof(speech))==1&&strcmp(speech,"time4b.wav!")==0);
 CHECK(gpm2_race_speech_fragment_time(4,0,5,speech,sizeof(speech))==1&&strcmp(speech,"time4.wav!")==0);
 CHECK(gpm2_race_speech_fragment_fspin(-2,0,speech,sizeof(speech))==1&&strcmp(speech,"fspin-2.wav!")==0);
 memcpy(speech,"x",2);
 CHECK(gpm2_race_speech_fragment_fblow(6,1,speech,sizeof(speech))==1&&strcmp(speech,"xfblow6.wav!")==0);
 CHECK(gpm2_race_speech_fragment_time(4,0,1,speech,9)==-1);
}

static void test_wave124_commentary_dispatch(void) {
 gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));
 in.speech_trigger=1;in.speech_flags=0x100;in.random_count=4;in.cycles[3]=1;
 CHECK(gpm2_race_commentary_dispatch(0x37,1,0,5,0,0,0,&in,&out)==1);
 CHECK(out.random_calls==0&&out.cycles[3]==2);
 CHECK(strcmp(out.speech,"d5.wav!fover1.wav!")==0);
 CHECK(out.tail_entered==1&&out.restart_sound_calls==1&&out.pause.sleep_milliseconds==3);
 CHECK(out.network_send_calls==0);

 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));
 in.random_count=4;in.random_values[0]=100;
 CHECK(gpm2_race_commentary_dispatch(0x33,1,1,5,0,0,0,&in,&out)==1);
 CHECK(out.random_calls==1&&strcmp(out.speech,"d5.wav!lap2.wav!")==0);

 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));
 in.random_count=4;in.cycles[8]=1;
 CHECK(gpm2_race_commentary_dispatch(0x3c,1,0,4,6,0,0,&in,&out)==1);
 CHECK(out.cycles[8]==2&&strcmp(out.speech,"d4.wav!and6.wav!ftwoc1.wav!ftwoc2.wav!")==0);

 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));
 in.random_count=4;in.random_values[0]=20000;in.send_enabled=1;in.speech_trigger=1;
 CHECK(gpm2_race_commentary_dispatch(0x47,1,5,0,0,0,0,&in,&out)==1);
 CHECK(out.random_calls==1&&strcmp(out.speech,"weat6.wav!")==0);
 CHECK(out.network_send_calls==1&&out.network_payload[0]==0x47&&out.network_payload[2]==5&&out.network_payload_size==0x1c);

 memset(&in,0,sizeof(in));memset(&out,0,sizeof(out));
 in.network_active=1;
 CHECK(gpm2_race_commentary_dispatch(0x37,0,0,5,0,0,0,&in,&out)==0);
 CHECK(out.entered==0&&out.cycles[3]==0&&out.speech[0]==0);
}

static void test_wave125_command_processor_commentary_integration(void) {
 uint8_t queue[16],cars[40*0x606],teams[20*0xe78],drivers[79*174],normal[79*21],special[50*20],palette[1024],media_cur[256],color=0;
 int32_t count=1;uint32_t index=0;uint8_t mirror=0;gpm2_media_state_t media_state;gpm2_media_play_open_in_t media;gpm2_ui_palette_rect_fill_in_t rect;gpm2_ui_centered_text_draw_in_t text_in;gpm2_race_command_processor_in_t in;gpm2_race_command_processor_out_t out;gpm2_race_commentary_dispatch_in_t speech_in;
 memset(queue,0,sizeof(queue));memset(cars,0,sizeof(cars));memset(teams,0,sizeof(teams));memset(drivers,0,sizeof(drivers));memset(normal,0,sizeof(normal));memset(special,0,sizeof(special));memset(palette,0,sizeof(palette));memset(media_cur,0,sizeof(media_cur));
 queue[0]=1;test_put_u32(queue,4,2);test_put_u32(queue,8,5);cars[2*0x606+0x22]=5;cars[2*0x606+0x24]=2;cars[5*0x606+0x22]=5;cars[5*0x606+0x24]=1;teams[2*0xe78+3]=2;teams[1*0xe78+3]=1;drivers[5*174]=5;memcpy(normal+5*21,"N5",3);
 memset(&media_state,0,sizeof(media_state));memset(&media,0,sizeof(media));media.state=&media_state;media.open_result=0;media.decoder_result=1;media.palette_result=1;media.start_result=1;
 memset(&rect,0,sizeof(rect));rect.system_palette_entries=palette;memset(&text_in,0,sizeof(text_in));
 memset(&speech_in,0,sizeof(speech_in));speech_in.cycles[3]=1;speech_in.speech_trigger=1;speech_in.speech_flags=0x100;
 memset(&in,0,sizeof(in));in.queue_count=&count;in.command_queue=queue;in.command_queue_capacity=1;in.index_647488=&index;in.command_6510d0=&mirror;in.cars=cars;in.car_count=40;in.team_records=teams;in.team_count=20;in.driver_records=drivers;in.normal_names=normal;in.special_names=special;in.current_media=(char*)media_cur;in.current_media_capacity=sizeof(media_cur);in.media_open=&media;in.resource_instance_6f7348=0x1122;in.color_6dd4f8=&color;in.palette_fill=&rect;in.centered_text=&text_in;in.commentary_dispatch=&speech_in;
 in.message_formats[0]="%s has gained a place!";in.message_formats[1]="%s is out!";in.message_formats[2]="%s and %s have collided!";in.message_formats[3]="%s enters the pits!";in.message_formats[4]="Stop/Go penalty for %s!";in.message_formats[5]="%s has won the race!";in.message_formats[6]="%s has lost a place!";
 CHECK(gpm2_race_command_processor(&in,&out)==1);
 CHECK(out.commentary_calls==1&&out.commentary_args[0]==0x37&&out.commentary_args[3]==5);
 CHECK(out.commentary_reconstructed==1&&out.commentary_result==1);
 CHECK(out.commentary.cycles[3]==2&&strcmp(out.commentary.speech,"d5.wav!fover1.wav!")==0);
 CHECK(out.commentary.tail_entered==1&&out.commentary.restart_sound_calls==1&&out.commentary.pause.sleep_milliseconds==3);
 CHECK(index==1u&&out.queue_increment==1);
}

static void test_wave126_speech_path_build(void) {
 char path[160];
 memset(path,0,sizeof(path));
 CHECK(gpm2_race_speech_path_build(1,"c:\\gpm\\","d5.wav",path,sizeof(path))==1);
 CHECK(strcmp(path,"spchexc\\d5.wav")==0);
 CHECK(gpm2_race_speech_path_build(0,"c:\\gpm\\","d5.wav",path,sizeof(path))==1);
 CHECK(strcmp(path,"c:\\gpm2\\spchexc\\d5.wav")==0);
 CHECK(gpm2_race_speech_path_build(0,"x:\\install\\","ftwoc2.wav",path,sizeof(path))==1);
 CHECK(strcmp(path,"x:\\gpm2\\spchexc\\ftwoc2.wav")==0);
 CHECK(gpm2_race_speech_path_build(0,"c:\\gpm\\","d5.wav",path,12)==-1);
 CHECK(gpm2_race_speech_path_build(0,0,"d5.wav",path,sizeof(path))==-1);
}

static void test_wave127_speech_wave_append(void) {
 uint8_t file[0x40],sound[0x200];
 gpm2_race_speech_wave_append_in_t in;gpm2_race_speech_wave_append_out_t out;
 memset(file,0,sizeof(file));memset(sound,0,sizeof(sound));
 test_put_u32(file,0x2c,5);memcpy(file+0x38,"abcde",5);
 test_put_u32(sound,4,10);test_put_u32(sound,0x28,100);test_put_u32(sound,0x2c,20);test_put_u32(sound,0x34,30);
 memset(&in,0,sizeof(in));in.offset=0x80;in.open_result=1;in.file_data=file;in.file_size=sizeof(file);in.sound_buffer=sound;in.sound_buffer_capacity=sizeof(sound);
 CHECK(gpm2_race_speech_wave_append(123,"one.wav",456,&in,&out)==1);
 CHECK(out.open_calls==1&&out.close_calls==1&&out.header_reads==1&&out.data_reads==1);
 CHECK(out.secondary_header_offset==0x80&&out.chunk_size==5&&out.new_offset==0x85);
 CHECK(test_u32_at(sound,4)==15u&&test_u32_at(sound,0x2c)==25u&&test_u32_at(sound,0x34)==35u);
 CHECK(memcmp(sound+0x80,"abcde",5)==0);
 memset(file,0,sizeof(file));memset(sound,0,sizeof(sound));test_put_u32(file,0x2c,4);memcpy(file+0x38,"wxyz",4);test_put_u32(sound,0x28,100);
 in.fallback_size_source=1;
 CHECK(gpm2_race_speech_wave_append(0,"two.wav",0,&in,&out)==1);
 CHECK(test_u32_at(sound,0x28)==104u&&test_u32_at(sound,4)==0u&&out.new_offset==0x84u);
 in.open_result=-1;
 CHECK(gpm2_race_speech_wave_append(0,"missing.wav",0,&in,&out)==0);
 CHECK(out.open_calls==1&&out.close_calls==0);
 in.open_result=1;in.offset=0;
 CHECK(gpm2_race_speech_wave_append(0,"two.wav",0,&in,&out)==0);
 in.offset=0x27101;
 CHECK(gpm2_race_speech_wave_append(0,"two.wav",0,&in,&out)==0);
}

static void test_wave128_speech_wave_build(void) {
 static uint8_t base[0x38+4],extra[0x38+2],fade[0x38+1],sound[3000],mix[2400];
 gpm2_race_speech_file_t files[3];gpm2_race_speech_wave_build_in_t in;gpm2_race_speech_wave_build_out_t out;
 memset(base,0,sizeof(base));memset(extra,0,sizeof(extra));memset(fade,0,sizeof(fade));memset(sound,0,sizeof(sound));memset(mix,0,sizeof(mix));
 test_put_u32(base,4,2300);test_put_u32(base,0x2c,4);base[0x38]=10;base[0x39]=20;base[0x3a]=30;base[0x3b]=40;
 test_put_u32(extra,0x2c,2);extra[0x38]=50;extra[0x39]=60;
 test_put_u32(fade,0x2c,1);fade[0x38]=70;
 mix[0]=1;mix[1]=3;mix[2]=5;mix[3]=7;mix[2244]=9;mix[2245]=11;
 memset(files,0,sizeof(files));files[0].path="c:\\gpm2\\spchexc\\base.wav";files[0].open_result=1;files[0].data=base;files[0].size=sizeof(base);files[1].path="c:\\gpm2\\spchexc\\extra.wav";files[1].open_result=1;files[1].data=extra;files[1].size=sizeof(extra);files[2].path="fade.wav";files[2].open_result=1;files[2].data=fade;files[2].size=sizeof(fade);
 memset(&in,0,sizeof(in));in.base_path="c:\\gpm\\";in.speech="base.wav!extra.wav!";in.files=files;in.file_count=3;in.sound_buffer=sound;in.sound_buffer_capacity=sizeof(sound);in.mix_buffer=mix;in.mix_buffer_capacity=sizeof(mix);
 CHECK(gpm2_race_speech_wave_build(11,22,&in,&out)==1);
 CHECK(out.path_build_calls==2&&out.initial_open_calls==1&&out.append_calls==2&&out.token_count==2);
 CHECK(out.accumulated_size==2303&&out.mix_iterations==2302&&out.duration==2);
 CHECK(sound[0x38]==5&&sound[0x39]==11&&sound[0x3a]==17&&sound[0x3b]==23);
 CHECK(sound[2300]==29&&sound[2301]==35&&sound[2302]==70);
 CHECK(out.fade_append_result==1&&out.fallback_size_source==0);
 files[0].open_result=-1;memset(&out,0,sizeof(out));
 CHECK(gpm2_race_speech_wave_build(11,22,&in,&out)==0);
 CHECK(out.initial_open_calls==1&&out.append_calls==0);
 files[0].open_result=1;in.speech="base.wav";
 CHECK(gpm2_race_speech_wave_build(11,22,&in,&out)==-1);
}

static void test_wave129_restart_speech_sound(void) {
 static uint8_t base[0x3c],fade[0x39],sound[3000],mix[2400];
 gpm2_race_speech_file_t files[2];gpm2_race_speech_wave_build_in_t wave;gpm2_race_restart_speech_sound_in_t in;gpm2_race_restart_speech_sound_out_t out;
 memset(base,0,sizeof(base));memset(fade,0,sizeof(fade));memset(sound,0,sizeof(sound));memset(mix,0,sizeof(mix));test_put_u32(base,4,2300);test_put_u32(base,0x2c,4);test_put_u32(fade,0x2c,1);
 memset(files,0,sizeof(files));files[0].path="c:\\gpm2\\spchexc\\base.wav";files[0].open_result=1;files[0].data=base;files[0].size=sizeof(base);files[1].path="fade.wav";files[1].open_result=1;files[1].data=fade;files[1].size=sizeof(fade);
 memset(&wave,0,sizeof(wave));wave.base_path="c:\\gpm\\";wave.speech="base.wav!";wave.files=files;wave.file_count=2;wave.sound_buffer=sound;wave.sound_buffer_capacity=sizeof(sound);wave.mix_buffer=mix;wave.mix_buffer_capacity=sizeof(mix);
 memset(&in,0,sizeof(in));in.speech_flags=0x100;in.current_restart_sound=1;in.last_music_index=7;in.window=0x1234;in.sound_level=100;in.wave_build=&wave;
 CHECK(gpm2_race_restart_speech_sound(0x32,0,&in,&out)==1);
 CHECK(out.wave_build_calls==1&&out.wave_build_result==1&&out.copied_speech==1);
 CHECK(out.timer_calls==1&&out.timer_window==0x1234u&&out.timer_id==0x47&&out.timer_milliseconds==100);
 CHECK(out.media_close_calls==1&&out.sound_level==91&&out.sndplay_calls==1&&out.sndplay_flags==7);
 CHECK(out.restart_sound_write==1&&out.restart_sound==0x32&&out.last_music_index==0&&out.pause.sleep_milliseconds==3);
 memset(&out,0,sizeof(out));in.current_restart_sound=0x32;in.last_music_index=0;
 CHECK(gpm2_race_restart_speech_sound(0x32,0,&in,&out)==1);
 CHECK(out.early_return==1&&out.wave_build_calls==0&&out.pause.sleep_calls==0);
 memset(&out,0,sizeof(out));files[0].open_result=-1;in.current_restart_sound=1;in.last_music_index=7;
 CHECK(gpm2_race_restart_speech_sound(0x32,0,&in,&out)==1);
 CHECK(out.wave_build_calls==1&&out.wave_build_result==0&&out.timer_calls==0&&out.restart_sound==0x32&&out.pause.sleep_milliseconds==3);
 memset(&out,0,sizeof(out));in.speech_flags=0;
 CHECK(gpm2_race_restart_speech_sound(0x32,0,&in,&out)==1);
 CHECK(out.wave_build_calls==0&&out.restart_sound_write==0&&out.last_music_index==0&&out.pause.sleep_milliseconds==3);
}

static void test_wave130_commentary_restart_integration(void) {
 static uint8_t base[0x3c],fade[0x39],sound[3000],mix[2400];
 gpm2_race_speech_file_t files[2];gpm2_race_speech_wave_build_in_t wave;gpm2_race_restart_speech_sound_in_t restart;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(base,0,sizeof(base));memset(fade,0,sizeof(fade));memset(sound,0,sizeof(sound));memset(mix,0,sizeof(mix));test_put_u32(base,4,2300);test_put_u32(base,0x2c,4);test_put_u32(fade,0x2c,1);
 memset(files,0,sizeof(files));files[0].path="c:\\gpm2\\spchexc\\base.wav";files[0].open_result=1;files[0].data=base;files[0].size=sizeof(base);files[1].path="fade.wav";files[1].open_result=1;files[1].data=fade;files[1].size=sizeof(fade);
 memset(&wave,0,sizeof(wave));wave.base_path="c:\\gpm\\";wave.speech="base.wav!";wave.files=files;wave.file_count=2;wave.sound_buffer=sound;wave.sound_buffer_capacity=sizeof(sound);wave.mix_buffer=mix;wave.mix_buffer_capacity=sizeof(mix);
 memset(&restart,0,sizeof(restart));restart.speech_flags=0x100;restart.current_restart_sound=1;restart.last_music_index=7;restart.window=0x1234;restart.sound_level=100;restart.wave_build=&wave;
 memset(&in,0,sizeof(in));in.cycles[3]=1;in.speech_trigger=1;in.speech_flags=0x100;in.restart_sound=&restart;
 CHECK(gpm2_race_commentary_dispatch(0x37,1,0,5,0,0,0,&in,&out)==1);
 CHECK(out.restart_sound_calls==1&&out.restart_reconstructed==1&&out.restart_result==1);
 CHECK(out.restart.timer_calls==1&&out.restart.sndplay_calls==1&&out.restart.restart_sound==0x32);
 CHECK(out.restart.pause.sleep_milliseconds==3&&out.pause.sleep_milliseconds==3);
}

static void test_wave131_network_player_slots_reset(void) {
 uint32_t slots[7];int i;gpm2_network_player_slots_reset_in_t in;gpm2_network_player_slots_reset_out_t out;
 for(i=0;i<7;i++)slots[i]=(uint32_t)(0x100+i);
 memset(&in,0,sizeof(in));memset(&out,0xff,sizeof(out));in.slots_55dbe4=slots;in.slot_count=7;
 CHECK(gpm2_network_player_slots_reset(&in,&out)==1);
 CHECK(out.writes==7);for(i=0;i<7;i++)CHECK(slots[i]==0xffffffffu);
 for(i=0;i<7;i++)slots[i]=(uint32_t)(0x200+i);
 CHECK(gpm2_network_player_slots_reset(0,&out)==-1&&slots[0]==0x200u);
}

static void test_wave132_network_callbacks_and_diagnostic(void) {
 uint32_t first=1,callback=2,third=3;gpm2_network_callback_state_in_t state;gpm2_network_callback_table_install_out_t install;
 gpm2_network_callback_set_out_t set;gpm2_network_diagnostic_log_in_t diagin;gpm2_network_diagnostic_log_out_t diag;
 memset(&state,0,sizeof(state));state.first_57b2f2=&first;state.callback_57b2f6=&callback;state.third_57b2fa=&third;
 CHECK(gpm2_network_callback_table_install(0x111,0x222,0x333,&state,&install)==1);
 CHECK(install.write_order[0]==2&&install.write_order[1]==1&&install.write_order[2]==3);
 CHECK(first==0x111&&callback==0x222&&third==0x333);
 first=0;CHECK(gpm2_network_callback_first_set(0x444,&state,&set)==1&&first==0x444&&set.write_lane==1);
 callback=0;CHECK(gpm2_network_callback_set(0x555,&state,&set)==1&&callback==0x555&&set.write_lane==2);
 third=0;CHECK(gpm2_network_callback_third_set(0x666,&state,&set)==1&&third==0x666&&set.write_lane==3);
 memset(&diagin,0,sizeof(diagin));diagin.message="x";CHECK(gpm2_network_diagnostic_log(&diagin,&diag)==1&&diag.calls==1);
 CHECK(gpm2_network_diagnostic_log(0,&diag)==-1);CHECK(gpm2_network_callback_table_install(1,2,3,0,&install)==-1);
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

static void test_wave134_network_dialog_end(void) {
 uint32_t h=0x55;gpm2_network_dialog_end_in_t in;gpm2_network_dialog_end_out_t out;memset(&in,0,sizeof(in));in.dialog_56c6a0=&h;
 CHECK(gpm2_network_dialog_end(&in,&out)==1&&out.enddialog_calls==1&&out.dialog==0x55&&out.result_arg==0);
 h=0;memset(&out,0xff,sizeof(out));CHECK(gpm2_network_dialog_end(&in,&out)==1&&out.enddialog_calls==0);
 CHECK(gpm2_network_dialog_end(0,&out)==-1);
}

static void test_wave135_network_slot_global_free(void) {
 uint8_t table[100];gpm2_network_slot_global_free_in_t in;gpm2_network_slot_global_free_out_t out;int32_t r;
 memset(table,0,sizeof(table));*(uint32_t *)(table+50)=1;*(uint32_t *)(table+50+0x1c)=0x7788;
 memset(&in,0,sizeof(in));in.table_55d430=table;in.table_capacity=sizeof(table);
 r=gpm2_network_slot_global_free(1,&in,&out);CHECK(r==1&&out.globalfree_calls==1&&out.globalfree_handle==0x7788&&*(uint32_t *)(table+50)==0);
 memset(&out,0xff,sizeof(out));r=gpm2_network_slot_global_free(1,&in,&out);CHECK(r==0&&out.globalfree_calls==0);
 CHECK(gpm2_network_slot_global_free(-1,&in,&out)==-1);CHECK(gpm2_network_slot_global_free(2,&in,&out)==-1);
}

static void test_wave136_network_window_position(void) {
 gpm2_network_window_position_in_t in;gpm2_network_window_position_out_t out;memset(&in,0,sizeof(in));
 in.parent_rect.right=10;in.parent_rect.bottom=20;in.child_rect.right=104;in.child_rect.bottom=64;in.metric8=2;in.metric4=1;in.metric7=3;in.desktop_rect.right=800;in.desktop_rect.bottom=600;
 CHECK(gpm2_network_window_position(0x111,0x222,&in,&out)==1);
 CHECK(out.getclientrect_calls==2&&out.getclientrect_windows[0]==0x222&&out.getclientrect_windows[1]==0x111);
 CHECK(out.desktop_calls==1&&out.metric_calls[0]==8&&out.metric_calls[1]==4&&out.metric_calls[2]==7);
 CHECK(out.setwindowpos_calls==1&&out.setwindowpos_window==0x111&&out.x==345&&out.y==177&&out.flags==1&&out.cx==0&&out.cy==0);
 CHECK(gpm2_network_window_position(0x111,0x222,0,&out)==-1);
}

static void test_wave137_network_self_message(void) {
 uint8_t header[16],payload[64],slots[100],queue[256];uint32_t dialog=0x77,qval=0x88,qlimit=1,qcount=0;gpm2_network_self_message_in_t in;gpm2_network_self_message_out_t out;
 memset(header,0,sizeof(header));memset(payload,0,sizeof(payload));memset(slots,0,sizeof(slots));memset(queue,0,sizeof(queue));memset(&in,0,sizeof(in));
 in.window_57b2d6=0xaaa;in.dialog_window_57b2d2=0xbbb;in.own_player_57b2e6=9;in.beep_enabled_71b958=1;in.top_enabled_71b95c=1;in.position_enabled_71b960=1;in.main_window_6e932c=0xccc;in.sendmessage_result=0x42;in.slots_55d430=slots;in.slot_capacity=sizeof(slots);in.dialog_56c6a0=&dialog;in.queue_55d530=queue;in.queue_capacity=sizeof(queue);
 in.position.child_rect.right=110;in.position.child_rect.bottom=69;in.position.desktop_rect.right=800;in.position.desktop_rect.bottom=600;
 test_put_u32(header,2,0);test_put_u32(header,0xa,5);
 CHECK(gpm2_network_self_message(header,payload,&in,&out)==1);
 CHECK(out.case_type==0&&out.sendmessage_calls==2&&out.sendmessage_messages[0]==0x180&&out.sendmessage_messages[1]==0x186&&out.sendmessage_wparams[1]==0x42);
 CHECK(out.messagebeep_calls==1&&out.bringwindowtop_calls==1&&out.position_calls==1&&out.position.x==345&&out.position.y==177);
 test_put_u32(header,2,10);test_put_u32(payload,0,99);memset(&out,0,sizeof(out));
 CHECK(gpm2_network_self_message(header,payload,&in,&out)==1);
 CHECK(out.networksend_calls==1&&out.networksend_types[0]==9&&out.networksend_targets[0]==5&&out.networksend_var1[0]==99);
 test_put_u32(header,2,8);memset(&out,0,sizeof(out));test_put_u32(payload,0,1);test_put_u32(slots,50+0xc,1);test_put_u32(slots,50,1);test_put_u32(slots,50+0x1c,0x7788);slots[50+0x21]=1;
 CHECK(gpm2_network_self_message(header,payload,&in,&out)==1);
 CHECK(slots[5+50+0x14]==1&&out.slot_free_calls==1&&out.slot_free.globalfree_handle==0x7788&&out.dialog_end_calls==1);
 in.value_55d540=&qval;in.limit_55d548=&qlimit;in.count_55d54c=&qcount;in.queue_callback_55d5b0=0xeee;test_put_u32(header,2,4);memset(&out,0,sizeof(out));
 CHECK(gpm2_network_self_message(header,payload,&in,&out)==1);CHECK(qcount==1&&out.queue_callback_calls==1&&out.queue_copy_calls==1);
 test_put_u32(header,2,5);in.callback_third_57b2fa=0xdef;in.callback_local[0]=0x123;in.callback_local[3]=0x456;memset(&out,0,sizeof(out));
 CHECK(gpm2_network_self_message(header,payload,&in,&out)==1);
 CHECK(out.networksend_calls==1&&out.networksend_types[0]==6&&out.networksend_var1[0]==0x456&&out.networksend_var2[0]==0x123);
 test_put_u32(header,2,2);in.callback_57b2f6=0xabc;memset(&out,0,sizeof(out));
 CHECK(gpm2_network_self_message(header,payload,&in,&out)==1&&out.callback_events==1&&out.callback_slots[0]==2);
}

static void test_wave138_network_send(void) {
 uint8_t payload[0x90],queue[160],copy[160];uint32_t reentry=0,state=9,limit=0;gpm2_network_send_in_t in;gpm2_network_send_out_t out;int32_t r;
 memset(payload,0,sizeof(payload));memset(queue,0,sizeof(queue));memset(copy,0xff,sizeof(copy));memset(&in,0,sizeof(in));
 in.mode_57b2ee=2;in.player_count_57b2ea=2;in.own_player_57b2e6=0;in.reentry_71b9e0=&reentry;in.send_state_55dc00=&state;in.payload=payload;in.payload_capacity=0x1c;in.header_byte1=0x55;in.player_id_count=2;in.player_ids[0]=100;in.player_ids[1]=200;in.limit_55d548=&limit;in.queue_55d530=queue;in.queue_capacity=sizeof(queue);in.type3copy_56c6b0=copy;in.type3copy_capacity=sizeof(copy);in.callback_57b2f6=1;in.directplay.dplay_71eaa4=1;
 r=gpm2_network_send(5,0,1,0,&in,&out);CHECK(r==0);
 CHECK(reentry==0&&state==0&&out.slot_reset.writes==7&&out.payload_size==0x1c&&out.recipient_start==1&&out.recipient_end==1);
 CHECK(out.header[0]==0x1f&&out.header[1]==0x55&&out.header[2]==5&&out.header[10]==0);
 CHECK(out.remote_send_calls==1&&out.remote_recipients[0]==1&&out.remote_packet_sizes[0]==0x2f&&out.direct_statuses[0]==0);
 CHECK(out.success_callback_events==1&&out.self_calls==0);
 reentry=0;memset(&out,0,sizeof(out));r=gpm2_network_send(5,0,2,0,&in,&out);CHECK(r==0&&reentry==1&&state==0&&out.remote_send_calls==0);
 memset(&out,0,sizeof(out));reentry=0;r=gpm2_network_send(8,0,1,0,&in,&out);CHECK(r==0&&out.payload_size==4&&out.remote_send_calls==1);
 memset(&out,0,sizeof(out));reentry=0;{gpm2_network_self_message_in_t self;memset(&self,0,sizeof(self));in.self=&self;r=gpm2_network_send(5,0,0xfb,0,&in,&out);CHECK(r==0&&out.self_calls==1&&out.remote_send_calls==1);in.self=0;}
 memset(&out,0,sizeof(out));reentry=0;r=gpm2_network_send(9,0,1,0,&in,&out);CHECK(r==0&&out.unlock_calls==1);
}

static void test_wave139_commentary_network_send_integration(void) {
 uint8_t netpayload[1],queue[160],copy[160];uint32_t reentry=0,state=0,limit=0;gpm2_network_send_in_t net;gpm2_race_commentary_dispatch_in_t in;gpm2_race_commentary_dispatch_out_t out;
 memset(netpayload,0,sizeof(netpayload));memset(queue,0,sizeof(queue));memset(copy,0,sizeof(copy));memset(&net,0,sizeof(net));memset(&in,0,sizeof(in));
 net.mode_57b2ee=2;net.player_count_57b2ea=2;net.own_player_57b2e6=0;net.reentry_71b9e0=&reentry;net.send_state_55dc00=&state;net.payload=netpayload;net.payload_capacity=1;net.player_id_count=2;net.player_ids[0]=100;net.player_ids[1]=200;net.limit_55d548=&limit;net.queue_55d530=queue;net.queue_capacity=sizeof(queue);net.type3copy_56c6b0=copy;net.type3copy_capacity=sizeof(copy);net.callback_57b2f6=1;net.directplay.dplay_71eaa4=1;
 in.cycles[3]=1;in.speech_trigger=1;in.send_enabled=1;in.network_send=&net;
 CHECK(gpm2_race_commentary_dispatch(0x37,1,0,5,0,0,0,&in,&out)==1);
 CHECK(out.network_send_calls==1&&out.network_reconstructed==1&&out.network_result==0);
 CHECK(out.network_remote_send_calls==1&&out.network_remote_packet_size==0x2f);
}

static void test_wave140_network_interface_status_read(void) {
 gpm2_network_interface_status_read_in_t in;gpm2_network_interface_status_read_out_t out;int32_t r;
 memset(&in,0,sizeof(in));in.interface_57b2ca=0xabc;in.child_method_result=7;in.child_status=0;
 r=gpm2_network_interface_status_read(0x11,0x22,&in,&out);CHECK(r==7);
 CHECK(out.method_calls==1&&out.method_arg2==0x11&&out.method_arg3==0x22&&out.method_vtable_offset==0x5c);
 in.child_status=-1;r=gpm2_network_interface_status_read(0x11,0x22,&in,&out);CHECK(r==-7);
 in.interface_57b2ca=0;memset(&out,0xff,sizeof(out));CHECK(gpm2_network_interface_status_read(0x11,0x22,&in,&out)==0&&out.method_calls==0);
}

static void test_wave141_network_status_forward(void) {
 uint8_t storage[28],source[24],netpayload[1],queue[160],copy[160];uint32_t reentry=0,state=0,limit=0;gpm2_network_send_in_t net;gpm2_network_status_forward_in_t in;gpm2_network_status_forward_out_t out;int i;
 memset(storage,0,sizeof(storage));memset(netpayload,0,sizeof(netpayload));memset(queue,0,sizeof(queue));memset(copy,0,sizeof(copy));for(i=0;i<24;i++)source[i]=(uint8_t)(i+1);
 memset(&net,0,sizeof(net));net.mode_57b2ee=2;net.player_count_57b2ea=3;net.own_player_57b2e6=0;net.reentry_71b9e0=&reentry;net.send_state_55dc00=&state;net.payload=netpayload;net.player_id_count=3;net.player_ids[0]=100;net.player_ids[1]=200;net.player_ids[2]=300;net.limit_55d548=&limit;net.queue_55d530=queue;net.queue_capacity=sizeof(queue);net.type3copy_56c6b0=copy;net.type3copy_capacity=sizeof(copy);net.callback_57b2f6=1;net.directplay.dplay_71eaa4=1;
 memset(&in,0,sizeof(in));in.storage_55dbb0=storage;in.storage_capacity=sizeof(storage);in.network_send=&net;
 CHECK(gpm2_network_status_forward(2,3,source,0xabc,&in,&out)==1);
 CHECK(*(uint32_t *)storage==0xabc&&memcmp(storage+4,source,24)==0);
 CHECK(out.network_send_calls==1&&out.network_reconstructed==1&&out.priority==1&&out.target==2&&(out.flags&4)!=0);
 CHECK(out.network.remote_send_calls==1&&out.network.payload_size==0x1c);
 CHECK(gpm2_network_status_forward(2,3,0,0xabc,&in,&out)==-1);
}

static void test_wave142_network_session_reset(void) {
 uint8_t players[34*8];gpm2_network_session_reset_in_t in;gpm2_network_session_reset_out_t out;
 memset(players,0,sizeof(players));players[2*34]=1;memset(&in,0xff,sizeof(in));in.own_player_57b2e6=2;in.players_589f00=players;in.players_capacity=sizeof(players);
 CHECK(gpm2_network_session_reset(&in,&out)==1);
 CHECK(out.value_57b3c8==10&&out.value_55dbcc==10&&out.value_57b3cc==0&&out.value_57b294==0);
 CHECK(out.byte_55dbd0==0&&out.byte_71b940==0&&out.byte_54e7fa==1);
 in.own_player_57b2e6=1;CHECK(gpm2_network_session_reset(&in,&out)==1&&out.byte_54e7fa==0);
 in.players_capacity=34;CHECK(gpm2_network_session_reset(&in,&out)==-1);
}

static void test_wave143_network_session_close(void) {
 gpm2_network_session_close_in_t in;gpm2_network_session_close_out_t out;
 memset(&in,0,sizeof(in));in.dialog_55d5c4=0x1234;in.close_state_55d5c8=0;in.callback_55d69c=0xabc;in.extra_state_55d5d0=1;
 CHECK(gpm2_network_session_close(&in,&out)==1);
 CHECK(out.destroy_window_calls==1&&out.destroyed_dialog==0x1234&&out.dialog_after==0);
 CHECK(out.helper_50a6f0_calls==1&&out.helper_509e50_calls==1&&out.helper_509e50_arg==0x7f00);
 CHECK(out.callback_calls==1&&out.callback_arg==1&&out.helper_50ab30_calls==1);
 in.close_state_55d5c8=1;CHECK(gpm2_network_session_close(&in,&out)==1&&out.callback_arg==0);
 memset(&in,0,sizeof(in));memset(&out,0xff,sizeof(out));CHECK(gpm2_network_session_close(&in,&out)==1&&out.destroy_window_calls==0);
}

static void test_wave144_network_worker_close(void) {
 gpm2_network_worker_close_in_t in;gpm2_network_worker_close_out_t out;
 memset(&in,0,sizeof(in));in.worker_fn_71b948=0x777;in.thread_71b94c=0x888;in.close_result=1;
 CHECK(gpm2_network_worker_close(&in,&out)==1);
 CHECK(out.worker_after==0&&out.close_calls==1&&out.close_first_arg==0&&out.close_second_arg==0x888&&out.thread_after==0);
 in.close_result=0;CHECK(gpm2_network_worker_close(&in,&out)==1&&out.close_calls==1&&out.thread_after==0x888);
 memset(&in,0,sizeof(in));CHECK(gpm2_network_worker_close(&in,&out)==1&&out.close_calls==0);
}

static void test_wave145_ui_cursor_override(void) {
 gpm2_ui_cursor_override_in_t in;gpm2_ui_cursor_override_out_t out;
 memset(&in,0,sizeof(in));in.window_6e932c=0x1234;in.window_long_result=0x456;in.load_cursor_result=0x1abc9def;in.set_cursor_result=0x777;
 CHECK(gpm2_ui_cursor_override(0x7f02,&in,&out)==0x777);
 CHECK(out.initial_calls==1&&out.initial_arg==0&&out.window_long_calls==1&&out.window_long_index==-12);
 CHECK(out.pre_cursor_calls==1&&out.pre_cursor_value==0x456);
 CHECK(out.load_cursor_calls==1&&out.load_cursor_instance==0&&out.load_cursor_id==0x7f02);
 CHECK(out.set_class_calls==1&&out.set_class_window==0x1234&&out.set_class_index==-12&&out.set_class_value==0x9def);
 CHECK(out.set_cursor_calls==1&&out.set_cursor_value==0x9def&&out.final_calls==1&&out.final_arg==1);
}

static void test_wave146_windows_version_supported(void) {
 gpm2_windows_version_supported_in_t in;gpm2_windows_version_supported_out_t out;
 memset(&in,0,sizeof(in));in.version_result=0x00000004;CHECK(gpm2_windows_version_supported(&in,&out)==1&&out.get_version_calls==1);
 in.version_result=0x00005f03;CHECK(gpm2_windows_version_supported(&in,&out)==1);
 in.version_result=0x00005e03;CHECK(gpm2_windows_version_supported(&in,&out)==0);
 in.version_result=0xffff0003;CHECK(gpm2_windows_version_supported(&in,&out)==0);
}

static void test_wave147_network_hidden_window_create(void) {
 gpm2_network_hidden_window_create_in_t in;gpm2_network_hidden_window_create_out_t out;
 memset(&in,0,sizeof(in));in.parent=0x444;in.instance_result=0x555;in.version_result=4;
 CHECK(gpm2_network_hidden_window_create(0x444,&in,&out)==1);
 CHECK(out.version_calls==1&&out.window_long_calls==1&&out.window_long_index==-6);
 CHECK(out.create_calls==1&&out.ex_style==0&&out.class_value==0x71be60&&out.name_value==0&&out.style==0x50800084);
 CHECK(out.width==(uint32_t)0x80000000&&out.height==(uint32_t)0x80000000&&out.parent==0x444&&out.instance==0x555&&out.param==0);
 in.version_result=3;CHECK(gpm2_network_hidden_window_create(0x444,&in,&out)==1);
 CHECK(out.class_value==0x71be6c&&out.name_value==0x71be68&&out.style==0x50800080&&out.width==5&&out.height==5);
}

static void test_wave148_compiled_out_network_table_helpers(void) {
 gpm2_compiled_out_noop_out_t out;
 memset(&out,0,sizeof(out));
 CHECK(gpm2_network_table_reset_compiled_out(&out)==1);
 CHECK(gpm2_network_table_add_compiled_out(1,2,&out)==1);
 CHECK(gpm2_network_table_check_compiled_out(&out)==1);
 CHECK(gpm2_network_table_test_compiled_out(0,&out)==1);
 CHECK(gpm2_network_table_pop_compiled_out(&out)==1);
 CHECK(out.calls==5&&out.memory_writes==0);
}

static void test_wave149_network_state_flag_helpers(void) {
 gpm2_network_state_flag_in_t in;gpm2_network_state_flag_out_t out;
 memset(&in,0,sizeof(in));in.flag_55dc0c=7;memset(&out,0,sizeof(out));
 CHECK(gpm2_network_table_counter_clear(&out)==1&&out.value_54e6b8==0);
 CHECK(gpm2_network_state_flag_set(&out)==1&&out.value_55dc0c==1);
 CHECK(gpm2_network_state_flag_clear(&out)==1&&out.value_55dc0c==0);
 CHECK(gpm2_network_state_flag_is_clear(&in,&out)==0);
 in.flag_55dc0c=0;CHECK(gpm2_network_state_flag_is_clear(&in,&out)==1);
 in.flag_55dc0c=7;CHECK(gpm2_network_state_flag_get(&in,&out)==7);
}

static void test_wave150_network_message_worker_close(void) {
 gpm2_network_message_worker_close_in_t in;gpm2_network_message_worker_close_out_t out;
 memset(&in,0,sizeof(in));in.worker_fn_71b9f0=0x777;in.thread_71b9f4=0x888;in.close_result=1;in.network_mode_57b2ee=1;in.pending_71b9f8=1;in.helper_507c30_result=0;
 CHECK(gpm2_network_message_worker_close(&in,&out)==1);
 CHECK(out.worker_after==0&&out.thread_after==0&&out.close_calls==1);
 CHECK(out.helper_533c90_calls==1&&out.cursor_restore_calls==1&&out.cursor_restore_arg==0x7f00);
 CHECK(out.helper_507c30_calls==1&&out.flag_clear_calls==1&&out.pending_after==0);
 in.close_result=0;in.pending_71b9f8=0;in.helper_507c30_result=1;CHECK(gpm2_network_message_worker_close(&in,&out)==1);
 CHECK(out.thread_after==0x888&&out.helper_533c90_calls==0&&out.flag_clear_calls==0);
 memset(&in,0,sizeof(in));CHECK(gpm2_network_message_worker_close(&in,&out)==1&&out.cursor_restore_calls==0);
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

static void test_wave152_network_message_worker_shutdown(void) {
 gpm2_network_message_worker_shutdown_in_t in;gpm2_network_message_worker_shutdown_out_t out;
 memset(&in,0,sizeof(in));in.close.network_mode_57b2ee=1;in.close.thread_71b9f4=0x888;in.close.close_result=1;in.close.pending_71b9f8=1;
 CHECK(gpm2_network_message_worker_shutdown(&in,&out)==1);
 CHECK(out.close_calls==1&&out.close_reconstructed==1&&out.close.close_calls==1&&out.pending_after==0);
 memset(&in,0,sizeof(in));CHECK(gpm2_network_message_worker_shutdown(&in,&out)==1&&out.close.close_calls==0);
}

static void test_wave153_network_message_worker_start(void) {
 gpm2_network_message_worker_start_in_t in;gpm2_network_message_worker_start_out_t out;
 memset(&in,0,sizeof(in));in.network_mode_57b2ee=1;in.thread_create_result=0x999;
 CHECK(gpm2_network_message_worker_start(&in,&out)==1);
 CHECK(out.close_calls==1&&out.worker_after==0x50ad10&&out.thread_create_calls==1);
 CHECK(out.thread_args[0]==0&&out.thread_args[1]==0&&out.thread_args[2]==0xfa0&&out.thread_args[3]==0x50ad10);
 CHECK(out.thread_after==0x999&&out.pending_after==0);
 memset(&in,0,sizeof(in));CHECK(gpm2_network_message_worker_start(&in,&out)==1&&out.close_calls==0&&out.thread_create_calls==0);
}

static void test_wave154_network_constant_one(void) {
 CHECK(gpm2_network_constant_one()==1);
}

static void test_wave155_network_modal_helpers(void) {
 gpm2_network_modal_out_t out;memset(&out,0,sizeof(out));
 CHECK(gpm2_network_modal_enable(&out)==1&&out.byte_57b2c8==1);
 CHECK(gpm2_network_modal_disable(&out)==1&&out.byte_57b2c8==0);
 CHECK(gpm2_network_modal_window_close(0,&out)==0&&out.close_calls==0);
 CHECK(gpm2_network_modal_window_close(0x123,&out)==1&&out.close_calls==1&&out.closed_window==0x123);
}

static void test_wave156_network_player_table_ops(void) {
 uint8_t players[34*4],rec[34];gpm2_network_player_table_in_t in;gpm2_network_player_table_out_t out;int i;
 memset(players,0,sizeof(players));memset(rec,0,sizeof(rec));rec[2]=2;rec[3]=0;for(i=4;i<34;i++)rec[i]=(uint8_t)i;
 memset(&in,0,sizeof(in));in.players_589f00=players;in.players_capacity=sizeof(players);in.player_count_57b2ea=2;
 CHECK(gpm2_network_player_add(rec,&in,&out)==2&&memcmp(players+68,rec,34)==0);
 in.player_count_57b2ea=4;CHECK(gpm2_network_player_add(rec,&in,&out)==-1);
 memset(players,0,sizeof(players));for(i=0;i<4*34;i++)players[i]=(uint8_t)(i/34+1);in.player_count_57b2ea=3;in.own_player_57b2e6=2;
 CHECK(gpm2_network_player_remove(1,&in,&out)==1);CHECK(out.own_after==1);CHECK(players[34]==3);CHECK(players[68]==4);
 CHECK(out.first_byte_after==1);
 CHECK(gpm2_network_player_remove(3,&in,&out)==-1);
}

static void test_wave157_network_queue_message_send(void) {
 uint8_t block[0x84],source[24],netpayload[1],copy[160];uint32_t reentry=0,state=0,limit=0;gpm2_network_send_in_t net;gpm2_network_queue_message_in_t in;gpm2_network_queue_message_out_t out;int i;
 memset(block,0,sizeof(block));memset(source,0,sizeof(source));memset(copy,0,sizeof(copy));for(i=0;i<24;i++)source[i]=(uint8_t)(i+1);
 memset(&net,0,sizeof(net));net.mode_57b2ee=2;net.player_count_57b2ea=3;net.own_player_57b2e6=0;net.reentry_71b9e0=&reentry;net.send_state_55dc00=&state;net.payload=netpayload;net.player_id_count=3;net.player_ids[0]=100;net.player_ids[1]=200;net.player_ids[2]=300;net.limit_55d548=&limit;net.queue_55d530=block;net.queue_capacity=sizeof(block);net.type3copy_56c6b0=copy;net.type3copy_capacity=sizeof(copy);net.callback_57b2f6=1;net.directplay.dplay_71eaa4=1;
 memset(&in,0,sizeof(in));in.block_55d530=block;in.block_capacity=sizeof(block);in.network_send=&net;
 CHECK(gpm2_network_queue_message_send(2,0,source,0xabc,&in,&out)==1);
 CHECK(out.type==3&&(out.flags&2)!=0&&out.payload_size==0x84&&out.callback_after==0xabc);
 CHECK(memcmp(block,source,24)==0&&out.network_reconstructed==1);
 CHECK(gpm2_network_queue_message_send0(2,0,source,&in,&out)==1&&out.type==7&&(out.flags&2)==0&&out.callback_after==0);
}

static void test_wave158_network_session_probe_and_ui_close(void) {
 gpm2_network_session_ui_close_in_t in;gpm2_network_session_ui_close_out_t out;
 CHECK(gpm2_network_session_dialog_active(0)==0&&gpm2_network_session_dialog_active(9)==1);
 memset(&in,0,sizeof(in));in.mode_byte_6e8ef0=3;in.window_6f7348=0x456;in.close.network_mode_57b2ee=1;in.close.thread_71b9f4=0x888;in.close.close_result=1;
 CHECK(gpm2_network_session_ui_close(&in,&out)==1);
 CHECK(out.mode_during==0xb&&out.mode_after==3&&out.string_load_calls==1&&out.string_load_window==0x456);
 CHECK(out.dialog_helper_calls==1&&out.dialog_helper_args[0]==0x6dace0&&out.dialog_helper_args[1]==1&&out.dialog_helper_args[2]==0);
 CHECK(out.worker_close_calls==1&&out.worker_close.close_calls==1);
}

static void test_wave159_network_session_open_gate(void) {
 gpm2_network_session_open_gate_in_t in;gpm2_network_session_open_gate_out_t out;
 memset(&in,0,sizeof(in));in.mode_byte_6e8ef0=1;in.graphics_mode_66dc37=1;in.resolution_695f00=0x52c400;in.create_result=0x777;in.close.dialog_55d5c4=0x123;
 CHECK(gpm2_network_session_open_gate("abc",2,3,&in,&out)==0x777);
 CHECK(out.close_calls==1&&out.close_reconstructed==1&&out.create_calls==1&&out.create_args[0]!=0&&out.create_args[1]==2&&out.create_args[2]==3);
 in.mode_byte_6e8ef0=10;CHECK(gpm2_network_session_open_gate("abc",2,3,&in,&out)==0&&out.create_calls==0);
 in.mode_byte_6e8ef0=1;in.resolution_695f00=1;in.resolution_58abe0=2;CHECK(gpm2_network_session_open_gate("abc",2,3,&in,&out)==0&&out.create_calls==0);
 in.graphics_mode_66dc37=0;CHECK(gpm2_network_session_open_gate("abc",2,3,&in,&out)==0x777&&out.create_calls==1);
}

static void test_wave160_network_session_create(void) {
 uint8_t block[128];gpm2_network_session_create_in_t in;gpm2_network_session_create_out_t out;
 memset(block,0,sizeof(block));memset(&in,0,sizeof(in));in.parent_57b2c0=0x111;in.instance_result=0x222;in.dialog_create_result=0x333;in.session_block_55d5c0=block;in.session_block_capacity=sizeof(block);in.thread_create_result=0x444;in.flag_55dc0c=0;in.own_player_57b2e6=0;in.graphics_mode_66dc37=1;
 CHECK(gpm2_network_session_create("abc",0x555,0x666,&in,&out)==0x333);
 CHECK(out.close_calls==1&&strcmp((char *)block+0x14,"abc")==0&&out.dialog_create_calls==1);
 CHECK(out.dialog_args[0]==0x222&&out.dialog_args[1]==0x6d&&out.dialog_args[2]==0x111&&out.dialog_args[3]==0x507650&&out.dialog_args[4]==2);
 CHECK(out.value_55d5cc==0x555&&out.value_55d69c==0x666&&out.value_55d5c8==0&&out.value_55d5d0==1);
 CHECK(out.flag_get_calls==1&&out.flag_set_calls==1&&out.cursor_calls==1&&out.cursor_arg==0x7f02);
 CHECK(out.worker_after==0x50a690&&out.thread_args[1]==1&&out.thread_args[2]==0x61a8&&out.thread_args[3]==0x50a690&&out.thread_after==0x444);
 in.own_player_57b2e6=1;CHECK(gpm2_network_session_create("abc",0x555,0x666,&in,&out)==0x333&&out.thread_args[2]==0x3a98);
 in.busy_71b974=1;CHECK(gpm2_network_session_create("abc",0x555,0x666,&in,&out)==0&&out.close_calls==0);
}

static void test_wave161_network_session_open_integration(void) {
 uint8_t block[128];gpm2_network_session_open_gate_in_t in;gpm2_network_session_open_gate_out_t out;gpm2_network_session_create_in_t create;
 memset(block,0,sizeof(block));memset(&create,0,sizeof(create));create.parent_57b2c0=0x111;create.instance_result=0x222;create.dialog_create_result=0x333;create.session_block_55d5c0=block;create.session_block_capacity=sizeof(block);create.thread_create_result=0x444;
 memset(&in,0,sizeof(in));in.graphics_mode_66dc37=0;in.create=&create;
 CHECK(gpm2_network_session_open_gate("abc",2,3,&in,&out)==0x333);
 CHECK(out.create_reconstructed==1&&out.create.dialog_create_calls==1&&out.create.value_55d5cc==2&&out.create.value_55d69c==3);
}

static void test_wave162_network_mode99_wait_window(void) {
 gpm2_network_mode99_wait_window_in_t in;gpm2_network_mode99_wait_window_out_t out;
 memset(&in,0,sizeof(in));in.network_mode_57b2ee=0x63;in.first_cursor_result=0x12345678;
 CHECK(gpm2_network_mode99_wait_window(0x7d0,&in,&out)==1);
 CHECK(out.first_cursor_calls==1&&out.first_cursor_arg==0x7f02&&out.busy_during==1&&out.helper_537790_calls==1&&out.helper_arg==0x7d0);
 CHECK(out.busy_after==0&&out.second_cursor_calls==1&&out.second_cursor_arg==0x5678);
 in.network_mode_57b2ee=1;CHECK(gpm2_network_mode99_wait_window(0x7d0,&in,&out)==1&&out.helper_537790_calls==1);
 in.network_mode_57b2ee=2;CHECK(gpm2_network_mode99_wait_window(0x7d0,&in,&out)==1&&out.helper_537790_calls==0);
}

static void test_wave163_network_timer_callback_chain(void) {
 uint8_t storage[28],event[24];gpm2_network_timer_chain_in_t in;gpm2_network_timer_chain_out_t out;
 memset(storage,0,sizeof(storage));memset(event,0,sizeof(event));memset(&in,0,sizeof(in));in.timer_55d424=0x777;in.timer_create_result=0x888;in.status.storage_55dbb0=storage;in.status.storage_capacity=sizeof(storage);
 CHECK(gpm2_network_timer_callback(&in,&out)==1);
 CHECK(out.kill_timer_calls==1&&out.kill_args[0]==0&&out.kill_args[1]==0x777);
 CHECK(out.status_forward_calls==1&&out.status_target==0xfe&&out.status_flags==0&&out.status_callback==0x508270);
 CHECK(out.timer_create_calls==1&&out.timer_args[0]==0&&out.timer_args[1]==1&&out.timer_args[2]==0x7d0&&out.timer_args[3]==0x508210&&out.timer_after==0x888);
 *(uint32_t *)(event+0x10)=1;CHECK(gpm2_network_timer_event_callback(event,&in,&out)==1&&out.close_callback_calls==1);
 *(uint32_t *)(event+0x10)=2;CHECK(gpm2_network_timer_event_callback(event,&in,&out)==1&&out.close_callback_calls==0);
 CHECK(gpm2_network_timer_close_callback(&in,&out)==1&&out.kill_timer_calls==1&&out.session_close_calls==1);
}

static void test_wave164_network_dialog_open(void) {
 gpm2_network_dialog_open_in_t in;gpm2_network_dialog_open_out_t out;memset(&in,0,sizeof(in));in.instance_57b2c4=0x111;in.parent_57b2c0=0x222;
 CHECK(gpm2_network_dialog_open(0xabc,&in,&out)==1);CHECK(out.value_56c6a8==0xabc);
 CHECK(out.dialog_calls==1&&out.dialog_args[0]==0x111&&out.dialog_args[1]==0x71&&out.dialog_args[2]==0x222&&out.dialog_args[3]==0x5082f0&&out.dialog_args[4]==0);
}

static void test_wave165_network_dialog_proc(void) {
 gpm2_network_dialog_proc_in_t in;gpm2_network_dialog_proc_out_t out;
 memset(&in,0,sizeof(in));in.main_window_6e932c=0x111;in.window_long_57b2ce=0x222;in.timer_create_result=0x333;in.timer_56c6a4=0x444;in.value_56c6a8=0x555;
 CHECK(gpm2_network_dialog_proc(0x99,0x110,0,0,&in,&out)==1);
 CHECK(out.dialog_after==0x99&&out.position_calls==1&&out.window_long_calls==1&&out.show_calls==1&&out.show_mode==5);
 CHECK(out.timer_create_calls==1&&out.timer_args[0]==0x99&&out.timer_args[1]==1&&out.timer_args[2]==0x7d0&&out.timer_args[3]==0&&out.timer_after==0x333);
 CHECK(gpm2_network_dialog_proc(0x99,0x113,0,0,&in,&out)==1&&out.network_send_calls==1&&out.network_type==9&&out.network_var1==0x555);
 CHECK(gpm2_network_dialog_proc(0x99,0xf,0,0,&in,&out)==1&&out.paint_begin_calls==1&&out.paint_end_calls==1);
 CHECK(gpm2_network_dialog_proc(0x99,0x204,0,0,&in,&out)==1&&out.end_dialog_calls==1&&out.end_dialog_args[1]==0);
 CHECK(gpm2_network_dialog_proc(0x99,0x10,0,0,&in,&out)==1&&out.dialog_after==0&&out.kill_timer_calls==1&&out.kill_args[1]==0x444);
 CHECK(gpm2_network_dialog_proc(0x99,0x44,0,0,&in,&out)==0x44);
 CHECK(gpm2_network_dialog_proc(0x99,0x999,0,0,&in,&out)==0);
}

static void test_wave166_network_timeout_tick(void) {
 gpm2_network_timeout_tick_in_t in;gpm2_network_timeout_tick_out_t out;memset(&in,0,sizeof(in));
 CHECK(gpm2_network_timeout_tick(&in,&out)==0&&out.counter_after==0);
 in.state_byte_541eac=4;in.counter_71b940=9;in.wait.network_mode_57b2ee=1;
 CHECK(gpm2_network_timeout_tick(&in,&out)==1);CHECK(out.counter_after==0&&out.wait_calls==1&&out.wait_arg==0x7d0);
 CHECK(out.busy_after==1&&out.flood_after==0&&out.helper_509b20_calls==1);
 in.state_byte_541eac=0;in.counter_71b940=1;CHECK(gpm2_network_timeout_tick(&in,&out)==0&&out.counter_after==2&&out.wait_calls==0);
}

static void test_wave167_network_reset(void) {
 gpm2_network_reset_in_t in;gpm2_network_reset_out_t out;memset(&in,0,sizeof(in));in.parent_57b2c0=0x111;in.interface_57b2ca=0x222;in.interface_child=0x333;in.value_71b9a4=0x444;in.dialog_create_result=0x555;in.enumerate_result=0x666;in.value_55dc3c=0xfb;in.value_55dc38=0x777;in.callback_57b2f6=1;
 CHECK(gpm2_network_reset(&in,&out)==1);CHECK(out.byte_71b990==0&&out.byte_71b98c_after==0&&out.value_71b978_after==0&&out.byte_55dbd0==0);
 CHECK(out.value_55dbe0==0x55dc20&&out.value_55d5cc==1&&out.value_55d69c==0&&out.helper_53a4e0_calls==1&&out.helper_53a4e0_arg==0x444);
 CHECK(out.dialog_create_calls==1&&out.dialog_args[0]==0&&out.dialog_args[1]==0x6d&&out.dialog_args[2]==0x111&&out.dialog_args[3]==0x507650&&out.dialog_args[4]==1);
 CHECK(out.enumerate_calls==1&&out.enumerate_args[0]==0x333&&out.enumerate_args[1]==0x54e800&&out.enumerate_args[2]==0x507950&&out.enumerate_args[3]==0x5079b0&&out.enumerate_args[4]==0);
 CHECK(out.dialog_destroy_calls==1&&out.destroyed_dialog==0x555&&out.helper_509f70_calls==1&&out.byte_55d414==0&&out.busy_after==0);
 CHECK(out.callback_calls==1&&out.helper_450a70_calls==1&&out.value_690a00==0x10&&out.value_6973c0==3);
 in.value_55dc3c=0;CHECK(gpm2_network_reset(&in,&out)==1&&out.callback_calls==0);
}

static void test_wave168_network_reset_cleanup(void) {
 gpm2_network_reset_cleanup_in_t in;gpm2_network_reset_cleanup_out_t out;memset(&in,0,sizeof(in));in.value_71b9ec=1;in.close.dialog_55d5c4=0x123;
 CHECK(gpm2_network_reset_cleanup(&in,&out)==1);CHECK(out.session_close_calls==1&&out.session_close_reconstructed==1&&out.session_close.destroy_window_calls==1);
 CHECK(out.cursor_restore_calls==1&&out.cursor_restore_arg==0x7f00);
 memset(&in,0,sizeof(in));CHECK(gpm2_network_reset_cleanup(&in,&out)==1&&out.session_close_calls==0&&out.cursor_restore_calls==1);
}

static void test_wave169_network_reset_cleanup_integration(void) {
 gpm2_network_reset_in_t in;gpm2_network_reset_out_t out;gpm2_network_reset_cleanup_in_t cleanup;memset(&cleanup,0,sizeof(cleanup));cleanup.value_71b9ec=1;cleanup.close.dialog_55d5c4=0x123;
 memset(&in,0,sizeof(in));in.cleanup=&cleanup;CHECK(gpm2_network_reset(&in,&out)==1);CHECK(out.cleanup_reconstructed==1&&out.cleanup.session_close_calls==1&&out.cleanup.cursor_restore_calls==1);
}

static void test_wave170_network_message_worker_refresh(void) {
 gpm2_network_message_worker_refresh_in_t in;gpm2_network_message_worker_refresh_out_t out;
 memset(&in,0,sizeof(in));CHECK(gpm2_network_message_worker_refresh(&in,&out)==1&&out.start_calls==0&&out.close_calls==0);
 in.network_mode_57b2ee=1;CHECK(gpm2_network_message_worker_refresh(&in,&out)==1&&out.start_calls==0&&out.close_calls==0);
 in.own_player_57b2e6=1;in.screenptr_695f00=0x52c400;CHECK(gpm2_network_message_worker_refresh(&in,&out)==1&&out.start_calls==1&&out.close_calls==0);
 in.screenptr_695f00=0x481250;CHECK(gpm2_network_message_worker_refresh(&in,&out)==1&&out.start_calls==1&&out.close_calls==0);
 in.screenptr_695f00=0x1234;CHECK(gpm2_network_message_worker_refresh(&in,&out)==1&&out.start_calls==0&&out.close_calls==1);
}

static void test_wave171_network_message_worker_callback(void) {
 gpm2_network_message_worker_callback_in_t in;gpm2_network_message_worker_callback_out_t out;memset(&in,0,sizeof(in));in.close.network_mode_57b2ee=1;in.close.thread_71b9f4=0x99;in.close.close_result=1;
 CHECK(gpm2_network_message_worker_callback(1,2,3,4,&in,&out)==1);CHECK(out.close_reconstructed==1&&out.close.thread_after==0&&out.pending_after==1);
 CHECK(out.helper_533c90_calls==1&&out.helper_533c90_arg==1&&out.cursor_override_calls==1&&out.cursor_override_arg==0x7f02&&out.state_flag_set_calls==1);
 in.mode_byte_6e8ef0=0xa;in.value_6be6f0=0x51e690;CHECK(gpm2_network_message_worker_callback(1,2,3,4,&in,&out)==1);CHECK(out.helper_533c90_calls==0&&out.cursor_override_calls==0&&out.state_flag_set_calls==0);
}

static void test_wave172_network_small_helpers(void) {
 gpm2_compiled_out_noop_out_t noop;uint8_t cell=0;gpm2_network_queue_byte_append_in_t qin;gpm2_network_queue_byte_append_out_t qout;gpm2_network_tenths_state_in_t tin;gpm2_network_tenths_state_out_t tout;
 CHECK(gpm2_network_compiled_out_noop_a(&noop)==1&&noop.calls==1);
 CHECK(gpm2_network_constant_byte_one()==1);
 CHECK(gpm2_network_compiled_out_noop_b(&noop)==1&&noop.calls==1);
 CHECK(gpm2_network_compiled_out_noop_c(&noop)==1&&noop.calls==1);
 memset(&qin,0,sizeof(qin));qin.value=0x5a;qin.write_ptr_55dba8=0x1000;qin.write_byte=&cell;qin.count_57b2fe=0xff;CHECK(gpm2_network_queue_byte_append(0x5a,&qin,&qout)==1&&cell==0x5a&&qout.write_ptr_after==0x1001&&qout.count_after==0);
 memset(&tin,0,sizeof(tin));CHECK(gpm2_network_tenths_state(-25,25,&tin,&tout)==1&&tout.first_after==-2&&tout.second_after==2);
 CHECK(gpm2_network_busy_gate_zero(0)==0);CHECK(gpm2_network_busy_gate_zero(1)==-605);
}

static void test_wave173_network_triple_dword_send(void) {
 uint8_t payload[12];uint32_t reentry=0,state=0;gpm2_network_send_in_t net;gpm2_network_triple_dword_send_in_t in;gpm2_network_triple_dword_send_out_t out;
 memset(payload,0,sizeof(payload));memset(&net,0,sizeof(net));net.mode_57b2ee=2;net.player_count_57b2ea=3;net.own_player_57b2e6=0;net.reentry_71b9e0=&reentry;net.send_state_55dc00=&state;net.payload=payload;net.payload_capacity=sizeof(payload);net.player_id_count=3;net.player_ids[0]=100;net.player_ids[1]=200;net.player_ids[2]=300;net.callback_57b2f6=1;net.directplay.dplay_71eaa4=1;
 memset(&in,0,sizeof(in));in.network_mode_57b2ee=0;in.network_send=&net;CHECK(gpm2_network_triple_dword_send(2,0x11,0x22,0x33,&in,&out)==1&&out.network_send_calls==0);
 in.network_mode_57b2ee=2;CHECK(gpm2_network_triple_dword_send(2,0x11,0x22,0x33,&in,&out)==1);CHECK(out.network_send_calls==1&&out.type==0x60&&out.priority==0&&out.target==2&&out.flags==0&&out.payload_size==0xc);
 CHECK(out.values[0]==0x11&&out.values[1]==0x22&&out.values[2]==0x33);CHECK(out.network_reconstructed==1&&out.network.remote_send_calls==1);
}

static void test_wave174_network_session_worker_callback(void) {
 uint8_t block[0x84];gpm2_network_session_worker_callback_in_t in;gpm2_network_session_worker_callback_out_t out;int i;
 memset(block,0,sizeof(block));memset(&in,0,sizeof(in));for(i=0;i<16;i++)in.source_prefix[i]=(uint8_t)i;for(i=0;i<4;i++)in.source_tail[i]=(uint8_t)(0xf0+i);in.queue.block_55d530=block;in.queue.block_capacity=sizeof(block);
 CHECK(gpm2_network_session_worker_callback(1,2,3,4,&in,&out)==1&&out.queue_send_calls==0&&out.session_close_calls==0);
 in.network_mode_57b2ee=1;in.graphics_mode_66dc37=1;CHECK(gpm2_network_session_worker_callback(1,2,3,4,&in,&out)==1);CHECK(out.queue_send_calls==1&&out.target==0xfe&&out.flags==0&&out.callback==0x502670);CHECK((block[16]==0x75&&block[17]==0&&block[18]==0&&block[19]==0)&&block[0]==0&&block[15]==15&&block[20]==0xf0);
 in.graphics_mode_66dc37=0;in.close.dialog_55d5c4=0x123;CHECK(gpm2_network_session_worker_callback(1,2,3,4,&in,&out)==1);CHECK(out.session_close_calls==1&&out.session_close_reconstructed==1&&out.session_close.destroy_window_calls==1&&out.helper_5025b0_calls==1);
}

static void test_wave175_network_session_connect_start(void) {
 uint8_t text[32];gpm2_network_session_connect_start_gate_in_t in;gpm2_network_session_connect_start_gate_out_t out;
 memset(text,0,sizeof(text));memcpy(text,"netgame",8);memset(&in,0,sizeof(in));in.network_mode_57b2ee=0;CHECK(gpm2_network_session_connect_start_gate(&in,&out)==1&&out.connect_calls==0);
 in.network_mode_57b2ee=1;in.desktop_window_result=0x444;in.instance_6f7348=0x777;in.string_buffer=(char *)text;in.string_buffer_capacity=sizeof(text);in.open.create_result=0x1234;in.cursor_result=0x555;
 CHECK(gpm2_network_session_connect_start_gate(&in,&out)==1);CHECK(out.connect_calls==1&&out.get_desktop_calls==1&&out.get_client_window==0x444);
 CHECK(out.load_string_calls==1&&out.load_instance==0x777&&out.load_id==0x3b58&&out.load_capacity==0xff);
 CHECK(out.open_reconstructed==1&&out.open.create_args[1]==1&&out.open.create_args[2]==0&&out.value_71b9ec==0x1234);
 CHECK(out.cursor_calls==1&&out.cursor_arg==0x7f02&&out.value_55dc10==0x555);
 in.network_mode_57b2ee=2;CHECK(gpm2_network_session_connect_start_gate(&in,&out)==1&&out.connect_calls==0);
 {
  gpm2_network_session_connect_start_in_t direct_in;gpm2_network_session_connect_start_out_t direct_out;memset(&direct_in,0,sizeof(direct_in));direct_in.instance_6f7348=in.instance_6f7348;direct_in.string_buffer=(char *)text;direct_in.string_buffer_capacity=sizeof(text);direct_in.open.create_result=0x99;direct_in.cursor_result=1;
  CHECK(gpm2_network_session_connect_start(&direct_in,&direct_out)==1&&direct_out.load_string_calls==1&&direct_out.value_71b9ec==0x99);
 }
}

static void test_wave176_network_shutdown_message(void) {
 gpm2_network_shutdown_message_in_t in;gpm2_network_shutdown_message_out_t out;memset(&in,0,sizeof(in));in.modal_window_57b2d2=0x111;in.instance_6f7348=0x222;in.main_window_6e932c=0x333;in.close.dialog_55d5c4=0x444;
 CHECK(gpm2_network_shutdown_message(2,&in,&out)==1);CHECK(out.modal_close_calls==1&&out.closed_window==0x111&&out.flood_after==0&&out.helper_504cf0_calls==1);
 CHECK(out.session_close_reconstructed==1&&out.session_close.destroy_window_calls==1);CHECK(out.load_string_calls==1&&out.string_id==0x3b64&&out.load_instance==0x222&&out.load_capacity==0xff);
 CHECK(out.helper_44d760_calls==1&&out.helper_window==0x333&&out.helper_args[2]==0x715030&&out.helper_args[3]==0&&out.helper_43b8a0_calls==1);
 CHECK(gpm2_network_shutdown_message(1,&in,&out)==1&&out.string_id==0x3b65);CHECK(gpm2_network_shutdown_message(3,&in,&out)==1&&out.string_id==0x3b66);CHECK(gpm2_network_shutdown_message(0,&in,&out)==1&&out.string_id==0x3b60);CHECK(gpm2_network_shutdown_message(-1,&in,&out)==1&&out.string_id==0x3b60);
}

static void test_wave177_network_flood_queue_prune(void) {
 uint8_t queue[3*127];gpm2_network_flood_queue_prune_in_t in;gpm2_network_flood_queue_prune_out_t out;int i;
 memset(queue,0,sizeof(queue));for(i=0;i<3;i++)queue[i*127+4]=(uint8_t)(i==1?2:1);
 memset(&in,0,sizeof(in));in.network_mode_57b2ee=1;in.flood_count_57b294=3;in.queue_53ecd0=queue;in.queue_capacity=sizeof(queue);in.helper_535870_result=1;
 CHECK(gpm2_network_flood_queue_prune(&in,&out)==1);CHECK(out.format_before_calls==1&&out.before_count==3&&out.diagnostic_before_calls==1);CHECK(out.loop_iterations==2&&out.memmove_calls==1&&out.remove_calls==1&&out.flood_after==2);
 CHECK(queue[4]==2&&out.format_after_calls==1&&out.after_count==2&&out.diagnostic_after_calls==1);
 memset(queue,0,sizeof(queue));queue[4]=2;queue[7]=0x33;queue[0x19]=0x66;in.flood_count_57b294=1;in.helper_535870_result=0;CHECK(gpm2_network_flood_queue_prune(&in,&out)==1&&out.remove_calls==0&&out.flood_after==1);
 in.network_mode_57b2ee=2;CHECK(gpm2_network_flood_queue_prune(&in,&out)==1&&out.helper_535a00_calls==1);
 in.network_mode_57b2ee=0;CHECK(gpm2_network_flood_queue_prune(&in,&out)==1&&out.format_before_calls==0);
}

static void test_wave178_network_flood_queue_refresh(void) {
 uint8_t queue[127];gpm2_network_flood_queue_refresh_in_t in;gpm2_network_flood_queue_refresh_out_t out;memset(queue,0,sizeof(queue));memset(&in,0,sizeof(in));in.prune.queue_53ecd0=queue;in.prune.queue_capacity=sizeof(queue);
 CHECK(gpm2_network_flood_queue_refresh(&in,&out)==1&&out.prune_calls==0&&out.helper_535a00_calls==0);
 in.network_mode_57b2ee=2;in.prune.network_mode_57b2ee=2;CHECK(gpm2_network_flood_queue_refresh(&in,&out)==1&&out.helper_535a00_calls==1&&out.prune_calls==0);
 in.network_mode_57b2ee=1;in.prune.network_mode_57b2ee=1;in.prune.flood_count_57b294=0;CHECK(gpm2_network_flood_queue_refresh(&in,&out)==1&&out.prune_calls==1&&out.prune_reconstructed==1&&out.prune.format_before_calls==1);
}

static void test_wave179_network_diagnostic_message(void) {
 gpm2_network_diagnostic_message_in_t in;gpm2_network_diagnostic_message_out_t out;memset(&in,0,sizeof(in));in.window_57b2d6=0x123;in.first_send_result=7;
 CHECK(gpm2_network_diagnostic_message(0x456,&in,&out)==1);CHECK(out.send_calls==2&&out.window==0x123&&out.first_message==0x180&&out.first_wparam==0&&out.first_lparam==0x456);
 CHECK(out.second_message==0x186&&out.second_wparam==7&&out.second_lparam==0);
 CHECK(gpm2_network_diagnostic_message_mirror(0x456,&in,&out)==1&&out.send_calls==2&&out.first_lparam==0x456);
}

static void test_wave180_network_queue_bytes_append(void) {
 uint8_t data[3]={1,2,3};uint8_t queue[8];gpm2_network_queue_bytes_append_in_t in;gpm2_network_queue_bytes_append_out_t out;memset(queue,0,sizeof(queue));memset(&in,0,sizeof(in));
 in.append.write_ptr_55dba8=0x1000;in.append.write_byte=queue;in.append.count_57b2fe=9;CHECK(gpm2_network_queue_bytes_append(3,data,&in,&out)==1);CHECK(out.append_calls==3&&out.write_ptr_after==0x1003&&out.count_after==12&&queue[0]==1&&queue[1]==2&&queue[2]==3);
 CHECK(gpm2_network_queue_bytes_append(0,data,&in,&out)==1&&out.append_calls==0);
}

static void test_wave181_network_baton_result(void) {
 gpm2_network_baton_result_in_t in;gpm2_network_baton_result_out_t out;memset(&in,0,sizeof(in));in.helper_508490_result=1;in.diagnostic.window_57b2d6=0x222;
 CHECK(gpm2_network_baton_result(1,&in,&out)==1);CHECK(out.helper_calls==1&&out.helper_arg==1&&out.diagnostic_calls==1&&out.diagnostic_text==0x71bcf8);CHECK(out.byte_54e7fa_after==0&&out.byte_66d254_after==0&&out.value_57b3cc_after==0&&out.diagnostic.window==0x222);
 in.helper_508490_result=0;CHECK(gpm2_network_baton_result(7,&in,&out)==0);CHECK(out.diagnostic_calls==1&&out.diagnostic_text==0x71bd04);
 CHECK(gpm2_network_baton_result(4,&in,&out)==0&&out.diagnostic_calls==0);
}

static void test_wave182_network_timeout_monitor(void) {
 gpm2_network_timeout_monitor_in_t in;gpm2_network_timeout_monitor_out_t out;memset(&in,0,sizeof(in));in.value_55dbcc=5;in.value_71b998=0xd3;in.own_player_57b2e6=0;in.shutdown.close.dialog_55d5c4=0x123;
 CHECK(gpm2_network_timeout_monitor(&in,&out)==1);CHECK(out.primary_after==0xd4&&out.shutdown_calls==1&&out.shutdown_reason==3&&out.shutdown_reconstructed==1&&out.keepalive_calls==0);
 memset(&in,0,sizeof(in));in.value_55dbcc=5;in.value_71b998=1;in.value_71b99c=0x33;in.own_player_57b2e6=1;CHECK(gpm2_network_timeout_monitor(&in,&out)==1);CHECK(out.secondary_after==0x34&&out.shutdown_reason==2);
 memset(&in,0,sizeof(in));in.value_55dbcc=5;in.value_71b998=1;in.value_71b99c=1;in.mode_byte_54e7fa=1;in.own_player_57b2e6=0;in.value_57b3c8=2;in.value_57b3cc=2;CHECK(gpm2_network_timeout_monitor(&in,&out)==1);CHECK(out.shutdown_calls==0&&out.counter_57b3cc_after==3&&out.keepalive_calls==1&&out.keepalive_args[0]==1&&out.keepalive_args[1]==0);
 memset(&in,0,sizeof(in));CHECK(gpm2_network_timeout_monitor(&in,&out)==1&&out.keepalive_calls==0&&out.shutdown_calls==0);
}

static void test_wave183_network_shutdown_and_cleanup_helpers(void) {
 gpm2_network_zero_shutdown_in_t zin;gpm2_network_zero_shutdown_out_t zout;gpm2_network_cleanup_pair_out_t cout;memset(&zin,0,sizeof(zin));zin.close.dialog_55d5c4=0x123;
 CHECK(gpm2_network_zero_shutdown(1,&zin,&zout)==1&&zout.session_close_calls==0);CHECK(gpm2_network_zero_shutdown(0,&zin,&zout)==1);CHECK(zout.session_close_calls==1&&zout.session_close_reconstructed==1&&zout.session_close.destroy_window_calls==1&&zout.helper_504ca0_calls==1&&zout.helper_43b8a0_calls==1);
 CHECK(gpm2_network_cleanup_pair(&cout)==1&&cout.helper_538940_calls==1&&cout.helper_538730_calls==1&&cout.order[0]==0x538940&&cout.order[1]==0x538730);
}

static void test_wave184_network_message_route(void) {
 uint8_t src[8]={1,2,3,4,5,6,7,8};uint8_t dest[16];gpm2_network_message_route_in_t in;gpm2_network_message_route_out_t out;memset(dest,0,sizeof(dest));memset(&in,0,sizeof(in));in.network_mode_57b2ee=1;in.buffer_57b4a0=dest;in.buffer_capacity=sizeof(dest);
 CHECK(gpm2_network_message_route(9,src,4,0,&in,&out)==1);CHECK(dest[0]==9&&memcmp(dest+1,src,4)==0&&out.forward_calls==1&&out.forward_args[0]==5&&out.forward_args[1]==5);
 CHECK(gpm2_network_message_route(9,src,4,1,&in,&out)==1&&out.forward_args[0]==6);
 in.network_mode_57b2ee=2;CHECK(gpm2_network_message_route(9,src,4,0,&in,&out)==1);CHECK(out.network_send_calls==1&&out.type==9&&out.priority==0&&out.target==0xfe&&out.flags==0&&out.payload_size==4&&out.forward_calls==0);
}

static void test_wave185_network_type_range_check(void) {
 CHECK(gpm2_network_type_range_check(7)==1);CHECK(gpm2_network_type_range_check(8)==0);CHECK(gpm2_network_type_range_check(9)==0);CHECK(gpm2_network_type_range_check(10)==0);CHECK(gpm2_network_type_range_check(11)==1);CHECK(gpm2_network_type_range_check(-1)==1);
}

static void test_wave186_network_join_reset(void) {
 uint32_t slots[7];gpm2_network_join_reset_in_t in;gpm2_network_join_reset_out_t out;memset(&in,0,sizeof(in));in.parent_57b2c0=0x111;in.interface_child=0x222;in.value_71b9a4=0x333;in.dialog_create_result=0x444;in.enumerate_result=0x555;in.value_55dc38=0xabcdef01;in.callback_57b2f6=1;in.slot_reset.slots_55dbe4=slots;in.slot_reset.slot_count=7;
 CHECK(gpm2_network_join_reset(&in,&out)==1);CHECK(out.byte_71b98c_during==1&&out.value_71b978_during==1&&out.slot_reset_reconstructed==1&&out.value_55d5cc==1&&out.value_55d69c==0);
 CHECK(out.helper_53a4e0_arg==0x333&&out.dialog_args[0]==0&&out.dialog_args[1]==0x6d&&out.dialog_args[2]==0x111&&out.dialog_args[3]==0x507650&&out.dialog_args[4]==0);
 CHECK(out.enumerate_args[0]==0x222&&out.enumerate_args[1]==0&&out.enumerate_args[2]==in.value_71b9a0&&out.enumerate_args[3]==0&&out.destroyed_dialog==0x444);
 CHECK(out.byte_71b98c_after==0&&out.byte_55d414_after==0&&out.value_71b978_after==0&&out.callback_calls==1&&out.callback_payload==0xabcdef01&&out.helper_450a70_calls==1&&out.value_690a00==0x10&&out.value_6973c0==3);
}

static void test_wave187_network_packet_forward(void) {
 uint8_t payload[3]={9,8,7};uint8_t alloc[16];uint32_t reentry=0,state=0;gpm2_network_send_in_t net;gpm2_network_packet_forward_in_t in;gpm2_network_packet_forward_out_t out;
 memset(alloc,0,sizeof(alloc));memset(&net,0,sizeof(net));net.mode_57b2ee=2;net.player_count_57b2ea=2;net.own_player_57b2e6=0;net.reentry_71b9e0=&reentry;net.send_state_55dc00=&state;net.player_id_count=2;net.player_ids[0]=100;net.player_ids[1]=200;net.callback_57b2f6=1;net.directplay.dplay_71eaa4=1;
 memset(&in,0,sizeof(in));in.network_mode_57b2ee=2;in.alloc_block=alloc;in.alloc_capacity=sizeof(alloc);in.network_send=&net;
 CHECK(gpm2_network_packet_forward(1,0x60,0x11223344,payload,3,&in,&out)==1);CHECK(out.alloc_calls==1&&out.alloc_size==7&&out.header_after==0x11223344&&memcmp(alloc+4,payload,3)==0);CHECK(out.network_send_calls==1&&out.type==0x60&&out.target==1&&out.payload_size==7&&out.network_reconstructed==1&&out.free_calls==1);
 memset(&in,0,sizeof(in));in.network_mode_57b2ee=1;CHECK(gpm2_network_packet_forward(1,0x60,0x11223344,payload,3,&in,&out)==1);CHECK(out.format_calls==1&&out.file_create_calls==1&&out.file_write_calls==2&&out.first_write_size==4&&out.second_write_size==3&&out.file_close_calls==1&&out.helper_5068a0_calls==1&&out.network_send_calls==0);
 in.alloc_block=0;in.alloc_capacity=16;in.network_mode_57b2ee=2;CHECK(gpm2_network_packet_forward(1,0x60,0x11223344,payload,3,&in,&out)==1&&out.network_send_calls==0&&out.free_calls==0);
}

static void test_wave188_network_timeout_text_callback(void) {
 gpm2_network_timeout_text_callback_in_t in;gpm2_network_timeout_text_callback_out_t out;memset(&in,0,sizeof(in));in.stricmp_result=1;in.count_55dbd0=2;
 CHECK(gpm2_network_timeout_text_callback("x",&in,&out)==1&&out.compare_calls==1&&out.count_after==2&&out.forward_calls==0);
 in.stricmp_result=0;CHECK(gpm2_network_timeout_text_callback("x",&in,&out)==1&&out.count_after==3&&out.forward_calls==1&&out.forward_args[0]==4&&out.forward_args[1]==0);
 in.count_55dbd0=1;CHECK(gpm2_network_timeout_text_callback("x",&in,&out)==1&&out.count_after==2&&out.forward_calls==0);
}

static void test_wave189_network_inbound_gate(void) {
 gpm2_network_inbound_gate_in_t in;gpm2_network_inbound_gate_out_t out;memset(&in,0,sizeof(in));in.reentry_71b988=1;in.diagnostic.window_57b2d6=0x222;
 CHECK(gpm2_network_inbound_gate(4,&in,&out)==0);CHECK(out.diagnostic_calls==1&&out.reject_calls==1&&out.reentry_after==1&&out.accept_calls==0);
 memset(&in,0,sizeof(in));in.accept_result=1;CHECK(gpm2_network_inbound_gate(4,&in,&out)==0);CHECK(out.reject_calls==1&&out.flag_55d414_after==1&&out.reentry_after==0);
 in.flag_55d414=1;CHECK(gpm2_network_inbound_gate(4,&in,&out)==1);CHECK(out.accept_calls==1&&out.accept_arg==4&&out.reentry_after==0);
 CHECK(gpm2_network_inbound_gate(1,&in,&out)==1&&out.accept_calls==1);CHECK(gpm2_network_inbound_gate(7,&in,&out)==1);
 in.mode_byte_54e7fa=0;CHECK(gpm2_network_inbound_gate(2,&in,&out)==0&&out.reject_calls==1);in.mode_byte_54e7fa=1;in.flood_count_57b294=1;CHECK(gpm2_network_inbound_gate(2,&in,&out)==0);in.flood_count_57b294=0;in.flag_55d414=1;CHECK(gpm2_network_inbound_gate(2,&in,&out)==0);in.flag_55d414=0;in.accept_result=5;CHECK(gpm2_network_inbound_gate(2,&in,&out)==5&&out.accept_arg==2);
}

static void test_wave190_network_dialog_open_once(void) {
 char first[32],second[32];gpm2_network_dialog_open_once_in_t in;gpm2_network_dialog_open_once_out_t out;memset(first,0,sizeof(first));memset(second,0,sizeof(second));memset(&in,0,sizeof(in));in.first_54e8d0=first;in.first_capacity=sizeof(first);in.second_57b300=second;in.second_capacity=sizeof(second);in.instance_57b2c4=0x111;in.main_window_6e932c=0x222;
 CHECK(gpm2_network_dialog_open_once("one","two",&in,&out)==1);CHECK(memcmp(first,"one",4)==0&&memcmp(second,"two",4)==0&&out.callback_after==0x50a1d0);CHECK(out.dialog_calls==1&&out.dialog_args[0]==0x111&&out.dialog_args[1]==0x88&&out.dialog_args[2]==0x222&&out.dialog_args[3]==0x50a1d0&&out.dialog_args[4]==0&&out.value_56c744_after==0);
 in.value_56c744=1;CHECK(gpm2_network_dialog_open_once("x","y",&in,&out)==1&&out.dialog_calls==0);
}

static void test_wave191_network_helper_44c2b0_forward(void) {
 gpm2_network_helper44c2b0_forward_out_t out;CHECK(gpm2_network_helper44c2b0_forward(&out)==1&&out.helper_44c2b0_calls==1);
}

static void test_wave192_network_queue_command_send(void) {
 uint8_t queue[64],payload[8]={9,8,7};gpm2_network_queue_command_send_in_t in;gpm2_network_queue_command_send_out_t out;memset(queue,0,sizeof(queue));memset(&in,0,sizeof(in));in.network_mode_57b2ee=1;in.interface_child=1;in.queue_541ea8=queue;in.queue_capacity=sizeof(queue);in.buffer_57b4a0=payload;in.buffer_capacity=sizeof(payload);in.checksum_result=0x1234;in.baton.helper_508490_result=1;
 CHECK(gpm2_network_queue_command_send(5,3,&in,&out)==1);CHECK(out.flush_calls==1);CHECK(out.payload_length==3);CHECK(out.append_calls==8);CHECK(out.array_append_calls==1);CHECK(queue[0]==8&&queue[1]==0x12&&queue[2]==0x34&&queue[3]==3&&queue[4]==5&&queue[5]==9&&queue[6]==8&&queue[7]==7);CHECK(out.checksum_calls==1&&out.baton_calls==1&&out.baton_arg==5);
 memset(queue,0,sizeof(queue));memset(&in,0,sizeof(in));in.network_mode_57b2ee=1;in.interface_child=1;in.queue_541ea8=queue;in.queue_capacity=sizeof(queue);in.checksum_result=0;in.baton.helper_508490_result=1;CHECK(gpm2_network_queue_command_send(9,0,&in,&out)==1);CHECK(out.flush_calls==0);CHECK(out.payload_length==1);CHECK(queue[0]==6);CHECK(queue[3]==0);CHECK(queue[4]==9);CHECK(queue[5]==1);
 memset(&in,0,sizeof(in));in.network_mode_57b2ee=2;in.interface_child=1;in.queue_541ea8=queue;in.queue_capacity=sizeof(queue);CHECK(gpm2_network_queue_command_send(5,3,&in,&out)==1&&out.append_calls==0);
}

static void test_wave193_network_progress_bar_update(void) {
 uint8_t rec[0x60];char fmt[32];gpm2_network_progress_bar_update_in_t in;gpm2_network_progress_bar_update_out_t out;memset(rec,0,sizeof(rec));memset(fmt,0,sizeof(fmt));memcpy(fmt,"%d/%d",6);test_put_u32(rec,0xc,50);test_put_u32(rec,0x10,100);test_put_u32(rec,0x30,1);test_put_u32(rec,0x40,2);test_put_u32(rec,0x38,3);test_put_u32(rec,0x4c,4);rec[0x5a]=7;
 memset(&in,0,sizeof(in));in.record=rec;in.record_capacity=sizeof(rec);in.window_71b9a8=0x111;in.dc_result=0x222;in.client_left=0;in.client_right=200;in.text_height=10;in.instance_6f7348=0x333;in.format_string=fmt;
 CHECK(gpm2_network_progress_bar_update(&in,&out)==1);CHECK(out.get_dc_calls==1&&out.client_rect_calls==1&&out.text_metrics_calls==1);CHECK(out.rect_left==15&&out.rect_width==170&&out.rect_top==35&&out.rect_bottom==50);CHECK(out.fill_calls==2&&out.stock_ids[0]==4&&out.stock_ids[1]==2&&out.progress_right==85);CHECK(out.load_string_calls==1&&out.string_id==0x3e83&&out.textout_calls==1&&out.textout_x==15&&out.textout_y==5&&out.text_len==6&&memcmp(out.text,"50/100",6)==0);CHECK(out.release_dc_calls==1&&out.state[0]==1&&out.state[1]==2&&out.state[2]==50&&out.state[3]==3&&out.state[4]==4&&out.state[5]==100&&out.state[6]==7);
 in.previous_55dbec=50;CHECK(gpm2_network_progress_bar_update(&in,&out)==1);CHECK(out.fill_calls==0&&out.textout_calls==0&&out.release_dc_calls==1&&out.state[2]==50);
}

static void test_wave194_network_player_status_broadcast(void) {
 uint8_t players[8*34];char fmt[8];char line[32];gpm2_network_player_status_broadcast_in_t in;gpm2_network_player_status_broadcast_out_t out;memset(players,0,sizeof(players));memset(fmt,0,sizeof(fmt));memset(line,0,sizeof(line));memcpy(fmt,"%s",3);memcpy((char *)players+2*34+4,"Adam",5);memcpy(line,"@x",3);
 memset(&in,0,sizeof(in));in.player_base_589f00=players;in.player_capacity=sizeof(players);in.own_player_57b2e6=2;in.format_71ba68=fmt;in.edit_window_57b2da=0x111;in.edit_line_result=2;in.edit_line_text=line;in.player_count_57b2ea=4;in.active_mask_71b970=1;in.cursor_flag_71b968=1;in.restore_flag_71b964=1;
 CHECK(gpm2_network_player_status_broadcast(&in,&out)==1);CHECK(out.sprintf_calls==1&&out.send_message_calls==1&&out.send_message_args[1]==0xc4&&out.send_message_args[2]==0&&out.text_len==6&&memcmp(out.text,"Adam@x",7)==0);CHECK(out.send_calls==2&&out.send_targets[0]==0&&out.send_targets[1]==2&&out.send_types[0]==1&&out.send_priorities[0]==0&&out.send_flags[0]==0);CHECK(out.show_cursor_calls==1&&out.cursor_restore_calls==1);
 in.player_count_57b2ea=1;in.active_mask_71b970=0;in.cursor_flag_71b968=0;in.restore_flag_71b964=0;CHECK(gpm2_network_player_status_broadcast(&in,&out)==1&&out.send_calls==0&&out.show_cursor_calls==0&&out.cursor_restore_calls==0);
}

static void test_wave195_network_receive_poll(void) {
 uint8_t child[0x20],buf[0x100];gpm2_network_receive_poll_in_t in;gpm2_network_receive_poll_out_t out;memset(child,0,sizeof(child));memset(buf,0,sizeof(buf));test_put_u32(child,0x18,3);buf[0]=0xab;buf[1]=1;buf[2]=2;buf[3]=9;
 memset(&in,0,sizeof(in));in.interface_child=child;in.child_capacity=sizeof(child);in.packet_542310=buf;in.packet_capacity=sizeof(buf);in.mode_57b2ee=1;in.control_byte_71b98c=1;in.receive_result=0x77;
 CHECK(gpm2_network_receive_poll(&in,&out)==1);CHECK(out.method_calls==1&&out.method_result==0x77&&out.method_arg==0x7f&&buf[3]==0&&out.helper_508950_calls==1&&out.timeout_reconstructed==1&&out.poll_byte_after==0);
 memset(&in,0,sizeof(in));in.interface_child=child;in.child_capacity=sizeof(child);in.packet_542310=buf;in.packet_capacity=sizeof(buf);in.mode_57b2ee=1;in.control_byte_71b98c=1;in.reentrancy_71b988=1;CHECK(gpm2_network_receive_poll(&in,&out)==1&&out.method_calls==0);
 memset(&in,0,sizeof(in));in.interface_child=child;in.child_capacity=sizeof(child);in.packet_542310=buf;in.packet_capacity=sizeof(buf);in.mode_57b2ee=1;in.control_byte_71b98c=1;in.poll_71b9e8=1;CHECK(gpm2_network_receive_poll(&in,&out)==1&&out.method_calls==0);
 memset(&in,0,sizeof(in));in.interface_child=child;in.child_capacity=sizeof(child);in.packet_542310=buf;in.packet_capacity=sizeof(buf);in.mode_57b2ee=2;in.control_byte_71b98c=1;CHECK(gpm2_network_receive_poll(&in,&out)==1&&out.method_calls==0);
}

static void test_wave196_network_file_copy(void) {
 uint8_t alloc[8],dst[8];gpm2_network_file_copy_in_t in;gpm2_network_file_copy_out_t out;memset(alloc,0,sizeof(alloc));memset(dst,0,sizeof(dst));memset(&in,0,sizeof(in));in.source=(const uint8_t *)"abc";in.source_len=3;in.allocation=alloc;in.allocation_capacity=sizeof(alloc);in.destination=dst;in.destination_capacity=sizeof(dst);
 CHECK(gpm2_network_file_copy("src","dst",&in,&out)==0);CHECK(out.open_calls==2&&out.open_flags[0]==0x8000&&out.open_flags[1]==0x8502&&out.filelength_calls==1&&out.chunk_size==3);CHECK(out.malloc_sizes[0]==3&&out.eof_calls==2&&out.read_calls==1&&out.write_calls==1&&out.write_sizes[0]==3&&memcmp(dst,"abc",3)==0);CHECK(out.close_calls==2&&out.free_calls==1);
 memset(&in,0,sizeof(in));in.source_open_result=-1;in.errno_value=5;CHECK(gpm2_network_file_copy("src","dst",&in,&out)==5&&out.open_calls==1&&out.close_calls==0);
 memset(alloc,0,sizeof(alloc));memset(dst,0,sizeof(dst));memset(&in,0,sizeof(in));in.source=(const uint8_t *)"z";in.source_len=1;in.allocation=alloc;in.allocation_capacity=sizeof(alloc);in.destination=dst;in.destination_capacity=sizeof(dst);in.dest_open_results[0]=-1;in.errno_after_dest_open=0x11;CHECK(gpm2_network_file_copy("src","dst",&in,&out)==0&&out.open_calls==3&&out.open_flags[1]==0x8502&&out.open_flags[2]==0x8302);
 memset(&in,0,sizeof(in));in.source=(const uint8_t *)"abc";in.source_len=3;in.fail_first_malloc=1;in.fail_fallback_malloc=1;CHECK(gpm2_network_file_copy("src","dst",&in,&out)==12&&out.malloc_sizes[0]==3&&out.malloc_sizes[1]==0x2ee0);
}

static void test_wave197_network_text_dialog_proc(void) {
 int32_t rect[4]={0,0,100,80};char text[32];uint8_t pkt[4]={0};gpm2_network_text_dialog_proc_in_t in;gpm2_network_text_dialog_proc_out_t out;memset(text,0,sizeof(text));memcpy(text,"hello",6);memset(&in,0,sizeof(in));in.main_window_6e932c=0x111;in.rect_541e70=rect;in.client_right=100;in.client_bottom=80;in.text_54e8d0=text;in.begin_paint_result=0x222;in.poll.packet_542310=pkt;in.poll.packet_capacity=sizeof(pkt);
 CHECK(gpm2_network_text_dialog_proc(0xaaaa,0x110,0,0,&in,&out)==1);CHECK(out.position_calls==1&&out.set_window_text_calls==1&&out.show_window_calls==1&&out.show_command==5);
 CHECK(gpm2_network_text_dialog_proc(0xaaaa,0x111,0x403,0,&in,&out)==1&&out.end_dialog_calls==1);
 CHECK(gpm2_network_text_dialog_proc(0xaaaa,0x111,0x404,0,&in,&out)==0&&out.end_dialog_calls==0);
 rect[0]=rect[1]=rect[2]=rect[3]=0;CHECK(gpm2_network_text_dialog_proc(0xaaaa,0xf,0,0,&in,&out)==0);CHECK(out.begin_paint_calls==1&&out.client_rect_calls==1&&rect[0]==10&&rect[1]==20&&rect[2]==80&&rect[3]==40&&out.draw_focus_calls==1&&out.draw_text_calls==1&&out.draw_text_len==5&&out.draw_text_flags==0x110&&out.end_paint_calls==1);
 CHECK(gpm2_network_text_dialog_proc(0xaaaa,0x44,0,0,&in,&out)==0&&out.receive_poll_reconstructed==1);
}

static void test_wave198_network_flood_queue_resend(void) {
 uint8_t rec[254],q[16];gpm2_network_flood_queue_resend_in_t in;gpm2_network_flood_queue_resend_out_t out;memset(rec,0,sizeof(rec));memset(q,0xaa,sizeof(q));rec[0]=3;rec[1]=1;rec[2]=2;rec[4]=7;memset(&in,0,sizeof(in));in.records_53ecd0=rec;in.record_capacity=sizeof(rec);in.queue_541ea8=q;in.queue_capacity=sizeof(q);in.flood_count_57b294=1;in.transmit_results[0]=1;
 CHECK(gpm2_network_flood_queue_resend(&in,&out)==1);CHECK(out.transmit_calls==1&&out.transmit_types[0]==7&&memcmp(q,"",3)==0&&q[3]==0&&out.flood_count_after==0&&out.diagnostic_calls==2);
 memset(&in,0,sizeof(in));in.records_53ecd0=rec;in.record_capacity=sizeof(rec);in.queue_541ea8=q;in.queue_capacity=sizeof(q);in.flood_count_57b294=2;in.transmit_results[0]=0;in.mode_byte_54e7fa=1;CHECK(gpm2_network_flood_queue_resend(&in,&out)==1);CHECK(out.transmit_calls==1&&out.memmove_calls==2&&out.flood_count_after==2&&out.keepalive_calls==1&&out.diagnostic_calls==3);
 memset(&in,0,sizeof(in));in.flood_count_57b294=0;CHECK(gpm2_network_flood_queue_resend(&in,&out)==1&&out.diagnostic_calls==0);
}

static void test_wave199_network_flood_queue_store(void) {
 uint8_t q[8]={3,9,8,7},r[254];gpm2_network_flood_queue_store_in_t in;gpm2_network_flood_queue_store_out_t out;memset(r,0,sizeof(r));memset(&in,0,sizeof(in));in.queue_541ea8=q;in.queue_capacity=sizeof(q);in.records_53ecd0=r;in.record_capacity=sizeof(r);in.queue_count_57b2fe=3;
 CHECK(gpm2_network_flood_queue_store(&in,&out)==1);CHECK(out.scan_records==0&&out.copy_to_record==1&&memcmp(r,"	",3)==0&&q[3]==0&&out.flood_count_after==1&&out.diagnostic_calls==1);
 q[4]=1;memset(&in,0,sizeof(in));in.queue_541ea8=q;in.queue_capacity=sizeof(q);in.records_53ecd0=r;in.record_capacity=sizeof(r);CHECK(gpm2_network_flood_queue_store(&in,&out)==1&&out.diagnostic_calls==0&&out.copy_to_record==0);
}

static void test_wave200_network_link_transmit_retry(void) {
 uint8_t child[0x20],inbuf[8],q[8];gpm2_network_link_transmit_retry_in_t in;gpm2_network_link_transmit_retry_out_t out;memset(child,0,sizeof(child));memset(inbuf,0,sizeof(inbuf));memset(q,0,sizeof(q));test_put_u32(child,0x18,2);inbuf[0]=0x83;q[4]=5;
 memset(&in,0,sizeof(in));in.interface_child=child;in.child_capacity=sizeof(child);in.incoming_542310=inbuf;in.incoming_capacity=sizeof(inbuf);in.queue_541eac=q;in.queue_capacity=sizeof(q);in.queue_count_57b2fe=3;in.initial_reply=0x83;in.ack_reply=0x97;in.ack_type=5;
 CHECK(gpm2_network_link_transmit_retry(5,&in,&out)==1);CHECK(out.send_calls==1&&out.ack_calls==1&&out.ack_size==3&&out.sleep_calls==2&&out.sleep_pairs[0]==1&&out.sleep_pairs[1]==2&&out.reentrancy_after==0&&out.retry_count==0&&out.flood_store_calls==0);
 memset(&in,0,sizeof(in));in.interface_child=child;in.child_capacity=sizeof(child);in.incoming_542310=inbuf;in.incoming_capacity=sizeof(inbuf);in.queue_541eac=q;in.queue_capacity=sizeof(q);in.reentrancy_71b9e4=1;CHECK(gpm2_network_link_transmit_retry(5,&in,&out)==0&&out.send_calls==0);
}

static void test_wave201_network_wait_dialog_proc(void) {
 uint8_t pkt[4]={0};gpm2_network_wait_dialog_proc_in_t in;gpm2_network_wait_dialog_proc_out_t out;memset(&in,0,sizeof(in));in.main_window_6e932c=0x111;in.instance_6f7348=0x222;in.wait_window_55d5c4=0x333;in.file_open_result=-1;in.flag_55d5cc=1;in.poll.packet_542310=pkt;in.poll.packet_capacity=sizeof(pkt);
 CHECK(gpm2_network_wait_dialog_proc(0x333,0x110,0,0,&in,&out)==1);CHECK(out.position_calls==1&&out.lparam_stored==0&&out.load_string_ids[0]==0x3e87&&out.load_string_ids[1]==0x12f9&&out.window_text_calls==2&&out.get_dlg_item_calls==1&&out.hide_item_calls==1&&out.file_open_calls==1&&out.file_close_calls==1&&out.show_window_calls==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_wait_dialog_proc(0x333,0x110,0,1,&in,&out)==1&&out.load_string_ids[0]==0x3e86);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_wait_dialog_proc(0x333,0x110,0,2,&in,&out)==1&&out.load_string_ids[0]==0x3a9f&&out.window_text_calls==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_wait_dialog_proc(0x333,0x111,2,0,&in,&out)==1&&out.close_reconstructed==1&&out.state_55dc00==1&&out.state_55d5c8==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_wait_dialog_proc(0x333,0xf,0,0,&in,&out)==0&&out.begin_paint_calls==1&&out.draw_text_calls==1&&out.draw_text_flags==0x110&&out.end_paint_calls==1);
 memset(&out,0,sizeof(out));CHECK(gpm2_network_wait_dialog_proc(0x333,0x44,0,0,&in,&out)==0&&out.receive_poll_reconstructed==1);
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

static void test_wave214_network_packet_receive(void) {
 uint8_t child[0x20],pkt[32],validation[140];gpm2_network_packet_receive_in_t in;gpm2_network_packet_receive_out_t out;memset(child,0,sizeof(child));memset(pkt,0,sizeof(pkt));memset(validation,0,sizeof(validation));test_put_u32(child,0x18,8);pkt[0]=8;pkt[1]=1;pkt[2]=2;pkt[3]=4;pkt[4]=5;pkt[5]=9;pkt[6]=8;pkt[7]=7;
 memset(&in,0,sizeof(in));in.interface_child=child;in.child_capacity=sizeof(child);in.packet_542310=pkt;in.packet_capacity=sizeof(pkt);in.validation_53e890=validation;in.validation_capacity=sizeof(validation);in.checksum_result=0x102;in.serial_read_result=1;
 CHECK(gpm2_network_packet_receive(&in,&out)==1);CHECK(out.hello_calls==1&&out.header_read_calls==1&&out.payload_read_calls==1&&out.payload_length==3&&out.ack_calls==1&&out.ack_bytes[0]==0x97&&out.ack_bytes[1]==5&&out.dispatch_type==5&&out.callback_calls==1&&out.callback_len==2);
 memset(&in,0,sizeof(in));in.interface_child=child;in.child_capacity=sizeof(child);in.packet_542310=pkt;in.packet_capacity=sizeof(pkt);in.validation_53e890=validation;in.validation_capacity=sizeof(validation);in.checksum_result=0x999;in.serial_read_result=1;CHECK(gpm2_network_packet_receive(&in,&out)==1);CHECK(out.ack_bytes[0]==0xa1&&out.checksum_mismatch==1&&out.callback_calls==0);
 memset(&in,0,sizeof(in));in.interface_child=child;in.child_capacity=sizeof(child);test_put_u32(child,0x18,0);CHECK(gpm2_network_packet_receive(&in,&out)==1&&out.ack_calls==0&&out.dispatch_type==0);
}

static void test_wave215_network_data_send_wrapper(void) {
 uint8_t payload[4]={1,2,3,4},buf[8]={0};gpm2_network_data_send_in_t in;gpm2_network_data_send_out_t out;memset(&in,0,sizeof(in));in.mode_57b2ee=0x63;in.channel=0x42;in.payload=payload;in.size=4;in.reliable=1;in.copy_buffer_57b4a0=buf;in.copy_buffer_capacity=sizeof(buf);
 CHECK(gpm2_network_data_send(&in,&out)==1);CHECK(buf[0]==0x42&&memcmp(buf+1,payload,4)==0&&out.copy_size==4&&out.queue_calls==1&&out.queue_type==6&&out.queue_size==5&&out.network_send_calls==0);
 memset(&in,0,sizeof(in));in.mode_57b2ee=0x63;in.channel=0x42;in.payload=payload;in.size=4;in.reliable=0;in.copy_buffer_57b4a0=buf;in.copy_buffer_capacity=sizeof(buf);CHECK(gpm2_network_data_send(&in,&out)==1&&out.queue_type==5);
 memset(&in,0,sizeof(in));in.mode_57b2ee=7;in.channel=0x42;in.payload=payload;in.size=4;in.copy_buffer_57b4a0=buf;in.copy_buffer_capacity=sizeof(buf);CHECK(gpm2_network_data_send(&in,&out)==1);CHECK(out.queue_calls==0&&out.network_send_calls==1&&out.network_type==0x42&&out.network_message_type==0xfe&&out.network_size==4);
}

static void test_wave216_network_join_helpers(void) {
 gpm2_network_divide10_in_t di;gpm2_network_divide10_out_t dout;gpm2_network_join_complete_in_t in;gpm2_network_join_complete_out_t out;di.first=-25;di.second=25;CHECK(gpm2_network_divide10(&di,&dout)==1&&dout.value_57b3c8==-2&&dout.value_55dbcc==2);
 memset(&in,0,sizeof(in));in.parent_57b2c0=0x111;in.interface_ptr_57b2ca=0x222;in.serial_context_71b9a4=0x333;in.join_arg_71b9a0=0x444;CHECK(gpm2_network_join_complete(&in,&out)==1);CHECK(out.slots_reset_calls==1&&out.dialog_create_calls==1&&out.dialog_template==0x6d&&out.dialog_proc==0x507650&&out.dialog_parent==0x111&&out.join_calls==1&&out.join_args[0]==0x222&&out.join_args[2]==0x444);CHECK(out.window_destroy_calls==1&&out.callback_calls==1&&out.helper450a70_calls==1&&out.state_690a00==0x10&&out.state_6973c0==3&&out.busy_byte_initial==1&&out.busy_byte_final==0&&out.stage_dword_initial==1&&out.stage_dword_final==0);
}

static void test_wave217_network_file_send(void) {
 uint8_t file[300],packet[260];gpm2_network_file_send_in_t in;gpm2_network_file_send_out_t out;int i;for(i=0;i<300;i++)file[i]=(uint8_t)i;memset(packet,0,sizeof(packet));memset(&in,0,sizeof(in));in.target=7;in.path="x";in.file_bytes=file;in.file_capacity=sizeof(file);in.file_size_54e7f6=300;in.mode_54e7f2=2;in.read_chunk_limit=128;in.packet_542310=packet;in.packet_capacity=sizeof(packet);
 CHECK(gpm2_network_file_send(&in,&out)==1);CHECK(out.create_calls==1&&out.handshake_type==0x63&&out.wait_2000_calls==1&&out.packet_send_calls==1&&out.packet_type==0x17&&out.packet_sizes[0]==303&&out.final_marker==0&&out.sleep20_calls==1&&out.close_calls==1&&out.free_calls==1);
 memset(&in,0,sizeof(in));in.target=7;in.path="x";in.file_size_54e7f6=300;in.allocation_failure=1;CHECK(gpm2_network_file_send(&in,&out)==1&&out.create_calls==1&&out.handshake_type==0&&out.packet_send_calls==0&&out.close_calls==1);
}

static void test_wave218_network_table_send(void) {
 uint8_t table[24],copy[24],zeros[4*24];gpm2_network_table_send_in_t in;gpm2_network_table_send_out_t out;int i;for(i=0;i<24;i++)table[i]=(uint8_t)(i+1);memset(copy,0,sizeof(copy));memset(zeros,0xff,sizeof(zeros));memset(&in,0,sizeof(in));in.first=0x11;in.second=0x20;in.table=table;in.mode=0;in.copy_55d530=copy;in.copy_capacity=sizeof(copy);in.zero_slots_55d564=zeros;in.zero_slots_capacity=sizeof(zeros);
 CHECK(gpm2_network_table_send(&in,&out)==1);CHECK(memcmp(copy,table,24)==0&&zeros[0]==0&&zeros[24]==0&&zeros[48]==0&&zeros[72]==0&&out.send_calls==1&&out.send_type==7&&out.send_second==1&&out.send_first==0x11&&out.send_flags==0x20&&out.send_size==0x84&&out.mode_55d5b0==0);
 memset(&in,0,sizeof(in));in.first=0x11;in.second=0x20;in.table=table;in.mode=9;in.copy_55d530=copy;in.copy_capacity=sizeof(copy);in.zero_slots_55d564=zeros;in.zero_slots_capacity=sizeof(zeros);CHECK(gpm2_network_table_send(&in,&out)==1&&out.send_type==3&&out.send_flags==0x22&&out.mode_55d5b0==9);
 memset(&in,0,sizeof(in));in.first=0x11;in.second=0x20;in.table=table;in.copy_55d530=copy;in.copy_capacity=sizeof(copy);in.zero_slots_55d564=zeros;in.zero_slots_capacity=sizeof(zeros);CHECK(gpm2_network_table_send_wrapper(&in,&out)==1&&out.send_type==7&&out.mode_55d5b0==0);
}

static void test_wave219_network_wait_and_shutdown(void) {
 gpm2_network_wait_cursor_in_t wi;gpm2_network_wait_cursor_out_t wo;gpm2_network_shutdown_if_zero_in_t si;gpm2_network_shutdown_if_zero_out_t so;memset(&wi,0,sizeof(wi));wi.mode_57b2ee=0x63;wi.delay=2000;wi.cursor_result=0x123456;CHECK(gpm2_network_wait_cursor(&wi,&wo)==1);CHECK(wo.cursor_calls==2&&wo.cursor_values[0]==0x7f02&&wo.cursor_values[1]==0x3456&&wo.delay_calls==1&&wo.delay==2000&&wo.flag_set==1&&wo.flag_clear==1);
 memset(&wi,0,sizeof(wi));wi.mode_57b2ee=7;wi.delay=2000;CHECK(gpm2_network_wait_cursor(&wi,&wo)==1&&wo.cursor_calls==0&&wo.delay_calls==0);
 memset(&si,0,sizeof(si));si.argument=0;CHECK(gpm2_network_shutdown_if_zero(&si,&so)==1&&so.network_close_calls==1&&so.helper504ca0_calls==1&&so.helper43b8a0_calls==1);
 memset(&si,0,sizeof(si));si.argument=1;CHECK(gpm2_network_shutdown_if_zero(&si,&so)==1&&so.network_close_calls==0&&so.helper504ca0_calls==0&&so.helper43b8a0_calls==0);
}

static void test_wave220_network_session_small_helpers(void) {
 uint8_t slots[250];gpm2_network_small_in_t in;gpm2_network_small_out_t out;memset(slots,0,sizeof(slots));test_put_u32(slots,0,1);test_put_u32(slots,50,1);test_put_u32(slots,100,2);memset(&in,0,sizeof(in));in.mode_57b2ee=1;in.own_player_57b2e6=0;in.word_6dc7e0=(uint16_t)-7;in.scan_slots=slots;in.scan_capacity=sizeof(slots);in.window_57b2c0=0x111;in.window_6e932c=0x222;in.interface_57b2ca=0x333;in.value_57b2c4=0x444;in.argument=0x99;
 CHECK(gpm2_network_host_start(&in,&out)==1&&out.state_589fd0==1&&out.arg_589fc0==0x99&&out.table_send_calls==1&&out.table_type==0xfe&&out.table_flags==0);
 CHECK(gpm2_network_host_tick(&in,&out)==1&&out.callback_calls==1&&out.call504130==0);in.own_player_57b2e6=1;CHECK(gpm2_network_host_tick(&in,&out)==1&&out.callback_calls==0&&out.call504130==1);
 CHECK(gpm2_network_host_command(&in,&out)==1&&out.big504160_calls==1&&out.big_args[0]==0xfc&&out.big_args[1]==-7&&out.big_args[2]==0x4f);
 memset(&in,0,sizeof(in));in.mode_57b2ee=1;CHECK(gpm2_network_status_send(&in,&out)==1&&out.flag_6b3d28==1&&out.network_send_calls==1&&out.network_type==0x50&&out.network_size==4);
 memset(&in,0,sizeof(in));in.scan_slots=slots;in.scan_capacity=sizeof(slots);CHECK(gpm2_network_slot_scan(&in,&out)==2);CHECK(gpm2_network_slot_scan_wrapper(&in,&out)==2);test_put_u32(slots,100,1);test_put_u32(slots,150,1);test_put_u32(slots,200,1);CHECK(gpm2_network_slot_scan(&in,&out)==-1);
 memset(&in,0,sizeof(in));in.mode_57b2ee=1;CHECK(gpm2_network_session_leave(&in,&out)==1&&out.helper5066c0==1&&out.network_type==0x12&&out.state_71b944==0);
 memset(&in,0,sizeof(in));in.mode_57b2ee=2;in.own_player_57b2e6=1;in.window_57b2c0=0x111;in.window_6e932c=0x222;CHECK(gpm2_network_session_shutdown(&in,&out)==1&&out.helper5066c0==1&&out.window_messages[0]==0x11&&out.window_messages[1]==1&&out.window_messages[2]==0x1e&&out.mode_final==0);
 memset(&in,0,sizeof(in));in.interface_57b2ca=0x333;in.value_57b2c4=0x444;CHECK(gpm2_network_session_close_full(&in,&out)==1&&out.helper503f90==1&&out.session_leave_calls==1&&out.helper505000==1&&out.free_value==0x333);
 CHECK(gpm2_network_worker_close_call(&in,&out)==1&&out.close_args[0]==0x444&&out.close_args[1]==0x71b9b0);in.dword_57b2d2=9;CHECK(gpm2_network_dword57b2d2_nonzero(&in,&out)==1);in.dword_57b2d2=0;CHECK(gpm2_network_dword57b2d2_nonzero(&in,&out)==0);in.own_player_57b2e6=77;CHECK(gpm2_network_own_player_local(&in,&out)==1&&out.callback_calls==77);
}

static void test_wave221_network_window_helpers(void) {
 uint8_t a[20],b[24];gpm2_network_window_in_t in;gpm2_network_window_out_t out;memset(a,0,sizeof(a));memset(b,0,sizeof(b));test_put_u32(a,6,11);test_put_u32(a,10,22);test_put_u32(b,0,33);test_put_u32(b,16,44);memset(&in,0,sizeof(in));in.record_a=a;in.record_b=b;in.text="title";in.parent_57b2c4=0x111;in.class_57b2ce=0x222;in.instance_57b2da=0x333;
 CHECK(gpm2_network_position_locals(&in,&out)==1&&out.local_a10==22&&out.local_a6==11&&out.local_b0==33&&out.local_b16==44);
 CHECK(gpm2_network_status_window_open(&in,&out)==(int32_t)out.created_handle);CHECK(out.copy_calls==1&&out.create_window_calls==1&&out.create_width==0x190&&out.create_height==0x64&&out.show_calls==1&&out.show_command==5&&out.update_calls==1&&out.setpos_calls==1&&out.setpos_insert_after==(uint32_t)-1);
 memset(&in,0,sizeof(in));in.existing_57b3d0=0x777;in.text="new";CHECK(gpm2_network_status_window_open(&in,&out)==0x777&&out.create_window_calls==0&&out.reposition_calls==1&&out.set_text_calls==1);
 memset(&in,0,sizeof(in));in.parent_57b2c4=0x111;in.class_57b2ce=0x222;in.instance_57b2da=0x333;CHECK(gpm2_network_main_window_create(&in,&out)==(int32_t)out.created_handle);CHECK(out.create_window_calls==1&&out.create_x==10&&out.create_y==10&&out.create_width==300&&out.create_height==200&&out.getdc_calls==1&&out.control_create_calls==2&&out.load_string_calls==1&&out.show_command==5&&out.helper539b7c_args[0]==0x333&&out.helper539b7c_args[1]==1);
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

static void test_wave248_tiny_wrappers(void){CHECK(gpm2_helper40bd30_arg(0x47)==0x47);CHECK(gpm2_helper40bd30_arg(0x4e)==0x4e);CHECK(gpm2_helper40bd30_arg(0x4f)==0x4f);CHECK(gpm2_kill_timer1f(9)==9);CHECK(gpm2_call_chain4ef290()==2);CHECK(gpm2_call4eec70_entry()==1);}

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
    test_wave104_mode_activate();
    test_wave103_mode_refresh();
    test_wave102_horizontal_line_strip();
    test_wave105_border_draw();
    test_wave106_driver_name_lookup();
    test_wave107_record_show_window();
    test_wave108_command_media_callback();
    test_wave109_weather_status_draw();
    test_wave110_media_play_open();
    test_wave111_command_processor();
    test_wave112_media_callback_processor_integration();
    test_wave112_zero_event_processor_integration();
    test_wave113_speech_number_fragments();
    test_wave114_literal_speech_fragments();
    test_wave115_adjusted_speech_fragments();
    test_wave116_ceuro_speech_fragment();
    test_wave117_parted_speech_fragments();
    test_wave118_speech_pause();
    test_wave119_selector_speech_fragments();
    test_wave120_two_part_speech_fragments();
    test_wave121_race_speech_fragment();
    test_wave122_speech_status_window_text();
    test_wave123_remaining_speech_fragments();
    test_wave124_commentary_dispatch();
    test_wave125_command_processor_commentary_integration();
    test_wave126_speech_path_build();
    test_wave127_speech_wave_append();
    test_wave128_speech_wave_build();
    test_wave129_restart_speech_sound();
    test_wave130_commentary_restart_integration();
    test_wave131_network_player_slots_reset();
    test_wave132_network_callbacks_and_diagnostic();
    test_wave133_directplay_send_retry();
    test_wave134_network_dialog_end();
    test_wave135_network_slot_global_free();
    test_wave136_network_window_position();
    test_wave137_network_self_message();
    test_wave138_network_send();
    test_wave139_commentary_network_send_integration();
    test_wave140_network_interface_status_read();
    test_wave141_network_status_forward();
    test_wave142_network_session_reset();
    test_wave143_network_session_close();
    test_wave144_network_worker_close();
    test_wave145_ui_cursor_override();
    test_wave146_windows_version_supported();
    test_wave147_network_hidden_window_create();
    test_wave148_compiled_out_network_table_helpers();
    test_wave149_network_state_flag_helpers();
    test_wave150_network_message_worker_close();
    test_wave151_network_system_message_send();
    test_wave152_network_message_worker_shutdown();
    test_wave153_network_message_worker_start();
    test_wave154_network_constant_one();
    test_wave155_network_modal_helpers();
    test_wave156_network_player_table_ops();
    test_wave157_network_queue_message_send();
    test_wave158_network_session_probe_and_ui_close();
    test_wave159_network_session_open_gate();
    test_wave160_network_session_create();
    test_wave161_network_session_open_integration();
    test_wave162_network_mode99_wait_window();
    test_wave163_network_timer_callback_chain();
    test_wave164_network_dialog_open();
    test_wave165_network_dialog_proc();
    test_wave166_network_timeout_tick();
    test_wave167_network_reset();
    test_wave168_network_reset_cleanup();
    test_wave169_network_reset_cleanup_integration();
    test_wave170_network_message_worker_refresh();
    test_wave171_network_message_worker_callback();
    test_wave172_network_small_helpers();
    test_wave173_network_triple_dword_send();
    test_wave174_network_session_worker_callback();
    test_wave175_network_session_connect_start();
    test_wave176_network_shutdown_message();
    test_wave177_network_flood_queue_prune();
    test_wave178_network_flood_queue_refresh();
    test_wave179_network_diagnostic_message();
    test_wave180_network_queue_bytes_append();
    test_wave181_network_baton_result();
    test_wave182_network_timeout_monitor();
    test_wave183_network_shutdown_and_cleanup_helpers();
    test_wave184_network_message_route();
    test_wave185_network_type_range_check();
    test_wave186_network_join_reset();
    test_wave187_network_packet_forward();
    test_wave188_network_timeout_text_callback();
    test_wave189_network_inbound_gate();
    test_wave190_network_dialog_open_once();
    test_wave191_network_helper_44c2b0_forward();
    test_wave192_network_queue_command_send();
    test_wave193_network_progress_bar_update();
    test_wave194_network_player_status_broadcast();
    test_wave195_network_receive_poll();
    test_wave196_network_file_copy();
    test_wave197_network_text_dialog_proc();
    test_wave198_network_flood_queue_resend();
    test_wave199_network_flood_queue_store();
    test_wave200_network_link_transmit_retry();
    test_wave201_network_wait_dialog_proc();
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
    test_wave214_network_packet_receive();
    test_wave215_network_data_send_wrapper();
    test_wave216_network_join_helpers();
    test_wave217_network_file_send();
    test_wave218_network_table_send();
    test_wave219_network_wait_and_shutdown();
    test_wave220_network_session_small_helpers();
    test_wave221_network_window_helpers();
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
    test_wave248_tiny_wrappers();
    test_wave249_tiny_wrappers();
    test_wave250_ui_small_helpers();
    test_wave251_ui_control_helpers();
    test_wave252_ui_timer_helpers();
    test_wave253_ui_misc_helpers();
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
    if (failures != 0) {
        printf("%d_failures\n", failures);
        return 1;
    }
    printf("ok\n");
    return 0;
}

