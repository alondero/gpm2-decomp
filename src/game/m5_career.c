#define _CRT_SECURE_NO_WARNINGS
#include "m5_career.h"

#include <stdio.h>
#include <string.h>

static const uint32_t gpm2_sponsor_exposure_table[5] = { 750u, 500u, 350u, 175u, 0u };
static const uint32_t gpm2_sponsor_zone_rate[5] = { 45u, 25u, 15u, 10u, 5u };
static const uint32_t gpm2_sponsor_zone_tier[22] = {
    0u, 0u, 1u, 1u, 0u, 1u, 1u, 4u, 4u, 4u, 4u,
    4u, 4u, 3u, 3u, 3u, 3u, 3u, 3u, 2u, 1u, 1u
};

static int32_t gpm2_sponsor_category_index(int16_t category)
{
    int32_t index = category;
    if (index < 0) {
        index = 0;
    }
    if (index > 4) {
        index = 4;
    }
    return index;
}

uint32_t gpm2_sponsor_zone_value(const gpm2_sponsor_negotiation_ctx_t *ctx, int32_t sponsor_index, int32_t zone)
{
    uint32_t base;
    uint32_t relationship_percent;
    uint32_t total;
    uint32_t exposure;
    int32_t category;

    if (ctx == 0 || sponsor_index < 0 || sponsor_index >= 22 || zone < 0 || zone >= 22) {
        return 0u;
    }

    category = gpm2_sponsor_category_index(ctx->category);
    base = ((uint32_t)ctx->initial_budget * gpm2_sponsor_zone_rate[gpm2_sponsor_zone_tier[zone]]) / 100u;
    if (ctx->remaining_budget < base) {
        base = 0u;
    }

    exposure = gpm2_sponsor_exposure_table[category];
    if (exposure == 0u) {
        relationship_percent = 100u;
    } else {
        relationship_percent = ((uint32_t)ctx->relationship * 100u) / exposure;
        if (relationship_percent >= 100u) {
            relationship_percent = 100u;
        }
    }
    if (ctx->game_mode == 3 && relationship_percent < 10u) {
        relationship_percent = 10u;
    }

    total = (base * relationship_percent) / 100u;
    total += (uint32_t)(sponsor_index / 10) * 1000u;
    total = (total / 1000u) * 1000u;

    if (ctx->remaining_budget < total) {
        total = ctx->remaining_budget;
    }
    return total;
}

int32_t gpm2_sponsor_available(const gpm2_sponsor_negotiation_ctx_t *ctx, int32_t team, int32_t sponsor_index)
{
    int32_t same_count;
    int32_t slot;
    int32_t category;
    uint32_t threshold;
    int32_t position_limit;

    if (ctx == 0 || sponsor_index < 0 || sponsor_index >= 22) {
        return 0;
    }

    if (ctx->contracted_team < 14) {
        if (ctx->contracted_team_status != 1 && ctx->contracted_team != team) {
            return 0;
        }
    }

    if (ctx->game_mode == 3) {
        return 1;
    }

    same_count = 0;
    for (slot = 0; slot < 22; ++slot) {
        if (ctx->team_slots[slot] == (uint8_t)sponsor_index) {
            ++same_count;
        }
    }
    if (same_count >= 5) {
        return 0;
    }

    category = gpm2_sponsor_category_index(ctx->category);
    if (category != 4) {
        position_limit = 14 - (4 - category) * 2;
        if (!(position_limit > (int32_t)ctx->team_position)) {
            return 0;
        }
    }

    threshold = gpm2_sponsor_exposure_table[category];
    if ((uint32_t)ctx->relationship <= threshold / 2u) {
        return 0;
    }

    if (ctx->remaining_budget <= 1000u) {
        return 0;
    }
    return gpm2_sponsor_zone_value(ctx, sponsor_index, 7) != 0u;
}

gpm2_sponsor_offer_term_t gpm2_make_sponsor_offer_term(const gpm2_sponsor_negotiation_ctx_t *ctx, uint32_t zone_value)
{
    gpm2_sponsor_offer_term_t term;
    int32_t percent;
    int32_t length;
    int32_t category;
    uint32_t exposure;

    term.length = 0;
    term.total = 0;
    term.valid = 0;
    if (ctx == 0) {
        return term;
    }

    category = gpm2_sponsor_category_index(ctx->category);
    exposure = gpm2_sponsor_exposure_table[category];
    if (exposure == 0u) {
        return term;
    }

    percent = (int32_t)(((uint32_t)ctx->relationship * 16u) / exposure);
    if (percent < 4) {
        percent = 4;
    } else if (percent > 16) {
        percent = 16;
    }
    percent = (percent >> 1) << 1;
    length = 20 - percent;

    term.length = (uint8_t)length;
    term.total = (zone_value * (uint32_t)length) >> 4;
    term.valid = (term.total >> 4) > 1000u;
    return term;
}

int32_t gpm2_evaluate_sponsor_offer(const gpm2_sponsor_negotiation_ctx_t *ctx, int32_t team, int32_t sponsor_index, int32_t zone, int32_t money, int32_t races, uint8_t *attempt_count)
{
    uint32_t zone_value;
    int32_t per_race;

    if (attempt_count != 0) {
        *attempt_count = (uint8_t)(*attempt_count + 1u);
    }
    if (ctx == 0 || races == 0) {
        return 0;
    }

    zone_value = gpm2_sponsor_zone_value(ctx, sponsor_index, zone);
    if (!gpm2_sponsor_available(ctx, team, sponsor_index)) {
        return 0;
    }

    per_race = money / races;
    return per_race <= (int32_t)(zone_value >> 4);
}

int32_t gpm2_evaluate_driver_offer(const gpm2_driver_offer_ctx_t *ctx, uint8_t *attempts) {
    int32_t base_pct;
    int32_t pre_nat_pct;
    int32_t diff;
    if (ctx->avail_ok == 0 || ctx->max_length == 0 || ctx->length > ctx->max_length) {
        return 0x4b;
    }
    if (*attempts >= 5u) {
        if (ctx->current_team == ctx->offer_team && ctx->current_remaining == 0u) {
            return 0x47;
        }
        return -1;
    }
    *attempts = (uint8_t)(*attempts + 1u);
    if (ctx->pay_flag != 0u) {
        return (ctx->backing * 11) / 10 < ctx->offered_salary ? 0x12 : 0;
    }
    if (ctx->length >= 0x31) {
        return 0x10;
    }
    if (ctx->current_team == ctx->offer_team) {
        if (ctx->current_salary < ctx->offered_salary) {
            int32_t drop = (int32_t)ctx->curr_pos - (int32_t)ctx->prev_pos + 1;
            if (drop < 1 || ((drop * 5 + 100) * ctx->current_salary) / 100 <= ctx->offered_salary) {
                if (ctx->length < (int32_t)ctx->current_remaining) {
                    return 0xd;
                }
                if ((int32_t)ctx->current_remaining < ctx->length &&
                    ctx->offered_salary < ctx->current_salary + (ctx->current_salary * 5) / 100 +
                        ((ctx->length >> 4) * ctx->current_salary * 5) / 100) {
                    return 9;
                }
                if (ctx->param5 < ctx->min_salary) {
                    return 6;
                }
                if (ctx->param6 < ctx->min_bonus) {
                    return 6;
                }
                return 0;
            }
            return 2;
        }
        if (ctx->offered_salary < ctx->current_salary) {
            if (ctx->current_salary <= (ctx->offered_salary * 100) / 0x5a) {
                return 9;
            }
            if (ctx->current_salary <= (ctx->offered_salary * 100) / 0x4b) {
                return 10;
            }
            if (ctx->morale < 2u) {
                return 0xb;
            }
            return 1;
        }
        return 0xe;
    }
    if (ctx->offered_salary < (((5 - (int32_t)ctx->character) * -5 + 0x78) * ctx->current_salary) / 100) {
        return 1;
    }
    if (ctx->offered_salary < (((5 - (int32_t)ctx->ambition) * -2 + 0x6e) * ctx->current_salary) / 100) {
        return 1;
    }
    if (ctx->length < 0x10 && ctx->min_length > 0x10u) {
        return 5;
    }
    switch (ctx->morale) {
    case 0:
        base_pct = 0x32;
        break;
    case 1:
        base_pct = 100;
        break;
    case 2:
        base_pct = 0x69;
        break;
    case 3:
        base_pct = 0x6e;
        break;
    case 4:
        base_pct = 0x7d;
        break;
    default:
        base_pct = 0;
        break;
    }
    if (ctx->seat == 2u) {
        base_pct -= 5;
    }
    if (ctx->curr_pos < ctx->offer_pos) {
        diff = (int32_t)ctx->offer_pos - (int32_t)ctx->curr_pos;
        base_pct += diff * 10;
        if (7 - (int32_t)ctx->ambition <= diff) {
            return 0x11;
        }
    }
    pre_nat_pct = base_pct < 1 ? 0 : base_pct;
    if (ctx->offer_team_nat == ctx->nationality) {
        base_pct -= 5;
    }
    if (ctx->offer_engine_mfr == ctx->nationality) {
        base_pct -= 5;
    }
    if (base_pct < 1) {
        base_pct = 0;
    }
    if (ctx->offered_salary < (ctx->current_salary * base_pct) / 100 && ctx->morale > 2u) {
        return 9;
    }
    if (ctx->offered_salary < (ctx->current_salary * pre_nat_pct) / 100) {
        return 3;
    }
    if (ctx->morale < 3u || ctx->length > 0xf) {
        if (ctx->curr_pos < 3u && ctx->param5 < ctx->min_salary && ctx->param6 < ctx->min_bonus) {
            return 6;
        }
        if (ctx->current_team < 0xdu && (ctx->curr_team_status == 1u || ctx->curr_team_status == 0u) &&
            ctx->seat < 2u && ctx->seat_role == 2) {
            return 7;
        }
        if (ctx->seat_role == 1 && ctx->seat == 0u && ctx->curr_pos < ctx->offer_pos) {
            return 8;
        }
        if (ctx->offer_rejections < 6u) {
            return 0;
        }
        return 0xf;
    }
    if (ctx->curr_pos < ctx->offer_pos && ctx->length < 0x1f) {
        return 0xd;
    }
    return 0xc;
}

/* FUN_00423180 (VA 0x00423180): staff contract offer evaluation.
 * Self-contained arithmetic reconstruction; per-team bytes and finance
 * globals are passed in through the context. Return codes match the
 * original: 0 accept, 1 counter-offer, 2..0xe rejection reasons,
 * 0x47/-1 the negotiation-exhausted special cases. */
int32_t gpm2_evaluate_staff_offer(const gpm2_staff_offer_ctx_t *ctx, uint8_t *attempts) {
    int32_t percent;
    int32_t diff;
    int32_t counter;
    if (*attempts >= 3u) {
        if (ctx->offer_team == ctx->current_team && ctx->flag8 == 0) {
            return 0x47;
        }
        return -1;
    }
    *attempts = (uint8_t)(*attempts + 1u);
    if (ctx->length > 5) {
        return 0xe;
    }
    if (ctx->offer_team == ctx->current_team) {
        /* Renegotiation with an already-employed staff member. */
        int32_t threshold;
        int32_t drop;
        if (ctx->current_salary >= ctx->offered_salary) {
            return 7;
        }
        threshold = ctx->fin_b0 >> 2;
        threshold = (ctx->quality_a_staff >> 2) * threshold;
        /* original: round-toward-zero signed division by 32 via and/add/sar */
        threshold = threshold / 32;
        threshold += ctx->fin_a8;
        if (ctx->offered_salary < threshold) {
            return 7;
        }
        drop = ctx->quality_a_staff - ctx->quality_b_staff + 1;
        if (drop > 0) {
            counter = ((drop * 5 + 100) * ctx->current_salary) / 100;
            if (counter > ctx->offered_salary) {
                return 1;
            }
        }
        return 0;
    }
    if (ctx->current_salary > ctx->offered_salary) {
        /* Lowball poaching attempt. */
        if ((ctx->offered_salary * 100) / 0x5a >= ctx->current_salary) {
            return 7;
        }
        if ((ctx->offered_salary * 100) / 0x4b >= ctx->current_salary) {
            return 8;
        }
        if (ctx->rounds < 2) {
            return 9;
        }
        return 1;
    }
    if (ctx->offer_team == ctx->current_team) {
        /* unreachable in practice (the branch above returns first) but present
         * in the original control flow */
        if (ctx->length < 1) {
            return 0xa;
        }
        if (ctx->param6 < ctx->min_param1 || ctx->param7 < ctx->min_param2) {
            return 5;
        }
    }
    if (ctx->length < 1) {
        return 2;
    }
    switch (ctx->rounds) {
    case 0:
        percent = 0x32;
        break;
    case 1:
        percent = 0x64;
        break;
    case 2:
        percent = 0x66;
        break;
    case 3:
        percent = 0x69;
        break;
    case 4:
        percent = 0x6e;
        break;
    default:
        /* original reads an uninitialized stack slot here; documented unknown */
        percent = 0;
        break;
    }
    if (ctx->offer_team == 0xd) {
        percent = ctx->personality * 20 + 20;
    }
    diff = ctx->quality_a_staff - ctx->quality_a_offer;
    percent += diff * 10;
    if (percent <= 1) {
        percent = 1;
    }
    counter = (ctx->current_salary * percent) / 100;
    if (counter >= ctx->offered_salary) {
        if (ctx->rounds >= 2) {
            return 8;
        }
        if (ctx->rounds > 1) {
            /* dead code in the original (rounds < 2 implies rounds <= 1);
             * it compared FUN_0041de80(staff_type, current_team) against
             * FUN_0041de80(staff_type, offer_team) and returned 6 when the
             * current team quality was not lower */
            return 6;
        }
    }
    diff = ctx->quality_a_offer - ctx->quality_a_staff;
    if (diff > 5) {
        return 4;
    }
    if (ctx->rounds > 2) {
        int32_t min_length = 2;
        if (ctx->quality_a_staff < ctx->quality_a_offer) {
            min_length = 3;
        }
        if (ctx->length < min_length) {
            return 3;
        }
    }
    if (ctx->quality_a_staff < 3) {
        if (ctx->staff_type == 7) {
            if (ctx->param6 <= 9) {
                uint32_t scaled = ((uint32_t)ctx->team_invested * (uint32_t)ctx->param6) / 100u;
                if (scaled < (uint32_t)((ctx->fin_b8 * 75) / 100)) {
                    return 5;
                }
            }
        } else {
            if ((ctx->fin_b8 * 75) / 100 > ctx->param6) {
                return 5;
            }
            if ((ctx->fin_d0 * 75) / 100 > ctx->param7) {
                return 5;
            }
        }
    }
    if (ctx->staff_type != 7) {
        if (ctx->param6 < ctx->min_param1 || ctx->param7 < ctx->min_param2) {
            return 5;
        }
    }
    if (ctx->player_team_byte2 > 5) {
        return 0xc;
    }
    if (ctx->age >= 0x41) {
        return 0xd;
    }
    return 0;
}

static int32_t gpm2_rand_below(gpm2_rng_t *rng, int32_t n) {
    return (gpm2_msvc_rand(rng) * n) / 0x7fff;
}

int32_t gpm2_season_end_driver_step(gpm2_driver_t *d, gpm2_driver_t *seat1_teammate, gpm2_rng_t *rng) {
    if (gpm2_rand_below(rng, 4) == 0 && d->attr[GPM2_ATTR_STAMINA] < 4) {
        d->attr[GPM2_ATTR_STAMINA] = (int8_t)(d->attr[GPM2_ATTR_STAMINA] + 1);
    }
    if (d->season_points != 0u && d->attr[GPM2_ATTR_QUICKNESS] < 4) {
        d->attr[GPM2_ATTR_QUICKNESS] = (int8_t)(d->attr[GPM2_ATTR_QUICKNESS] + 1);
    }
    if (d->seat == 0u && seat1_teammate != NULL) {
        if (seat1_teammate->attr[GPM2_ATTR_QUICKNESS] < d->attr[GPM2_ATTR_QUICKNESS] &&
            seat1_teammate->attr[GPM2_ATTR_QUICKNESS] < 4) {
            seat1_teammate->attr[GPM2_ATTR_QUICKNESS] =
                (int8_t)(seat1_teammate->attr[GPM2_ATTR_QUICKNESS] + 1);
        }
    }
    if (d->season_races > 0xcu) {
        if (d->attr[GPM2_ATTR_EXPERIENCE] < 4) {
            d->attr[GPM2_ATTR_EXPERIENCE] = (int8_t)(d->attr[GPM2_ATTR_EXPERIENCE] + 1);
        } else {
            int32_t tries = 0;
            int32_t done = 0;
            do {
                int32_t idx = gpm2_rand_below(rng, 0xc);
                if (d->attr[idx] < 4) {
                    d->attr[idx] = (int8_t)(d->attr[idx] + 1);
                    done = 1;
                } else {
                    tries += 1;
                    if (tries > 0x13) {
                        done = 1;
                    }
                }
            } while (done == 0);
        }
    }
    if ((int32_t)d->attr[GPM2_ATTR_QUICKNESS] * 2 + 0x1e < (int32_t)d->age) {
        int32_t retired = 0;
        if (d->attr[GPM2_ATTR_QUICKNESS] < 1) {
            retired = 1;
        } else {
            d->attr[GPM2_ATTR_QUICKNESS] = (int8_t)(d->attr[GPM2_ATTR_QUICKNESS] - 1);
        }
        if (d->attr[GPM2_ATTR_RELIABILITY] > 0) {
            d->attr[GPM2_ATTR_RELIABILITY] = (int8_t)(d->attr[GPM2_ATTR_RELIABILITY] - 1);
        }
        if (d->attr[GPM2_ATTR_WET_WEATHER] > 0) {
            d->attr[GPM2_ATTR_WET_WEATHER] = (int8_t)(d->attr[GPM2_ATTR_WET_WEATHER] - 1);
        }
        if (d->attr[GPM2_ATTR_LUCK] > 0) {
            d->attr[GPM2_ATTR_LUCK] = (int8_t)(d->attr[GPM2_ATTR_LUCK] - 1);
        }
        if (d->attr[GPM2_ATTR_STAMINA] > 0) {
            d->attr[GPM2_ATTR_STAMINA] = (int8_t)(d->attr[GPM2_ATTR_STAMINA] - 1);
        }
        d->field60 = d->field38;
        d->field37 = 0;
        d->field38 = 0;
        d->field62 = d->season_points;
        d->season_points = 0;
        d->age = (uint8_t)(d->age + 1u);
        d->field53 = 0;
        return retired;
    }
    d->field60 = d->field38;
    d->field37 = 0;
    d->field38 = 0;
    d->field62 = d->season_points;
    d->season_points = 0;
    d->age = (uint8_t)(d->age + 1u);
    d->field53 = 0;
    return 0;
}

void gpm2_season_end_team_status_check(uint8_t *status, uint32_t balance, uint8_t season, uint8_t special_flag) {
    if (*status == 1u && (balance == 0u || season == 0xau || (season == 2u && special_flag != 0u))) {
        *status = 5u;
    }
}

void gpm2_season_end_leadership_mentoring(int8_t leader_attr, gpm2_driver_t *seat1, gpm2_driver_t *seat2, gpm2_rng_t *rng) {
    gpm2_driver_t *seats[2];
    int32_t s;
    int32_t i;
    seats[0] = seat1;
    seats[1] = seat2;
    for (s = 0; s < 2; s++) {
        if (seats[s] != NULL) {
            for (i = 0; i < (int32_t)leader_attr; i++) {
                int32_t idx = gpm2_rand_below(rng, 0xc);
                if (seats[s]->attr[idx] < 4) {
                    seats[s]->attr[idx] = (int8_t)(seats[s]->attr[idx] + 1);
                }
            }
        }
    }
}

