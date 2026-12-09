#ifndef GPM2_UI_H
#define GPM2_UI_H

#include <stdint.h>

#define GPM2_UI_RECORD_STRIDE 21850u
#define GPM2_UI_CONTROL_TABLE_BYTES 0x2f80u
#define GPM2_UI_TABLE_692F30_BYTES 0x32u
#define GPM2_UI_CONTROL_TEXT_BYTES 0x251cu

typedef struct {
    int32_t window_index;
    uint32_t field_71b324;
    uint32_t field_715000;
    uint32_t field_6e5710;
    uint32_t field_6973d4;
    uint8_t window_stack_depth;
    uint32_t window_stack_field_713d40[10];
    uint32_t window_stack_wing_memory[10];
    uint32_t window_stack_wing_framebuffer[10];
    uint32_t window_stack_background[10];
    int32_t window_stack_window_index[10];
    uint32_t field_713d40;
    uint32_t wing_framebuffer;
    uint32_t wing_memory_context;
    uint32_t background_buffer;
    uint32_t field_6909fc;
    uint32_t field_6b741c;
    uint32_t field_695f00;
    uint32_t screen_callback;
    uint32_t field_695f08;
    uint32_t field_6be6f0;
    uint32_t field_6be6f4;
    uint32_t field_6be6f8;
    uint32_t control_count;
    uint32_t focused_control;
    uint32_t field_690a00;
    uint8_t field_690a04;
    uint32_t input_state;
    uint32_t field_695f10;
    uint32_t field_695f18;
    uint32_t field_690a08;
    uint32_t field_695ef0;
    uint32_t zero_field_6e932c;
    uint32_t zero_wing_framebuffer;
    uint32_t zero_wing_memory_context;
    uint32_t zero_background_buffer;
    uint32_t field_717610;
    uint32_t field_717608;
    int8_t field_6e8ef0;
    uint8_t control_records[GPM2_UI_CONTROL_TABLE_BYTES];
    uint8_t table_692f30[GPM2_UI_TABLE_692F30_BYTES];
    uint8_t control_text[GPM2_UI_CONTROL_TEXT_BYTES];
    uint32_t field_692f6c;
} gpm2_ui_state_t;

typedef struct {
    uint32_t set_window_long_calls;
    uint32_t set_window_long_hwnd;
    uint32_t set_window_long_index;
    uint32_t set_window_long_value;
    uint32_t send_message_calls;
    uint32_t send_message_hwnd;
    uint32_t send_message_message;
    uint32_t send_message_wparam;
    uint32_t send_message_lparam;
    uint32_t bring_to_top_calls;
    uint32_t bring_to_top_hwnd;
    uint32_t set_active_calls;
    uint32_t set_active_hwnd;
} gpm2_ui_window_focus_events_t;

typedef struct {
    int32_t activation_results[6];
    int32_t draw_calls[6];
    int32_t close_calls[6];
    int32_t draw_order[6];
    uint32_t draw_count;
} gpm2_ui_window_cycle_group_events_t;

typedef struct {
    uint32_t formatter_calls;
    uint32_t set_window_text_calls;
    uint32_t set_window_text_hwnd;
    char set_window_text_text[200];
} gpm2_ui_window_title_events_t;

typedef struct {
    gpm2_ui_window_title_events_t title_events;
    gpm2_ui_window_cycle_group_events_t cycle_events;
    int32_t restore_result;
} gpm2_ui_window_batch_events_t;

typedef struct {
    uint32_t redraw_callback_calls;
    uint32_t helper451140_calls;
    uint32_t control_redraw_calls;
    int32_t control_redraw_first;
    int32_t control_redraw_last;
    uint32_t helper4079d0_calls;
    uint32_t post_callback_calls;
    uint32_t region_helper_calls;
    int32_t region_args[4];
} gpm2_ui_screen_refresh_events_t;

typedef struct {
    int32_t rect_left;
    int32_t rect_top;
    int32_t rect_right;
    int32_t rect_bottom;
    uint32_t callback_present;
} gpm2_ui_client_update_input_t;

typedef struct {
    uint32_t get_client_rect_calls;
    uint32_t get_client_rect_hwnd;
    uint32_t helper_44ead0_calls;
    gpm2_ui_screen_refresh_events_t screen_refresh_events;
    uint32_t callback_calls;
    uint32_t region_helper_calls;
    int32_t region_args[6];
} gpm2_ui_client_update_events_t;

/* FUN_004f81f0 controlled UI record restore. Returns 1 after restoring the
   selected record and -1 for controlled-input failure. */
int32_t gpm2_ui_record_restore(int32_t index,
                               const uint8_t *records,
                               int32_t record_count,
                               gpm2_ui_state_t *state);

/* FUN_004f7d80 controlled UI record capture. Returns 1 after capturing the
   selected record and -1 for controlled-input failure. */
int32_t gpm2_ui_record_capture(int32_t index,
                               uint32_t capture_value,
                               uint8_t *records,
                               int32_t record_count,
                               const gpm2_ui_state_t *state);

/* FUN_004f8990 controlled root-record initialization and capture. */
int32_t gpm2_ui_root_record_capture(uint8_t *records,
                                    int32_t record_count,
                                    const gpm2_ui_state_t *state);

/* FUN_004f5540 controlled record-group update. hidden_window_handles
   receives the handles passed to ShowWindow for records 1..6, or zero when
   the record gates suppress the hide operation. */
int32_t gpm2_ui_record_group_update(uint8_t *records,
                                    int32_t record_count,
                                    gpm2_ui_state_t *state,
                                    uint32_t hidden_window_handles[6]);

/* FUN_004f56e0 controlled record-window hide. Returns 1 when ShowWindow
   would be invoked, 0 when oracle gates suppress it and -1 for invalid
   controlled input. */
int32_t gpm2_ui_record_hide_window(int32_t index,
                                   const uint8_t *records,
                                   int32_t record_count,
                                   uint32_t *show_window_handle);

/* FUN_004f5610 controlled record-window show. Returns 1 when ShowWindow
   would be invoked with command 5, 0 when oracle gates suppress it and -1
   for invalid controlled input. Record key 1 additionally requires mode
   0x0b and screen callback value 0x00481250. */
int32_t gpm2_ui_record_show_window(int32_t index,
                                   const uint8_t *records,
                                   int32_t record_count,
                                   int8_t mode_6e8ef0,
                                   uint32_t field_695f00,
                                   uint32_t *show_window_handle);

/* FUN_004f86d0 controlled window activation. Returns 1 for a valid controlled
   invocation and -1 for invalid controlled input; result receives the original
   function result. */
int32_t gpm2_ui_window_activate(int32_t index,
                                const uint8_t *records,
                                int32_t record_count,
                                gpm2_ui_state_t *state,
                                uint32_t *message_beep,
                                int32_t *result);

/* FUN_004f8830 controlled window close/pop. message_beep is -1 when no beep
   would be emitted; focus_helper_calls counts FUN_004f50e0(0) invocations and
   focus_events receives that helper's controlled window events. */
int32_t gpm2_ui_window_close(const uint8_t *records,
                             int32_t record_count,
                             gpm2_ui_state_t *state,
                             uint32_t window_visible,
                             int32_t *message_beep,
                             int32_t *focus_helper_calls,
                             gpm2_ui_window_focus_events_t *focus_events,
                             int32_t *result);

/* FUN_004f50e0 controlled record-window focus/activation. Returns 1 when the
   record gates pass, 0 when they suppress the operation and -1 for invalid
   controlled input. */
