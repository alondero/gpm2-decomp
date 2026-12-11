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


/* Personnel-name database tables, populated by the original loader
 * FUN_0043b340 from persname.dat. Geometry is byte-pinned in
 * tests/test_community_claims.py (test_persname_loader_evidence):
 * nine sequential classes, every slot stride 20 except the 21-byte
 * driver slots. Class order in the original file: teams, drivers,
 * then four cap-32 personnel classes (designers/engineers/commercial
 * and one further class), two cap-16 classes and the cap-50 name pool. */
#define GPM2_TEAM_NAME_SLOTS 14
#define GPM2_DRIVER_NAME_SLOTS 78
#define GPM2_PERSONNEL_CLASS_SLOTS 32
#define GPM2_NAME_GROUP_SLOTS 16
#define GPM2_NAME_POOL_SLOTS 50

typedef struct {
    char team_names[GPM2_TEAM_NAME_SLOTS][20];
    char driver_names[GPM2_DRIVER_NAME_SLOTS][21];
    char personnel_names1[GPM2_PERSONNEL_CLASS_SLOTS][20];
    char personnel_names2[GPM2_PERSONNEL_CLASS_SLOTS][20];
    char personnel_names3[GPM2_PERSONNEL_CLASS_SLOTS][20];
    char personnel_names4[GPM2_PERSONNEL_CLASS_SLOTS][20];
    char group_names1[GPM2_NAME_GROUP_SLOTS][20];
    char group_names2[GPM2_NAME_GROUP_SLOTS][20];
    char name_pool[GPM2_NAME_POOL_SLOTS][20];
} gpm2_name_tables_t;

/* Original FUN_0043b340 semantics: opens persname.dat in text mode with a
 * plain fopen (no fallback prefix, no null-check on the handle — the
 * original crashes when the file is missing) and runs nine sequential
 * fgets loops. Each loop reads lines of at most 0x50 bytes, skips lines
 * whose first byte is '/', strips the first newline, trims trailing
 * spaces in place (original FUN_00477ad0: copy then strip trailing 0x20
 * bytes) and stores into the class slot until the class cap is reached,
 * at which point reading for that class stops even mid-file. */
void gpm2_load_personnel_names(gpm2_name_tables_t *tables);


/* Driver-record baseline initialization, the 78-record loop of original
 * FUN_0042cc20 byte-pinned in test_driver_init_loop_evidence. Records are
 * 174 (0xae) bytes at the original table 0x6adb20. Byte 0x00 receives a
 * per-driver staged constant extracted from the oracle prologue memory
 * image (including the genuine overlap reads into adjacent local arrays
 * for indices 73-77); byte 0x67 is the driver index modulo 20. The loop
 * also trims trailing spaces in each 21-byte driver-name slot, matching
 * the documented initializer behaviour. */
#define GPM2_DRIVER_RECORD_BYTES 174
#define GPM2_DRIVER_RECORD_COUNT 78

void gpm2_init_driver_baseline(uint8_t *driver_records, char driver_names[GPM2_DRIVER_NAME_SLOTS][21]);


/* Personnel-class-one initialization, the 32-record loop of original
 * FUN_0042cc20 at 0x42d9cf. Records are 76 bytes at the original table
 * 0x6b3d30. Several fields derive from the owning team's byte at team
 * record offset 0x773, and one word uses the MSVC rand stream — the
 * caller supplies the RNG so stream ordering composes faithfully. */
#define GPM2_PERSONNEL_RECORD_BYTES 76
/* Fourth personnel class uses a distinct 78-byte stride at table
 * 0x69d240. */
#define GPM2_PERSONNEL_CLASS4_RECORD_BYTES 78

#define GPM2_PERSONNEL_RECORD_COUNT 32
#define GPM2_TEAM_RECORD_BYTES 3704
#define GPM2_TEAM_BYTE_773 0x773