void gpm2_calendar_reset(gpm2_calendar_queue_t *q) {
    memset(q->records, 0, sizeof(q->records));
    q->final_count = 0;
    q->cursor = 0;
    q->build_count = 0;
}

void gpm2_calendar_append(gpm2_calendar_queue_t *q, uint8_t team_status, const gpm2_calendar_record_t *rec) {
    if (team_status == 1u) {
        gpm2_calendar_append_raw(q, rec);
    }
}

void gpm2_calendar_append_raw(gpm2_calendar_queue_t *q, const gpm2_calendar_record_t *rec) {
    if (q->build_count < 80u) {
        q->records[q->build_count] = *rec;
    }
    q->build_count += 1u;
}

void gpm2_calendar_finalize(gpm2_calendar_queue_t *q) {
    q->final_count = (uint8_t)q->build_count;
    q->build_count = 0;
    q->cursor = 0xffu;
}

void gpm2_post_race_team_economy_step(gpm2_team_economy_t *econ, int32_t team_index) {
    int32_t s;
    int32_t premium;
    int32_t seat_premiums[3];
    int32_t sponsor_income = 0;
    if (team_index < 13) {
        memset(econ->fin.current_race_ledger, 0, sizeof(econ->fin.current_race_ledger));
    }
    premium = gpm2_calc_insurance_premiums(econ->seat_salary, econ->seat_exp, econ->seat_policy,
                                         econ->seat_present, seat_premiums);
    econ->insurance_premium = premium;
    gpm2_finance_transaction(&econ->fin, 26, premium);
    if (econ->prev_pos < 5u && econ->penalty_countdown == 0u) {
        gpm2_finance_transaction(&econ->fin, 8, (5 - (int32_t)econ->prev_pos) * 25000);
    }
    for (s = 0; s < 30; s++) {
        if (econ->sponsors[s].active != 0u && econ->sponsors[s].races != 0u) {
            int32_t per_race = econ->sponsors[s].total / (int32_t)econ->sponsors[s].races;
            gpm2_balance_adjust(&econ->fin.bank_balance, per_race);
            gpm2_ledger_update(&econ->fin, econ->sponsors[s].kind, per_race);
            sponsor_income += per_race;
        }
    }
    if (sponsor_income != 0) {
        gpm2_finance_transaction(&econ->fin, 10,
                                 (econ->commercial_commission_pct * sponsor_income) / 100);
    }
    for (s = 0; s < 20; s++) {
        if (econ->merchandising[s].kind == 0u && econ->merchandising[s].amount != 0) {
            gpm2_finance_transaction(&econ->fin, 5, econ->merchandising[s].amount);
        } else if (econ->merchandising[s].kind == 0x1au) {
            gpm2_finance_transaction(&econ->fin, 29, econ->merchandising[s].amount);
        }
    }
    gpm2_supplier_contract_step(&econ->suppliers, econ->status, econ->team_quality,
                                econ->engine_fuel_supplier, econ->fuel_users, econ->tyre_users,
                                econ->parts_users);
    gpm2_finance_transaction(&econ->fin, 19, econ->parts_cost);
    gpm2_finance_transaction(&econ->fin, 17, econ->fuel_cost);
    gpm2_finance_transaction(&econ->fin, 23, econ->security_cost);
    gpm2_finance_transaction(&econ->fin, 18, econ->tyres_cost);
    gpm2_finance_transaction(&econ->fin, 11, econ->design_payroll / (int32_t)econ->races_in_season);
    gpm2_finance_transaction(&econ->fin, 12, econ->eng_payroll / (int32_t)econ->races_in_season);
    gpm2_finance_transaction(&econ->fin, 13, econ->mech_payroll / (int32_t)econ->races_in_season);
    gpm2_finance_transaction(&econ->fin, 10, econ->comm_payroll / (int32_t)econ->races_in_season);
    gpm2_finance_transaction(&econ->fin, 14, econ->drivers_payroll / (int32_t)econ->races_in_season);
    gpm2_finance_transaction(&econ->fin, 20, (int32_t)econ->transport_cost);
    if (econ->prev_pos < 0xau || econ->current_points != 0u) {
        gpm2_finance_transaction(&econ->fin, 9, (int32_t)(econ->transport_cost / 10u));
    }
    gpm2_post_race_loan_step(&econ->fin, &econ->loan);
    gpm2_post_race_overheads(&econ->fin, econ->total_dept_staff, econ->has_test_driver,
                             econ->facility_status);
    if (econ->status == 0u) {
        econ->fin.bank_balance = econ->saved_prev_balance;
    }
    econ->saved_prev_balance = econ->fin.bank_balance;
    if (econ->is_final_race != 0) {
        econ->eos_balance = econ->fin.bank_balance;
    }
}

/* Copy then trim trailing spaces, original FUN_00477ad0: the copy happens
 * first, then trailing 0x20 bytes in the destination are NUL-terminated
 * from index strlen(source)-1 downwards. Returns the destination. */
static char *gpm2_copy_trim_spaces(char *dst, const char *src) {
    int32_t index = (int32_t)strlen(src) - 1;
    strcpy(dst, src);
    while (index >= 0) {
        if (dst[index] == 0x20) {
            dst[index] = 0;
            index--;
        } else {
            break;
        }
    }
    return dst;
}

static int32_t gpm2_load_name_class(FILE *handle, char *slots, uint32_t stride, int32_t cap) {
    char line[0x50];
    int32_t count = 0;
    for (;;) {
        char *newline;
        if (fgets(line, 0x50, handle) == 0) {
            break;
        }
        if (count >= cap) {
            break;
        }
        if (line[0] == '/') {
            continue;
        }
        newline = strchr(line, 10);
        if (newline != 0) {
            *newline = 0;
        }
        gpm2_copy_trim_spaces(line, line);
        strcpy(slots + (uint32_t)count * stride, line);
        count++;
    }
    return count;
}

void gpm2_load_personnel_names(gpm2_name_tables_t *tables) {
    FILE *handle = fopen("persname.dat", "r");
    gpm2_load_name_class(handle, (char *)tables->team_names, 20, GPM2_TEAM_NAME_SLOTS);
    gpm2_load_name_class(handle, (char *)tables->driver_names, 21, GPM2_DRIVER_NAME_SLOTS);
    gpm2_load_name_class(handle, (char *)tables->personnel_names1, 20, GPM2_PERSONNEL_CLASS_SLOTS);
    gpm2_load_name_class(handle, (char *)tables->personnel_names2, 20, GPM2_PERSONNEL_CLASS_SLOTS);
    gpm2_load_name_class(handle, (char *)tables->personnel_names3, 20, GPM2_PERSONNEL_CLASS_SLOTS);
    gpm2_load_name_class(handle, (char *)tables->personnel_names4, 20, GPM2_PERSONNEL_CLASS_SLOTS);
    gpm2_load_name_class(handle, (char *)tables->group_names1, 20, GPM2_NAME_GROUP_SLOTS);
    gpm2_load_name_class(handle, (char *)tables->group_names2, 20, GPM2_NAME_GROUP_SLOTS);
    gpm2_load_name_class(handle, (char *)tables->name_pool, 20, GPM2_NAME_POOL_SLOTS);
    fclose(handle);
}

/* Per-driver byte-0 constants as read by the oracle loop from its staged
 * locals image. Indices 0-47 are the explicit staged dword array; indices
 * 48-77 read overlapping adjacent locals (including the money-constant
 * array low bytes at 73-77), reproduced here exactly as memory-read
 * results. Index 72 is unresolved in the oracle prologue (no staging
 * write reaches it); zero is used and the uncertainty is documented in
 * docs/BOOTABLE-SHELL.md. */
static const uint8_t gpm2_driver_init_byte0[GPM2_DRIVER_RECORD_COUNT] = {
    1, 30, 22, 31, 0, 32, 33, 6, 34, 16, 35, 3, 10, 11, 36, 37,
    38, 17, 39, 25, 12, 9, 4, 5, 29, 40, 24, 41, 18, 42, 2, 7,
    8, 14, 43, 44, 23, 20, 26, 21, 19, 27, 45, 46, 47, 28, 13, 15,
    4, 0, 30, 12, 35, 20, 37, 41, 25, 44, 16, 47, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 4, 8, 12, 0, 16, 200, 104, 216, 72
};

void gpm2_init_driver_baseline(uint8_t *driver_records, char driver_names[GPM2_DRIVER_NAME_SLOTS][21]) {
    int32_t i;
    for (i = 0; i < GPM2_DRIVER_RECORD_COUNT; i++) {
        uint8_t *rec = driver_records + i * GPM2_DRIVER_RECORD_BYTES;
        int32_t j;
        rec[0x00] = gpm2_driver_init_byte0[i];
        rec[0x08] = 0x10;
        rec[0x09] = 0x10;
        rec[0x38] = 0;
        rec[0x3a] = 0;
        rec[0x3b] = 0;
        rec[0x67] = (uint8_t)(i % 20);
        rec[0x6e] = 0;
        rec[0x37] = 0;
        rec[0x31] = 0;
        rec[0x32] = 0;
        rec[0x33] = 0;
        rec[0x34] = 0;
        rec[0x35] = 0;
        rec[0x36] = 0;
        rec[0x5e] = 0;
        rec[0x5f] = 7;
        rec[0x60] = 7;
        rec[0x62] = 0;
        rec[0x63] = 0;
        rec[0x6a] = 0;
        rec[0x6b] = 0;
        /* In-loop trailing-space trim of the 21-byte name slot: scan index
         * 19 downwards, NUL each trailing 0x20, stop at the first
         * non-space. */
        for (j = 19; j > 0; j--) {
            if (driver_names[i][j] == 0x20) {
                driver_names[i][j] = 0;
            } else {
                break;
            }
        }
    }
}

void gpm2_init_personnel_class1(uint8_t *personnel_records, const uint8_t *team_records, gpm2_rng_t *rng) {
    int32_t i;
    for (i = 0; i < GPM2_PERSONNEL_RECORD_COUNT; i++) {
        uint8_t *rec = personnel_records + i * GPM2_PERSONNEL_RECORD_BYTES;
        int32_t team = i < 13 ? i : 13;
        uint32_t teambyte = team_records[team * GPM2_TEAM_RECORD_BYTES + GPM2_TEAM_BYTE_773];
        int32_t j;
        int32_t r;
        rec[0x00] = (uint8_t)i;
        rec[0x01] = (uint8_t)team;
        rec[0x02] = (uint8_t)team;
        {
            uint32_t wage = 500000u - teambyte * 40000u;
            rec[0x04] = (uint8_t)wage;
            rec[0x05] = (uint8_t)(wage >> 8);
            rec[0x06] = (uint8_t)(wage >> 16);
            rec[0x07] = (uint8_t)(wage >> 24);
        }
        rec[0x08] = 1;
        rec[0x09] = 0;
        rec[0x0a] = 0;
        rec[0x0b] = 0;
        rec[0x0c] = 1;
        /* Oracle arithmetic: (rand() * 10) / 32767 as a signed quotient,
         * plus 31, stored as a word. */
        r = gpm2_msvc_rand(rng) * 10;
        {
            int16_t w = (int16_t)(r / 32767 + 31);
            rec[0x0e] = (uint8_t)w;
            rec[0x0f] = (uint8_t)((uint16_t)w >> 8);
        }
        rec[0x10] = (uint8_t)(9 - (int32_t)teambyte);
        rec[0x11] = 0;
        rec[0x12] = 4;
        rec[0x13] = 0;
        rec[0x14] = 0xf4; rec[0x15] = 0x01; rec[0x16] = 0; rec[0x17] = 0;
        rec[0x18] = 0x88; rec[0x19] = 0x13; rec[0x1a] = 0; rec[0x1b] = 0;
        /* One oracle loop writes both arrays per iteration. */
        for (j = 0; j < 5; j++) {
            uint32_t v = 0xc738u + (uint32_t)j * 4000u;
            rec[0x1c + j * 2] = 0;
            rec[0x1c + j * 2 + 1] = 0;
            rec[0x26 + j * 4] = (uint8_t)v;
            rec[0x26 + j * 4 + 1] = (uint8_t)(v >> 8);
            rec[0x26 + j * 4 + 2] = (uint8_t)(v >> 16);
            rec[0x26 + j * 4 + 3] = (uint8_t)(v >> 24);
        }
        rec[0x1c] = 1;
        rec[0x1d] = 0;
    }
}

void gpm2_init_personnel_class2(uint8_t *personnel_records, const uint8_t *class1_records, const uint8_t *team_records, gpm2_rng_t *rng) {
    int32_t i;
    for (i = 0; i < GPM2_PERSONNEL_RECORD_COUNT; i++) {
        uint8_t *rec = personnel_records + i * GPM2_PERSONNEL_RECORD_BYTES;
        int32_t team = i < 13 ? i : 13;
        int32_t class1_team = (int8_t)class1_records[i * GPM2_PERSONNEL_RECORD_BYTES + 0x01];
        uint32_t teambyte = team_records[class1_team * GPM2_TEAM_RECORD_BYTES + GPM2_TEAM_BYTE_773];
        int32_t j;
        int32_t r;
        rec[0x00] = (uint8_t)i;
        rec[0x01] = (uint8_t)team;
        rec[0x02] = (uint8_t)team;
        {
            uint32_t wage = 65000u - teambyte * 2000u;
            rec[0x04] = (uint8_t)wage;
            rec[0x05] = (uint8_t)(wage >> 8);
            rec[0x06] = (uint8_t)(wage >> 16);
            rec[0x07] = (uint8_t)(wage >> 24);
        }
        rec[0x08] = 1;
        rec[0x09] = 0;
        rec[0x0a] = 0;
        rec[0x0b] = 0;
        rec[0x0c] = 1;
        r = gpm2_msvc_rand(rng) * 10;
        {
            int16_t w = (int16_t)(r / 32767 + 35);
            rec[0x0e] = (uint8_t)w;
            rec[0x0f] = (uint8_t)((uint16_t)w >> 8);
        }
        rec[0x10] = (uint8_t)(9 - (int32_t)teambyte);
        rec[0x11] = 0;
        rec[0x12] = 4;
        rec[0x13] = 0;
        rec[0x14] = 0xf4; rec[0x15] = 0x01; rec[0x16] = 0; rec[0x17] = 0;
        rec[0x18] = 0x88; rec[0x19] = 0x13; rec[0x1a] = 0; rec[0x1b] = 0;
        /* One oracle loop writes both arrays per iteration. */
        for (j = 0; j < 5; j++) {
            uint32_t v = 0x4e20u + (uint32_t)j * 5000u;
            rec[0x1c + j * 2] = 0;
            rec[0x1c + j * 2 + 1] = 0;
            rec[0x26 + j * 4] = (uint8_t)v;
            rec[0x26 + j * 4 + 1] = (uint8_t)(v >> 8);
            rec[0x26 + j * 4 + 2] = (uint8_t)(v >> 16);
            rec[0x26 + j * 4 + 3] = (uint8_t)(v >> 24);
        }
        rec[0x1c] = 2;
        rec[0x1d] = 0;
    }
}

void gpm2_init_personnel_class3(uint8_t *personnel_records, const uint8_t *class1_records, const uint8_t *team_records, gpm2_rng_t *rng) {
    int32_t i;
    for (i = 0; i < GPM2_PERSONNEL_RECORD_COUNT; i++) {
        uint8_t *rec = personnel_records + i * GPM2_PERSONNEL_RECORD_BYTES;
        int32_t team = i < 13 ? i : 13;
        int32_t j;
        int32_t r;
        rec[0x00] = (uint8_t)i;
        rec[0x01] = (uint8_t)team;
        rec[0x02] = (uint8_t)team;
        /* Wage team byte comes from this record's own byte 0x01. */
        {
            int32_t own_team = (int8_t)rec[0x01];
            uint32_t teambyte = team_records[own_team * GPM2_TEAM_RECORD_BYTES + GPM2_TEAM_BYTE_773];
            uint32_t wage = 55000u - teambyte * 2000u;
            rec[0x04] = (uint8_t)wage;
            rec[0x05] = (uint8_t)(wage >> 8);
            rec[0x06] = (uint8_t)(wage >> 16);
            rec[0x07] = (uint8_t)(wage >> 24);
        }
        rec[0x08] = 1;
        rec[0x09] = 0;
        rec[0x0a] = 0;
        rec[0x0b] = 0;
        rec[0x0c] = 1;
        r = gpm2_msvc_rand(rng) * 10;
        {
            int16_t w = (int16_t)(r / 32767 + 27);
            rec[0x0e] = (uint8_t)w;
            rec[0x0f] = (uint8_t)((uint16_t)w >> 8);
        }
        /* Byte 0x10 team byte comes through the class-one record. */
        {
            int32_t class1_team = (int8_t)class1_records[i * GPM2_PERSONNEL_RECORD_BYTES + 0x01];
            uint32_t teambyte = team_records[class1_team * GPM2_TEAM_RECORD_BYTES + GPM2_TEAM_BYTE_773];
            rec[0x10] = (uint8_t)(9 - (int32_t)teambyte);
        }
        rec[0x11] = 0;
        rec[0x12] = 4;
        rec[0x13] = 0;
        rec[0x14] = 0xf4; rec[0x15] = 0x01; rec[0x16] = 0; rec[0x17] = 0;
        rec[0x18] = 0x88; rec[0x19] = 0x13; rec[0x1a] = 0; rec[0x1b] = 0;
        for (j = 0; j < 5; j++) {
            uint32_t v = 0x3a98u + (uint32_t)j * 5000u;
            rec[0x1c + j * 2] = 0;
            rec[0x1c + j * 2 + 1] = 0;
            rec[0x26 + j * 4] = (uint8_t)v;
            rec[0x26 + j * 4 + 1] = (uint8_t)(v >> 8);
            rec[0x26 + j * 4 + 2] = (uint8_t)(v >> 16);
            rec[0x26 + j * 4 + 3] = (uint8_t)(v >> 24);
        }
        rec[0x1c] = 3;
        rec[0x1d] = 0;
    }
}