int32_t gpm2_ui_record_focus_window(int32_t index,
                                    const uint8_t *records,
                                    int32_t record_count,
                                    gpm2_ui_state_t *state,
                                    gpm2_ui_window_focus_events_t *events);

/* FUN_004f5770 controlled record-window activation cycle. Returns 1 when the
   record gates pass, 0 when they suppress the operation and -1 for invalid
   controlled input. draw_calls counts execution of reconstructed
   FUN_004f5ec0; close_calls records whether FUN_004f8830 was reached. */
int32_t gpm2_ui_record_window_cycle(int32_t index,
                                    const uint8_t *records,
                                    int32_t record_count,
                                    gpm2_ui_state_t *state,
                                    uint32_t window_visible,
                                    const gpm2_ui_client_update_input_t *client_input,
                                    int32_t *activation_result,
                                    int32_t *draw_calls,
                                    gpm2_ui_client_update_events_t *client_events,
                                    int32_t *close_calls);

/* FUN_004f54e0 controlled thin forwarder into FUN_004f5770. */
int32_t gpm2_ui_record_window_cycle_forward(int32_t index,
                                            const uint8_t *records,
                                            int32_t record_count,
                                            gpm2_ui_state_t *state,
                                            uint32_t window_visible,
                                            const gpm2_ui_client_update_input_t *client_input,
                                            int32_t *activation_result,
                                            int32_t *draw_calls,
                                            gpm2_ui_client_update_events_t *client_events,
                                            int32_t *close_calls);

/* FUN_004f5500 controlled ascending record-window activation-cycle caller.
   Returns 1 for a valid controlled invocation and -1 for invalid input. */
int32_t gpm2_ui_record_window_cycle_group(uint8_t *records,
                                          int32_t record_count,
                                          gpm2_ui_state_t *state,
                                          uint32_t window_visible,
                                          const gpm2_ui_client_update_input_t *client_input,
                                          gpm2_ui_window_cycle_group_events_t *events);

/* FUN_004f6460 controlled identity-one window-title update. The title string
   models the output of the still-boundary FUN_004f6370 formatter. */
int32_t gpm2_ui_record_one_title_update(const char *title,
                                        const uint8_t *records,
                                        int32_t record_count,
                                        gpm2_ui_window_title_events_t *events);

/* FUN_004a1850 controlled composition: identity-one title update, ascending
   record-window cycle group, then full restore of record zero. */
int32_t gpm2_ui_window_batch_update(const char *title,
                                    uint8_t *records,
                                    int32_t record_count,
                                    gpm2_ui_state_t *state,
                                    uint32_t window_visible,
                                    const gpm2_ui_client_update_input_t *client_input,
                                    gpm2_ui_window_batch_events_t *events);

/* FUN_0044eaf0 controlled screen refresh. Callback and helper side effects
   are counted as controlled boundaries in oracle order. */
int32_t gpm2_ui_screen_refresh(uint32_t flags,
                               gpm2_ui_state_t *state,
                               gpm2_ui_screen_refresh_events_t *events);

/* FUN_0044ead0 controlled forwarding entry for FUN_0044eaf0. */
int32_t gpm2_ui_screen_refresh_entry(uint32_t flags,
                                     gpm2_ui_state_t *state,
                                     gpm2_ui_screen_refresh_events_t *events);

/* FUN_004f5ec0 controlled current-record client update. The injected rectangle
   models the GetClientRect result; callback_present models the parallel
   function-pointer slot. FUN_0044ead0 and FUN_004f60b0 remain counted
   controlled boundaries. */
int32_t gpm2_ui_current_record_client_update(const uint8_t *records,
                                             int32_t record_count,
                                             gpm2_ui_state_t *state,
                                             int32_t rect_left,
                                             int32_t rect_top,
                                             int32_t rect_right,
                                             int32_t rect_bottom,
                                             uint32_t callback_present,
                                             gpm2_ui_client_update_events_t *events);

#define GPM2_UI_CONTROL_MAX_ENTRIES 190

#define GPM2_UI_TEXT_WIDTH_EVENT_CAP 32

typedef struct {
    int32_t helper404530_result;
    int32_t helper404210_result;
    int32_t helper404890_result;
    int32_t helper404ba0_result;
    int32_t helper403e30_result;
} gpm2_ui_character_width_in_t;

typedef struct {
    int32_t case_index;
    int32_t selected_helper;
    int32_t pre_increment;
    int32_t helper_calls;
    uint32_t helper_arg;
    int32_t helper_result;
} gpm2_ui_character_width_out_t;

/* Reconstructed leaf font-width helpers FUN_00403e30, FUN_00404210,
   FUN_00404530, FUN_00404890 and FUN_00404ba0. Only the low byte of the
   character argument participates in the oracle lookup. */
int32_t gpm2_ui_font_width_403e30(int32_t character);
int32_t gpm2_ui_font_width_404210(int32_t character);
int32_t gpm2_ui_font_width_404530(int32_t character);
int32_t gpm2_ui_font_width_404890(int32_t character);
int32_t gpm2_ui_font_width_404ba0(int32_t character);

/* FUN_00403d60 controlled character-width font dispatch. */
int32_t gpm2_ui_character_width(int32_t character,
                                int32_t font,
                                const gpm2_ui_character_width_in_t *in,
                                gpm2_ui_character_width_out_t *out);

typedef struct {
    int32_t character_count;
    int32_t width_call_count;
    int32_t width_sum;
    uint32_t encoded_args[GPM2_UI_TEXT_WIDTH_EVENT_CAP];
    int32_t fonts[GPM2_UI_TEXT_WIDTH_EVENT_CAP];
    int32_t helper_ids[GPM2_UI_TEXT_WIDTH_EVENT_CAP];
    int32_t width_results[GPM2_UI_TEXT_WIDTH_EVENT_CAP];
} gpm2_ui_text_width_out_t;

/* FUN_00407d40 controlled text-width accumulation helper. */
int32_t gpm2_ui_text_width(const char *text,
                           int32_t font,
                           const gpm2_ui_character_width_in_t *in,
                           gpm2_ui_text_width_out_t *out);

#define GPM2_UI_GLYPH_WRITE_EVENT_CAP 128
#define GPM2_UI_FRAMEBUFFER_WIDTH 640u
#define GPM2_UI_FRAMEBUFFER_HEIGHT 459u
#define GPM2_UI_FRAMEBUFFER_BYTES (GPM2_UI_FRAMEBUFFER_WIDTH * GPM2_UI_FRAMEBUFFER_HEIGHT)

typedef struct {
    int32_t x_6e5714;
    int32_t y_6e5718;
    int32_t character_index;
    uint8_t *framebuffer;
    uint32_t framebuffer_size;
    const uint8_t *font_sources[11];
    uint32_t font_source_sizes[11];
    const uint8_t *font9_extended;
    uint32_t font9_extended_size;
    const uint8_t *font10_extended;
    uint32_t font10_extended_size;
} gpm2_ui_glyph_blit_in_t;

typedef struct {
    int32_t selected_font_id;
    int32_t final_character_index;
    uint32_t glyph_source_offset;
    uint32_t framebuffer_offset;
    int32_t clip_call_count;
    uint32_t clip_args[4];
    int32_t write_count;
    uint32_t write_framebuffer_offsets[GPM2_UI_GLYPH_WRITE_EVENT_CAP];
    uint32_t write_source_offsets[GPM2_UI_GLYPH_WRITE_EVENT_CAP];
    uint8_t write_pixels[GPM2_UI_GLYPH_WRITE_EVENT_CAP];
    uint8_t write_values[GPM2_UI_GLYPH_WRITE_EVENT_CAP];
    uint8_t write_color_replacements[GPM2_UI_GLYPH_WRITE_EVENT_CAP];
    int32_t skipped_negative_position;
    int32_t skipped_bottom;
    int32_t skipped_extended_index;
} gpm2_ui_glyph_blit_out_t;