void gpm2_init_personnel_class1(uint8_t *personnel_records, const uint8_t *team_records, gpm2_rng_t *rng);


/* Personnel-class-two initialization, the second 32-record loop at
 * 0x42dc4d targeting table 0x6ac4e0. Same record geometry as class one;
 * the owning team is inherited through the class-one record byte 0x01 at
 * the same index, the wage is 65000 - teambyte*2000, the rand word adds
 * 35, the inner dword array starts at 20000 stepping 5000 and the final
 * word overwrite is 2. */
void gpm2_init_personnel_class2(uint8_t *personnel_records, const uint8_t *class1_records, const uint8_t *team_records, gpm2_rng_t *rng);


/* Personnel-class-three initialization, the third 32-record loop at
 * 0x42deb9 targeting table 0x6ad150. Same record geometry as class one;
 * the wage lookup reads the record's own just-written team byte while
 * the byte-0x10 lookup reads through the class-one record (both values
 * are the same assignment in oracle order); wage 55000 -
 * teambyte*2000, rand word adds 27, inner dword array starts at 15000
 * stepping 5000, final word overwrite 3. */
void gpm2_init_personnel_class3(uint8_t *personnel_records, const uint8_t *class1_records, const uint8_t *team_records, gpm2_rng_t *rng);


/* Personnel-class-four initialization, the fourth 32-record loop at
 * 0x42e143 targeting table 0x69d240 with the distinct 78-byte stride.
 * Record offsets shift by two after byte 0x12 compared to the other
 * classes: extra byte 0x14 = 2, dwords 500/5000 at 0x16/0x1a, word
 * array at 0x1e, dword array at 0x28. Wage 150000 - teambyte*10000,
 * rand word adds 27, inner array 32000 stepping 4000, final overwrite
 * 1. */
void gpm2_init_personnel_class4(uint8_t *personnel_records, const uint8_t *class1_records, const uint8_t *team_records, gpm2_rng_t *rng);


/* Team-record initialization, the 13-iteration loop 0x42e7db-0x430046
 * of FUN_0042cc20 writing the 3704-byte team records at 0x69eb30.
 * Hardcoded per-team arrays extracted from the oracle prologue:
 * byte 0x773 tier values 0,0,1,1,3,3,3,4,4,5,7,3,1,5 (index 13 is not
 * covered by the loop), byte 0x58/0x59 pairs, byte 0x35 ordering, and
 * the stride-3 driver-assignment triples copied into bytes
 * 0x61e/0x61f/0x620. The rand-derived driver-skill matrix section and
 * the helper calls (0x46ef20/0x46ec70/0x459eb0/0x4e26c0/0x46d020/
 * 0x46ee00/0x455c60/0x4c9950) are documented controlled boundaries not
 * yet implemented; the skill matrix receives its faithful 0x10
 * baseline fill only. */
#define GPM2_TEAM_INIT_COUNT 13

void gpm2_init_team_baseline(uint8_t *team_records, char *team_names, gpm2_rng_t *rng);

/* Static per-row gate table at 0x715f80: caps for the skill-matrix
 * index fill, indexed by matrix row. */
#define GPM2_TEAM_SKILL_ROWS 19


/* Car-component table initialization, the three-iteration inner loop
 * inside the team loop writing the component records at 0x6b4780 with
 * a 432-byte per-team stride and a 144-byte per-slot sub-stride, plus
 * the 3x(10+2) word matrix in the team record at +0x36c/+0x36e/+0x370.
 * The helper-derived words at +0x2c/+0x72 are computed genuinely:
 * helper 0x4e26c0 gives (word +0x74 - season)/10 + 55 and 0x46d020
 * gives 132 - half(word +0x74 - 500), both over the zero-initialized
 * component state; the season global 0x69cefa is initialized to 600
 * in the pre-personnel region. 0x46ee00 chains into further helpers
 * and remains controlled. */