void gpm2_init_personnel_class4(uint8_t *personnel_records, const uint8_t *class1_records, const uint8_t *team_records, gpm2_rng_t *rng) {
    int32_t i;
    for (i = 0; i < GPM2_PERSONNEL_RECORD_COUNT; i++) {
        uint8_t *rec = personnel_records + i * GPM2_PERSONNEL_CLASS4_RECORD_BYTES;
        int32_t team = i < 13 ? i : 13;
        int32_t j;
        int32_t r;
        rec[0x00] = (uint8_t)i;
        rec[0x01] = (uint8_t)team;
        rec[0x02] = (uint8_t)team;
        /* Wage team byte comes from this record's own byte 0x01. */
        {
            int32_t own_team = (int8_t)rec[0x01];
            uint32_t teambyte = team_records[own_team * GPM2_TEAM_RECORD_BYTES + GPM2_TEAM_BYTE_773];
            uint32_t wage = 150000u - teambyte * 10000u;
            rec[0x04] = (uint8_t)wage;
            rec[0x05] = (uint8_t)(wage >> 8);
            rec[0x06] = (uint8_t)(wage >> 16);
            rec[0x07] = (uint8_t)(wage >> 24);
        }
        rec[0x08] = 1;
        rec[0x09] = 0;
        rec[0x0a] = 0;
        rec[0x0b] = 0;
        rec[0x0c] = 1;
        r = gpm2_msvc_rand(rng) * 10;
        {
            int16_t w = (int16_t)(r / 32767 + 27);
            rec[0x0e] = (uint8_t)w;
            rec[0x0f] = (uint8_t)((uint16_t)w >> 8);
        }
        /* Byte 0x10 team byte comes through the class-one record. */
        {
            int32_t class1_team = (int8_t)class1_records[i * GPM2_PERSONNEL_RECORD_BYTES + 0x01];
            uint32_t teambyte = team_records[class1_team * GPM2_TEAM_RECORD_BYTES + GPM2_TEAM_BYTE_773];
            rec[0x10] = (uint8_t)(9 - (int32_t)teambyte);
        }
        rec[0x11] = 0;
        rec[0x12] = 4;
        rec[0x13] = 0;
        rec[0x14] = 2;
        rec[0x15] = 0;
        rec[0x16] = 0xf4; rec[0x17] = 0x01; rec[0x18] = 0; rec[0x19] = 0;
        rec[0x1a] = 0x88; rec[0x1b] = 0x13; rec[0x1c] = 0; rec[0x1d] = 0;
        for (j = 0; j < 5; j++) {
            uint32_t v = 0x7d00u + (uint32_t)j * 4000u;
            rec[0x1e + j * 2] = 0;
            rec[0x1e + j * 2 + 1] = 0;
            rec[0x28 + j * 4] = (uint8_t)v;
            rec[0x28 + j * 4 + 1] = (uint8_t)(v >> 8);
            rec[0x28 + j * 4 + 2] = (uint8_t)(v >> 16);
            rec[0x28 + j * 4 + 3] = (uint8_t)(v >> 24);
        }
        rec[0x1e] = 1;
        rec[0x1f] = 0;
    }
}

/* Hardcoded per-team arrays staged into FUN_0042cc20 locals. */
static const uint8_t gpm2_team_byte773[14] = { 0, 0, 1, 1, 3, 3, 3, 4, 4, 5, 7, 3, 1, 5 };
static const uint8_t gpm2_team_byte58[14] = { 7, 7, 10, 7, 6, 7, 10, 7, 7, 10, 10, 7, 7, 0 };
static const uint8_t gpm2_team_byte59[14] = { 13, 13, 6, 13, 9, 13, 6, 13, 13, 6, 6, 13, 13, 0 };
static const uint8_t gpm2_team_byte35[14] = { 0, 0, 6, 11, 3, 8, 2, 1, 4, 13, 13, 15, 7, 0 };
static const uint8_t gpm2_team_drivers[14][3] = {
    { 3, 4, 30 }, { 5, 6, 31 }, { 1, 2, 32 }, { 7, 8, 33 }, { 9, 10, 34 },
    { 11, 12, 35 }, { 14, 15, 36 }, { 18, 19, 38 }, { 16, 17, 37 }, { 20, 21, 39 },
    { 22, 23, 40 }, { 24, 25, 41 }, { 26, 27, 42 }, { 0, 0, 0 }
};

static void gpm2_trim_trailing_spaces(char *s, int32_t len) {
    int32_t i = len - 1;
    while (i >= 0) {
        if (s[i] != ' ') {
            break;
        }
        s[i] = 0;
        i--;
    }
}

/* Static per-row gate table extracted from oracle data at 0x715f80. */
static const uint8_t gpm2_team_skill_gate[GPM2_TEAM_SKILL_ROWS] = {
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 7, 6, 16, 7, 7, 6, 2, 6, 2
};

void gpm2_init_team_baseline(uint8_t *team_records, char *team_names, gpm2_rng_t *rng) {
    int32_t i;
    for (i = 0; i < GPM2_TEAM_INIT_COUNT; i++) {
        uint8_t *rec = team_records + i * GPM2_TEAM_RECORD_BYTES;
        int32_t tier;
        int32_t j;
        int32_t k;
        rec[0x00] = (uint8_t)i;
        /* Copy-plus-trim of the stride-20 team name; the oracle passes
         * the same pointer as source and destination. */
        gpm2_trim_trailing_spaces(team_names + i * 20, 19);
        rec[0x773] = gpm2_team_byte773[i];
        rec[0x774] = 0;
        /* Early constants at +0x0c/+0x18/+0x08; +0x18 is overwritten
         * with tier>>1 later in oracle order. */
        rec[0x0c] = 5;
        rec[0x08] = 0x10;
        rec[0x01] = (uint8_t)i;
        rec[0x02] = (uint8_t)i;
        rec[0x03] = (uint8_t)i;
        rec[0x04] = (uint8_t)i;
        rec[0xde] = 0;
        rec[0xdf] = 0;
        rec[0xe2] = 0;
        rec[0xe0] = 0;
        rec[0xe1] = 0;
        rec[0xaf8] = 0; rec[0xaf9] = 0;
        rec[0xe36] = 0; rec[0xe37] = 0;
        /* Helper 0x46ef20 writes 0xff at +0xe47; helper 0x46ec70 copies
         * the static "???" placeholder into the three 66-byte driver
         * name slots at +0xafe. */
        rec[0xe47] = 0xff;
        for (j = 0; j < 3; j++) {
            memcpy(rec + 0xafe + j * 66, "???", 4);
        }
        /* Dead writes: the 19-iteration word fill below zeroes bytes
         * +0x50..+0x75 after these are written, so the per-team arrays
         * never survive the iteration. Oracle ordering preserved. */
        rec[0x58] = gpm2_team_byte58[i];
        rec[0x59] = gpm2_team_byte59[i];
        rec[0x3b4] = 0x21;
        rec[0x3e8] = 0x21;
        rec[0x41c] = 0x21;
        rec[0x450] = 0x21;
        rec[0x4b4] = 0;
        rec[0x4e8] = 0;
        rec[0x51c] = 0;
        for (j = 0; j < 6; j++) {
            rec[0x2a + j] = 0;
        }
        for (j = 0; j < 19; j++) {
            rec[0x3d + j] = 0;
            rec[0x9c + j] = 0;
            rec[0x50 + j * 2] = 0;
            rec[0x51 + j * 2] = 0;
            rec[0x76 + j * 2] = 0xdc;
            rec[0x77 + j * 2] = 0x05;
            rec[0xc2 + j] = 0;
            rec[0xaf + j] = 0xa;
        }
        rec[0x94] = 0x64; rec[0x95] = 0;
        rec[0xbe] = 4;
        rec[0x38] = 0; rec[0x39] = 0;
        rec[0x3a] = 0x19; rec[0x3b] = 0;
        rec[0x36] = 0xcc; rec[0x37] = 0x07;
        rec[0x3c] = 0;
        rec[0xe0] = 0;
        rec[0x771] = 0;
        tier = rec[0x773];
        for (j = 0; j < 9; j++) {
            int32_t d;
            rec[0x520 + j] = 0;
            /* Oracle writes zero dwords at three consecutive positions
             * per group, striding 12 per slot - contiguous coverage
             * +0x52a..+0x601 across the loop. */
            for (d = 0; d < 4; d++) {
                rec[0x52a + j * 12 + d] = 0;
                rec[0x52e + j * 12 + d] = 0;
                rec[0x532 + j * 12 + d] = 0;
                rec[0x596 + j * 12 + d] = 0;
                rec[0x59a + j * 12 + d] = 0;
                rec[0x59e + j * 12 + d] = 0;
            }
        }
        /* 19x16 skill matrix: per row a 0x10 baseline fill, then a
         * rand-derived level - (9-tier)/3 for rows below 11, (9-tier)/5
         * otherwise, plus rand*3 signed-div 32767, clamped to minimum 2 -
         * then sequential stat indices written into the row up to the
         * smaller of level and the static per-row cap, and the filled
         * count scanned back out and stored at +0x629+row, matching the
         * oracle helper 0x4c9950 round-trip. */
        for (j = 0; j < 19; j++) {
            int32_t level;
            int32_t count;
            int32_t divisor = j < 11 ? 3 : 5;
            for (k = 0; k < 16; k++) {
                rec[0x63c + j * 16 + k] = 0x10;
            }
            level = (9 - tier) / divisor + gpm2_msvc_rand(rng) * 3 / 32767;
            if (level < 2) {
                level = 2;
            }
            count = 0;
            for (k = 0; k < 16; k++) {
                rec[0x63c + j * 16 + k] = (uint8_t)k;
                count = k + 1;
                if (k + 1 >= level) {
                    break;
                }
                if (gpm2_team_skill_gate[j] > k + 1) {
                    continue;
                }
                break;
            }
            /* The oracle rescans the row for the first surviving 0x10
             * baseline entry; the result equals the filled count. */
            for (k = 0; k < 16; k++) {
                if (rec[0x63c + j * 16 + k] == 0x10) {
                    break;
                }
            }
            rec[0x629 + j] = (uint8_t)k;
            (void)count;
        }
        /* 7-iteration index fill at +0x6dc. */
        for (j = 0; j < 7; j++) {
            rec[0x6dc + j] = (uint8_t)j;
        }
        rec[0x14] = (uint8_t)(tier >> 1);
        rec[0x15] = 5;
        rec[0x20] = (uint8_t)(tier >> 1);
        rec[0x18] = (uint8_t)(tier >> 1);
        rec[0x1a] = 0x10;
        rec[0x1b] = 0x10;
        rec[0x61c] = 0; rec[0x61d] = 0;
        rec[0x776] = 0;
        rec[0x779] = 0;
        rec[0x77a] = 0; rec[0x77b] = 0;
        rec[0x77c] = 0; rec[0x77d] = 0;
        rec[0x77e] = 0; rec[0x77f] = 0;
        rec[0x780] = 0; rec[0x781] = 0;
        rec[0x782] = 0;
        rec[0x783] = 0;
        rec[0x784] = 0;
        rec[0x777] = 0;
        rec[0x9e6] = 0xa8; rec[0x9e7] = 0x61; rec[0x9e8] = 0; rec[0x9e9] = 0;
        rec[0x3b] = 0;
        rec[0x772] = 0;
        rec[0x1ef] = 0;
        /* Nine consecutive dwords at +0x9b0: zero except the 20000000
         * starting budget at +0x9bc; zero bytes at +0xaea/+0xaeb and
         * zero word at +0xaec follow in oracle order. */
        for (j = 0; j < 9; j++) {
            rec[0x9b0 + j * 4] = 0;
            rec[0x9b1 + j * 4] = 0;
            rec[0x9b2 + j * 4] = 0;
            rec[0x9b3 + j * 4] = 0;
        }
        rec[0x9bc] = 0x00; rec[0x9bd] = 0x2d; rec[0x9be] = 0x31; rec[0x9bf] = 0x01;
        rec[0xaea] = 0;
        rec[0xaeb] = 0;
        rec[0xaec] = 0; rec[0xaed] = 0;
        rec[0xaea] = 0;
        rec[0xaeb] = 0;
        rec[0x1d0] = 0; rec[0x1d1] = 0; rec[0x1d2] = 0; rec[0x1d3] = 0;
        /* Ordered fill sequence from the oracle body; the 0xff fill at
         * +0x2e0 overlaps the zero fill at +0x2f4, so ordering matters.
         * The word write to the separate table at 0x5c80e0 is a
         * documented controlled boundary. */
        memset(rec + 0x1f0, 0xff, 0x1e);
        memset(rec + 0x20e, 0, 0x78);
        memset(rec + 0x286, 0x10, 0x1e);
        memset(rec + 0x2e0, 0xff, 0x1e);
        memset(rec + 0x2f4, 0, 0x50);
        memset(rec + 0x344, 0x10, 0x14);
        memset(rec + 0x9ea, 0, 0x80);
        memset(rec + 0xa6a, 0, 0x80);
        memset(rec + 0x898, 0, 0x118);
        memset(rec + 0x876, 0, 0x22);
        memset(rec + 0x1d4, 0, 0x1a);
        /* Hardcoded 30-byte template memcpyed into +0x20e over the zeroed
         * 120-byte region, then every dword scaled by 200000 (the
         * shl/sub/lea chain computes x*3125*64). Template dwords are
         * 10,5,5,5,10,10,5,5 with the eighth completed by the zero fill;
         * remaining dwords stay zero. */
        {
            static const uint32_t tmpl[8] = { 10, 5, 5, 5, 10, 10, 5, 5 };
            for (j = 0; j < 30; j++) {
                uint32_t v = j < 8 ? tmpl[j] * 200000u : 0u;
                rec[0x20e + j * 4] = (uint8_t)v;
                rec[0x20e + j * 4 + 1] = (uint8_t)(v >> 8);
                rec[0x20e + j * 4 + 2] = (uint8_t)(v >> 16);
                rec[0x20e + j * 4 + 3] = (uint8_t)(v >> 24);
            }
        }
        /* Byte +0x35 copy chain, then +0x36/+0x37 overwrite the word
         * written earlier, preserving oracle final state. */
        rec[0x35] = gpm2_team_byte35[i];
        rec[0x39] = rec[0x35];
        rec[0x3a] = rec[0x35];
        rec[0x36] = 0;
        rec[0x37] = 1;
        rec[0xe4] = 0; rec[0xe5] = 0; rec[0xe6] = 0; rec[0xe7] = 0;
        rec[0xec] = 0; rec[0xed] = 0; rec[0xee] = 0; rec[0xef] = 0;
        rec[0xf4] = 0; rec[0xf5] = 0; rec[0xf6] = 0; rec[0xf7] = 0;
        rec[0xaee] = gpm2_team_drivers[i][0];
        rec[0xaef] = gpm2_team_drivers[i][1];
        rec[0xaf0] = gpm2_team_drivers[i][2];
        rec[0x61e] = gpm2_team_drivers[i][0];
        rec[0x61f] = gpm2_team_drivers[i][1];
        rec[0x620] = gpm2_team_drivers[i][2];
        for (j = 0; j < 26; j++) {
            for (k = 0; k < 6; k++) {
                rec[0x100 + j * 6 + k] = 0;
            }
        }
        for (j = 0; j < 108; j++) {
            rec[0x809 + j] = 0;
        }
        for (j = 0; j < 32; j++) {
            rec[0x785 + j] = 0;
            rec[0x7c7 + j] = 0;
            rec[0x7a6 + j] = 0;
            rec[0x7e8 + j] = 0;
        }
        /* The three-iteration car-component loop writes the 0x6b4780
         * component table rather than the team record; implemented
         * separately. Its helper calls are the same controlled boundary. */
    }
}

void gpm2_init_postloop_class4_transform(uint8_t *class4_records) {
    int32_t i;
    for (i = 0; i < 16; i++) {
        uint8_t *rec = class4_records + i * GPM2_PERSONNEL_CLASS4_RECORD_BYTES;
        int8_t source = (int8_t)rec[0x10];
        rec[0x14] = (uint8_t)((source >> 1) + 1);
    }
}

static void gpm2_postloop_linking_one(uint8_t *rec, uint32_t stride, gpm2_rng_t *rng) {
    int32_t q;
    (void)stride;
    rec[0x0c] = 0;
    rec[0x08] = 0; rec[0x09] = 0; rec[0x0a] = 0; rec[0x0b] = 0;
    q = gpm2_msvc_rand(rng) * 10 / 32767;
    {
        uint32_t wage = (uint32_t)(q * 1000 + 20000);
        rec[0x04] = (uint8_t)wage;
        rec[0x05] = (uint8_t)(wage >> 8);
        rec[0x06] = (uint8_t)(wage >> 16);
        rec[0x07] = (uint8_t)(wage >> 24);
    }
    q = gpm2_msvc_rand(rng) * 3 / 32767;
    rec[0x10] = (uint8_t)q;
    q = gpm2_msvc_rand(rng) * 3 / 32767;
    rec[0x12] = (uint8_t)q;
    rec[0x13] = 0;
    rec[0x01] = 0xd;
}

static const uint8_t gpm2_driver_assign_team[48] = {
    1, 12, 7, 7, 2, 0, 1, 3, 6, 4, 11, 6, 5, 2, 12, 14,
    14, 10, 14, 14, 5, 14, 0, 0, 14, 14, 9, 2, 9, 8, 3, 4,
    6, 7, 8, 14, 14, 14, 10, 14, 4, 14, 11, 11, 3, 12, 5, 1
};
static const uint8_t gpm2_driver_assign_slot[48] = {
    0, 0, 0, 2, 0, 2, 1, 0, 2, 2, 2, 0, 0, 1, 2, 2,
    2, 1, 2, 2, 1, 0, 0, 1, 0, 2, 0, 2, 1, 1, 1, 0,
    1, 1, 0, 2, 2, 0, 0, 1, 1, 1, 0, 1, 2, 1, 2, 2
};
static const uint8_t gpm2_driver_assign_b69[48] = {
    13, 6, 4, 9, 2, 6, 5, 19, 7, 13, 6, 13, 0, 13, 9, 9,
    6, 6, 0, 6, 13, 13, 9, 17, 17, 19, 11, 6, 6, 0, 13, 9,
    2, 19, 18, 4, 6, 9, 6, 4, 0, 6, 9, 9, 22, 6, 6, 9
};

void gpm2_init_tail_finance_settle(uint8_t *team_records, const uint8_t *driver_records, int32_t team) {
    uint8_t *rec = team_records + team * GPM2_TEAM_RECORD_BYTES;
    int32_t i;
    int32_t seat;
    int32_t total;
    for (seat = 0; seat < 3; seat++) {
        rec[0xe4 + seat * 4] = 0;
        rec[0xe5 + seat * 4] = 0;
        rec[0xe6 + seat * 4] = 0;
        rec[0xe7 + seat * 4] = 0;
    }
    for (i = 0; i < GPM2_DRIVER_RECORD_COUNT; i++) {
        const uint8_t *driver = driver_records + i * GPM2_DRIVER_RECORD_BYTES;
        uint32_t wage;
        int32_t flags;
        if (driver[0x01] != (uint8_t)team) {
            continue;
        }
        seat = driver[0x02];
        rec[0xe4 + seat * 4] = 0;
        rec[0xe5 + seat * 4] = 0;
        rec[0xe6 + seat * 4] = 0;
        rec[0xe7 + seat * 4] = 0;
        wage = (uint32_t)driver[0x04] | ((uint32_t)driver[0x05] << 8) |
               ((uint32_t)driver[0x06] << 16) | ((uint32_t)driver[0x07] << 24);
        flags = rec[0xf0 + seat * 4];
        if (flags & 4) {
            int32_t share = 27 - 2 * (int8_t)driver[0x14];
            int32_t amt = (int32_t)((int32_t)(wage * share) / 100);
            amt = amt / 16;
            if (amt < 10000) {
                amt = 10000;
            }
            {
                uint32_t cur = (uint32_t)rec[0xe4 + seat * 4] | ((uint32_t)rec[0xe5 + seat * 4] << 8) |
                               ((uint32_t)rec[0xe6 + seat * 4] << 16) | ((uint32_t)rec[0xe7 + seat * 4] << 24);
                cur += (uint32_t)amt;
                rec[0xe4 + seat * 4] = (uint8_t)cur;
                rec[0xe5 + seat * 4] = (uint8_t)(cur >> 8);
                rec[0xe6 + seat * 4] = (uint8_t)(cur >> 16);
                rec[0xe7 + seat * 4] = (uint8_t)(cur >> 24);
            }
        }
        if (flags & 2) {
            int32_t share = 7 - (int8_t)driver[0x14];
            int32_t amt = (int32_t)((int32_t)(wage * share) / 100);
            amt = amt / 16;
            if (amt < 5000) {
                amt = 5000;
            }
            {
                uint32_t cur = (uint32_t)rec[0xe4 + seat * 4] | ((uint32_t)rec[0xe5 + seat * 4] << 8) |
                               ((uint32_t)rec[0xe6 + seat * 4] << 16) | ((uint32_t)rec[0xe7 + seat * 4] << 24);
                cur += (uint32_t)amt;
                rec[0xe4 + seat * 4] = (uint8_t)cur;
                rec[0xe5 + seat * 4] = (uint8_t)(cur >> 8);
                rec[0xe6 + seat * 4] = (uint8_t)(cur >> 16);
                rec[0xe7 + seat * 4] = (uint8_t)(cur >> 24);
            }
        }
    }
    total = 0x3d09;
    for (seat = 0; seat < 3; seat++) {
        uint32_t cur = (uint32_t)rec[0xe4 + seat * 4] | ((uint32_t)rec[0xe5 + seat * 4] << 8) |
                       ((uint32_t)rec[0xe6 + seat * 4] << 16) | ((uint32_t)rec[0xe7 + seat * 4] << 24);
        total += (int32_t)cur;
    }
    rec[0xfc] = (uint8_t)total;
    rec[0xfd] = (uint8_t)((uint32_t)total >> 8);
    rec[0xfe] = (uint8_t)((uint32_t)total >> 16);
    rec[0xff] = (uint8_t)((uint32_t)total >> 24);
}