/* FUN_00408c30 reconstructed glyph blitter with integrated right-edge clipping. */
int32_t gpm2_ui_glyph_blit(int32_t color,
                           int32_t mode,
                           int32_t width,
                           int32_t height,
                           const gpm2_ui_glyph_blit_in_t *in,
                           gpm2_ui_glyph_blit_out_t *out);


typedef struct {
    int32_t x_6e5714;
    int32_t y_6e5718;
    int32_t character_index;
    uint8_t *framebuffer;
    uint32_t framebuffer_size;
    const uint8_t *font;
    uint32_t font_size;
} gpm2_ui_glyph_clip_blit_in_t;

typedef struct {
    uint32_t glyph_source_offset;
    uint32_t framebuffer_offset;
    int32_t write_count;
    uint32_t write_framebuffer_offsets[GPM2_UI_GLYPH_WRITE_EVENT_CAP];
    uint32_t write_source_offsets[GPM2_UI_GLYPH_WRITE_EVENT_CAP];
    uint8_t write_pixels[GPM2_UI_GLYPH_WRITE_EVENT_CAP];
    uint8_t write_values[GPM2_UI_GLYPH_WRITE_EVENT_CAP];
    uint8_t write_color_replacements[GPM2_UI_GLYPH_WRITE_EVENT_CAP];
    int32_t initial_x_clipped;
} gpm2_ui_glyph_clip_blit_out_t;

/* FUN_00408ea0 reconstructed right-edge glyph blit helper. */
int32_t gpm2_ui_glyph_clip_blit(int32_t color,
                                int32_t width,
                                int32_t height,
                                const gpm2_ui_glyph_clip_blit_in_t *in,
                                gpm2_ui_glyph_clip_blit_out_t *out);

#define GPM2_UI_RASTER_EVENT_CAP 256

typedef struct {
    uint8_t *framebuffer;
    uint32_t framebuffer_size;
    uint8_t color_6dfb08;
} gpm2_ui_raster_in_t;

typedef struct {
    int32_t write_count;
    uint32_t write_offsets[GPM2_UI_RASTER_EVENT_CAP];
    int32_t write_x[GPM2_UI_RASTER_EVENT_CAP];
    int32_t write_y[GPM2_UI_RASTER_EVENT_CAP];
} gpm2_ui_raster_out_t;

/* Reconstructed framebuffer raster primitives FUN_004051f0, FUN_00405230,
   FUN_00405280, FUN_00405410 and FUN_004054a0. */
int32_t gpm2_ui_pixel_plot(int32_t x,
                           int32_t y,
                           const gpm2_ui_raster_in_t *in,
                           gpm2_ui_raster_out_t *out);
int32_t gpm2_ui_line_horizontal(int32_t x,
                                int32_t y,
                                int32_t length,
                                const gpm2_ui_raster_in_t *in,
                                gpm2_ui_raster_out_t *out);
int32_t gpm2_ui_line_vertical(int32_t x,
                              int32_t y,
                              int32_t length,
                              const gpm2_ui_raster_in_t *in,
                              gpm2_ui_raster_out_t *out);
int32_t gpm2_ui_line_shallow(int32_t x,
                             int32_t y,
                             int32_t dx,
                             int32_t dy,
                             int32_t direction,
                             const gpm2_ui_raster_in_t *in,
                             gpm2_ui_raster_out_t *out);
int32_t gpm2_ui_line_steep(int32_t x,
                           int32_t y,
                           int32_t dx,
                           int32_t dy,
                           int32_t direction,
                           const gpm2_ui_raster_in_t *in,
                           gpm2_ui_raster_out_t *out);

#define GPM2_UI_TEXT_RENDER_EVENT_CAP 96

typedef struct {
    uint8_t color_6dd4f8;
    uint32_t effect_result;
    uint32_t framebuffer_6dd4f4;
    const gpm2_ui_glyph_blit_in_t *glyph_blit;
    const gpm2_ui_raster_in_t *line_raster;
} gpm2_ui_text_render_in_t;

typedef struct {
    int32_t effect_call_count;
    uint32_t effect_args[GPM2_UI_TEXT_RENDER_EVENT_CAP][2];
    int32_t glyph_dispatch_calls;
    int32_t glyph_inner_call_count;
    uint32_t glyph_inner_args[GPM2_UI_TEXT_RENDER_EVENT_CAP][4];
    int32_t glyph_skipped_count;
    int32_t glyph_blit_write_count;
    int32_t glyph_clip_call_count;
    int32_t effect_x[GPM2_UI_TEXT_RENDER_EVENT_CAP];
    int32_t effect_y[GPM2_UI_TEXT_RENDER_EVENT_CAP];
    uint32_t effect_character_index[GPM2_UI_TEXT_RENDER_EVENT_CAP];
    int32_t line_call_count;
    int32_t line_args[GPM2_UI_TEXT_RENDER_EVENT_CAP][5];
    int32_t line_dispatch_calls;
    int32_t line_primitive_call_count;
    int32_t line_primitive_helpers[GPM2_UI_TEXT_RENDER_EVENT_CAP];
    int32_t line_primitive_args[GPM2_UI_TEXT_RENDER_EVENT_CAP][5];
    int32_t line_raster_write_count;
    int32_t character_count;
    int32_t width_call_count;
    uint32_t width_encoded_args[GPM2_UI_TEXT_RENDER_EVENT_CAP];
    int32_t width_results[GPM2_UI_TEXT_RENDER_EVENT_CAP];
    int32_t newline_count;
    int32_t marker_count;
    int32_t unsafe_marker_at_end;
    int32_t final_x;
    int32_t final_y;
    int32_t final_global_x;
    int32_t final_global_y;
    uint32_t final_character_index;
} gpm2_ui_text_render_out_t;

/* FUN_004039a0 text renderer with reconstructed glyph and line dispatch. */
int32_t gpm2_ui_text_render(const char *text,
                            int32_t x,
                            int32_t y,
                            int32_t font,
                            const gpm2_ui_text_render_in_t *in,
                            gpm2_ui_text_render_out_t *out);


typedef struct {
    int32_t character_index;
    int32_t inner_result;
    uint32_t framebuffer_6dd4f4;
    int32_t x_6e5714;
    int32_t y_6e5718;
    const gpm2_ui_glyph_blit_in_t *glyph_blit;
} gpm2_ui_glyph_effect_dispatch_in_t;

typedef struct {
    int32_t inner_calls;
    uint32_t inner_args[4];
    int32_t selected_mode;
    int32_t inner_width;
    int32_t inner_height;
    int32_t skipped_negative_index;
    int32_t skipped_index_83;
    int32_t inner_reconstructed;
    int32_t blit_write_count;
    int32_t blit_clip_call_count;
    int32_t blit_selected_font_id;
} gpm2_ui_glyph_effect_dispatch_out_t;

/* FUN_00408b40 glyph-effect dispatch helper with optional reconstructed
   glyph-blit backing. */
int32_t gpm2_ui_glyph_effect_dispatch(int32_t color,
                                      int32_t mode,
                                      const gpm2_ui_glyph_effect_dispatch_in_t *in,
                                      gpm2_ui_glyph_effect_dispatch_out_t *out);