#define GPM2_COMPONENT_TEAM_STRIDE 432
#define GPM2_COMPONENT_SLOT_STRIDE 144
#define GPM2_COMPONENT_SLOTS 3
void gpm2_init_component_baseline(uint8_t *component_table, uint8_t *team_records, int16_t season_word);
/* Post-team-loop chain start (0x43004b-0x4300f1): the 16-iteration
 * class-four transformation byte[+0x14] = (sbyte[+0x10] >> 1) + 1 using
 * arithmetic-shift signed halving. The linker loop, setup helpers and
 * misc global writes remain controlled boundaries. */
void gpm2_init_postloop_class4_transform(uint8_t *class4_records);
#define GPM2_LINKING_RECORD_BYTES 76
#define GPM2_LINKING_RECORD_COUNT 32

/* Post-loop 13-31 linking generation (0x43011b-0x4304c3): entries 13-31
 * of the linking table and personnel classes two/three/four receive
 * byte+0xc zero copied into dword+0x8, a rand-derived dword at +0x4 of
 * (rand*10/32767)*1000 + 20000, byte+0x10 and word+0x12 from independent
 * rand*3/32767 quotients, and byte+0x1 = 0xd marking teamless entries.
 * Oracle order per iteration: linking table, class three, class two,
 * class four. */

/* Post-loop component word arrays (0x4304cd-0x430572): per team, nineteen
 * words of 100 at team-block offsets +0x2e/+0xbe/+0x14e striding 2. */
void gpm2_init_postloop_component_words(uint8_t *component_table);
/* Post-loop team word array (0x430573-0x4305c2): per team, twenty-six
 * zero words at team-record +0x19c striding 2. */
void gpm2_init_postloop_team_zero_words(uint8_t *team_records);
/* Post-loop component naming (helpers 0x430b50/0x430bb0): per team and
 * slot, sprintf into component +0x6a with format "%c%c%.2d%.3d" fed by
 * the first two team-name bytes and the incremented word at +0x7a. The
 * oracle passes only three varargs for four conversions - the trailing
 * %.3d reads an unmatched stack argument, a documented oracle quirk
 * reproduced here as a controlled boundary emitting no trailing digits. */
void gpm2_init_postloop_component_names(uint8_t *component_table,
                                        const uint8_t *team_records,
                                        const char *team_names);

/* Tail helper 0x431880: forty-eight hardcoded driver assignments. Writes
 * driver byte +0x01 = team index (0x0e marks the free-agent pool), byte
 * +0x02 = seat slot and byte +0x69 = a third per-driver constant for the
 * first 48 driver records; records 48-77 keep their zeroed bytes. The
 * arrays are self-consistent: every team 0-12 holds exactly one driver
 * per seat 0/1/2 except teams 8/9/10, whose third seat is vacant. */
void gpm2_init_tail_driver_assignments(uint8_t *driver_records);

/* Tail scan helper 0x4417d0: scan the seventy-eight driver records for
 * the first entry whose byte +0x01 equals team and byte +0x02 equals
 * seat, returning the one-based index or zero when absent. */
int32_t gpm2_driver_pair_scan(const uint8_t *driver_records, int32_t team, int32_t seat);

/* Tail eligibility gate 0x4d14f0: one when a seat-two driver exists for
 * the team, the sign-extended component-team word at +0x19a is
 * non-negative and the component byte at +0x1a8 is nonzero. */
int32_t gpm2_tail_team_eligible(const uint8_t *driver_records, const uint8_t *component_table, int32_t team);

/* Tail word writes 0x4d15d0/0x4d1570: team record words +0xafa/+0xafc
 * receive 0x15e/0xc8 when eligible, zero otherwise. */
void gpm2_init_seat_record_baseline(uint8_t *seat_records, int16_t threshold);
void gpm2_init_tail_team_words(uint8_t *team_records, const uint8_t *driver_records,
                               const uint8_t *component_table, int32_t team);