/* Extracted from oracle helper 0x431ca0: hardcoded per-driver constants
 * for the forty-eight contracted drivers. Layout per field; drivers
 * forty-eight through seventy-seven keep zeroed bytes. */
static const uint32_t gpm2_driver_stats_4[48] = {
    6000000, 10000, 50000, 250000, 12000000, 25000, 500000, 2000000, 100000, 50000, 40000, 1000000, 3000000, 750000, 50000, 100000,
    500000, 25000, 200000, 150000, 750000, 750000, 5000000, 10000000, 400000, 500000, 200000, 250000, 50000, 25000, 400000, 200000,
    850000, 400000, 200000, 50000, 100000, 200000, 10000, 10000, 3000000, 10000, 50000, 50000, 100000, 10000, 500000, 200000,
};  /* dword at +0x4 */
static const uint32_t gpm2_driver_stats_a[48] = {
    35, 24, 32, 24, 27, 29, 28, 27, 23, 28, 31, 31, 23, 30, 21, 26,
    29, 25, 23, 25, 36, 30, 31, 36, 27, 20, 23, 32, 23, 27, 24, 29,
    28, 28, 24, 27, 22, 33, 31, 32, 25, 27, 24, 24, 22, 20, 28, 26,
};  /* byte at +0xa */
static const uint32_t gpm2_driver_stats_b[48] = {
    3, 3, 3, 3, 4, 0, 4, 3, 2, 2, 3, 0, 3, 3, 3, 1,
    1, 2, 3, 2, 3, 2, 3, 4, 1, 3, 3, 2, 1, 2, 3, 2,
    2, 3, 2, 3, 0, 3, 1, 3, 3, 1, 0, 1, 2, 3, 2, 2,
};  /* byte at +0xb */
static const uint32_t gpm2_driver_stats_c[48] = {
    3, 1, 1, 1, 4, 0, 2, 4, 2, 3, 1, 3, 3, 3, 1, 1,
    2, 1, 2, 1, 3, 2, 4, 3, 2, 2, 2, 2, 2, 2, 4, 2,
    3, 3, 2, 1, 1, 2, 1, 0, 1, 1, 2, 1, 2, 0, 2, 2,
};  /* byte at +0xc */
static const uint32_t gpm2_driver_stats_d[48] = {
    3, 0, 1, 2, 4, 1, 3, 3, 1, 3, 1, 2, 3, 2, 1, 2,
    4, 2, 4, 2, 3, 3, 4, 4, 3, 1, 3, 3, 2, 1, 2, 4,
    3, 1, 2, 1, 1, 3, 1, 1, 1, 2, 2, 2, 2, 1, 3, 2,
};  /* byte at +0xd */
static const uint32_t gpm2_driver_stats_e[48] = {
    4, 0, 0, 1, 4, 0, 0, 2, 0, 2, 0, 1, 0, 1, 0, 0,
    0, 0, 0, 0, 2, 2, 4, 2, 0, 0, 0, 0, 0, 0, 2, 0,
    2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0,
};  /* byte at +0xe */
static const uint32_t gpm2_driver_stats_f[48] = {
    3, 0, 2, 2, 4, 0, 2, 3, 2, 2, 1, 3, 2, 2, 3, 1,
    1, 3, 2, 2, 3, 3, 2, 4, 2, 2, 1, 2, 2, 2, 4, 3,
    3, 3, 3, 3, 2, 3, 3, 1, 2, 1, 1, 1, 2, 1, 2, 2,
};  /* byte at +0xf */
static const uint32_t gpm2_driver_stats_10[48] = {
    3, 1, 1, 2, 4, 0, 2, 2, 2, 2, 3, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 3, 2, 2, 3, 2, 2, 2, 2, 2, 2, 4, 2,
    2, 2, 2, 3, 1, 2, 2, 2, 2, 2, 2, 2, 2, 1, 2, 2,
};  /* byte at +0x10 */
static const uint32_t gpm2_driver_stats_11[48] = {
    3, 0, 3, 2, 4, 4, 3, 4, 2, 2, 2, 4, 3, 2, 2, 1,
    2, 4, 1, 2, 2, 2, 4, 3, 3, 2, 3, 1, 3, 2, 4, 3,
    3, 4, 3, 3, 2, 1, 4, 4, 4, 1, 1, 2, 2, 3, 3, 2,
};  /* byte at +0x11 */
static const uint32_t gpm2_driver_stats_12[48] = {
    2, 1, 1, 2, 3, 4, 1, 2, 2, 2, 3, 1, 2, 2, 2, 0,
    3, 2, 1, 3, 1, 1, 2, 2, 1, 1, 3, 1, 1, 1, 2, 2,
    2, 1, 0, 2, 1, 0, 2, 2, 1, 0, 2, 1, 1, 1, 3, 1,
};  /* byte at +0x12 */
static const uint32_t gpm2_driver_stats_13[48] = {
    3, 0, 1, 2, 4, 0, 3, 2, 1, 1, 1, 2, 3, 1, 1, 2,
    3, 1, 2, 2, 3, 1, 3, 4, 1, 1, 2, 2, 1, 0, 2, 1,
    1, 1, 1, 0, 2, 2, 1, 0, 0, 2, 0, 1, 1, 0, 1, 1,
};  /* byte at +0x13 */
static const uint32_t gpm2_driver_stats_14[48] = {
    4, 0, 3, 0, 3, 0, 2, 3, 0, 1, 2, 3, 1, 2, 3, 3,
    4, 1, 0, 3, 4, 2, 4, 4, 2, 3, 1, 1, 0, 0, 1, 1,
    2, 0, 2, 0, 0, 2, 0, 1, 1, 2, 0, 0, 1, 1, 4, 0,
};  /* byte at +0x14 */
static const uint32_t gpm2_driver_stats_15[48] = {
    2, 1, 3, 1, 4, 1, 2, 4, 2, 2, 2, 2, 2, 3, 2, 2,
    2, 2, 2, 2, 2, 2, 4, 4, 2, 2, 1, 2, 2, 2, 2, 3,
    3, 3, 3, 2, 2, 2, 3, 1, 2, 2, 3, 2, 2, 1, 3, 3,
};  /* byte at +0x15 */
static const uint32_t gpm2_driver_stats_16[48] = {
    4, 2, 2, 2, 4, 2, 3, 3, 2, 2, 2, 4, 3, 3, 1, 2,
    2, 3, 2, 2, 2, 3, 4, 4, 2, 2, 4, 2, 2, 3, 4, 3,
    3, 3, 2, 3, 2, 2, 3, 3, 3, 2, 4, 3, 2, 2, 2, 3,
};  /* byte at +0x16 */
static const uint32_t gpm2_driver_stats_18[48] = {
    25000, 10000, 50000, 50000, 100000, 25000, 25000, 100000, 25000, 50000, 20000, 200000, 250000, 200000, 25000, 25000,
    100000, 100000, 25000, 250000, 25000, 25000, 100000, 100000, 50000, 25000, 1000, 15000, 100000, 25000, 100000, 25000,
    25000, 200000, 50000, 50000, 25000, 50000, 10000, 25000, 0, 10000, 25000, 50000, 25000, 40000, 35000, 50000,
};  /* dword at +0x18 */
static const uint32_t gpm2_driver_stats_1c[48] = {
    100000, 100000, 250000, 50000, 500000, 50000, 250000, 500000, 25000, 100000, 25000, 500000, 250000, 500000, 250000, 25000,
    100000, 100000, 100000, 250000, 100000, 150000, 100000, 250000, 50000, 50000, 1000, 50000, 250000, 100000, 100000, 50000,
    25000, 150000, 50000, 100000, 25000, 100000, 50000, 25000, 0, 50000, 25000, 50000, 25000, 50000, 35000, 250000,
};  /* dword at +0x1c */
static const uint32_t gpm2_driver_stats_20[48] = {
    51, 0, 62, 0, 69, 0, 0, 63, 0, 0, 0, 80, 48, 32, 0, 0,
    0, 29, 0, 0, 142, 0, 102, 180, 0, 0, 16, 44, 0, 0, 25, 33,
    32, 19, 15, 0, 0, 0, 17, 18, 17, 0, 0, 0, 1, 0, 60, 11,
};  /* word at +0x20 */
static const uint32_t gpm2_driver_stats_22[48] = {
    13, 0, 0, 0, 19, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 1, 9, 0, 0, 0, 0, 0, 0, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};  /* word at +0x22 */
static const uint32_t gpm2_driver_stats_24[48] = {
    229, 0, 5, 0, 303, 0, 0, 60, 0, 0, 0, 63, 32, 17, 0, 0,
    0, 0, 0, 0, 90, 0, 142, 337, 0, 0, 1, 6, 0, 0, 63, 25,
    22, 5, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 9, 3,
};  /* word at +0x24 */
static const uint32_t gpm2_driver_stats_26[48] = {
    11, 0, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 1, 11, 0, 0, 0, 0, 0, 0, 5, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};  /* word at +0x26 */
static const uint32_t gpm2_driver_stats_28[48] = {
    14, 0, 0, 0, 23, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 2, 18, 0, 0, 0, 0, 0, 0, 4, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};  /* word at +0x28 */
static const uint32_t gpm2_driver_stats_2a[48] = {
    33, 0, 3, 0, 45, 0, 0, 18, 0, 0, 0, 18, 11, 8, 0, 0,
    0, 0, 0, 0, 34, 0, 39, 81, 0, 0, 1, 1, 0, 0, 14, 9,
    12, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 2,
};  /* word at +0x2a */
static const uint32_t gpm2_driver_stats_64[48] = {
    0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};  /* byte at +0x64 */

/* Season calendar extracted from oracle helper 0x438bd0: twenty stride-148
 * race records for the opening season. Strings occupy five twenty-byte slots;
 * the remaining constant words and bytes fill the record exactly as the oracle
 * stages them before each rep-movsl copy. */
typedef struct {
    char track[20];
    char name1[20];  /* record +0x1e */
    char name2[20];  /* record +0x32 */
    char team[20];   /* record +0x46 */
    char name3[20];  /* record +0x64 */
    uint16_t words[13];   /* ebp disps 128,124,122,120,58,54,52,50,20,14,12,10,6 in that order */
    uint8_t bytes[16];    /* ebp disps 28,27,26,25,24,23,22,18,17,16,8,7,4,3,2,1 in that order */
} gpm2_season_race_info;

static const gpm2_season_race_info gpm2_season_races[20] = {
    { "Interlagos", "Michael Schumacher", "Michael Schumacher", "Benetton", "Damon Hill",
      { 0, 1, 20, 921, 65535, 1, 20, 81, 81, 154, 500, 4729, 455 },
      { 71, 27, 51, 255, 255, 1, 20, 1, 38, 34, 1, 18, 249, 27, 1, 1 } },
    { "Buenos Aires", "Michael Schumacher", "Damon Hill", "Williams", "David Coulthard",
      { 7, 1, 30, 522, 0, 1, 53, 241, 552, 532, 500, 6526, 522 },
      { 72, 24, 48, 0, 0, 1, 30, 1, 53, 14, 1, 30, 7, 57, 0, 2 } },
    { "Imola", "Gerhard Berger", "Damon Hill", "Williams", "Michael Schumacher",
      { 8, 1, 29, 568, 0, 1, 27, 274, 548, 552, 500, 5512, 335 },
      { 63, 19, 47, 0, 0, 1, 21, 1, 40, 42, 1, 24, 7, 53, 0, 2 } },
    { "Catalunya", "Damon Hill", "Michael Schumacher", "Benetton", "Michael Schumacher",
      { 1, 1, 24, 531, 65535, 1, 21, 452, 809, 0, 500, 5190, 989 },
      { 65, 23, 47, 0, 0, 1, 17, 1, 35, 0, 1, 21, 8, 51, 0, 2 } },
    { "Monte Carlo", "Jean Alesi", "Michael Schumacher", "Benetton", "Damon Hill",
      { 12, 1, 24, 621, 65535, 1, 21, 952, 560, 372, 500, 3626, 62 },
      { 78, 27, 54, 0, 0, 1, 18, 1, 49, 55, 1, 21, 6, 68, 0, 1 } },
    { "Montreal", "Michael Schumacher", "Jean Alesi", "Ferrari", "Michael Schumacher",
      { 5, 1, 29, 174, 0, 1, 27, 661, 178, 887, 500, 4866, 927 },
      { 69, 21, 47, 0, 0, 1, 26, 1, 44, 31, 1, 28, 249, 43, 0, 3 } },
    { "Magny-Cours", "Michael Schumacher", "Michael Schumacher", "Benetton", "Damon Hill",
      { 9, 1, 20, 218, 0, 1, 17, 225, 282, 704, 500, 4664, 678 },
      { 72, 23, 47, 0, 0, 1, 16, 1, 38, 35, 1, 19, 249, 59, 0, 3 } },
    { "Silverstone", "Damon Hill", "Johnny Herbert", "Benetton", "Damon Hill",
      { 13, 1, 29, 752, 0, 1, 28, 124, 282, 640, 500, 5649, 100 },
      { 61, 19, 40, 0, 0, 1, 25, 1, 34, 3, 1, 27, 7, 43, 1, 3 } },
    { "Hockenheim", "Michael Schumacher", "Michael Schumacher", "Benetton", "Damon Hill",
      { 2, 1, 48, 824, 0, 1, 44, 385, 582, 272, 500, 7427, 211 },
      { 45, 15, 31, 0, 0, 1, 43, 1, 22, 37, 1, 46, 7, 3, 1, 2 } },
    { "Spa", "David Coulthard", "Michael Schumacher", "Benetton", "Gerhard Berger",
      { 3, 1, 53, 412, 0, 1, 54, 392, 117, 170, 500, 7656, 412 },
      { 44, 15, 31, 0, 0, 1, 57, 1, 35, 47, 1, 53, 250, 37, 1, 3 } },
    { "Monza", "Gerhard Berger", "Johnny Herbert", "Benetton", "David Coulthard",
      { 6, 1, 26, 419, 1, 1, 24, 462, 844, 754, 500, 6343, 930 },
      { 53, 17, 35, 0, 0, 1, 23, 1, 18, 2, 1, 25, 7, 13, 0, 4 } },
    { "Estoril", "David Coulthard", "David Coulthard", "Williams", "David Coulthard",
      { 11, 1, 23, 220, 0, 1, 20, 537, 608, 165, 500, 4767, 446 },
      { 71, 24, 49, 0, 0, 1, 20, 1, 41, 10, 1, 22, 7, 35, 0, 2 } },
    { "Nurburgring", "Michael Schumacher", "Michael Schumacher", "Benetton", "David Coulthard",
      { 2, 1, 21, 180, 1, 1, 18, 738, 871, 44, 500, 4966, 180 },
      { 67, 23, 47, 0, 0, 1, 20, 1, 39, 59, 1, 21, 5, 64, 1, 4 } },
    { "Aida", "Michael Schumacher", "Michael Schumacher", "Benetton", "David Coulthard",
      { 4, 1, 14, 23, 0, 1, 14, 11, 218, 693, 500, 4072, 23 },
      { 83, 29, 59, 0, 0, 1, 10, 1, 46, 1, 1, 14, 5, 61, 1, 2 } },
    { "Suzuka", "Michael Schumacher", "Michael Schumacher", "Benetton", "Michael Schumacher",
      { 4, 1, 42, 976, 1, 1, 38, 19, 209, 532, 500, 6411, 976 },
      { 53, 17, 34, 0, 0, 1, 37, 1, 55, 53, 1, 42, 5, 33, 1, 3 } },
    { "Melbourne", "", "", "", "",
      { 10, 9999, 9999, 9999, 0, 9999, 9999, 9999, 159, 491, 500, 5761, 421 },
      { 58, 20, 41, 0, 0, 1, 32, 1, 32, 50, 1, 33, 8, 55, 0, 2 } },
    { "Hungaroring", "Damon Hill", "Damon Hill", "Williams", "Damon Hill",
      { 14, 1, 20, 247, 0, 1, 16, 982, 258, 185, 500, 3750, 247 },
      { 77, 26, 50, 0, 0, 1, 18, 1, 48, 0, 1, 20, 5, 64, 1, 2 } },
    { "Adelaide", "Michael Schumacher", "Damon Hill", "Williams", "Damon Hill",
      { 10, 1, 17, 140, 0, 1, 15, 505, 179, 480, 500, 5220, 140 },
      { 81, 27, 57, 0, 0, 1, 16, 1, 47, 51, 1, 17, 251, 61, 0, 2 } },
    { "Jerez", "", "", "", "",
      { 1, 9999, 9999, 9999, 0, 0, 0, 0, 762, 689, 500, 5984, 40 },
      { 69, 23, 46, 0, 0, 1, 22, 1, 40, 26, 1, 25, 251, 42, 0, 3 } },
    { "Kyalami", "", "", "", "",
      { 20, 9999, 9999, 9999, 0, 0, 0, 0, 486, 320, 500, 5452, 578 },
      { 72, 23, 47, 0, 0, 1, 15, 1, 36, 45, 1, 17, 251, 51, 0, 3 } },
};


/* Track-table generation: the sixteen-iteration loop inside the initializer
 * at 0x42e6d2 writes baseline values into the stride-32 track table, then
 * helper 0x431410 overwrites several fields with hardcoded per-track data.
 * Entries whose class word at +0x14 is below two receive the prize-money
 * dword at +0x6; the rest keep zero. Where the baseline writes are dead
 * (overwritten before any read) the implementation notes the ordering but
 * writes final values directly. */
static const uint8_t gpm2_track_field_e[16] = {
    9, 4, 15, 4, 13, 6, 6, 13, 9, 4, 2, 2, 13, 13, 4, 13
};
static const uint8_t gpm2_track_field_14[16] = {
    2, 2, 2, 1, 0, 1, 2, 0, 2, 1, 1, 2, 1, 1, 0, 0
};
static const uint8_t gpm2_track_field_11[16] = {
    9, 6, 7, 5, 6, 4, 8, 3, 7, 7, 6, 7, 5, 4, 5, 6
};
static const uint8_t gpm2_track_field_d[16] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 2, 2, 14, 15
};
static const uint32_t gpm2_track_prize[16] = {
    0, 3000000, 0, 1500000, 2000000, 1000000, 4000000, 750000,
    0, 2250000, 1750000, 10000, 3500000, 2500000, 900000, 500000
};
static const uint16_t gpm2_track_word2[16] = {
    710, 670, 680, 675, 660, 730, 700, 640, 690, 720, 710, 695, 685, 640, 650, 700
};
static const uint16_t gpm2_track_word4[16] = {
    135, 125, 130, 153, 127, 157, 142, 126, 133, 153, 141, 123, 130, 130, 110, 175
};