typedef struct {
    const gpm2_ui_raster_in_t *raster;
    int32_t horizontal_result;
    int32_t vertical_result;
    int32_t diagonal_405410_result;
    int32_t diagonal_4054a0_result;
} gpm2_ui_line_draw_in_t;

typedef struct {
    uint32_t character_index_write;
    int32_t primitive_calls;
    int32_t primitive_helper;
    int32_t primitive_args[5];
    int32_t horizontal_lane;
    int32_t vertical_lane;
    int32_t diagonal_lane;
    int32_t swapped_x;
    int32_t swapped_y;
    int32_t swapped_points;
    int32_t primitive_reconstructed;
    int32_t raster_write_count;
} gpm2_ui_line_draw_out_t;

/* FUN_00405530 line-draw dispatcher. Raster backing is optional controlled
   memory; without it the primitive result lanes remain controlled. */
int32_t gpm2_ui_line_draw(int32_t x1,
                          int32_t y1,
                          int32_t x2,
                          int32_t y2,
                          int32_t color,
                          const gpm2_ui_line_draw_in_t *in,
                          gpm2_ui_line_draw_out_t *out);


typedef struct {
    int32_t measure_result;
    int32_t draw_result;
    const char *measure_text;
    const gpm2_ui_character_width_in_t *character_width;
    const char *draw_text;
    const gpm2_ui_text_render_in_t *text_render;
} gpm2_ui_centered_text_draw_in_t;

typedef struct {
    int32_t measure_calls;
    int32_t measure_args[2];
    int32_t measure_reconstructed;
    gpm2_ui_text_width_out_t text_width;
    int32_t center_adjustment;
    int32_t draw_calls;
    int32_t draw_args[4];
    int32_t draw_reconstructed;
    gpm2_ui_text_render_out_t text_render;
} gpm2_ui_centered_text_draw_out_t;

/* FUN_00403d00 controlled centered-text forwarding helper. */
int32_t gpm2_ui_centered_text_draw(int32_t arg1,
                                   int32_t arg2,
                                   int32_t arg3,
                                   int32_t arg4,
                                   const gpm2_ui_centered_text_draw_in_t *in,
                                   gpm2_ui_centered_text_draw_out_t *out);


typedef uint32_t (*gpm2_ui_get_palette_entries_hook427b70)(uint32_t palette,
                                                              uint32_t start,
                                                              uint32_t count,
                                                              uint8_t *entries,
                                                              void *user);
typedef uint32_t (*gpm2_ui_create_solid_brush_hook427b70)(uint32_t colorref, void *user);
typedef int32_t (*gpm2_ui_fill_rect_hook427b70)(uint32_t target,
                                                 const int32_t rect[4],
                                                 uint32_t brush,
                                                 void *user);
typedef int32_t (*gpm2_ui_delete_object_hook427b70)(uint32_t object, void *user);

typedef struct {
    const uint8_t *system_palette_entries;
    uint32_t field_713cf4;
    const uint32_t *field_713cf4_ptr;
    uint32_t wing_target_6f7380;
    uint32_t create_brush_result;
    int32_t delete_object_result;
    gpm2_ui_get_palette_entries_hook427b70 get_palette_entries_hook;
    gpm2_ui_create_solid_brush_hook427b70 create_solid_brush_hook;
    gpm2_ui_fill_rect_hook427b70 fill_rect_hook;
    gpm2_ui_delete_object_hook427b70 delete_object_hook;
    void *hook_user;
} gpm2_ui_palette_rect_fill_in_t;

typedef struct {
    int32_t get_palette_entries_calls;
    uint32_t get_palette_entries_args[3];
    uint32_t get_palette_entries_result;
    uint32_t colorref;
    int32_t create_solid_brush_calls;
    uint32_t create_solid_brush_arg;
    uint32_t create_solid_brush_result;
    int32_t rect[4];
    int32_t fill_rect_calls;
    uint32_t fill_rect_target;
    uint32_t fill_rect_brush;
    int32_t fill_rect_result;
    int32_t delete_object_calls;
    uint32_t delete_object_arg;
} gpm2_ui_palette_rect_fill_out_t;

/* FUN_00427b70 logical-palette rectangle fill helper. */
int32_t gpm2_ui_palette_rect_fill(int32_t x,
                                  int32_t y,
                                  int32_t width,
                                  int32_t height,
                                  int32_t palette_index,
                                  const gpm2_ui_palette_rect_fill_in_t *in,
                                  gpm2_ui_palette_rect_fill_out_t *out);

typedef uint32_t (*gpm2_ui_select_palette_hook08740)(uint32_t dc,
                                                       uint32_t palette,
                                                       uint32_t force_background,
                                                       void *user);
typedef int32_t (*gpm2_ui_delete_object_hook08740)(uint32_t object, void *user);
typedef int32_t (*gpm2_ui_realize_palette_hook08740)(uint32_t dc, void *user);

typedef struct {
    uint32_t select_palette_result;
    int32_t realize_palette_result;
    gpm2_ui_select_palette_hook08740 select_palette_hook;
    gpm2_ui_delete_object_hook08740 delete_object_hook;
    gpm2_ui_realize_palette_hook08740 realize_palette_hook;
    void *hook_user;
} gpm2_ui_palette_select_in_t;

typedef struct {
    int32_t main_entered;
    int32_t select_palette_calls;
    int32_t select_palette_args[3];
    uint32_t select_palette_result;
    int32_t delete_object_calls;
    uint32_t delete_object_arg;
    int32_t realize_palette_calls;
    uint32_t realize_palette_arg;
} gpm2_ui_palette_select_out_t;

/* FUN_00408740 palette selection helper. With nonzero device context and
   palette it invokes SelectPalette(dc,palette,flags), conditionally invokes
   DeleteObject(previous) when previous differs from palette, then invokes
   RealizePalette(dc). Win32 operations are explicit hooks; the realize result
   is returned to preserve the oracle EAX lane. Either zero input gate returns 0. */
int32_t gpm2_ui_palette_select(uint32_t device_context,
                               uint32_t palette,
                               int32_t flags,
                               const gpm2_ui_palette_select_in_t *in,
                               gpm2_ui_palette_select_out_t *out);

typedef struct {
    int32_t helper4f8630_calls;
    int32_t helper4f8630_args[4];
} gpm2_ui_rectangle_blit_forward_out_t;

/* FUN_0044d6a0 controlled four-argument forwarder into FUN_004f8630. */
int32_t gpm2_ui_rectangle_blit_forward(int32_t arg1,
                                       int32_t arg2,
                                       int32_t arg3,
                                       int32_t arg4,
                                       gpm2_ui_rectangle_blit_forward_out_t *out);

typedef uint32_t (*gpm2_ui_getdc44dae0_hook)(uint32_t window, void *user);
typedef void (*gpm2_ui_release_dc44dae0_hook)(uint32_t window, uint32_t dc, void *user);

typedef void (*gpm2_ui_bitblt_hook)(uint32_t device_context,
                                    int32_t x,
                                    int32_t y,
                                    int32_t width,
                                    int32_t height,
                                    uint32_t source_context,
                                    int32_t source_x,
                                    int32_t source_y,
                                    void *user);