/* Ledger helper 0x4752c0: modes up to two zero the ledger arrays (mode
 * one additionally zeroing the second array); higher modes accumulate
 * amount into the dword ledger slots at +0x9ea/+0xa6a plus mode*4. */
void gpm2_team_ledger_update(uint8_t *team_records, int32_t team, int32_t mode, int32_t amount);

/* Tail helper 0x431200: twenty-six iterations generating the stride-26
 * table entries. Per iteration a type 0-4 is drawn with quotas 6/5/4/5/6
 * (re-rolling exhausted types), then two rand draws produce offsets in
 * -1..1. Words at +0xa/+0xc receive type-dependent complementary bases plus
 * the offsets (type0 5/13, type1 3/11, type2 7/7, type3 10/5, default
 * 13/2) and the word at +0x10 receives the type. Oracle quirk reproduced
 * faithfully: a maximum rand draw yields type 5, whose quota slot aliases
 * the second offset variable in oracle locals - replicated here through
 * a shared array element. */
void gpm2_init_tail_str26_generation(uint8_t *table, gpm2_rng_t *rng);

/* Tail helper 0x430cf0: fourteen-team pass zeroing words +0xaf4/+0xaf6,
 * byte +0x1ee and the nineteen byte slots at +0x9c/+0xc2, with a repair
 * branch comparing bytes +0x3d against +0xaf that is dead at first init
 * (zeros versus tens). Then zeroes bytes +0x782..+0x784 and fills
 * seventeen bytes of 0xff at +0x3c across all seventy-eight driver
 * records. The oracle calls 0x474f00 per team and 0x430f10 once between
 * the loops - both remain controlled boundaries. */
void gpm2_init_tail_team_zero_pass(uint8_t *team_records, uint8_t *driver_records);

/* Skill-row scan shared with oracle helper 0x4c9950: index of the first
 * 0x10 baseline byte in the row, zero through sixteen. */
int32_t gpm2_team_skill_scan(const uint8_t *rec, int32_t row);
uint8_t gpm2_team_skill_gate_row(int32_t row);

/* Gate helpers 0x49d1f0 and 0x49d290 plus the controlled-team enhancement
 * block at 0x430751. */
int32_t gpm2_component_affords(const uint8_t *component_table, int32_t team, int32_t slot,
                               int32_t amount);
int32_t gpm2_component_weight_gate(const uint8_t *component_table, const uint8_t *team_records,
                                   const uint8_t *track_table, int32_t team, int32_t slot);
void gpm2_init_tail_enhancements(uint8_t *team_records, uint8_t *component_table,
                                 const uint8_t *track_table, gpm2_rng_t *rng);
int32_t gpm2_team_budget_add(uint8_t *team_records, int32_t team, int32_t amount);
int32_t gpm2_component_byte_access(uint8_t *component_table, int32_t team,
                                   int32_t slot, int32_t row,
                                   int32_t value, int32_t mode);
void gpm2_init_component_flags_word(uint8_t *component_table, uint8_t *team_records,
                                    int32_t team, int32_t slot, uint16_t mask);
int32_t gpm2_component_staff_sum(const uint8_t *component_table, const uint8_t *staff_table,
                                 int32_t team, int32_t slot);
void gpm2_staff_cost_route(uint8_t *team_records, int32_t team, int32_t x15, int32_t value);
void gpm2_init_matrix_randomize(uint8_t *component_table, uint8_t *team_records,
                                const uint8_t *driver_records, uint8_t *staff_table,
                                gpm2_rng_t *rng);
void gpm2_init_team_order778(uint8_t *team_records);
void gpm2_init_component_curve(uint8_t *component_table);
void gpm2_component_curve_slot(uint8_t *comp);
void gpm2_init_tail_freeagent_randomize(uint8_t *driver_records, gpm2_rng_t *rng);
void gpm2_init_finance_distribution(uint8_t *team_records,
                                    const uint8_t *linking_records,
                                    const uint8_t *class2_records,
                                    const uint8_t *class3_records,
                                    const uint8_t *driver_records,
                                    const uint8_t *component_table,
                                    int32_t team);