/* Staff/seeded table helper 0x43a250: a flat array of 304 dwords consumed
 * sequentially across nineteen buckets of sixteen rows, written as words into
 * the stride-6 table at 0x6b2254. Negative entries become 0xffff words. */
static const int32_t gpm2_staff_seed_flat[304] = {
    15, 15, 15, 16, 16, 17, 16, 16, 15, 15, 14, 14, 13, 12, 10, 8,
    17, 18, 18, 19, 20, 21, 20, 19, 18, 18, 17, 17, 15, 13, 12, 11,
    35, 38, 41, 43, 42, 40, 42, 40, 39, 37, 35, 31, 27, 26, 23, 21,
    23, 25, 25, 27, 28, 28, 28, 27, 25, 24, 23, 21, 20, 19, 17, 15,
    11, 10, 10, 9, 9, 10, 11, 12, 13, 15, 13, 12, 11, 10, 9, 8,
    12, 13, 15, 15, 16, 14, 13, 13, 12, 12, 12, 11, 11, 11, 10, 9,
    5, 5, 5, 5, 5, 4, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3,
    5, 6, 7, 7, 8, 7, 6, 5, 5, 5, 4, 4, 3, 3, 3, 2,
    10, 10, 11, 12, 13, 13, 12, 12, 11, 10, 9, 8, 7, 6, 6, 5,
    10, 10, 10, 12, 13, 14, 12, 12, 11, 9, 8, 7, 6, 4, 3, 3,
    10, 9, 8, 7, 6, 5, 4, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    40, 41, 42, 41, 40, 39, 38, 37, 36, 35, 34, 33, 32, 31, 30, 29,
    12, 13, 13, 14, 14, 13, 14, 13, 12, 12, 13, 12, 11, 11, 11, 11,
    10, 12, 13, 13, 15, 17, 18, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    23, 25, 27, 28, 29, 31, 31, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    8, 7, 6, 5, 4, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    0, 7, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    0, 11, 13, 14, 15, 17, 17, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    20, 19, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};

/* Staff cost table generation from the new-game driver 0x42bf70, running
 * before the seed-table write: nineteen buckets of sixteen stride-6 entries,
 * the gate/cost dword at entry bytes 0-3. Per bucket the switch stages an
 * initial row-zero cost, a per-row increment, a periodic addition, a final
 * multiplier and the divisor; rows 1-14 copy forward cost[row-1]+increment,
 * plus the periodic addition when row is divisible, then row fifteen is row
 * fourteen times the multiplier. The trailing dword-zero write at byte 1470
 * (entry 245, through cap byte six of the static 0x715f80 table) is the
 * genuine pre-seed quirk, preserved here. */
static const struct {
    int32_t initial;
    int32_t increment;
    int32_t periodic;
    int32_t multiplier;
    int32_t divisor;
} gpm2_staff_cost_params[19] = {
    { 500, 200, 1000, 2, 4 },
    { 250, 50, 50, 2, 2 },
    { 5000, 1000, 1000, 2, 3 },
    { 1000, 500, 250, 2, 3 },
    { 500, 150, 100, 2, 3 },
    { 1000, 2500, 2000, 2, 4 },
    { 750, 100, 100, 2, 4 },
    { 500, 100, 1000, 2, 3 },
    { 250, 100, 250, 2, 4 },
    { 500, 250, 200, 2, 3 },
    { 3000, -100, 0, 2, 3 },
    { 500, 160, 0, 2, 3 },
    { 250, 50, 100, 2, 3 },
    { 5500, 2000, 0, 1, 3 },
    { 5500, 2000, 0, 1, 3 },
    { 250, 250, 0, 1, 3 },
    { 0, 20000, 0, 1, 3 },
    { 0, 1500, 0, 1, 3 },
    { 5000, 500, 0, 1, 3 },
};

static int32_t gpm2_staff_cost_read(const uint8_t *table, int32_t entry) {
    int32_t off = entry * 6;
    return (int32_t)((uint32_t)table[off] | ((uint32_t)table[off + 1] << 8) |
                     ((uint32_t)table[off + 2] << 16) | ((uint32_t)table[off + 3] << 24));
}

static void gpm2_staff_cost_write(uint8_t *table, int32_t entry, int32_t value) {
    int32_t off = entry * 6;
    uint32_t v = (uint32_t)value;
    table[off] = (uint8_t)(v & 0xffu);
    table[off + 1] = (uint8_t)((v >> 8) & 0xffu);
    table[off + 2] = (uint8_t)((v >> 16) & 0xffu);
    table[off + 3] = (uint8_t)((v >> 24) & 0xffu);
}

void gpm2_init_staff_cost_table(uint8_t *staff_table) {
    int32_t bucket;
    for (bucket = 0; bucket < 19; bucket++) {
        int32_t row;
        gpm2_staff_cost_write(staff_table, bucket * 16, gpm2_staff_cost_params[bucket].initial);
        for (row = 1; row < 15; row++) {
            int32_t cost = gpm2_staff_cost_read(staff_table, bucket * 16 + row - 1) +
                           gpm2_staff_cost_params[bucket].increment;
            gpm2_staff_cost_write(staff_table, bucket * 16 + row, cost);
            if (row % gpm2_staff_cost_params[bucket].divisor == 0) {
                gpm2_staff_cost_write(staff_table, bucket * 16 + row,
                                      gpm2_staff_cost_read(staff_table, bucket * 16 + row) +
                                      gpm2_staff_cost_params[bucket].periodic);
            }
        }
        gpm2_staff_cost_write(staff_table, bucket * 16 + 15,
                              gpm2_staff_cost_read(staff_table, bucket * 16 + 14) *
                              gpm2_staff_cost_params[bucket].multiplier);
    }
    /* Pre-seed zeroing write at byte 1470: the oracle computes it as 1434
     * plus six times byte fifteen of the static 0x715f80 cap table, whose
     * value is six - entry 245, bucket fifteen row five. */
    gpm2_staff_cost_write(staff_table, 239 + 6, 0);
}

void gpm2_init_staff_seed_table(uint8_t *staff_table) {
    int32_t flat = 0;
    int32_t bucket;
    for (bucket = 0; bucket < 19; bucket++) {
        int32_t row;
        for (row = 0; row < 16; row++) {
            uint8_t *ent = staff_table + 4 + (bucket * 16 + row) * 6;
            uint16_t word = (uint16_t)(gpm2_staff_seed_flat[flat] & 0xffff);
            ent[0] = (uint8_t)(word & 0xffu);
            ent[1] = (uint8_t)(word >> 8);
            flat++;
        }
    }
}

/* Sentinel passes from the pre-initializer driver 0x42bf70: eight staff-name
 * tables are scanned for placeholder entries beginning with a dash; each hit
 * writes a 0xffff word at the pass-specific entry and an 0xffffffff dword over
 * the entry upper bytes. The firing patterns are constant in the oracle because
 * the name tables are static data; they are reproduced here as extracted.
 * Before the seed write, one dword at byte offset 1470 is zeroed using cap
 * byte six of the static table at 0x715f80. */