typedef struct {
    int32_t selected_window_index;
    const uint8_t *ui_records;
    int32_t ui_record_count;
    uint32_t field_713cf4;
    uint32_t wing_source_6f7380;
    uint32_t getdc_result;
    gpm2_ui_getdc44dae0_hook getdc_hook;
    gpm2_ui_release_dc44dae0_hook release_dc_hook;
    void *device_user;
    const gpm2_ui_palette_select_in_t *palette_select;
    gpm2_ui_bitblt_hook bitblt_hook;
    void *bitblt_user;
} gpm2_ui_window_blit_in_t;

typedef struct {
    int32_t entered;
    uint32_t record_handle;
    int32_t getdc_calls;
    uint32_t getdc_arg;
    uint32_t getdc_result;
    int32_t helper408740_calls;
    int32_t helper408740_args[3];
    int32_t palette_select_result;
    gpm2_ui_palette_select_out_t palette_select;
    int32_t bitblt_calls;
    int32_t bitblt_args[8];
    int32_t releasedc_calls;
    uint32_t releasedc_args[2];
} gpm2_ui_window_blit_out_t;

/* FUN_004f8630 window blit helper. A negative signed selected window index
   exits. Otherwise record offset +0x0c is read through the 21,850-byte record
   stride, GetDC/ReleaseDC remain counted platform boundaries, and
   FUN_00408740(dc,0x00713cf4,0) is counted between them. WinGBitBlt is counted
   at its byte-pinned argument point; when supplied, bitblt_hook executes the
   platform bit-block transfer there before the release. getdc_hook and
   release_dc_hook are the real platform device boundaries when supplied;
   getdc_result remains the controlled fallback return value. */
int32_t gpm2_ui_window_blit(int32_t x,
                            int32_t y,
                            int32_t width,
                            int32_t height,
                            const gpm2_ui_window_blit_in_t *in,
                            gpm2_ui_window_blit_out_t *out);

typedef struct {
    int32_t helper44d6a0_calls;
    int32_t helper44d6a0_args[4];
    int32_t helper4f8630_calls;
    int32_t helper4f8630_args[4];
    int32_t window_blit_result;
    gpm2_ui_window_blit_out_t window_blit;
} gpm2_ui_rectangle_forward_out_t;

/* FUN_0044d670 controlled four-argument forwarder. The wave-72 FUN_0044d6a0
   forwarder is always executed; deepest FUN_004f8630 window blit behavior is
   reconstructed when optional controlled input is supplied. */
int32_t gpm2_ui_rectangle_forward(int32_t arg1,
                                  int32_t arg2,
                                  int32_t arg3,
                                  int32_t arg4,
                                  const gpm2_ui_window_blit_in_t *blit_in,
                                  gpm2_ui_rectangle_forward_out_t *out);

typedef struct {
    uint32_t enable_715068;
    uint32_t enable_71506c;
    uint32_t callback_713d38;
    uint32_t callback_713d3c;
} gpm2_ui_callback_mode_dispatch_in_t;

typedef struct {
    int32_t local_mode;
    int32_t first_callback_calls;
    int32_t first_callback_arg;
    uint32_t first_callback_value;
    int32_t second_callback_calls;
    int32_t second_callback_arg;
    uint32_t second_callback_value;
} gpm2_ui_callback_mode_dispatch_out_t;

/* FUN_004079d0 controlled callback mode dispatcher. Bit 1 of the argument
   chooses local mode 2 versus 4; the argument is then masked with ~2 on the
   oracle stack. Masked value 0 selects the first enabled indirect callback and
   masked value 1 selects the second. */
int32_t gpm2_ui_callback_mode_dispatch(int32_t flags,
                                       const gpm2_ui_callback_mode_dispatch_in_t *in,
                                       gpm2_ui_callback_mode_dispatch_out_t *out);

typedef struct {
    int32_t x_offset_6e8eec;
    int32_t y_offset_6be744;
    int32_t screen_width_6f734c;
    int32_t y_base_6e9330;
    int32_t tolower_result;
} gpm2_ui_control_create_in_t;

typedef struct {
    int32_t control_index;
    int32_t width;
    int32_t height;
    int32_t control_type;
    int32_t text_width;
    int32_t width_call_count;
    int32_t tolower_calls;
    uint32_t tolower_arg;
    int32_t strcpy_calls;
    uint32_t strcpy_destination_offset;
    uint32_t control_count_after;
} gpm2_ui_control_create_out_t;

/* FUN_00405f00 reconstructed control creator. The state control record and
   text arrays model 0x006e5700 and 0x006dd500; CRT tolower remains a
   controlled boundary. */
int32_t gpm2_ui_control_create(int32_t arg1,
                               const char *text,
                               int32_t x,
                               int32_t y,
                               int32_t width_units,
                               int32_t key,
                               int32_t text_limit,
                               int32_t image,
                               int32_t flags,
                               gpm2_ui_state_t *state,
                               const gpm2_ui_control_create_in_t *in,
                               gpm2_ui_control_create_out_t *out);

typedef struct {
    gpm2_ui_state_t *ui_state;
    uint32_t control_count_after_create;
    const char *create_text;
    const gpm2_ui_control_create_in_t *create_input;
} gpm2_ui_control_create_wrapper_in_t;

typedef struct {
    int32_t helper405f00_calls;
    int32_t helper405f00_args[9];
    int32_t control_index;
    uint32_t position_sources[2];
    int32_t position_write_offsets[2];
    uint32_t position_write_values[2];
    int32_t creation_reconstructed;
    gpm2_ui_control_create_out_t creation;
} gpm2_ui_control_create_wrapper_out_t;

/* FUN_00406630 controlled control-creation wrapper. It counts
   FUN_00405f00(arg1,0x007152c8,arg2,arg3,0,0,0,0,4), then updates the newest
   64-byte control record: entry+0x2c = entry+0x24 + arg4 and
   entry+0x30 = entry+0x28 + arg5. The post-create count is a controlled input
   when optional reconstruction backing is not supplied. */
int32_t gpm2_ui_control_create_wrapper(int32_t arg1,
                                       int32_t arg2,
                                       int32_t arg3,
                                       int32_t arg4,
                                       int32_t arg5,
                                       const gpm2_ui_control_create_wrapper_in_t *in,
                                       gpm2_ui_control_create_wrapper_out_t *out);

typedef struct {
    uint8_t *framebuffer_base_6dd4f4;
    uint32_t framebuffer_size;
    const uint8_t *source_base;
    uint32_t source_size;
} gpm2_ui_blit_in_t;

typedef struct {
    int32_t negative_image_exit;
    int32_t global_base_writes;
    int32_t clipped;
    int32_t write_count;
    int32_t transparent_count;
    uint32_t first_destination_offset;
    uint32_t first_source_offset;
} gpm2_ui_blit_out_t;

/* FUN_004091c0 reconstructed transparent framebuffer blit. */
int32_t gpm2_ui_blit(int32_t image,
                     int32_t x,
                     int32_t y,
                     int32_t width,
                     int32_t height,
                     uint32_t source_base_offset,
                     const gpm2_ui_blit_in_t *in,
                     gpm2_ui_blit_out_t *out);

typedef struct{uint32_t palette_713cf4;uint8_t pe_red;}gpm2_ui_palette_entry_probe_in_t;
typedef struct{int32_t get_entries_calls;uint32_t get_entries_args[4];int32_t result;}gpm2_ui_palette_entry_probe_out_t;
int32_t gpm2_ui_palette_entry_probe(const gpm2_ui_palette_entry_probe_in_t*,gpm2_ui_palette_entry_probe_out_t*);

#define GPM2_UI_SPRITE_WRITE_CAP 16