typedef struct {
    int32_t teams_scanned;
    int32_t simple_score_teams;
    int32_t weighted_score_teams;
    int32_t values[13];
} gpm2_race_finance_scan486cb7_out_t;

/* FUN_00486220 oracle 0x486cb7-0x486deb: refresh each team-record finance
 * dword +0x606 from the class-three personnel score. Network mode and empty
 * session allocations use the personnel-only score; otherwise session
 * allocation words +0x30..+0x38 supply the weighted staff contribution. */
int32_t gpm2_race_session_finance_scan486cb7(uint8_t *team_records,
                                             const uint8_t *session_team_records,
                                             const uint8_t *class3_records,
                                             uint16_t network_flags,
                                             gpm2_race_finance_scan486cb7_out_t *out);
void gpm2_init_setup_team_words(uint8_t *team_records, gpm2_rng_t *rng);
void gpm2_init_setup_stat_seeding(uint8_t *team_records,
                                  uint8_t *linking_records,
                                  uint8_t *class2_records,
                                  uint8_t *class3_records,
                                  uint8_t *class4_records,
                                  gpm2_rng_t *rng);
void gpm2_init_freeagent_drivers(uint8_t *driver_records, gpm2_rng_t *rng);

/* Tail helper 0x430f10: per stride-26 entry, word +4 receives fourteen,
 * dword +6 zero, and the type word at +0x10 selects one of five static
 * costs (13500000/9000000/6000000/2500000/750000) written into dwords
 * +0x12 and +0x16. Also computes the global budget reference as
 * (160000000/100)*85 = 136000000. */
void gpm2_init_tail_str26_costs(uint8_t *table, uint32_t *budget_out);

/* Oracle helper 0x4d1cb0: nibble adjustment. Starts from a masked to
 * three bits, increments for positions zero/two when the value exceeds
 * two below the cap, decrements for positions one/three then re-
 * increments under the same gate, and finally decrements once when the
 * signed current-weather byte at 0x645fca reaches two. At first init the
 * global is zero so the final step never fires. */
int32_t gpm2_nibble_adjust(int32_t a, int32_t b, int32_t position, int32_t weather);

/* Tail helper 0x4d1c00: when the driver pair scan finds the team/seat
 * combination, reads the signed byte at +0x0c of the matched driver
 * record and writes four nibble-adjusted bytes into the component slot
 * at +0x89..+0x8c, fed by the current race-copy byte (oracle 0x6ac4d3). */
void gpm2_init_tail_nibble_pass(uint8_t *component_table, const uint8_t *driver_records,
                                int32_t team, int32_t seat, int32_t race_byte, int32_t weather);

/* Initializer-tail 78-loop: writes the hardcoded driver-ordering
 * permutation into byte +0x68 of each driver record. Entries 0-47 hold
 * a genuine permutation of driver indices 0-47; the oracle leaves
 * entries 48-77 unwritten in its locals so those bytes read adjacent
 * stack memory - reproduced as zeros, a documented controlled boundary. */
void gpm2_init_tail_driver_ordering(uint8_t *driver_records);

/* Finance helper 0x474f00: per team, zeroes the three seat wage
 * accumulators at +0xe4/+0xe8/+0xec, then per driver matching the team
 * byte applies wage shares when the seat flag bytes at +0xf0+seat*4
 * carry bits 4 (share 27-2x percent, minimum 10000) or 2 (share 7-x
 * percent, minimum 5000), and finally stores the seat sum plus 15625
 * into dword +0xfc. At first init every flag byte is zero so the shares
 * never accumulate and the observable write is 15625 per team. */