static const uint8_t gpm2_staff_sentinel_fires[8][16] = {
    { 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
};
static const uint16_t gpm2_staff_sentinel_lea[8] = {
    0x210, 0x270, 0x2a0, 0x330, 0x300, 0x2d0, 0x360, 0x1e0,
};

void gpm2_init_staff_seed_sentinels(uint8_t *staff_table) {
    int32_t pass;
    /* Byte offsets here use the 0x6b2250 table base; seed words live four
     * bytes in. The pre-seed dword zero at offset 1470 is already covered
     * because the seed write overwrites it. */
    for (pass = 0; pass < 8; pass++) {
        int32_t i;
        for (i = 0; i < 16; i++) {
            if (gpm2_staff_sentinel_fires[pass][i]) {
                int32_t x = (i * 3 + gpm2_staff_sentinel_lea[pass]) * 2;
                int32_t b;
                staff_table[4 + x] = 0xff;
                staff_table[4 + x + 1] = 0xff;
                for (b = 0; b < 4; b++) {
                    staff_table[x + b] = 0xff;
                }
            }
        }
    }
}


/* Component-value helper 0x459eb0: sums staff-table words selected by the
 * component bytes at +0 through +0x12, each position indexing bucket-matched
 * rows of the stride-6 seed table (buckets zero through eighteen with the
 * seven/eight and eleven/twelve read pairs swapped, which is unobservable in
 * the sum). Adds the sign-extended component word at +0x76, the word+4
 * characteristic of the track-table entry indexed by the team-record byte
 * at +5 (oracle read 0x69def4 + byte*32), flag bonuses from component word
 * +0x14 - bits zero through eight adding 8,3,5,2,2,5,7,3,8 - and the final
 * constant 0xe8. */

/* Gate helper 0x49d1f0: threshold from component byte+2 scaled by twenty-five
 * plus 0x294, with ten added when the component word at +0x2a is six or twenty
 * when it is five. Returns one when the threshold is at least the supplied
 * amount. */
int32_t gpm2_component_affords(const uint8_t *component_table, int32_t team, int32_t slot,
                               int32_t amount) {
    const uint8_t *comp = component_table + team * GPM2_COMPONENT_TEAM_STRIDE + slot * GPM2_COMPONENT_SLOT_STRIDE;
    int32_t threshold = comp[0x02] * 25 + 0x294;
    int32_t w = (int16_t)(comp[0x2a] | (comp[0x2b] << 8));
    if (w == 6) {
        threshold += 10;
    } else if (w == 5) {
        threshold += 20;
    }
    return threshold >= amount ? 1 : 0;
}

/* Gate helper 0x49d290: weighted sum of component bytes - byte+1 by fourteen,
 * byte+0x11 by ten, byte+0xc by twenty-five, byte+0xb by eighteen - compared
 * against the team track word+2 characteristic minus 600. Returns one when
 * the weight is at least that reduced threshold. */
int32_t gpm2_component_weight_gate(const uint8_t *component_table, const uint8_t *team_records,
                                   const uint8_t *track_table, int32_t team, int32_t slot) {
    const uint8_t *comp = component_table + team * GPM2_COMPONENT_TEAM_STRIDE + slot * GPM2_COMPONENT_SLOT_STRIDE;
    const uint8_t *teamrec = team_records + team * GPM2_TEAM_RECORD_BYTES;
    const uint8_t *tent = track_table + teamrec[0x15] * 32;
    int32_t weight = comp[0x01] * 14 + comp[0x11] * 10 + comp[0x0c] * 25 + comp[0x0b] * 18;
    int32_t trackw2 = (int16_t)(tent[0x02] | (tent[0x03] << 8));
    return weight >= trackw2 - 0x258 ? 1 : 0;
}

/* Controlled-team enhancement block at 0x430751-0x430908: for every team
 * except the controlled one (team-record byte +0x1b equal one) and each seat,
 * weak components are enhanced. When the first gate fails, row two and row
 * six of the skill matrix gain their next sequential stat index bounded by
 * the gate caps, incrementing component bytes +2 and +6. When the second
 * gate fails, a rand-driven row choice - zero to row eleven, one to row
 * twelve, two to row seventeen, otherwise row one - gains the same, with the
 * component byte matching the chosen row incremented. */
void gpm2_init_tail_enhancements(uint8_t *team_records, uint8_t *component_table,
                                 const uint8_t *track_table, gpm2_rng_t *rng) {
    static const uint8_t rowmap[4] = { 0xb, 0xc, 0x11, 1 };
    int32_t team;
    for (team = 0; team < 14; team++) {
        uint8_t *rec = team_records + team * GPM2_TEAM_RECORD_BYTES;
        int32_t seat;
        if (rec[0x1b] == 1) {
            continue;
        }
        for (seat = 0; seat < 3; seat++) {
            const uint8_t *tent = track_table + rec[0x15] * 32;
            int32_t trackw2 = (int16_t)(tent[0x02] | (tent[0x03] << 8));
            uint8_t *comp = component_table + team * GPM2_COMPONENT_TEAM_STRIDE + seat * GPM2_COMPONENT_SLOT_STRIDE;
            if (!gpm2_component_affords(component_table, team, seat, trackw2)) {
                int32_t scan = gpm2_team_skill_scan(rec, 2);
                if ((int32_t)gpm2_team_skill_gate_row(2) - 1 > scan) {
                    scan++;
                    rec[0x63c + 2 * 16 + scan] = (uint8_t)scan;
                    comp[0x02]++;
                }
                scan = gpm2_team_skill_scan(rec, 6);
                if ((int32_t)gpm2_team_skill_gate_row(6) - 1 > scan) {
                    scan++;
                    rec[0x63c + 6 * 16 + scan] = (uint8_t)scan;
                    comp[0x06]++;
                }
            }
            if (!gpm2_component_weight_gate(component_table, team_records, track_table, team, seat)) {
                int32_t roll = gpm2_rand_below(rng, 4);
                int32_t row = roll < 3 ? rowmap[roll] : 1;
                int32_t scan = gpm2_team_skill_scan(rec, row);
                if ((int32_t)gpm2_team_skill_gate_row(row) - 1 > scan) {
                    scan++;
                    rec[0x63c + row * 16 + scan] = (uint8_t)scan;
                    comp[row]++;
                }
            }
        }
    }
}

int32_t gpm2_component_value(const uint8_t *component_table, const uint8_t *staff_table,
                             const uint8_t *team_records, const uint8_t *track_table,
                             int32_t team, int32_t slot) {
    static const uint8_t positions[19] = {
        0, 1, 2, 3, 4, 5, 6, 0xa, 7, 8, 9, 0xc, 0xb, 0xd, 0xe, 0xf, 0x10, 0x11, 0x12
    };
    static const uint8_t buckets[19] = {
        0, 1, 2, 3, 4, 5, 6, 10, 8, 7, 9, 12, 11, 13, 14, 15, 16, 17, 18
    };
    static const int32_t bonuses[9] = { 8, 3, 5, 2, 2, 5, 7, 3, 8 };
    const uint8_t *comp = component_table + team * GPM2_COMPONENT_TEAM_STRIDE + slot * GPM2_COMPONENT_SLOT_STRIDE;
    const uint8_t *teamrec = team_records + team * GPM2_TEAM_RECORD_BYTES;
    int32_t value = 0;
    int32_t k;
    int32_t flags;
    for (k = 0; k < 19; k++) {
        int32_t entry = buckets[k] * 16 + comp[positions[k]];
        const uint8_t *ent = staff_table + 4 + entry * 6;
        value += (int16_t)(ent[0] | (ent[1] << 8));
    }
    value += (int16_t)(comp[0x76] | (comp[0x77] << 8));
    {
        /* Oracle 0x45a0fe-0x45a127: team-record byte +5 times 32 selects
         * the track-table entry; the signed word at entry +4 is added.
         * The track table base is oracle 0x69def0 (stride 32), making the
         * read address 0x69def4 + byte*32 exactly. */
        int32_t track = teamrec[0x05];
        const uint8_t *tent = track_table + track * 32;
        value += (int16_t)(tent[0x04] | (tent[0x05] << 8));
    }
    flags = comp[0x14] | (comp[0x15] << 8);
    for (k = 0; k < 9; k++) {
        if (flags & (1 << k)) {
            value += bonuses[k];
        }
    }
    return value + 0xe8;
}

void gpm2_init_track_table(uint8_t *track_table) {
    int32_t i;
    int32_t b;
    for (i = 0; i < 16; i++) {
        uint8_t *ent = track_table + i * 32;
        /* Baseline loop writes (0x42e6d2): byte+0 index, word+2 0x352+i*5,
         * word+4 i+0xa, dword+6 4000, word+0xa 0x28, word+0xe i%0x18,
         * word+0x14 2, byte+0x10 zero, byte+0x11 i%0xa. The word+2, word+0xe,
         * word+0x14, byte+0x11 and dword+6 values are dead - overwritten in
         * the helper below before any read - so only the survivors are
         * written here. */
        ent[0x00] = (uint8_t)i;
        ent[0x04] = (uint8_t)((i + 0xa) & 0xff);
        ent[0x05] = (uint8_t)((i + 0xa) >> 8);
        ent[0x0a] = 0x28;
        ent[0x0b] = 0;
        ent[0x10] = 0;
        /* Helper 0x431410 writes. */
        ent[0x0e] = gpm2_track_field_e[i];
        ent[0x0f] = 0;
        ent[0x14] = gpm2_track_field_14[i];
        ent[0x15] = 0;
        ent[0x11] = gpm2_track_field_11[i];
        ent[0x0d] = gpm2_track_field_d[i];
        ent[0x02] = (uint8_t)(gpm2_track_word2[i] & 0xffu);
        ent[0x03] = (uint8_t)(gpm2_track_word2[i] >> 8);
        /* word+4 hardcoded overwrite comes after the helper loop in the
         * oracle; it replaces the baseline i+0xa written above. */
        ent[0x04] = (uint8_t)(gpm2_track_word4[i] & 0xffu);
        ent[0x05] = (uint8_t)(gpm2_track_word4[i] >> 8);
        /* Helper 0x430c60 writes word 1000 at +0x16 for every entry, then
         * overwrites six entries with per-track values. */
        ent[0x16] = 0xe8;
        ent[0x17] = 0x03;
        {
            static const uint16_t lapwords[16] = {
                0x5dc, 0x3e8, 0x514, 0x3e8, 0x3e8, 0x3e8, 0x578, 0x3e8,
                0x44c, 0x3e8, 0x3e8, 0x514, 0x514, 0x514, 0x3e8, 0x3e8
            };
            ent[0x16] = (uint8_t)(lapwords[i] & 0xffu);
            ent[0x17] = (uint8_t)(lapwords[i] >> 8);
        }
        {
            uint32_t prize = 0;
            if ((int16_t)gpm2_track_field_14[i] < 2) {
                prize = gpm2_track_prize[i];
            }
            for (b = 0; b < 4; b++) {
                ent[0x06 + b] = (uint8_t)(prize >> (b * 8));
            }
        }
    }
}

/* Helper 0x431780: scans the track table for the minimum and range of the
 * word+2 and word+4 characteristics, seeded with 10000/0 exactly like the
 * oracle. Outputs mirror globals 0x6909e8-0x6909f4. */
void gpm2_track_characteristic_bounds(const uint8_t *track_table,
                                      int32_t *out_min2, int32_t *out_range2,
                                      int32_t *out_min4, int32_t *out_range4) {
    int32_t max2 = 0;
    int32_t min2 = 10000;
    int32_t max4 = 0;
    int32_t min4 = 10000;
    int32_t i;
    for (i = 0; i < 16; i++) {
        const uint8_t *ent = track_table + i * 32;
        int32_t w2 = (int16_t)(ent[0x02] | (ent[0x03] << 8));
        int32_t w4 = (int16_t)(ent[0x04] | (ent[0x05] << 8));
        if (w2 > max2) max2 = w2;
        if (w2 < min2) min2 = w2;
        if (w4 > max4) max4 = w4;
        if (w4 < min4) min4 = w4;
    }
    *out_min2 = min2;
    *out_range2 = max2 - min2;
    *out_min4 = min4;
    *out_range4 = max4 - min4;
}

void gpm2_calendar_mutate4c8a80(uint8_t *count_byte, int16_t *order, uint8_t season_counter,
                                int16_t raceindex, gpm2_rng_t *rng,
                                gpm2_calendar_mutation_event4c8a80 *event) {
    int32_t venue_c = -2;
    int32_t slot_a = gpm2_rand_below(rng, 16);
    int32_t removed2 = -2;
    int32_t pos;
    int32_t venue_removed = -1;
    int32_t slot_b;
    int32_t venue_b;
    int32_t saved;
    int32_t counts[20];
    int32_t i, v;

    if (*count_byte == 0x11) {
        *count_byte = 0x10;
        do {
            pos = gpm2_rand_below(rng, 16);
        } while (pos == slot_a);
        venue_removed = order[pos];
        for (i = pos; i < 0x11; i++) {
            order[i] = order[i + 1];
        }
    }
    /* The venue-add branch at 0x4c8ac4-0x4c8b8f is unreachable in the
     * oracle: the entry jumps directly to the removal check at 0x4c8b94
     * and no direct, short or indirect jump anywhere in the executable
     * targets the branch. The season count can therefore never grow
     * through this pass; rotation happens only through the swaps below. */

    do {
        slot_b = gpm2_rand_below(rng, *count_byte);
    } while (slot_b == slot_a);

    venue_b = gpm2_rand_below(rng, 20);
    for (i = 0; i < *count_byte; i++) {
        if (order[i] == venue_b || venue_removed == venue_b ||
            order[slot_a] == venue_b || order[slot_b] == venue_b) {
            /* Oracle quirk: on a clash the scan index resets to zero and
             * the loop increment then advances it to one, so rescanning
             * never re-examines table index zero. Duplicates introduced
             * this way are corrected by the repair pass at the tail. */
            i = 0;
            venue_b++;
            if (venue_b == 0x14) {
                venue_b = 0;
            }
        }
    }

    saved = order[slot_a];
    order[slot_a] = (int16_t)venue_b;

    if (gpm2_rand_below(rng, 100) < 0x1e) {
        venue_c = gpm2_rand_below(rng, 20);
        for (i = 0; i < *count_byte; i++) {
            if (order[i] == venue_c || venue_removed == venue_c || venue_b == venue_c ||
                saved == venue_c || order[slot_a] == venue_c || order[slot_b] == venue_c) {
                i = 0;
                venue_c++;
                if (venue_c == 0x14) {
                    venue_c = 0;
                }
            }
        }
        removed2 = order[slot_b];
        order[slot_b] = (int16_t)venue_c;
    }

    memset(counts, 0, sizeof(counts));
    for (i = 0; i < *count_byte; i++) {
        counts[order[i]]++;
    }
    for (i = 0; i < *count_byte; i++) {
        if (counts[order[i]] > 1) {
            for (v = 0; v < 0x14; v++) {
                if (counts[v] == 0) {
                    /* Oracle no-op self-assignments: the duplicated value
                     * is copied back onto the venue locals unchanged. */
                    if (order[i] == venue_b) {
                        venue_b = order[i];
                    } else if (order[i] == venue_c) {
                        venue_c = order[i];
                    }
                    order[i] = (int16_t)v;
                    counts[v]++;
                    break;
                }
            }
        }
    }

    event->appended = 0;
    if (!(season_counter == 9 && *count_byte <= raceindex + 1)) {
        event->args[0] = 4;
        event->args[1] = 0;
        event->args[2] = 1;
        event->args[3] = 4;
        event->args[4] = venue_b;
        event->args[5] = saved;
        event->args[6] = venue_c;
        event->args[7] = removed2;
        event->args[8] = venue_removed;
        event->args[9] = -1;
        event->appended = 1;
    }
}

int32_t gpm2_gcf_read_career_block(const char *path, uint8_t career_block[0x60]) {
    /* Oracle order in FUN_004adb60: _lread 14 magic bytes, strncmp the first
     * five against "GPM: ", then two two-byte fields, then the 0x60-byte
     * career block. The oracle shows a dialog and returns zero when the
     * magic comparison fails; short reads leave the remainder of the oracle
     * .bss target unchanged, represented here by leaving the caller's
     * pre-zeroed block partially written. */
    uint8_t magic[14];
    uint8_t discard[4];
    FILE *handle = fopen(path, "rb");
    if (handle == 0) {
        return 0;
    }
    memset(magic, 0, sizeof(magic));
    if (fread(magic, 1, sizeof(magic), handle) != sizeof(magic) ||
        memcmp(magic, "GPM: ", 5) != 0) {
        fclose(handle);
        return 0;
    }
    if (fread(discard, 1, sizeof(discard), handle) != sizeof(discard)) {
        fclose(handle);
        return 0;
    }
    if (fread(career_block, 1, 0x60, handle) != 0x60) {
        fclose(handle);
        return 0;
    }
    fclose(handle);
    return 1;
}

void gpm2_fixture_order_from_career_block(const uint8_t career_block[0x60],
                                          int16_t fixture_order[20]) {
    int32_t i;
    memset(fixture_order, 0, 20 * sizeof(fixture_order[0]));
    for (i = 0; i < 16; i++) {
        fixture_order[i] = (int16_t)((uint16_t)career_block[0x3e + i * 2] |
                                     ((uint16_t)career_block[0x3e + i * 2 + 1] << 8));
    }
}

void gpm2_init_fixture_order(int16_t fixture_order[20]) {
    /* Live-oracle opening-career memory at 0x0069cf0e: sixteen signed words
     * ordering the twenty historical venue records into the 1996 calendar.
     * Record 15 is Melbourne, which makes it the first race. This is not a
     * runtime-generated opening permutation: byte-pinned FUN_004adb60 reads
     * the first 0x60-byte .gcf career block from file offset 0x12 into
     * 0x0069ced0, and the supplied DEFAULTS.GCF carries this exact word
     * sequence at file offset 0x50. The fixed values remain the shell's
     * controlled fallback until that loader is integrated. */
    static const int16_t opening_order[16] = {
        15, 0, 1, 12, 2, 4, 3, 5, 6, 7, 8, 16, 9, 10, 11, 14
    };
    memset(fixture_order, 0, 20 * sizeof(fixture_order[0]));
    memcpy(fixture_order, opening_order, sizeof(opening_order));
}

void gpm2_init_season_calendar(uint8_t *season_table) {
    static const uint8_t word_recoffs[13] = {
        0x14, 0x18, 0x1a, 0x1c, 0x5a, 0x5e, 0x60, 0x62, 0x80, 0x86, 0x88, 0x8a, 0x8e
    };
    static const uint8_t byte_recoffs[16] = {
        0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x82, 0x83, 0x84, 0x8c, 0x8d, 0x90, 0x91, 0x92, 0x93
    };
    int32_t race;
    for (race = 0; race < 20; race++) {
        const gpm2_season_race_info *info = &gpm2_season_races[race];
        uint8_t *rec = season_table + race * 148;
        int32_t i;
        memset(rec, 0, 148);
        memcpy(rec, info->track, strlen(info->track) + 1);
        memcpy(rec + 0x1e, info->name1, strlen(info->name1) + 1);
        memcpy(rec + 0x32, info->name2, strlen(info->name2) + 1);
        memcpy(rec + 0x46, info->team, strlen(info->team) + 1);
        memcpy(rec + 0x64, info->name3, strlen(info->name3) + 1);
        for (i = 0; i < 13; i++) {
            rec[word_recoffs[i]] = (uint8_t)(info->words[i] & 0xffu);
            rec[word_recoffs[i] + 1] = (uint8_t)(info->words[i] >> 8);
        }
        for (i = 0; i < 16; i++) {
            rec[byte_recoffs[i]] = info->bytes[i];
        }
        /* The oracle stages 0xff bytes at displacements 0x18/0x19 once before
         * the first copy and never rewrites them, so the staged values persist
         * into every race record at +0x7b/+0x7c. */
        rec[0x7b] = 0xff;
        rec[0x7c] = 0xff;
    }
}

void gpm2_init_tail_driver_stats(uint8_t *driver_records) {
    int32_t i;
    for (i = 0; i < 48; i++) {
        uint8_t *rec = driver_records + i * GPM2_DRIVER_RECORD_BYTES;
        uint32_t wage = gpm2_driver_stats_4[i];
        uint32_t d18 = gpm2_driver_stats_18[i];
        uint32_t d1c = gpm2_driver_stats_1c[i];
        int32_t b;
        for (b = 0; b < 4; b++) {
            rec[0x04 + b] = (uint8_t)(wage >> (b * 8));
            rec[0x18 + b] = (uint8_t)(d18 >> (b * 8));
            rec[0x1c + b] = (uint8_t)(d1c >> (b * 8));
        }
        rec[0x0a] = (uint8_t)gpm2_driver_stats_a[i];
        rec[0x0b] = (uint8_t)gpm2_driver_stats_b[i];
        rec[0x0c] = (uint8_t)gpm2_driver_stats_c[i];
        rec[0x0d] = (uint8_t)gpm2_driver_stats_d[i];
        rec[0x0e] = (uint8_t)(gpm2_driver_stats_e[i] & 0xffu);
        rec[0x0f] = (uint8_t)gpm2_driver_stats_f[i];
        rec[0x10] = (uint8_t)gpm2_driver_stats_10[i];
        rec[0x11] = (uint8_t)gpm2_driver_stats_11[i];
        rec[0x12] = (uint8_t)gpm2_driver_stats_12[i];
        rec[0x13] = (uint8_t)gpm2_driver_stats_13[i];
        rec[0x14] = (uint8_t)gpm2_driver_stats_14[i];
        rec[0x15] = (uint8_t)gpm2_driver_stats_15[i];
        rec[0x16] = (uint8_t)gpm2_driver_stats_16[i];
        rec[0x20] = (uint8_t)gpm2_driver_stats_20[i];
        rec[0x21] = (uint8_t)(gpm2_driver_stats_20[i] >> 8);
        rec[0x22] = (uint8_t)gpm2_driver_stats_22[i];
        rec[0x23] = (uint8_t)(gpm2_driver_stats_22[i] >> 8);
        rec[0x24] = (uint8_t)gpm2_driver_stats_24[i];
        rec[0x25] = (uint8_t)(gpm2_driver_stats_24[i] >> 8);
        rec[0x26] = (uint8_t)gpm2_driver_stats_26[i];
        rec[0x27] = (uint8_t)(gpm2_driver_stats_26[i] >> 8);
        rec[0x28] = (uint8_t)gpm2_driver_stats_28[i];
        rec[0x29] = (uint8_t)(gpm2_driver_stats_28[i] >> 8);
        rec[0x2a] = (uint8_t)gpm2_driver_stats_2a[i];
        rec[0x2b] = (uint8_t)(gpm2_driver_stats_2a[i] >> 8);
        rec[0x64] = (uint8_t)gpm2_driver_stats_64[i];
        /* Drivers twelve and forty carry two extra fields: a 3000000
         * dword at +0x2c and byte one at +0x30. */
        if (i == 12 || i == 40) {
            rec[0x2c] = (uint8_t)(3000000u & 0xffu);
            rec[0x2d] = (uint8_t)((3000000u >> 8) & 0xffu);
            rec[0x2e] = (uint8_t)((3000000u >> 16) & 0xffu);
            rec[0x2f] = 0;
            rec[0x30] = 1;
        }
    }
}


static const uint8_t gpm2_driver_ordering[48] = {
    4, 26, 2, 27, 0, 28, 29, 7, 30, 31, 32, 1, 12, 13, 33, 34,
    35, 19, 36, 18, 20, 6, 22, 23, 37, 38, 39, 40, 41, 42, 5, 21,
    25, 3, 11, 43, 44, 14, 15, 9, 16, 17, 45, 46, 47, 10, 8, 24
};

void gpm2_init_tail_driver_ordering(uint8_t *driver_records) {
    int32_t i;
    for (i = 0; i < GPM2_DRIVER_RECORD_COUNT; i++) {
        uint8_t val = i < 48 ? gpm2_driver_ordering[i] : 0;
        driver_records[i * GPM2_DRIVER_RECORD_BYTES + 0x68] = val;
    }
}

int32_t gpm2_nibble_adjust(int32_t a, int32_t b, int32_t position, int32_t weather) {
    int32_t fc = a & 7;
    if ((position == 2 || position == 0) && b > 2 && fc < 4) {
        fc++;
    }
    if (position == 3 || position == 1) {
        if (fc != 0) {
            fc--;
        }
        if (b > 2 && fc < 4 && a < 4) {
            fc++;
        }
    }
    if (weather >= 2 && fc > 0) {
        fc--;
    }
    return fc;
}

void gpm2_init_tail_nibble_pass(uint8_t *component_table, const uint8_t *driver_records,
                                int32_t team, int32_t seat, int32_t race_byte, int32_t weather) {
    int32_t count = gpm2_driver_pair_scan(driver_records, team, seat);
    if (count != 0) {
        const uint8_t *driver = driver_records + (count - 1) * GPM2_DRIVER_RECORD_BYTES;
        int32_t val = (int8_t)driver[0x0c];
        uint8_t *comp = component_table + team * GPM2_COMPONENT_TEAM_STRIDE + seat * GPM2_COMPONENT_SLOT_STRIDE;
        int32_t j;
        for (j = 0; j < 4; j++) {
            comp[0x89 + j] = (uint8_t)gpm2_nibble_adjust(race_byte, val, j, weather);
        }
    }
}

void gpm2_init_tail_str26_costs(uint8_t *table, uint32_t *budget_out) {
    static const uint32_t costs[5] = {13500000u, 9000000u, 6000000u, 2500000u, 750000u};
    int32_t i;
    *budget_out = (160000000u / 100u) * 85u;
    for (i = 0; i < 26; i++) {
        uint8_t *entry = table + i * 26;
        int32_t type = (int16_t)(entry[0x10] | (entry[0x11] << 8));
        uint32_t cost = costs[type];
        int32_t d;
        entry[4] = 0xe;
        entry[5] = 0;
        for (d = 0; d < 4; d++) {
            entry[6 + d] = 0;
            entry[0x12 + d] = (uint8_t)(cost >> (d * 8));
            entry[0x16 + d] = (uint8_t)(cost >> (d * 8));
        }
    }
}

int32_t gpm2_team_skill_scan(const uint8_t *rec, int32_t row) {
    /* Oracle helper 0x4c9950: matrix rows live at teamrec+0x63c because the
     * record base is 0x69eb30 - the oracle scan sums 0x69eb30 and 0x63c. It
     * scans for the first surviving 0x10 baseline
     * entry and returns one less than its index - the last filled position,
     * or minus one for an empty row. When no 0x10 survives the oracle falls
     * out of the loop with an unspecified register; sixteen is returned here
     * as the controlled boundary, which no first-init row can reach because
     * the gate caps are below sixteen. */
    int32_t k;
    for (k = 0; k < 16; k++) {
        if (rec[0x63c + row * 16 + k] == 0x10) {
            return k - 1;
        }
    }
    return 16;
}

/* Oracle 0x42b670 - the end-of-initializer free-agent driver generator,
 * called at 0x430b40 as the final act of the career initializer. Four
 * passes: free-agent baseline for drivers 48-77, seven star signings,
 * randomized stat passes over fourteen contracted drivers, and final
 * tweaks for twelve more. */

static void gpm2_put32le(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

static void gpm2_put16le(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
}

static const uint8_t gpm2_freeagent_tier[30] = {
    0, 1, 2, 2, 3, 4, 5, 6, 6, 7,
    0xc, 9, 9, 0xa, 0xb, 0xc, 0xd, 0xd, 0xe, 0xf,
    0xf, 0x10, 0x11, 0x12, 0x12, 4, 0x14, 9, 9, 9
};
static const uint8_t gpm2_randomized_contracted[14] = {
    0x19, 0x18, 0x15, 0x2d, 0x25, 0x29, 0x13, 0xa,
    0xe, 0xf, 0x10, 0x12, 0x23, 0x24
};
static const uint8_t gpm2_tweak_drivers[12] = {
    0x2b, 0x4b, 0x3b, 0x43, 0x3d, 0x49, 0x32, 0x36,
    0x33, 0x37, 0x3c, 0x44
};
static const uint8_t gpm2_tweak_ages[12] = {
    0x1e, 0x1a, 0x19, 0x21, 0x1d, 0x20,
    0x1c, 0x1e, 0x1e, 0x19, 0x1b, 0x19
};

/* Oracle setup chain, called inside the initializer at 0x430052-0x43005c
 * after the team loop: 0x4c95b0 then 0x4d1630 then 0x4c99d0. */

/* Oracle 0x4d1630: for teams 0-12 whose byte+0xb is not two, four words at
 * +0xe38/+0xe3a/+0xe3c/+0xe3e receive rand*10/32767 - 5 each. */
void gpm2_init_setup_team_words(uint8_t *team_records, gpm2_rng_t *rng) {
    int32_t team;
    for (team = 0; team < 13; team++) {
        uint8_t *rec = team_records + team * GPM2_TEAM_RECORD_BYTES;
        int32_t w;
        if (rec[0x0b] == 2) {
            continue;
        }
        for (w = 0; w < 4; w++) {
            int16_t v = (int16_t)(gpm2_msvc_rand(rng) * 10 / 32767 - 5);
            rec[0xe38 + w * 2] = (uint8_t)v;
            rec[0xe39 + w * 2] = (uint8_t)((uint16_t)v >> 8);
        }
    }
}

/* Oracle helpers 0x441650/0x4416b0/0x441710/0x441770: scan the first 32
 * records for byte+1 matching the team byte, returning the index or
 * fourteen when absent. */
static int32_t gpm2_personnel_lookup(const uint8_t *table, int32_t stride, int32_t teambyte) {
    int32_t i;
    for (i = 0; i < 32; i++) {
        if ((int8_t)table[i * stride + 1] == teambyte) {
            return i;
        }
    }
    return 14;
}

/* Oracle helper 0x4c9d00: collects teams 0-12 with byte+0xb equal zero into
 * (index, byte+0x778) pairs, sorts ascending by the zero-extended byte with the CRT
 * qsort, writes the sorted indices and returns the count minus one. The
 * reconstruction uses a stable insertion sort; first-init byte+0x778
 * values are constant per team so tie order follows team index, matching
 * the oracle for any tie-free input and documented otherwise. */
static int32_t gpm2_setup_sort_teams(const uint8_t *team_records, uint8_t *out) {
    int32_t idx[13];
    int32_t key[13];
    int32_t count = 0;
    int32_t team;
    int32_t i;
    int32_t j;
    for (team = 0; team < 13; team++) {
        const uint8_t *rec = team_records + team * GPM2_TEAM_RECORD_BYTES;
        if (rec[0x0b] == 0) {
            idx[count] = team;
            key[count] = rec[0x778];
            count++;
        }
    }
    for (i = 1; i < count; i++) {
        int32_t ti = idx[i];
        int32_t tk = key[i];
        for (j = i - 1; j >= 0 && key[j] > tk; j--) {
            idx[j + 1] = idx[j];
            key[j + 1] = key[j];
        }
        idx[j + 1] = ti;
        key[j + 1] = tk;
    }
    for (i = 0; i < count; i++) {
        out[i] = (uint8_t)idx[i];
    }
    return count - 1;
}

/* Oracle 0x4c99d0: personnel stat seeding. Teams sorted by byte+0x778 pick
 * tiered parameters by position - below three base 30/4/spread 20, below
 * six 10/3/20, below eleven 5/1/5, else 5/2/2. Four stats are rolled as
 * rand*spread/32767 + rand*2/32767 + base - rand*2/32767, the fourth with
 * the second base, then each is distributed across five consecutive word
 * slots capped at ten per slot in the four personnel tables. The oracle
 * prefill bytes three/four/0xff at a disjoint local are dead writes. */
void gpm2_init_setup_stat_seeding(uint8_t *team_records,
                                  uint8_t *linking_records,
                                  uint8_t *class2_records,
                                  uint8_t *class3_records,
                                  uint8_t *class4_records,
                                  gpm2_rng_t *rng) {
    uint8_t order[13];
    int32_t last = gpm2_setup_sort_teams(team_records, order);
    int32_t pos;
    for (pos = 0; pos <= last; pos++) {
        int32_t teambyte = (int8_t)order[pos];
        int32_t base;
        int32_t base2;
        int32_t spread;
        int32_t stats[4];
        int32_t s;
        int32_t j;
        if (pos < 3) {
            base = 30; base2 = 4; spread = 20;
        } else if (pos < 6) {
            base = 10; base2 = 3; spread = 20;
        } else if (pos < 11) {
            base = 5; base2 = 1; spread = 5;
        } else {
            base = 5; base2 = 2; spread = 2;
        }
        for (s = 0; s < 4; s++) {
            int32_t b = (s == 3) ? base2 : base;
            int32_t v = gpm2_msvc_rand(rng) * spread / 32767;
            v += gpm2_msvc_rand(rng) * 2 / 32767;
            v += b;
            v -= gpm2_msvc_rand(rng) * 2 / 32767;
            stats[s] = v;
        }
        {
            int32_t li = gpm2_personnel_lookup(linking_records, GPM2_LINKING_RECORD_BYTES, teambyte);
            int32_t c2 = gpm2_personnel_lookup(class2_records, GPM2_PERSONNEL_RECORD_BYTES, teambyte);
            int32_t c3 = gpm2_personnel_lookup(class3_records, GPM2_PERSONNEL_RECORD_BYTES, teambyte);
            int32_t c4 = gpm2_personnel_lookup(class4_records, GPM2_PERSONNEL_CLASS4_RECORD_BYTES, teambyte);
            for (j = 4; j >= 0; j--) {
                int32_t clamped[4];
                for (s = 0; s < 4; s++) {
                    clamped[s] = stats[s] < 10 ? stats[s] : 10;
                }
                gpm2_put16le(linking_records + li * GPM2_LINKING_RECORD_BYTES + 0x1c + j * 2, (uint16_t)clamped[0]);
                gpm2_put16le(class2_records + c2 * GPM2_PERSONNEL_RECORD_BYTES + 0x1c + j * 2, (uint16_t)clamped[1]);
                gpm2_put16le(class3_records + c3 * GPM2_PERSONNEL_RECORD_BYTES + 0x1c + j * 2, (uint16_t)clamped[2]);
                gpm2_put16le(class4_records + c4 * GPM2_PERSONNEL_CLASS4_RECORD_BYTES + 0x1e + j * 2, (uint16_t)clamped[3]);
                for (s = 0; s < 4; s++) {
                    stats[s] -= clamped[s];
                }
            }
        }
    }
}

/* Oracle 0x4c1130: per-team staff finance distribution. Three blocks cover
 * the class3, class1 and class2 personnel; each computes a weighted stat
 * sum and splits it by the team percentage words into record dwords.
 * Block A uses the class3 rating helper 0x4c1580 - the sign-extended byte
 * at class3 record +0x10 scaled by fifty plus the weighted stat words -
 * against the
 * team word at +0x39c. Blocks B and C compute the weighted sums inline,
 * scale them by three halves when the class byte (+0x2a for class1,
 * +0x2b for class2) is two, and split against the team words at +0x36c
 * and +0x384. Block C
 * additionally reduces the sum to 73 percent when the team has an eligible
 * driver pair through helper 0x4d14f0. Three trailing zero bytes land at
 * +0x626 through +0x628. */
static int32_t gpm2_finance_weighted_stats(const uint8_t *rec) {
    int32_t sum = 0;
    int32_t j;
    for (j = 0; j < 5; j++) {
        int16_t w = (int16_t)(rec[0x1c + j * 2] | (rec[0x1d + j * 2] << 8));
        sum += w * (j + 1) * 0x14;
    }
    return sum;
}

static int32_t gpm2_class3_rating(const uint8_t *class3_records, int32_t idx) {
    const uint8_t *rec;
    if (idx < 0 || idx >= 0x20) {
        idx = 0;
    }
    rec = class3_records + idx * GPM2_PERSONNEL_RECORD_BYTES;
    return (int8_t)rec[0x10] * 50 + gpm2_finance_weighted_stats(rec);
}

int32_t gpm2_race_session_finance_scan486cb7(uint8_t *team_records,
                                             const uint8_t *session_team_records,
                                             const uint8_t *class3_records,
                                             uint16_t network_flags,
                                             gpm2_race_finance_scan486cb7_out_t *out) {
    int32_t team;
    if (team_records == 0 || session_team_records == 0 || class3_records == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    for (team = 0; team < 13; team++) {
        const uint8_t *session = session_team_records + team * 0x62;
        uint8_t *trec = team_records + team * GPM2_TEAM_RECORD_BYTES;
        int16_t allocation_count = (int16_t)(session[0] | (session[1] << 8));
        int32_t idx = gpm2_personnel_lookup(class3_records, GPM2_PERSONNEL_RECORD_BYTES, team);
        int32_t score;
        if (idx < 0 || idx >= 0x20) {
            idx = 0;
        }
        if (allocation_count < 1 || (network_flags & 8u) != 0) {
            score = gpm2_class3_rating(class3_records, idx);
            out->simple_score_teams++;
        } else {
            int32_t slot;
            score = (int8_t)class3_records[idx * GPM2_PERSONNEL_RECORD_BYTES + 0x10] * 50;
            for (slot = 1; slot < 6; slot++) {
                int32_t offset = 0x2e + slot * 2;
                int16_t allocation = (int16_t)(session[offset] | (session[offset + 1] << 8));
                score += allocation * (slot + 1) * 0x14;
            }
            out->weighted_score_teams++;
        }
        score >>= 2;
        gpm2_put32le(trec + 0x606, (uint32_t)score);
        out->values[team] = score;
        out->teams_scanned++;
    }
    return 1;
}

static void gpm2_finance_split(uint8_t *trec, int32_t wordoff, int32_t sum,
                               int32_t out1, int32_t out2, int32_t out3) {
    int16_t w = (int16_t)(trec[wordoff] | (trec[wordoff + 1] << 8));
    int32_t first = w * sum / 100;
    int32_t second = (100 - w) * sum / 100;
    gpm2_put32le(trec + out1, (uint32_t)first);
    gpm2_put32le(trec + out2, (uint32_t)second);
    gpm2_put32le(trec + out3, (uint32_t)second);
}

void gpm2_init_finance_distribution(uint8_t *team_records,
                                    const uint8_t *linking_records,
                                    const uint8_t *class2_records,
                                    const uint8_t *class3_records,
                                    const uint8_t *driver_records,
                                    const uint8_t *component_table,
                                    int32_t team) {
    uint8_t *trec = team_records + team * GPM2_TEAM_RECORD_BYTES;
    int32_t idx;
    int32_t sum;
    /* Block A: class3 rating split by the linker-input word at +0x39c. */
    idx = gpm2_personnel_lookup((const uint8_t *)class3_records, GPM2_PERSONNEL_RECORD_BYTES, team);
    gpm2_finance_split(trec, 0x39c, gpm2_class3_rating(class3_records, idx), 0x602, 0x606, 0x60a);
    /* Block B: class1 weighted stats, scaled by three halves when byte +0x2a is two. */
    idx = gpm2_personnel_lookup((const uint8_t *)linking_records, GPM2_LINKING_RECORD_BYTES, team);
    if (idx < 0 || idx >= 0x20) {
        idx = 0;
    }
    sum = gpm2_finance_weighted_stats(linking_records + idx * GPM2_LINKING_RECORD_BYTES);
    if (trec[0x2a] == 2) {
        sum = sum * 3 >> 1;
    }
    gpm2_finance_split(trec, 0x36c, sum, 0x60e, 0x612, 0x616);
    /* Block C: class2 weighted stats, scaled by three halves when byte +0x2b is two and
     * reduced to 73 percent with an eligible driver pair. */
    idx = gpm2_personnel_lookup(class2_records, GPM2_PERSONNEL_RECORD_BYTES, team);
    if (idx < 0 || idx >= 0x20) {
        idx = 0;
    }
    sum = gpm2_finance_weighted_stats(class2_records + idx * GPM2_PERSONNEL_RECORD_BYTES);
    if (trec[0x2b] == 2) {
        sum = sum * 3 >> 1;
    }
    if (gpm2_tail_team_eligible(driver_records, component_table, team) != 0) {
        sum = sum * 73 / 100;
    }
    gpm2_finance_split(trec, 0x384, sum, 0x61a, 0x61e, 0x622);
    trec[0x626] = 0;
    trec[0x627] = 0;
    trec[0x628] = 0;
}

/* Oracle 0x455c60: the component curve helper, invoked once per team and
 * slot at the very end of the component loop iteration - after the constant
 * word writes, so its values overwrite the 36/72/103 constants wherever they
 * overlap. The count comes from the sign-extended word at +0x2a; the step is
 * 100 signed-divided by count minus one. Words at +0x1c + 2k receive
 * (k + 1) times the step for k below count; when the count is seven the
 * words at +0x22/+0x24/+0x26 are overwritten with 0x43/0x53/0x61. First
 * initialization has count seven everywhere, giving the final sequence
 * 16, 32, 48, 67, 83, 97, 112. */
void gpm2_component_curve_slot(uint8_t *comp) {
    int16_t count = (int16_t)(comp[0x2a] | (comp[0x2b] << 8));
    int32_t step;
    int32_t j;
    if (count - 1 == 0) {
        return;
    }
    step = 100 / (count - 1);
    for (j = 0; j < count; j++) {
        int16_t val = (int16_t)((j + 1) * step);
        comp[0x1c + j * 2] = (uint8_t)val;
        comp[0x1c + j * 2 + 1] = (uint8_t)((uint16_t)val >> 8);
    }
    if (count == 7) {
        comp[0x22] = 0x43; comp[0x23] = 0;
        comp[0x24] = 0x53; comp[0x25] = 0;
        comp[0x26] = 0x61; comp[0x27] = 0;
    }
}

void gpm2_init_component_curve(uint8_t *component_table) {
    int32_t i;
    for (i = 0; i < GPM2_TEAM_INIT_COUNT; i++) {
        int32_t k;
        for (k = 0; k < GPM2_COMPONENT_SLOTS; k++) {
            gpm2_component_curve_slot(component_table + i * GPM2_COMPONENT_TEAM_STRIDE + k * GPM2_COMPONENT_SLOT_STRIDE);
        }
    }
}

/* Oracle 0x42be60: the final initializer helper, called immediately after
 * the free-agent generator. Thirty drivers at indices 48-77 whose career
 * race-count word at +0x20 is zero receive twelve randomized bytes across
 * +0xb through +0x16, each rand times four over 32767 (values zero through
 * four). Byte +0x14 lies inside the fill range and is preserved through a
 * sign-extended save and restore. */
void gpm2_init_tail_freeagent_randomize(uint8_t *driver_records, gpm2_rng_t *rng) {
    int32_t i;
    for (i = 0; i < 0x1e; i++) {
        uint8_t *d = driver_records + (i + 0x30) * GPM2_DRIVER_RECORD_BYTES;
        if ((d[0x20] | (d[0x21] << 8)) == 0) {
            int8_t save = (int8_t)d[0x14];
            int32_t j;
            for (j = 0; j < 0xc; j++) {
                d[0xb + j] = (uint8_t)(gpm2_msvc_rand(rng) * 4 / 32767);
            }
            d[0x14] = (uint8_t)save;
        }
    }
}

/* Oracle 0x407a50: saturating team-budget adjustment over the dword at
 * team record +0x9bc. Positive amounts that wrap saturate to 0xffffffff
 * (return 2); negative amounts that underflow clamp to zero (return 3);
 * a zero amount returns 3 without writing; otherwise the sum is written
 * and a zero result also returns 3. */
int32_t gpm2_team_budget_add(uint8_t *team_records, int32_t team, int32_t amount) {
    uint8_t *trec = team_records + team * GPM2_TEAM_RECORD_BYTES;
    uint32_t budget = (uint32_t)trec[0x9bc] | ((uint32_t)trec[0x9bd] << 8) |
                      ((uint32_t)trec[0x9be] << 16) | ((uint32_t)trec[0x9bf] << 24);
    uint32_t sum;
    if (amount > 0 && budget + (uint32_t)amount < budget) {
        trec[0x9bc] = 0xff; trec[0x9bd] = 0xff; trec[0x9be] = 0xff; trec[0x9bf] = 0xff;
        return 2;
    }
    if (amount < 0 && budget < (uint32_t)(-amount)) {
        trec[0x9bc] = 0; trec[0x9bd] = 0; trec[0x9be] = 0; trec[0x9bf] = 0;
        return 3;
    }
    if (amount == 0) {
        return 3;
    }
    sum = budget + (uint32_t)amount;
    trec[0x9bc] = (uint8_t)sum;
    trec[0x9bd] = (uint8_t)(sum >> 8);
    trec[0x9be] = (uint8_t)(sum >> 16);
    trec[0x9bf] = (uint8_t)(sum >> 24);
    if (sum != 0) {
        return 0;
    }
    return 3;
}

/* Oracle 0x456dc0: switch-based component byte accessor. Rows zero through
 * eighteen map identically onto component bytes zero through eighteen (the
 * oracle switch is a compiler artifact of a source-level dispatch). Mode one
 * writes the value byte; every mode returns the byte at the target. */
int32_t gpm2_component_byte_access(uint8_t *component_table, int32_t team,
                                   int32_t slot, int32_t row,
                                   int32_t value, int32_t mode) {
    uint8_t *comp = component_table + team * GPM2_COMPONENT_TEAM_STRIDE + slot * GPM2_COMPONENT_SLOT_STRIDE;
    if (row < 0 || row > 0x12) {
        return 0;
    }
    if (mode == 1) {
        comp[row] = (uint8_t)value;
    }
    return comp[row];
}

/* Oracle 0x4c9870: rebuilds the component flags word +0x14 for one slot.
 * Bit positions zero through eight are set when the corresponding mask bit
 * of the global season word is clear and the team byte at +0xd20 + bit is
 * positive. First initialization has the mask word at 0x1df (bits 0-8 all
 * set), which makes every bit of the flags word zero. */
void gpm2_init_component_flags_word(uint8_t *component_table, uint8_t *team_records,
                                    int32_t team, int32_t slot, uint16_t mask) {
    uint8_t *comp = component_table + team * GPM2_COMPONENT_TEAM_STRIDE + slot * GPM2_COMPONENT_SLOT_STRIDE;
    uint8_t *trec = team_records + team * GPM2_TEAM_RECORD_BYTES;
    uint16_t flags = 0;
    int32_t bit;
    for (bit = 0; bit < 9; bit++) {
        if ((mask & (uint16_t)(1u << bit)) == 0 && (int8_t)trec[0xd20 + bit] > 0) {
            flags |= (uint16_t)(1u << bit);
        }
    }
    comp[0x14] = (uint8_t)flags;
    comp[0x15] = (uint8_t)(flags >> 8);
}

/* Oracle 0x460130: sums staff-table words indexed by row times sixteen plus
 * the component byte of each row. Reads use the pure mode so no writes. */
int32_t gpm2_component_staff_sum(const uint8_t *component_table, const uint8_t *staff_table,
                                 int32_t team, int32_t slot) {
    const uint8_t *comp = component_table + team * GPM2_COMPONENT_TEAM_STRIDE + slot * GPM2_COMPONENT_SLOT_STRIDE;
    int32_t sum = 0;
    int32_t row;
    for (row = 0; row < 19; row++) {
        int32_t idx = comp[row] + row * 16;
        const uint8_t *ent = staff_table + idx * 6;
        sum += (int32_t)((uint32_t)ent[0] | ((uint32_t)ent[1] << 8) |
                         ((uint32_t)ent[2] << 16) | ((uint32_t)ent[3] << 24));
    }
    return sum;
}

/* Oracle 0x475390: routes the staff cost into the team budget through the
 * signed scan and the budget adjustment. Costs for x15 values above nine
 * other than 0x1c and 0x1e are subtracted. */
void gpm2_staff_cost_route(uint8_t *team_records, int32_t team, int32_t x15, int32_t value) {
    if (x15 > 9 && x15 != 0x1c && x15 != 0x1e) {
        gpm2_team_budget_add(team_records, team, -value);
    } else {
        gpm2_team_budget_add(team_records, team, value);
    }
}

/* Oracle 0x4c95b0: the team component-byte randomization. Teams are sorted
 * by byte +0x778 exactly as in the stat seeding; rows zero through eighteen
 * receive random-fill counts tiered by sorted position against the static
 * gate table, clamped to the per-row cap (gate minus one, the prologue array
 * at oracle 0x69ced4) and to zero. The fill value written is the scan length
 * when it is below the cap, otherwise the cap itself - the oracle scans the
 * same pure function twice and keeps the second result, which is identical.
 * Slot zero is filled per row, then copied over slots one and two; the
 * per-slot nibble pass and the staff-cost routing follow in oracle order. */
void gpm2_init_matrix_randomize(uint8_t *component_table, uint8_t *team_records,
                                const uint8_t *driver_records, uint8_t *staff_table,
                                gpm2_rng_t *rng) {
    uint8_t order[13];
    int32_t last = gpm2_setup_sort_teams(team_records, order);
    int32_t pos;
    for (pos = 0; pos <= last; pos++) {
        int32_t teambyte = (int8_t)order[pos];
        int32_t row;
        for (row = 0; row < 19; row++) {
            int32_t cap;
            if (pos < 3) {
                cap = gpm2_team_skill_gate[row];
                if (gpm2_msvc_rand(rng) * 10 / 32767 == 1) {
                    cap -= gpm2_msvc_rand(rng) * 3 / 32767;
                }
            } else if (pos < 6) {
                cap = gpm2_team_skill_gate[row];
                if (gpm2_msvc_rand(rng) * 2 / 32767 == 1) {
                    cap -= gpm2_msvc_rand(rng) * 5 / 32767;
                }
            } else if (pos < 11) {
                cap = (int32_t)gpm2_team_skill_gate[row] - gpm2_msvc_rand(rng) * 7 / 32767;
            } else {
                cap = (int32_t)gpm2_team_skill_gate[row] - gpm2_msvc_rand(rng) * 6 / 32767;
            }
            {
                int32_t rowcap = (int8_t)(gpm2_team_skill_gate[row] - 1);
                if (cap > rowcap) {
                    cap = rowcap;
                }
            }
            if (cap < 0) {
                cap = 0;
            }
            {
                int32_t scan = gpm2_team_skill_scan(team_records + teambyte * GPM2_TEAM_RECORD_BYTES, row);
                int32_t val = scan < cap ? scan : cap;
                gpm2_component_byte_access(component_table, teambyte, 0, row, val, 1);
            }
        }
        gpm2_init_component_flags_word(component_table, team_records, teambyte, 0, 0x1df);
        {
            uint8_t *base = component_table + teambyte * GPM2_COMPONENT_TEAM_STRIDE;
            memcpy(base + GPM2_COMPONENT_SLOT_STRIDE, base, GPM2_COMPONENT_SLOT_STRIDE);
            memcpy(base + GPM2_COMPONENT_SLOT_STRIDE * 2, base, GPM2_COMPONENT_SLOT_STRIDE);
        }
        gpm2_init_tail_nibble_pass(component_table, driver_records, teambyte, 0, 0, 0);
        gpm2_init_tail_nibble_pass(component_table, driver_records, teambyte, 1, 0, 0);
        gpm2_init_tail_nibble_pass(component_table, driver_records, teambyte, 2, 0, 0);
        {
            int32_t sum = gpm2_component_staff_sum(component_table, staff_table, teambyte, 0);
            gpm2_staff_cost_route(team_records, teambyte, 0xf, sum * 3);
        }
    }
}

/* Oracle initializer prologue loop at 0x42d7c7: team byte +0x778 receives
 * the team index from a hardcoded identity byte array. The ordering array
 * is identity at first initialization; the sort keys change only during
 * season rollovers. */
void gpm2_init_team_order778(uint8_t *team_records) {
    int32_t i;
    for (i = 0; i < GPM2_TEAM_INIT_COUNT; i++) {
        team_records[i * GPM2_TEAM_RECORD_BYTES + 0x778] = (uint8_t)i;
    }
}

void gpm2_init_freeagent_drivers(uint8_t *driver_records, gpm2_rng_t *rng) {
    int32_t i;
    int32_t j;
    uint8_t *d;
    uint8_t *slot;
    int32_t idx;
    int32_t n;
    /* Pass one: drivers 48-77 become free agents. */
    for (i = 48; i < 78; i++) {
        d = driver_records + i * 174;
        d[0x00] = (uint8_t)i;
        d[0x01] = 0xe;
        d[0x68] = (uint8_t)i;
        d[0x0a] = (uint8_t)((int32_t)(gpm2_msvc_rand(rng) * 6 / 32767) + 0x12);
        gpm2_put32le(d + 0x04, 10000);
        gpm2_put32le(d + 0x18, 500);
        gpm2_put32le(d + 0x1c, 5000);
        d[0x02] = 2;
        d[0x29] = 0;
        d[0x28] = 0;
        d[0x69] = gpm2_freeagent_tier[i - 48];
        d[0x5f] = 0xff;
        memset(d + 0x3c, 0xff, 0x11);
    }
    /* Pass two: seven star signings picked from drivers 30-60. The oracle
     * rerolls while byte+0x30 is set, so each star is unique. */
    for (i = 0; i < 7; i++) {
        for (;;) {
            idx = gpm2_msvc_rand(rng) * 30 / 32767 + 0x1e;
            slot = driver_records + idx * 174;
            if (slot[0x30] == 0) {
                break;
            }
        }
        n = gpm2_msvc_rand(rng) * 6 / 32767;
        if (n >= 7) {
            n = 7;
        }
        if (n <= 1) {
            n = 1;
        }
        slot[0x30] = 1;
        gpm2_put32le(slot + 0x2c, 500000 * n);
        gpm2_put32le(slot + 0x18, 0);
        gpm2_put32le(slot + 0x1c, 0);
        gpm2_put32le(slot + 0x04, 500000 * n);
    }
    /* Pass three: fourteen contracted drivers get randomized stats. */
    for (i = 0; i < 14; i++) {
        idx = gpm2_randomized_contracted[i];
        d = driver_records + idx * 174;
        d[0x68] = 0x63;
        d[0x0a] = (uint8_t)((int32_t)(gpm2_msvc_rand(rng) * 5 / 32767) + 0x12);
        for (j = 0; j < 12; j++) {
            d[0x0b + j] = (uint8_t)(gpm2_msvc_rand(rng) * 2 / 32767);
        }
        d[0x14] = 0;
        gpm2_put16le(d + 0x20, 0);
        d[0x29] = 0;
        d[0x28] = 0;
    }
    /* Pass four: twelve drivers get preset ages and random bytes+0x14. */
    for (i = 0; i < 12; i++) {
        idx = gpm2_tweak_drivers[i];
        d = driver_records + idx * 174;
        d[0x0a] = gpm2_tweak_ages[i];
        d[0x14] = (uint8_t)((int32_t)(gpm2_msvc_rand(rng) * 3 / 32767) + 1);
    }
    /* Final zero bytes at oracle 0x6adbd7 (driver0+0xb7) and 0x6af7b5
     * (driver42+9) - written absolute at the very end. */
    driver_records[0xb7] = 0;
    driver_records[0x1c95] = 0;
}

uint8_t gpm2_team_skill_gate_row(int32_t row) {
    return gpm2_team_skill_gate[row];
}

void gpm2_init_tail_team_zero_pass(uint8_t *team_records, uint8_t *driver_records) {
    int32_t team;
    int32_t j;
    int32_t i;
    for (team = 0; team < 14; team++) {
        uint8_t *rec = team_records + team * GPM2_TEAM_RECORD_BYTES;
        rec[0xaf6] = 0;
        rec[0xaf7] = 0;
        rec[0xaf4] = 0;
        rec[0xaf5] = 0;
        rec[0x1ee] = 0;
        for (j = 0; j < 19; j++) {
            rec[0x9c + j] = 0;
            rec[0xc2 + j] = 0;
            if (rec[0x3d + j] == rec[0xaf + j]) {
                if (gpm2_team_skill_gate[j] - 1 != gpm2_team_skill_scan(rec, j)) {
                    rec[0x3d + j] = 0;
                }
            }
        }
        gpm2_init_tail_finance_settle(team_records, driver_records, team);
        rec[0x782] = 0;
        rec[0x783] = 0;
        rec[0x784] = 0;
    }
    /* Oracle calls 0x430f10 here - controlled boundary. */
    for (i = 0; i < GPM2_DRIVER_RECORD_COUNT; i++) {
        memset(driver_records + i * GPM2_DRIVER_RECORD_BYTES + 0x3c, 0xff, 0x11);
    }
}

void gpm2_init_tail_str26_generation(uint8_t *table, gpm2_rng_t *rng) {
    int32_t quota[6];
    int32_t i;
    quota[0] = 6;
    quota[1] = 5;
    quota[2] = 4;
    quota[3] = 5;
    quota[4] = 6;
    quota[5] = 0;
    for (i = 0; i < 26; i++) {
        uint8_t *entry = table + i * 26;
        int32_t type;
        int32_t off1;
        int32_t word0 = 0;
        int32_t word1 = 0;
        /* quota[5] aliases the second offset local in the oracle stack
         * frame: a type-5 draw tests and decrements that alias before the
         * fresh draw overwrites it. */
        do {
            type = (int32_t)(gpm2_msvc_rand(rng) * 5) / 32767;
        } while (quota[type] == 0);
        quota[type]--;
        off1 = (int32_t)(gpm2_msvc_rand(rng) * 3) / 32767 - 1;
        quota[5] = (int32_t)(gpm2_msvc_rand(rng) * 3) / 32767 - 1;
        switch (type) {
        case 0:
            word0 = off1 + 5;
            word1 = quota[5] + 0xd;
            break;
        case 1:
            word0 = off1 + 3;
            word1 = quota[5] + 0xb;
            break;
        case 2:
            word0 = off1 + 7;
            word1 = quota[5] + 7;
            break;
        case 3:
            word0 = off1 + 0xa;
            word1 = quota[5] + 5;
            break;
        default:
            word0 = off1 + 0xd;
            word1 = quota[5] + 2;
            type = 4;
            break;
        }
        entry[0xa] = (uint8_t)word0;
        entry[0xb] = (uint8_t)((uint16_t)word0 >> 8);
        entry[0xc] = (uint8_t)word1;
        entry[0xd] = (uint8_t)((uint16_t)word1 >> 8);
        entry[0x10] = (uint8_t)type;
        entry[0x11] = (uint8_t)((uint16_t)type >> 8);
    }
}

int32_t gpm2_driver_pair_scan(const uint8_t *driver_records, int32_t team, int32_t seat) {
    int32_t i;
    for (i = 0; i < GPM2_DRIVER_RECORD_COUNT; i++) {
        const uint8_t *rec = driver_records + i * GPM2_DRIVER_RECORD_BYTES;
        if (rec[0x01] == (uint8_t)team && rec[0x02] == (uint8_t)seat) {
            return i + 1;
        }
    }
    return 0;
}

int32_t gpm2_tail_team_eligible(const uint8_t *driver_records, const uint8_t *component_table, int32_t team) {
    const uint8_t *comp = component_table + team * GPM2_COMPONENT_TEAM_STRIDE;
    int16_t word;
    if (gpm2_driver_pair_scan(driver_records, team, 2) == 0) {
        return 0;
    }
    word = (int16_t)(comp[0x19a] | (comp[0x19b] << 8));
    if (word < 0) {
        return 0;
    }
    if (comp[0x1a8] == 0) {
        return 0;
    }
    return 1;
}

/* Seat-record baseline slice of the master data initialiser FUN_0042cc20.
 * Oracle 0x42fc00-0x430046 runs inside the thirteen-team loop with a
 * three-seat inner loop: each 144-byte seat record at team*432+seat*144
 * from base 0x6b4780 receives a twenty-byte name-field clear at +0x56,
 * zeroed words at +0x3e/+0x40/+0x7a/+0x76 and the eligibility mask word
 * +0x14, and the constant words 0x37/0x3e/0x5a at +0x16/+0x18/+0x1a, 7 at
 * +0x2a, 0x24/0x48/0x67 at +0x1c/+0x1e/+0x26. The derived words use the
 * genuine helper arithmetic: FUN_004e26c0 writes +0x2c as
 * (word+0x74 - threshold) / 10 + 0x37 with truncating signed division and
 * FUN_0046d020 writes +0x72 as 0x84 - trunc2(word+0x74 - 0x1f4); at this
 * point in oracle order word +0x74 is still zero, the score store into
 * +0x74 happens in the later loop at 0x4305d6. The oracle loop at
 * 0x4304dc then writes the nineteen-word array 0x64 at +0x2e stride two
 * per team. FUN_00459eb0 is pure and its first-inner-loop result is
 * discarded; FUN_0046ee00 zeroes its six stride-three markers and its
 * network tail is inactive in first initialization, while FUN_00455c60
 * supplies the genuine final curve overwrite. */
static void gpm2_career_wr16(uint8_t *rec, int32_t off, int32_t value) {
    rec[off] = (uint8_t)(value & 0xff);
    rec[off + 1] = (uint8_t)((value >> 8) & 0xff);
}

void gpm2_init_seat_record_baseline(uint8_t *seat_records, int16_t threshold) {
    int32_t team;
    int32_t seat;
    int32_t i;
    for (team = 0; team < GPM2_TEAM_INIT_COUNT; team++) {
        for (seat = 0; seat < 3; seat++) {
            uint8_t *rec = seat_records + (team * 3 + seat) * 144;
            int32_t half;
            memset(rec + 0x56, 0, 0x14);
            gpm2_career_wr16(rec, 0x3e, 0);
            gpm2_career_wr16(rec, 0x40, 0);
            gpm2_career_wr16(rec, 0x16, 0x37);
            gpm2_career_wr16(rec, 0x18, 0x3e);
            gpm2_career_wr16(rec, 0x1a, 0x5a);
            gpm2_career_wr16(rec, 0x2a, 7);
            gpm2_career_wr16(rec, 0x1c, 0x24);
            gpm2_career_wr16(rec, 0x1e, 0x48);
            gpm2_career_wr16(rec, 0x26, 0x67);
            gpm2_career_wr16(rec, 0x7a, 0);
            gpm2_career_wr16(rec, 0x76, 0);
            gpm2_career_wr16(rec, 0x14, 0);
            /* FUN_004e26c0/FUN_0046d020 with word+0x74 still zero. */
            gpm2_career_wr16(rec, 0x2c, (0 - (int32_t)threshold) / 10 + 0x37);
            half = (0 - 0x1f4) / 2;
            gpm2_career_wr16(rec, 0x72, 0x84 - half);
        }
    }
    for (team = 0; team < GPM2_TEAM_INIT_COUNT; team++) {
        for (seat = 0; seat < 3; seat++) {
            uint8_t *rec = seat_records + (team * 3 + seat) * 144;
            for (i = 0; i < 19; i++) {
                gpm2_career_wr16(rec, 0x2e + i * 2, 0x64);
            }
        }
    }
}

void gpm2_init_tail_team_words(uint8_t *team_records, const uint8_t *driver_records,
                               const uint8_t *component_table, int32_t team) {
    uint8_t *rec = team_records + team * GPM2_TEAM_RECORD_BYTES;
    int32_t eligible = gpm2_tail_team_eligible(driver_records, component_table, team);
    uint16_t first = eligible ? 0x15e : 0;
    uint16_t second = eligible ? 0xc8 : 0;
    rec[0xafa] = (uint8_t)first;
    rec[0xafb] = (uint8_t)(first >> 8);
    rec[0xafc] = (uint8_t)second;
    rec[0xafd] = (uint8_t)(second >> 8);
}

void gpm2_team_ledger_update(uint8_t *team_records, int32_t team, int32_t mode, int32_t amount) {
    uint8_t *rec = team_records + team * GPM2_TEAM_RECORD_BYTES;
    if (mode <= 2) {
        if (mode == 1) {
            memset(rec + 0xa6a, 0, 0x80);
        }
        memset(rec + 0x9ea, 0, 0x80);
        return;
    }
    {
        int32_t *slot1 = (int32_t *)(void *)(rec + 0x9ea + mode * 4);
        int32_t *slot2 = (int32_t *)(void *)(rec + 0xa6a + mode * 4);
        *slot1 += amount;
        *slot2 += amount;
    }
}

void gpm2_init_tail_driver_assignments(uint8_t *driver_records) {
    int32_t i;
    for (i = 0; i < 48; i++) {
        uint8_t *rec = driver_records + i * GPM2_DRIVER_RECORD_BYTES;
        rec[0x01] = gpm2_driver_assign_team[i];
        rec[0x02] = gpm2_driver_assign_slot[i];
        rec[0x69] = gpm2_driver_assign_b69[i];
    }
}

void gpm2_init_postloop_component_names(uint8_t *component_table,
                                        const uint8_t *team_records,
                                        const char *team_names) {
    int32_t i;
    int32_t k;
    for (i = 0; i < GPM2_TEAM_INIT_COUNT; i++) {
        const uint8_t *rec = team_records + i * GPM2_TEAM_RECORD_BYTES;
        int32_t name_index = rec[0];
        const char *name = team_names + name_index * 20;
        for (k = 0; k < GPM2_COMPONENT_SLOTS; k++) {
            uint8_t *comp = component_table + i * GPM2_COMPONENT_TEAM_STRIDE + k * GPM2_COMPONENT_SLOT_STRIDE;
            int16_t word = (int16_t)(comp[0x7a] | (comp[0x7b] << 8));
            sprintf((char *)comp + 0x6a, "%c%c%.2d", name[0], name[1], word + 1);
        }
    }
}

void gpm2_init_postloop_team_zero_words(uint8_t *team_records) {
    int32_t i;
    int32_t j;
    for (i = 0; i < GPM2_TEAM_INIT_COUNT; i++) {
        uint8_t *rec = team_records + i * GPM2_TEAM_RECORD_BYTES;
        for (j = 0; j < 26; j++) {
            rec[0x19c + j * 2] = 0;
            rec[0x19d + j * 2] = 0;
        }
    }
}

void gpm2_init_postloop_component_words(uint8_t *component_table) {
    int32_t i;
    int32_t j;
    for (i = 0; i < GPM2_TEAM_INIT_COUNT; i++) {
        uint8_t *block = component_table + i * GPM2_COMPONENT_TEAM_STRIDE;
        for (j = 0; j < 19; j++) {
            block[0x2e + j * 2] = 0x64;
            block[0x2f + j * 2] = 0;
            block[0xbe + j * 2] = 0x64;
            block[0xbf + j * 2] = 0;
            block[0x14e + j * 2] = 0x64;
            block[0x14f + j * 2] = 0;
        }
    }
}

void gpm2_init_postloop_linking(uint8_t *linking_records,
                                uint8_t *class2_records,
                                uint8_t *class3_records,
                                uint8_t *class4_records,
                                gpm2_rng_t *rng) {
    int32_t i;
    for (i = 13; i < 32; i++) {
        gpm2_postloop_linking_one(linking_records + i * GPM2_LINKING_RECORD_BYTES,
                                  GPM2_LINKING_RECORD_BYTES, rng);
        gpm2_postloop_linking_one(class3_records + i * GPM2_PERSONNEL_RECORD_BYTES,
                                  GPM2_PERSONNEL_RECORD_BYTES, rng);
        gpm2_postloop_linking_one(class2_records + i * GPM2_PERSONNEL_RECORD_BYTES,
                                  GPM2_PERSONNEL_RECORD_BYTES, rng);
        gpm2_postloop_linking_one(class4_records + i * GPM2_PERSONNEL_CLASS4_RECORD_BYTES,
                                  GPM2_PERSONNEL_CLASS4_RECORD_BYTES, rng);
    }
}

void gpm2_init_component_baseline(uint8_t *component_table, uint8_t *team_records, int16_t season_word) {
    int32_t i;
    for (i = 0; i < GPM2_TEAM_INIT_COUNT; i++) {
        uint8_t *rec = team_records + i * GPM2_TEAM_RECORD_BYTES;
        int32_t k;
        int32_t m;
        for (k = 0; k < GPM2_COMPONENT_SLOTS; k++) {
            uint8_t *comp = component_table + i * GPM2_COMPONENT_TEAM_STRIDE + k * GPM2_COMPONENT_SLOT_STRIDE;
            /* Team-record word matrix: 9 at +0x36e, ten zero words at
             * +0x370, 0x14 at +0x36c, all striding 24 per slot. */
            rec[0x36e + k * 24] = 9;
            rec[0x36e + k * 24 + 1] = 0;
            for (m = 0; m < 10; m++) {
                rec[0x370 + k * 24 + m * 2] = 0;
                rec[0x370 + k * 24 + m * 2 + 1] = 0;
            }
            rec[0x36c + k * 24] = 0x14;
            rec[0x36c + k * 24 + 1] = 0;
            /* Component record constants. */
            memset(comp + 0x56, 0, 0x14);
            comp[0x3e] = 0; comp[0x3f] = 0;
            comp[0x40] = 0; comp[0x41] = 0;
            comp[0x16] = 55; comp[0x17] = 0;
            comp[0x18] = 62; comp[0x19] = 0;
            comp[0x1a] = 90; comp[0x1b] = 0;
            comp[0x2a] = 7; comp[0x2b] = 0;
            comp[0x1c] = 36; comp[0x1d] = 0;
            comp[0x1e] = 72; comp[0x1f] = 0;
            comp[0x26] = 103; comp[0x27] = 0;
            comp[0x7a] = 0; comp[0x7b] = 0;
            comp[0x76] = 0; comp[0x77] = 0;
            comp[0x14] = 0; comp[0x15] = 0;
            comp[0x88] = 1;
            /* Helper-derived words, faithful to 0x4e26c0/0x46d020 over
             * the zero-initialized word at +0x74. */
            {
                int16_t base = (int16_t)(comp[0x74] | (comp[0x75] << 8));
                int16_t w1 = (int16_t)((base - season_word) / 10 + 0x37);
                int16_t half = (int16_t)((base - 500) / 2);
                int16_t w2 = (int16_t)(0x84 - half);
                comp[0x2c] = (uint8_t)w1;
                comp[0x2d] = (uint8_t)((uint16_t)w1 >> 8);
                comp[0x72] = (uint8_t)w2;
                comp[0x73] = (uint8_t)((uint16_t)w2 >> 8);
            }
            /* Helper 0x46ee00 zeroes bytes at team +0xe48 + 3j + k for
             * j in 0..5; its chained call 0x46efc0 is gated on globals
             * 0x57b2ee/0x57b2e6 and team byte +0x3b, all zero during
             * first initialization, so the chain is a faithful no-op. */
            {
                int32_t z;
                uint8_t *trec = team_records + i * GPM2_TEAM_RECORD_BYTES;
                for (z = 0; z < 6; z++) {
                    trec[0xe48 + z * 3 + k] = 0;
                }
            }
        }
    }
}