typedef struct {
    uint8_t *screen_base_6b75f0;
    uint32_t screen_size;
    const uint8_t *sprite_base;
    uint32_t sprite_size;
    const uint8_t *remap_6bd6e0;
    uint32_t remap_size;
    uint8_t *staging_6ba800;
    uint32_t staging_size;
    const gpm2_ui_blit_in_t *blit;
    const gpm2_ui_palette_entry_probe_in_t *palette_probe;
    int32_t helper4112e0_result;
} gpm2_ui_sprite_draw_in_t;

typedef struct {
    int32_t helper4112e0_calls;
    int32_t palette_probe_reconstructed;
    gpm2_ui_palette_entry_probe_out_t palette_probe;
    int32_t alternate_offsets;
    int32_t write_count;
    int32_t remap_write_count;
    int32_t copy_write_count;
    uint32_t write_offsets[GPM2_UI_SPRITE_WRITE_CAP];
    uint8_t write_values[GPM2_UI_SPRITE_WRITE_CAP];
    int32_t blit_calls;
    int32_t blit_args[6];
    int32_t blit_reconstructed;
    int32_t blit_result;
    gpm2_ui_blit_out_t blit;
} gpm2_ui_sprite_draw_out_t;

/* FUN_004097f0 reconstructed sprite draw. FUN_004112e0 is reduced to its
   controlled nonzero/zero result and FUN_004091c0 remains a counted boundary. */
int32_t gpm2_ui_sprite_draw(int32_t image,
                            int32_t x,
                            int32_t y,
                            int32_t width,
                            int32_t height,
                            uint32_t sprite_base_offset,
                            const gpm2_ui_sprite_draw_in_t *in,
                            gpm2_ui_sprite_draw_out_t *out);

typedef struct {
    const uint8_t *control_records;
    const gpm2_ui_sprite_draw_in_t *active_sprite_draw;
    const gpm2_ui_sprite_draw_in_t *workspace_sprite_draw;
    const gpm2_ui_window_blit_in_t *window_blit;
} gpm2_ui_control_icon_draw_in_t;

typedef struct {
    int32_t x;
    int32_t y;
    int32_t metadata;
    int32_t doubled_metadata;
    int32_t sprite;
    int32_t workspace_source;
    int32_t pressed;
    int32_t present;
    int32_t sprite_draw_calls;
    int32_t sprite_draw_result;
    gpm2_ui_sprite_draw_out_t sprite_draw;
    int32_t rectangle_calls;
    gpm2_ui_rectangle_forward_out_t rectangle;
} gpm2_ui_control_icon_draw_out_t;

/* FUN_0044ac50 reconstructed dropdown-origin large-control icon redraw.
   Oracle control records are 64 bytes wide: x/y live at +4/+8 and the
   signed image metadata lives at +0x2c. Bit 0x40 suppresses the normal-state
   sprite increment; bit 2 presents the 60x44 rectangle through FUN_0044d6a0. */
int32_t gpm2_ui_control_icon_draw(int32_t control_index,
                                  uint32_t flags,
                                  const gpm2_ui_control_icon_draw_in_t *in,
                                  gpm2_ui_control_icon_draw_out_t *out);

typedef void (*gpm2_ui_helper408280_hook)(int32_t arg, void *user);
typedef struct{int8_t *mode_6e8ef0;uint8_t *color_6dd4f8;uint32_t *field_6e8eec;uint32_t *field_6be744;const uint8_t *source_6e8b00;uint8_t *dest_7153fc;uint32_t flags_71508c;const gpm2_ui_window_blit_in_t *window_blit;gpm2_ui_helper408280_hook helper408280_hook;void *helper408280_user;}gpm2_ui_mode_activate_in_t;
typedef struct{int32_t entered;int32_t helper408280_calls;int32_t helper407980_calls;int32_t rectangle_calls;gpm2_ui_rectangle_forward_out_t rectangle;}gpm2_ui_mode_activate_out_t;
int32_t gpm2_ui_mode_activate(int32_t flags,const gpm2_ui_mode_activate_in_t *in,gpm2_ui_mode_activate_out_t *out);

typedef struct{const gpm2_ui_line_draw_in_t *line_draw;}gpm2_ui_line_strip_in_t;
typedef struct{int32_t line_calls;int32_t line_args[8][5];int32_t line_results[8];}gpm2_ui_line_strip_out_t;
int32_t gpm2_ui_horizontal_line_strip(int32_t x,int32_t y,int32_t x2,int32_t y_end,int32_t color,const gpm2_ui_line_strip_in_t *in,gpm2_ui_line_strip_out_t *out);

typedef struct{const gpm2_ui_line_draw_in_t *line_draw;}gpm2_ui_border_draw_in_t;
typedef struct{int32_t line_calls;int32_t line_args[4][5];int32_t line_results[4];int32_t inverted_colors;}gpm2_ui_border_draw_out_t;
int32_t gpm2_ui_border_draw(int32_t left,int32_t top,int32_t right,int32_t bottom,int32_t color_a,int32_t color_b,uint32_t flags,const gpm2_ui_border_draw_in_t *in,gpm2_ui_border_draw_out_t *out);

typedef struct{uint8_t *screen_6b75f0;uint32_t screen_size;uint8_t *dest_6dd4f4;uint32_t dest_size;const uint8_t *remap_6bd6e0;uint32_t remap_size;}gpm2_ui_fill_blit_in_t;
typedef struct{int32_t rows;int32_t columns;int32_t bytes_written;int32_t first_offset;int32_t last_offset;}gpm2_ui_fill_blit_out_t;
int32_t gpm2_ui_remap_fill(int32_t x,int32_t y,int32_t width,int32_t height,uint32_t remap_offset,const gpm2_ui_fill_blit_in_t *in,gpm2_ui_fill_blit_out_t *out);
int32_t gpm2_ui_framebuffer_copy(int32_t x,int32_t y,int32_t width,int32_t height,const gpm2_ui_fill_blit_in_t *in,gpm2_ui_fill_blit_out_t *out);

typedef struct{uint32_t field_6803a0;uint32_t field_6803a4;uint32_t field_6803a8;uint32_t field_6803ac;uint32_t field_6803b0;uint32_t field_6803b4;uint32_t field_6803bc;uint8_t field_6803c8;uint32_t field_68039c;}gpm2_ui_type3_draw_state_t;
typedef struct{gpm2_ui_type3_draw_state_t *draw_state;uint8_t *color_6dd4f8;const gpm2_ui_line_draw_in_t *line_draw;const gpm2_ui_text_render_in_t *text_render;const gpm2_ui_window_blit_in_t *window_blit;const gpm2_ui_fill_blit_in_t *fill_blit;}gpm2_ui_type3_text_draw_in_t;
typedef struct{int32_t unused_height;int32_t fill49_calls;int32_t fill49_args[2][4];int32_t fill40_calls;int32_t fill40_args[2][5];int32_t line_calls;int32_t line_args[5][5];int32_t line_results[5];int32_t width_calls;int32_t width_args[8];int32_t width_results[8];int32_t strlen_result;int32_t extra_width;int32_t color_writes;int32_t text_render_result;gpm2_ui_text_render_out_t text_render;int32_t rectangle_calls;gpm2_ui_rectangle_forward_out_t rectangle;int32_t remap_fill_reconstructed;int32_t framebuffer_copy_reconstructed;gpm2_ui_fill_blit_out_t fill_results[2];}gpm2_ui_type3_text_draw_out_t;
int32_t gpm2_ui_type3_text_draw(const char *text,uint32_t flags,const gpm2_ui_type3_text_draw_in_t *in,gpm2_ui_type3_text_draw_out_t *out);