void gpm2_init_tail_finance_settle(uint8_t *team_records, const uint8_t *driver_records, int32_t team);

/* Tail helper 0x431ca0: hardcoded per-driver statistics for the forty-
 * eight contracted drivers - wages, career records and ability bytes -
 * extracted mechanically from the oracle's unrolled constant writes.
 * Drivers twelve and forty carry an extra 3000000 dword at +0x2c and a
 * byte one at +0x30. */
void gpm2_init_tail_driver_stats(uint8_t *driver_records);

/* Season helper 0x438bd0: twenty stride-148 race records staged per race
 * from constant data and copied into the season table by rep-movsl. The
 * five twenty-byte strings are the track, two driver names, the winning
 * team and a further driver name. Bytes at +0x7b/+0x7c inherit staged
 * 0xff values in every record. */
void gpm2_init_season_calendar(uint8_t *season_table);
void gpm2_init_fixture_order(int16_t fixture_order[20]);

/* FUN_004c8a80 season-to-season fixture mutation pass. Operates on the
 * fixture-count byte 0x69cf0c and the signed-word permutation 0x69cf0e.
 * The calendar event append FUN_004c3c40 at the tail is not yet
 * reconstructed; its exact argument vector is reported through the
 * event structure instead. */
typedef struct {
    int32_t appended;
    int32_t args[10];
} gpm2_calendar_mutation_event4c8a80;

void gpm2_calendar_mutate4c8a80(uint8_t *count_byte, int16_t *order, uint8_t season_counter,
                                int16_t raceindex, gpm2_rng_t *rng,
                                gpm2_calendar_mutation_event4c8a80 *event);

/* FUN_004adb60 opening slice. The .gcf reader consumes fourteen magic
 * bytes (the first five must match "GPM: "), two two-byte fields, then
 * copies 0x60 bytes into the career block at oracle memory 0x69ced0.
 * Within that block, byte +0x3c is fixture-count byte 0x69cf0c and the
 * signed-word venue permutation begins at +0x3e (memory 0x69cf0e).
 * gpm2_gcf_read_career_block returns 1 when the magic validates and the
 * full block was read, 0 otherwise. */
int32_t gpm2_gcf_read_career_block(const char *path, uint8_t career_block[0x60]);
void gpm2_fixture_order_from_career_block(const uint8_t career_block[0x60],
                                          int16_t fixture_order[20]);

/* Track table at 0x69def0: sixteen stride-32 entries written by the
 * initializer baseline loop at 0x42e6d2 and helper 0x431410, including
 * hardcoded per-track characteristic words, class bytes and conditional
 * prize-money dwords. */
void gpm2_init_track_table(uint8_t *track_table);

/* Component-value helper 0x459eb0. */
int32_t gpm2_component_value(const uint8_t *component_table, const uint8_t *staff_table,
                             const uint8_t *team_records, const uint8_t *track_table,
                             int32_t team, int32_t slot);

/* Staff seed table at 0x6b2250: helper 0x43a250 writes 304 flat constants
 * as words across nineteen buckets of sixteen rows, then the driver 0x42bf70
 * sentinel passes overwrite entries whose static staff names begin with a
 * dash. Runs before the career initializer in the new-game chain. */
void gpm2_init_staff_cost_table(uint8_t *staff_table);
void gpm2_init_staff_seed_table(uint8_t *staff_table);
void gpm2_init_staff_seed_sentinels(uint8_t *staff_table);

/* Helper 0x431780 min/range scan over the track characteristic words. */
void gpm2_track_characteristic_bounds(const uint8_t *track_table,
                                      int32_t *out_min2, int32_t *out_range2,
                                      int32_t *out_min4, int32_t *out_range4);
void gpm2_init_postloop_linking(uint8_t *linking_records,
                                uint8_t *class2_records,
                                uint8_t *class3_records,
                                uint8_t *class4_records,
                                gpm2_rng_t *rng);

#endif