typedef struct{gpm2_ui_type3_draw_state_t *draw_state;const char *text;const gpm2_ui_type3_text_draw_in_t *text_draw;}gpm2_ui_type3_draw_in_t;
typedef struct{int32_t state_writes;uint32_t values[8];int32_t helper470430_calls;uint32_t helper470430_args[2];int32_t type3_text_reconstructed;gpm2_ui_type3_text_draw_out_t type3_text;}gpm2_ui_type3_draw_out_t;
int32_t gpm2_ui_type3_draw(int32_t control_index,uint32_t arg2,uint32_t text_arg,uint32_t arg4,gpm2_ui_state_t *state,const gpm2_ui_type3_draw_in_t *in,gpm2_ui_type3_draw_out_t *out);


int32_t gpm2_ui_window_type3_draw(int32_t control_index,uint32_t arg2,uint32_t text_arg,uint32_t arg4,const uint8_t *window_records,uint32_t window_record_count,const gpm2_ui_type3_draw_in_t *in,gpm2_ui_type3_draw_out_t *out);

typedef struct gpm2_ui_control_draw_in_t gpm2_ui_control_draw_in_t;

typedef struct {
    uint8_t *mode_6e8ef0;
    const uint32_t *field_71508c;
    uint32_t field_6e8eec;
    uint32_t field_6be744;
    uint32_t field_6f734c;
    uint32_t field_6e9330;
    uint32_t callback_6be6f0;
    int32_t control_count;
    const gpm2_ui_callback_mode_dispatch_in_t *mode_dispatch;
    const gpm2_ui_window_blit_in_t *window_blit;
    gpm2_ui_state_t *control_state;
    const gpm2_ui_control_draw_in_t *control_draw;
} gpm2_ui_control_redraw_update_in_t;

#define GPM2_UI_CONTROL_DRAW_SPRITE_CAP 8

typedef struct gpm2_ui_control_draw_in_t {
    uint32_t image_6f7350;
    uint32_t image_6f7374;
    uint8_t *color_6dd4f8;
    const gpm2_ui_window_blit_in_t *window_blit;
    const gpm2_ui_text_render_in_t *text_render;
    const gpm2_ui_raster_in_t *line_raster;
    const gpm2_ui_sprite_draw_in_t *sprite_draw;
    const gpm2_ui_type3_draw_in_t *type3_draw;
} gpm2_ui_control_draw_in_t;

typedef struct {
    int32_t skipped_negative_one;
    int32_t skipped_hidden;
    int32_t selected_image;
    int32_t x_adjust;
    int32_t y_adjust;
    int32_t sprite_call_count;
    uint32_t sprite_args[GPM2_UI_CONTROL_DRAW_SPRITE_CAP][6];
    int32_t sprite_draw_reconstructed;
    int32_t last_sprite_result;
    gpm2_ui_sprite_draw_out_t last_sprite;
    int32_t control3_call_count;
    uint32_t control3_args[4];
    int32_t type3_reconstructed;
    gpm2_ui_type3_draw_out_t type3;
    int32_t color_write_count;
    int32_t text_render_calls;
    int32_t text_render_result;
    gpm2_ui_text_render_out_t text_render;
    int32_t line_call_count;
    int32_t line_args[2][5];
    int32_t line_results[2];
    int32_t rectangle_calls;
    int32_t rectangle_args[4];
    gpm2_ui_rectangle_forward_out_t rectangle;
} gpm2_ui_control_draw_out_t;

/* FUN_00406830 reconstructed per-control redraw helper. FUN_004097f0 and
   FUN_0046f310 remain counted controlled boundaries. */
int32_t gpm2_ui_control_draw(int32_t control_index,
                             uint32_t mode,
                             gpm2_ui_state_t *state,
                             const gpm2_ui_control_draw_in_t *in,
                             gpm2_ui_control_draw_out_t *out);

typedef struct {
    int32_t mode_writes;
    int32_t helper405830_calls;
    int32_t helper405830_args[5];
    int32_t callback_calls;
    uint32_t callback_value;
    int32_t control_helper_calls;
    int32_t control_indexes[GPM2_UI_CONTROL_MAX_ENTRIES];
    int32_t control_modes[GPM2_UI_CONTROL_MAX_ENTRIES];
    int32_t control_draw_reconstructed;
    gpm2_ui_control_draw_out_t last_control_draw;
    int32_t helper4079d0_calls;
    int32_t helper4079d0_arg;
    int32_t callback_mode_dispatch_result;
    gpm2_ui_callback_mode_dispatch_out_t callback_mode_dispatch;
    int32_t helper44d670_calls;
    int32_t helper44d670_args[4];
    int32_t rectangle_forward_result;
    gpm2_ui_rectangle_forward_out_t rectangle_forward;
} gpm2_ui_control_redraw_update_out_t;

/* FUN_00406770 controlled control redraw/update. It writes byte 0x006e8ef0
   to 0x0b and then 0x0a, conditionally counts layout helper FUN_00405830,
   counts the indirect callback and ascending FUN_00406830(index,4) calls,
   counts FUN_004079d0(5), and conditionally counts rectangle boundary
   FUN_0044d670(0,0,0x280,0x1cb) when argument bit 4 is clear. */
int32_t gpm2_ui_control_redraw_update(uint32_t flags,
                                      const gpm2_ui_control_redraw_update_in_t *in,
                                      gpm2_ui_control_redraw_update_out_t *out);

typedef struct {
    int32_t helper40fae0_calls;
    int32_t helper40fae0_args[2];
} gpm2_ui_715a28_update_out_t;

/* FUN_0040faa0 controlled thin forwarder. The oracle forwards
   (0x00715a28,arg) to still-controlled FUN_0040fae0. */
int32_t gpm2_ui_715a28_update(int32_t arg,
                              gpm2_ui_715a28_update_out_t *out);

typedef uint32_t (*gpm2_ui_system_palette_use44dae0_hook)(uint32_t dc, void *user);
typedef int32_t (*gpm2_ui_device_caps44dae0_hook)(uint32_t dc, int32_t index, void *user);
typedef void (*gpm2_ui_system_palette_entries44dae0_hook)(uint32_t dc,
                                                           uint32_t start,
                                                           uint32_t count,
                                                           uint8_t *entries,
                                                           void *user);
typedef uint32_t (*gpm2_ui_create_palette44dae0_hook)(const uint8_t *rgb_entries,
                                                       uint32_t count,
                                                       void *user);

typedef struct {
    uint32_t getdc_result;
    uint32_t system_palette_use_result;
    int32_t device_caps_result;
    uint32_t create_palette_result;
    gpm2_ui_getdc44dae0_hook getdc_hook;
    gpm2_ui_system_palette_use44dae0_hook system_palette_use_hook;
    gpm2_ui_device_caps44dae0_hook device_caps_hook;
    gpm2_ui_system_palette_entries44dae0_hook system_palette_entries_hook;
    gpm2_ui_release_dc44dae0_hook release_dc_hook;
    gpm2_ui_create_palette44dae0_hook create_palette_hook;
    void *hook_user;
} gpm2_ui_logical_palette_create44dae0_in_t;

typedef struct {
    char events[8];
    int32_t event_count;
    uint32_t dc;
    uint32_t system_palette_use;
    int32_t device_caps;
    uint8_t entries[256 * 4];
} gpm2_ui_logical_palette_create44dae0_out_t;

/* FUN_0044dae0 logical-palette creation. Input entries use the BGR0 byte
   order required by WinGSetDIBColorTable; the constructed entries passed to
   the CreatePalette boundary use PALETTEENTRY red/green/blue/flags order.
   Win32 device and object calls remain explicit hooks. */
uint32_t gpm2_ui_logical_palette_create44dae0(const uint8_t *bgr0_entries,
                                               int32_t count,
                                               const gpm2_ui_logical_palette_create44dae0_in_t *in,
                                               gpm2_ui_logical_palette_create44dae0_out_t *out);

typedef struct {
    uint32_t window;
    uint32_t memory_context;
    uint32_t *palette_handle;
    uint32_t getdc_result;
    gpm2_ui_getdc44dae0_hook getdc_hook;
    gpm2_ui_release_dc44dae0_hook release_dc_hook;
    gpm2_ui_logical_palette_create44dae0_in_t logical_palette;
    gpm2_ui_palette_select_in_t palette_select;
    const gpm2_ui_window_blit_in_t *window_blit;
    void *hook_user;
} gpm2_ui_palette_apply127b0_in_t;

typedef struct {
    uint32_t dc;
    int32_t iterations;
    uint32_t palette_handle;
    int32_t releasedc_calls;
    uint8_t final_entries[256 * 4];
    gpm2_ui_rectangle_forward_out_t rectangle;
} gpm2_ui_palette_apply127b0_out_t;

/* FUN_004127b0 palette fade/apply helper. It performs sixty five-step
   channel-clamping passes, deleting the prior global palette before creating
   and realizing each new one, then releases the window device context and
   repaints through FUN_0044d670(0,0,0x280,0x1cc). */
int32_t gpm2_ui_palette_apply127b0(const uint8_t *bgr0_target_entries,
                                    const gpm2_ui_palette_apply127b0_in_t *in,
                                    gpm2_ui_palette_apply127b0_out_t *out);

typedef int32_t (*gpm2_ui_error_dialog_hook411de0)(uint32_t window,
                                                    const char *message,
                                                    const char *title,
                                                    uint32_t flags,
                                                    void *user);
typedef void (*gpm2_ui_get_palette_entries_hook411de0)(uint32_t palette,
                                                        uint32_t start,
                                                        uint32_t count,
                                                        uint8_t *entries,
                                                        void *user);
typedef uint32_t (*gpm2_ui_create_palette_hook411de0)(const uint8_t *entries,
                                                       uint32_t count,
                                                       void *user);
typedef void (*gpm2_ui_select_palette_hook411de0)(uint32_t context,
                                                   uint32_t palette,
                                                   uint32_t force_background,
                                                   void *user);
typedef void (*gpm2_ui_set_dib_color_table_hook411de0)(uint32_t context,
                                                        uint32_t start,
                                                        uint32_t count,
                                                        const uint8_t *entries,
                                                        void *user);
typedef void (*gpm2_ui_repaint_hook411de0)(int32_t x,
                                            int32_t y,
                                            int32_t width,
                                            int32_t rows,
                                            void *user);

typedef struct {
    gpm2_ui_logical_palette_create44dae0_in_t logical_palette;
    gpm2_ui_palette_select_in_t palette_select;
    gpm2_ui_palette_apply127b0_in_t palette_apply;
    uint8_t *framebuffer;
    const char *fallback_prefix;
    uint32_t window;
    uint32_t *current_palette;
    uint32_t memory_context;
    uint32_t dib_context;
    int32_t error_dialog_result;
    gpm2_ui_error_dialog_hook411de0 error_dialog_hook;
    gpm2_ui_get_palette_entries_hook411de0 get_palette_entries_hook;
    gpm2_ui_create_palette_hook411de0 create_palette_hook;
    gpm2_ui_select_palette_hook411de0 select_palette_hook;
    gpm2_ui_set_dib_color_table_hook411de0 set_dib_color_table_hook;
    gpm2_ui_repaint_hook411de0 repaint_hook;
    void *hook_user;
} gpm2_ui_pcx_draw411de0_in_t;

typedef struct {
    int32_t fallback_used;
    int32_t invalid_header;
    int32_t error_dialog_calls;
    int32_t rows;
    int32_t row_width;
    int32_t xstart;
    int32_t xend;
    int32_t decode_calls;
    int32_t get_palette_entries_calls;
    int32_t create_palette_calls;
    int32_t select_palette_calls;
    int32_t set_dib_color_table_calls;
    int32_t palette_apply_calls;
    int32_t repaint_calls;
    int32_t repaint_args[4];
    uint32_t created_palette;
    gpm2_ui_palette_apply127b0_out_t palette_apply_result;
} gpm2_ui_pcx_draw411de0_out_t;

/* FUN_00411de0 PCX file/header/palette/positioning wrapper. File decoding,
   logical-palette creation, palette selection and flag-0x80 palette fade/apply
   composition are genuine. Error-dialog and final repaint operations remain
   explicit hooks at the platform boundary. */
int32_t gpm2_ui_pcx_draw411de0(const char *path,
                               int32_t x,
                               int32_t y,
                               int32_t width,
                               int32_t height,
                               uint32_t flags,
                               const gpm2_ui_pcx_draw411de0_in_t *in,
                               gpm2_ui_pcx_draw411de0_out_t *out);

typedef const char *(*gpm2_ui_window_region_path_hook)(int32_t oracle_path, void *user);

typedef struct {
    int8_t mode_6e9328;
    int32_t strncmp_result;
    uint8_t *field_7153fc;
    gpm2_ui_window_region_path_hook path_hook;
    void *path_user;
    const gpm2_ui_pcx_draw411de0_in_t *pcx_draw;
} gpm2_ui_window_region_update_in_t;

typedef struct {
    int32_t strncmp_calls;
    int32_t strncmp_args[3];
    int32_t field7153fc_writes;
    int32_t helper411de0_calls;
    int32_t helper411de0_args[6];
    int32_t pcx_draw_result;
    gpm2_ui_pcx_draw411de0_out_t pcx_draw;
} gpm2_ui_window_region_update_out_t;

/* FUN_00411d80 controlled region-update wrapper. When byte 0x006e9328 is
   sign-extended value 0x0b, it counts strncmp(arg1,0x00715c44,3); a nonzero
   controlled result clears byte 0x007153fc. It then always counts and may
   genuinely compose FUN_00411de0(arg1,0,0,0x280,0x1cc,arg2) when a PCX input
   and path translation hook are supplied. The string compare result is a
   controlled input because the oracle reads fixed UI memory not modeled here. */
int32_t gpm2_ui_window_region_update(int32_t arg1,
                                     int32_t arg2,
                                     const gpm2_ui_window_region_update_in_t *in,
                                     gpm2_ui_window_region_update_out_t *out);

/* FUN_004f58c0 controlled record lookup. Returns -2 for invalid controlled
/* FUN_004f58c0 controlled record lookup. Returns -2 for invalid controlled
   input and -1 when no active record has the requested identity. */
int32_t gpm2_ui_record_index_from_id(uint32_t identity,
                                     const uint8_t *records,
                                     int32_t record_count);

/* FUN_004f5810 controlled active-record validation. */
int32_t gpm2_ui_record_index_active(int32_t index,
                                    const uint8_t *records,
                                    int32_t record_count);

/* FUN_004f5890 controlled identity validation composition. */
int32_t gpm2_ui_record_id_active(uint32_t identity,
                                 const uint8_t *records,
                                 int32_t record_count);

#endif
