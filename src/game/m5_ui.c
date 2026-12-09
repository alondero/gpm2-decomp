#define _CRT_SECURE_NO_WARNINGS

#include "m5_ui.h"

#include "m5_pcx.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint32_t ui_record_read_u32(const uint8_t *record, uint32_t offset) {
    uint32_t value;
    memcpy(&value, record + offset, sizeof(value));
    return value;
}

static void ui_record_write_u32(uint8_t *record, uint32_t offset, uint32_t value) {
    memcpy(record + offset, &value, sizeof(value));
}

int32_t gpm2_ui_record_restore(int32_t index,
                               const uint8_t *records,
                               int32_t record_count,
                               gpm2_ui_state_t *state) {
    const uint8_t *record;
    uint32_t offset;
    if (records == 0 || state == 0 || index < 0 || index >= record_count) {
        return -1;
    }
    offset = (uint32_t)index * GPM2_UI_RECORD_STRIDE;
    record = records + offset;

    state->window_index = index;
    state->field_713d40 = ui_record_read_u32(record, 0x000c);
    state->wing_framebuffer = ui_record_read_u32(record, 0x5542);
    state->wing_memory_context = ui_record_read_u32(record, 0x5546);
    state->background_buffer = ui_record_read_u32(record, 0x554a);
    state->field_6909fc = ui_record_read_u32(record, 0x0018);
    state->field_6b741c = ui_record_read_u32(record, 0x001c);
    state->field_695f00 = ui_record_read_u32(record, 0x0020);
    state->screen_callback = ui_record_read_u32(record, 0x0024);
    state->field_695f08 = ui_record_read_u32(record, 0x0028);
    state->field_6be6f0 = ui_record_read_u32(record, 0x002c);
    state->field_6be6f4 = ui_record_read_u32(record, 0x0030);
    state->field_6be6f8 = ui_record_read_u32(record, 0x0034);
    state->control_count = ui_record_read_u32(record, 0x0038);
    state->focused_control = ui_record_read_u32(record, 0x003c);
    state->field_690a00 = ui_record_read_u32(record, 0x0044);
    state->input_state = ui_record_read_u32(record, 0x0048);
    state->field_695f10 = ui_record_read_u32(record, 0x004c);
    state->field_695f18 = ui_record_read_u32(record, 0x0050);
    state->field_690a08 = ui_record_read_u32(record, 0x0054);
    state->field_695ef0 = ui_record_read_u32(record, 0x0058);
    memcpy(state->control_records, record + 0x005c, GPM2_UI_CONTROL_TABLE_BYTES);
    memcpy(state->table_692f30, record + 0x2fdc, GPM2_UI_TABLE_692F30_BYTES);
    memcpy(state->control_text, record + 0x300e, GPM2_UI_CONTROL_TEXT_BYTES);
    state->field_692f6c = ui_record_read_u32(record, 0x552a);
    return 1;
}

int32_t gpm2_ui_record_capture(int32_t index,
                               uint32_t capture_value,
                               uint8_t *records,
                               int32_t record_count,
                               const gpm2_ui_state_t *state) {
    uint8_t *record;
    uint32_t offset;
    if (records == 0 || state == 0 || index < 0 || index >= record_count) {
        return -1;
    }
    offset = (uint32_t)index * GPM2_UI_RECORD_STRIDE;
    record = records + offset;

    if (index == 0) {
        ui_record_write_u32(record, 0x000c, state->zero_field_6e932c);
        ui_record_write_u32(record, 0x5542, state->zero_wing_framebuffer);
        ui_record_write_u32(record, 0x554a, state->zero_background_buffer);
        ui_record_write_u32(record, 0x5546, state->zero_wing_memory_context);
    } else {
        ui_record_write_u32(record, 0x000c, capture_value);
        ui_record_write_u32(record, 0x5546, state->wing_memory_context);
        ui_record_write_u32(record, 0x5542, state->wing_framebuffer);
        ui_record_write_u32(record, 0x554a, state->background_buffer);
    }
    ui_record_write_u32(record, 0x0008, 1u);
    ui_record_write_u32(record, 0x0018, state->field_6909fc);
    ui_record_write_u32(record, 0x001c, state->field_6b741c);
    ui_record_write_u32(record, 0x0020, state->field_695f00);
    ui_record_write_u32(record, 0x0024, state->screen_callback);
    ui_record_write_u32(record, 0x0028, state->field_695f08);
    ui_record_write_u32(record, 0x002c, state->field_6be6f0);
    ui_record_write_u32(record, 0x0030, state->field_6be6f4);
    ui_record_write_u32(record, 0x0034, state->field_6be6f8);
    ui_record_write_u32(record, 0x0038, state->control_count);
    ui_record_write_u32(record, 0x003c, state->focused_control);
    ui_record_write_u32(record, 0x0040, state->field_717610);
    ui_record_write_u32(record, 0x0044, state->field_690a00);
    ui_record_write_u32(record, 0x0048, state->input_state);
    ui_record_write_u32(record, 0x004c, state->field_695f10);
    ui_record_write_u32(record, 0x0050, state->field_695f18);
    ui_record_write_u32(record, 0x0054, state->field_690a08);
    ui_record_write_u32(record, 0x0058, state->field_695ef0);
    ui_record_write_u32(record, 0x553e, (uint32_t)(int32_t)state->field_6e8ef0);
    memcpy(record + 0x005c, state->control_records, GPM2_UI_CONTROL_TABLE_BYTES);
    memcpy(record + 0x2fdc, state->table_692f30, GPM2_UI_TABLE_692F30_BYTES);
    memcpy(record + 0x300e, state->control_text, GPM2_UI_CONTROL_TEXT_BYTES);
    ui_record_write_u32(record, 0x552a, state->field_692f6c);
    return 1;
}

int32_t gpm2_ui_root_record_capture(uint8_t *records,
                                    int32_t record_count,
                                    const gpm2_ui_state_t *state) {
    if (records == 0 || state == 0 || record_count <= 0) {
        return -1;
    }
    ui_record_write_u32(records, 0x0000, 0xffffffffu);
    ui_record_write_u32(records, 0x0004, 0u);
    ui_record_write_u32(records, 0x0014, 0u);
    ui_record_write_u32(records, 0x0010, 0u);
    return gpm2_ui_record_capture(0, state->zero_field_6e932c,
                                  records, record_count, state);
}

int32_t gpm2_ui_record_group_update(uint8_t *records,
                                    int32_t record_count,
                                    gpm2_ui_state_t *state,
                                    uint32_t hidden_window_handles[6]) {
    int32_t index;
    if (records == 0 || state == 0 || hidden_window_handles == 0 || record_count < 7) {
        return -1;
    }
    state->field_71b324 = (uint32_t)state->window_index;
    for (index = 1; index < 7; index++) {
        uint32_t handle = 0;
        if (gpm2_ui_record_hide_window(index, records, record_count, &handle) != 1) {
            handle = 0;
        }
        hidden_window_handles[index - 1] = handle;
    }
    if (state->field_713d40 == state->zero_field_6e932c) {
        (void)gpm2_ui_record_capture(0, state->zero_field_6e932c,
                                     records, record_count, state);
    }
    return 1;
}

int32_t gpm2_ui_record_hide_window(int32_t index,
                                   const uint8_t *records,
                                   int32_t record_count,
                                   uint32_t *show_window_handle) {
    const uint8_t *record;
    uint32_t handle;
    if (records == 0 || show_window_handle == 0 || index >= record_count) {
        return -1;
    }
    if (index < 0) {
        return 0;
    }
    record = records + (uint32_t)index * GPM2_UI_RECORD_STRIDE;
    handle = ui_record_read_u32(record, 0x000c);
    if (handle == 0 || ui_record_read_u32(record, 0x0008) == 0) {
        return 0;
    }
    *show_window_handle = handle;
    return 1;
}

int32_t gpm2_ui_record_show_window(int32_t index,
                                   const uint8_t *records,
                                   int32_t record_count,
                                   int8_t mode_6e8ef0,
                                   uint32_t field_695f00,
                                   uint32_t *show_window_handle) {
    const uint8_t *record;
    uint32_t handle;
    if (records == 0 || show_window_handle == 0 || index >= record_count) {
        return -1;
    }
    if (index < 0) {
        return 0;
    }
    record = records + (uint32_t)index * GPM2_UI_RECORD_STRIDE;
    handle = ui_record_read_u32(record, 0x000c);
    if (handle == 0 || ui_record_read_u32(record, 0x0008) == 0) {
        return 0;
    }
    if (ui_record_read_u32(record, 0x0000) == 1u &&
        (mode_6e8ef0 != 0x0b || field_695f00 != 0x00481250u)) {
        return 0;
    }
    *show_window_handle = handle;
    return 1;
}

int32_t gpm2_ui_window_activate(int32_t index,
                                const uint8_t *records,
                                int32_t record_count,
                                gpm2_ui_state_t *state,
                                uint32_t *message_beep,
                                int32_t *result) {
    const uint8_t *record;
    uint8_t depth;
    if (state == 0 || message_beep == 0 || result == 0) {
        return -1;
    }
    *message_beep = 0;
    depth = state->window_stack_depth;
    if (depth == 10 || index == -1) {
        if (depth == 10) {
            *message_beep = 0x10u;
        }
        *result = -1;
        return 1;
    }
    if (records == 0 || index < -1 || index >= record_count) {
        return -1;
    }
    record = records + (uint32_t)index * GPM2_UI_RECORD_STRIDE;
    state->window_stack_field_713d40[depth] = state->field_713d40;
    state->window_stack_wing_memory[depth] = state->wing_memory_context;
    state->window_stack_wing_framebuffer[depth] = state->wing_framebuffer;
    state->window_stack_background[depth] = state->background_buffer;
    state->window_stack_window_index[depth] = state->window_index;
    state->window_index = index;
    state->field_713d40 = ui_record_read_u32(record, 0x000c);
    state->wing_memory_context = ui_record_read_u32(record, 0x5546);
    state->wing_framebuffer = ui_record_read_u32(record, 0x5542);
    state->background_buffer = ui_record_read_u32(record, 0x554a);
    (void)gpm2_ui_record_restore(index, records, record_count, state);
    state->window_stack_depth = (uint8_t)(depth + 1u);
    *result = index;
    return 1;
}

int32_t gpm2_ui_window_close(const uint8_t *records,
                             int32_t record_count,
                             gpm2_ui_state_t *state,
                             uint32_t window_visible,
                             int32_t *message_beep,
                             int32_t *focus_helper_calls,
                             gpm2_ui_window_focus_events_t *focus_events,
                             int32_t *result) {
    uint8_t depth;
    int32_t window_index;
    if (state == 0 || message_beep == 0 || focus_helper_calls == 0 || focus_events == 0 || result == 0) {
        return -1;
    }
    *message_beep = -1;
    *focus_helper_calls = 0;
    memset(focus_events, 0, sizeof(*focus_events));
    depth = state->window_stack_depth;
    if (depth == 0) {
        *message_beep = 0x30;
        *result = state->window_index;
        return 1;
    }
    if (depth > 10) {
        return -1;
    }
    window_index = state->window_stack_window_index[depth - 1u];
    if (state->window_stack_background[depth - 1u] != 0 &&
        (records == 0 || window_index < 0 || window_index >= record_count)) {
        return -1;
    }
    depth = (uint8_t)(depth - 1u);
    state->window_stack_depth = depth;
    if (state->window_stack_background[depth] == 0) {
        *message_beep = 0;
        *result = state->window_index;
        return 1;
    }
    window_index = state->window_stack_window_index[depth];
    if (window_visible == 0 && window_index != 0) {
        *focus_helper_calls = 1;
        (void)gpm2_ui_record_focus_window(0, records, record_count, state, focus_events);
    } else {
        state->window_index = window_index;
        state->field_713d40 = state->window_stack_field_713d40[depth];
        state->wing_memory_context = state->window_stack_wing_memory[depth];
        state->wing_framebuffer = state->window_stack_wing_framebuffer[depth];
        state->background_buffer = state->window_stack_background[depth];
        (void)gpm2_ui_record_restore(window_index, records, record_count, state);
    }
    *result = state->window_index;
    return 1;
}

int32_t gpm2_ui_record_focus_window(int32_t index,
                                    const uint8_t *records,
                                    int32_t record_count,
                                    gpm2_ui_state_t *state,
                                    gpm2_ui_window_focus_events_t *events) {
    const uint8_t *record;
    uint32_t handle;
    if (records == 0 || state == 0 || events == 0 || index < 0 || index >= record_count) {
        return -1;
    }
    memset(events, 0, sizeof(*events));
    record = records + (uint32_t)index * GPM2_UI_RECORD_STRIDE;
    handle = ui_record_read_u32(record, 0x000c);
    if (handle == 0 || ui_record_read_u32(record, 0x0008) == 0) {
        return 0;
    }
    if (state->field_715000 != 0 && state->field_6e5710 != 0) {
        events->set_window_long_calls = 1;
        events->set_window_long_hwnd = state->field_715000;
        events->set_window_long_index = 0xfffffffcu;
        events->set_window_long_value = state->field_6973d4;
        events->send_message_calls = 1;
        events->send_message_hwnd = state->field_715000;
        events->send_message_message = 0x112u;
        events->send_message_wparam = 0xf060u;
        events->send_message_lparam = 0u;
        state->field_715000 = 0u;
    }
    events->bring_to_top_calls = 1;
    events->bring_to_top_hwnd = handle;
    events->set_active_calls = 1;
    events->set_active_hwnd = handle;
    (void)gpm2_ui_record_restore(index, records, record_count, state);
    return 1;
}

int32_t gpm2_ui_record_window_cycle(int32_t index,
                                    const uint8_t *records,
                                    int32_t record_count,
                                    gpm2_ui_state_t *state,
                                    uint32_t window_visible,
                                    const gpm2_ui_client_update_input_t *client_input,
                                    int32_t *activation_result,
                                    int32_t *draw_calls,
                                    gpm2_ui_client_update_events_t *client_events,
                                    int32_t *close_calls) {
    const uint8_t *record;
    uint32_t activate_beep;
    int32_t close_beep;
    int32_t focus_helper_calls;
    int32_t close_result;
    gpm2_ui_window_focus_events_t focus_events;
    if (client_input == 0 || activation_result == 0 || draw_calls == 0 ||
        client_events == 0 || close_calls == 0) {
        return -1;
    }
    *activation_result = 0;
    *draw_calls = 0;
    *close_calls = 0;
    if (records == 0 || state == 0 || index >= record_count) {
        return -1;
    }
    if (index < 0) {
        return 0;
    }
    record = records + (uint32_t)index * GPM2_UI_RECORD_STRIDE;
    if (ui_record_read_u32(record, 0x000c) == 0 ||
        ui_record_read_u32(record, 0x0008) == 0) {
        return 0;
    }
    if (gpm2_ui_window_activate(index, records, record_count, state,
                                &activate_beep, activation_result) != 1) {
        return -1;
    }
    if (gpm2_ui_current_record_client_update(records, record_count, state,
                                             client_input->rect_left,
                                             client_input->rect_top,
                                             client_input->rect_right,
                                             client_input->rect_bottom,
                                             client_input->callback_present,
                                             client_events) != 1) {
        return -1;
    }
    *draw_calls = 1;
    if (*activation_result != -1) {
        if (gpm2_ui_window_close(records, record_count, state, window_visible,
                                 &close_beep, &focus_helper_calls,
                                 &focus_events, &close_result) != 1) {
            return -1;
        }
        *close_calls = 1;
    }
    return 1;
}

int32_t gpm2_ui_record_window_cycle_forward(int32_t index,
                                            const uint8_t *records,
                                            int32_t record_count,
                                            gpm2_ui_state_t *state,
                                            uint32_t window_visible,
                                            const gpm2_ui_client_update_input_t *client_input,
                                            int32_t *activation_result,
                                            int32_t *draw_calls,
                                            gpm2_ui_client_update_events_t *client_events,
                                            int32_t *close_calls) {
    return gpm2_ui_record_window_cycle(index, records, record_count, state,
                                       window_visible, client_input,
                                       activation_result, draw_calls,
                                       client_events, close_calls);
}

int32_t gpm2_ui_record_window_cycle_group(uint8_t *records,
                                          int32_t record_count,
                                          gpm2_ui_state_t *state,
                                          uint32_t window_visible,
                                          const gpm2_ui_client_update_input_t *client_input,
                                          gpm2_ui_window_cycle_group_events_t *events) {
    int32_t index;
    if (records == 0 || state == 0 || client_input == 0 || events == 0 || record_count < 7) {
        return -1;
    }
    memset(events, 0, sizeof(*events));
    for (index = 1; index < 7; index++) {
        int32_t activation_result = 0;
        int32_t draw_calls = 0;
        int32_t close_calls = 0;
        gpm2_ui_client_update_events_t client_events;
        if (gpm2_ui_record_window_cycle(index, records, record_count, state,
                                        window_visible, client_input,
                                        &activation_result, &draw_calls,
                                        &client_events, &close_calls) == -1) {
            return -1;
        }
        events->activation_results[index - 1] = activation_result;
        events->draw_calls[index - 1] = draw_calls;
        events->close_calls[index - 1] = close_calls;
        if (draw_calls != 0 && events->draw_count < 6u) {
            events->draw_order[events->draw_count] = index;
        }
        if (draw_calls != 0) {
            events->draw_count++;
        }
    }
    return 1;
}

int32_t gpm2_ui_record_one_title_update(const char *title,
                                        const uint8_t *records,
                                        int32_t record_count,
                                        gpm2_ui_window_title_events_t *events) {
    int32_t index;
    const uint8_t *record;
    if (title == 0 || records == 0 || events == 0 || record_count < 7 ||
        strlen(title) >= 200u) {
        return -1;
    }
    memset(events, 0, sizeof(*events));
    events->formatter_calls = 1;
    index = gpm2_ui_record_index_from_id(1u, records, record_count);
    if (index == -2) {
        return -1;
    }
    if (index != -1) {
        record = records + (uint32_t)index * GPM2_UI_RECORD_STRIDE;
        events->set_window_text_calls = 1;
        events->set_window_text_hwnd = ui_record_read_u32(record, 0x000c);
        memcpy(events->set_window_text_text, title, strlen(title) + 1u);
    }
    return 1;
}

int32_t gpm2_ui_window_batch_update(const char *title,
                                    uint8_t *records,
                                    int32_t record_count,
                                    gpm2_ui_state_t *state,
                                    uint32_t window_visible,
                                    const gpm2_ui_client_update_input_t *client_input,
                                    gpm2_ui_window_batch_events_t *events) {
    if (title == 0 || records == 0 || state == 0 || client_input == 0 || events == 0 || record_count < 7) {
        return -1;
    }
    memset(events, 0, sizeof(*events));
    if (gpm2_ui_record_one_title_update(title, records, record_count,
                                        &events->title_events) != 1) {
        return -1;
    }
    if (gpm2_ui_record_window_cycle_group(records, record_count, state,
                                          window_visible, client_input,
                                          &events->cycle_events) != 1) {
        return -1;
    }
    events->restore_result = gpm2_ui_record_restore(0, records, record_count, state);
    if (events->restore_result != 1) {
        return -1;
    }
    return 1;
}

int32_t gpm2_ui_screen_refresh(uint32_t flags,
                               gpm2_ui_state_t *state,
                               gpm2_ui_screen_refresh_events_t *events) {
    int32_t index;
    int32_t count;
    if (state == 0 || events == 0 || state->field_695f00 == 0) {
        return -1;
    }
    memset(events, 0, sizeof(*events));
    events->control_redraw_first = -1;
    events->control_redraw_last = -1;
    events->redraw_callback_calls = 1;
    if (state->field_690a04 != 0) {
        events->helper451140_calls = 1;
    }
    count = (int32_t)state->control_count;
    for (index = 0; index < count; index++) {
        if (events->control_redraw_first == -1) {
            events->control_redraw_first = index;
        }
        events->control_redraw_last = index;
        events->control_redraw_calls++;
    }
    events->helper4079d0_calls = 1;
    if (state->field_6b741c != 0) {
        events->post_callback_calls = 1;
    }
    if ((flags & 4u) == 0) {
        events->region_helper_calls = 1;
        events->region_args[0] = 0;
        events->region_args[1] = 0;
        events->region_args[2] = 640;
        events->region_args[3] = 459;
    }
    state->field_717608 = 0;
    return 1;
}

int32_t gpm2_ui_screen_refresh_entry(uint32_t flags,
                                     gpm2_ui_state_t *state,
                                     gpm2_ui_screen_refresh_events_t *events) {
    return gpm2_ui_screen_refresh(flags, state, events);
}

int32_t gpm2_ui_current_record_client_update(const uint8_t *records,
                                             int32_t record_count,
                                             gpm2_ui_state_t *state,
                                             int32_t rect_left,
                                             int32_t rect_top,
                                             int32_t rect_right,
                                             int32_t rect_bottom,
                                             uint32_t callback_present,
                                             gpm2_ui_client_update_events_t *events) {
    const uint8_t *record;
    uint8_t flags;
    int32_t window_index;
    if (records == 0 || state == 0 || events == 0 ||
        state->window_index < 0 || state->window_index >= record_count) {
        return -1;
    }
    memset(events, 0, sizeof(*events));
    window_index = state->window_index;
    events->get_client_rect_calls = 1;
    events->get_client_rect_hwnd = state->field_713d40;
    record = records + (uint32_t)window_index * GPM2_UI_RECORD_STRIDE;
    flags = record[0x14];
    if ((flags & 4u) != 0) {
        events->helper_44ead0_calls = 1;
        if (gpm2_ui_screen_refresh_entry(0, state,
                                         &events->screen_refresh_events) != 1) {
            return -1;
        }
        return 1;
    }
    if ((flags & 1u) != 0) {
        if (callback_present != 0) {
            events->callback_calls = 1;
        }
        if ((flags & 8u) == 0) {
            return 1;
        }
    }
    events->region_helper_calls = 1;
    events->region_args[0] = window_index;
    events->region_args[1] = 0;
    events->region_args[2] = 0;
    events->region_args[3] = rect_right - rect_left;
    events->region_args[4] = rect_bottom - rect_top;
    events->region_args[5] = 0;
    return 1;
}

static const uint8_t gpm2_ui_font_width_403e30_table[256] = {
    13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,
    13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,
    13,6,9,20,15,24,18,13,9,9,12,16,6,13,6,10,
    15,10,15,15,16,15,15,15,14,15,6,6,16,16,16,15,
    25,20,18,18,18,16,14,19,18,6,14,18,15,21,18,20,
    16,20,18,16,16,18,18,26,18,19,16,8,10,8,16,14,
    7,15,15,15,15,15,10,15,14,6,8,15,6,22,14,16,
    15,15,10,14,10,14,16,22,16,16,14,13,13,13,13,13,
    13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,
    13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,
    13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,
    13,13,13,13,13,13,13,13,13,13,13,13,13,13,13,15,
    20,20,20,20,20,20,26,18,13,16,13,13,13,13,13,13,
    13,18,13,13,13,13,20,16,20,13,13,13,17,13,13,13,
    18,18,13,13,13,18,22,15,15,15,15,15,6,6,6,6,
    13,14,16,16,16,13,16,13,16,14,14,14,14,13,13,16,
};

static const uint8_t gpm2_ui_font_width_404210_table[256] = {
    6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,
    6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,
    4,2,6,8,6,11,7,2,3,3,6,6,3,5,2,6,
    6,4,6,6,6,6,6,6,6,6,2,3,4,6,4,6,
    6,8,7,7,7,6,6,8,7,2,6,7,6,8,7,8,
    6,8,7,7,6,7,8,12,7,7,7,4,6,4,6,6,
    2,6,6,6,6,6,4,6,6,2,3,5,2,8,6,6,
    6,6,4,6,4,6,6,10,6,6,6,6,6,6,6,6,
    14,7,14,7,6,6,6,6,6,6,6,6,6,6,6,6,
    6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,
    6,2,8,6,8,9,2,5,4,11,4,7,5,4,10,7,
    4,4,4,4,3,6,4,3,4,3,4,7,10,10,10,6,
    10,10,10,10,9,10,10,7,6,6,6,6,4,4,5,5,
    9,7,9,9,9,9,9,6,8,8,8,8,8,8,6,5,
    6,6,6,6,6,6,11,6,6,6,6,6,4,4,4,4,
    6,6,6,6,6,6,6,10,6,6,6,6,6,6,6,6,
};

static const uint8_t gpm2_ui_font_width_404530_table[256] = {
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    5,3,7,9,8,12,8,3,4,4,7,7,4,5,3,7,
    7,5,7,7,8,7,7,7,7,7,3,4,5,6,5,7,
    7,10,10,10,10,9,8,10,10,2,7,10,9,11,10,11,
    9,11,10,9,10,10,10,16,10,10,10,5,7,5,7,7,
    3,7,7,7,7,7,5,7,7,3,4,7,3,12,7,7,
    7,7,5,7,5,7,8,12,9,8,7,7,7,7,7,7,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    7,3,8,11,8,13,3,7,7,12,5,8,7,5,12,9,
    5,7,6,6,4,9,6,4,6,4,5,8,10,11,10,8,
    11,11,11,11,11,11,13,11,10,10,10,10,4,4,5,5,
    12,10,12,12,12,12,12,7,7,10,10,10,10,11,10,8,
    8,8,8,8,8,8,13,8,8,8,8,8,5,5,5,5,
    8,8,8,8,8,8,8,8,12,8,8,8,8,9,8,9,
};

static const uint8_t gpm2_ui_font_width_404890_table[256] = {
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    5,3,7,9,7,12,8,3,4,4,7,7,4,5,3,7,
    7,5,7,7,7,7,7,7,7,7,3,4,5,6,5,7,
    7,9,9,8,9,8,8,9,9,3,7,9,8,11,9,9,
    9,9,10,8,9,9,9,15,10,11,10,5,7,5,7,7,
    3,7,7,7,7,7,5,7,7,3,4,7,3,11,7,7,
    7,7,5,7,5,7,8,11,9,8,7,7,7,7,7,7,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    7,4,7,7,9,9,4,7,6,11,4,8,7,5,11,9,
    4,7,5,5,5,8,6,3,5,4,4,8,12,12,12,7,
    9,9,9,9,9,9,13,8,8,8,8,8,4,4,5,5,
    10,9,9,9,9,9,9,7,9,9,9,9,9,11,8,7,
    7,7,7,7,7,7,11,7,7,7,7,7,5,5,5,5,
    7,7,7,7,7,7,7,5,7,7,7,7,7,9,7,9,
};

static const uint8_t gpm2_ui_font_width_404ba0_table[256] = {
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    5,4,7,9,8,12,9,7,4,4,7,7,4,6,4,5,
    8,6,8,7,8,7,8,8,8,8,4,4,8,6,8,6,
    12,9,9,10,10,9,9,11,9,6,8,11,9,13,10,11,
    9,11,10,8,10,10,10,13,10,10,9,5,7,5,7,8,
    6,8,7,7,7,7,7,8,7,4,5,8,4,10,7,8,
    7,8,6,6,6,7,7,10,7,8,7,5,3,5,7,7,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    7,4,7,7,7,10,4,6,7,12,5,9,8,7,12,10,
    5,8,6,7,5,8,6,4,6,5,5,9,12,12,13,7,
    9,9,9,9,9,9,11,10,9,9,9,9,6,6,6,6,
    10,9,11,11,11,11,11,7,11,10,10,10,10,10,8,9,
    6,6,6,6,6,6,10,7,7,7,7,7,6,6,6,6,
    8,7,8,8,8,8,8,6,8,7,7,7,7,8,7,8,
};

int32_t gpm2_ui_font_width_403e30(int32_t character) {
    return gpm2_ui_font_width_403e30_table[(uint8_t)character];
}

int32_t gpm2_ui_font_width_404210(int32_t character) {
    return gpm2_ui_font_width_404210_table[(uint8_t)character];
}

int32_t gpm2_ui_font_width_404530(int32_t character) {
    return gpm2_ui_font_width_404530_table[(uint8_t)character];
}

int32_t gpm2_ui_font_width_404890(int32_t character) {
    return gpm2_ui_font_width_404890_table[(uint8_t)character];
}

int32_t gpm2_ui_font_width_404ba0(int32_t character) {
    return gpm2_ui_font_width_404ba0_table[(uint8_t)character];
}

int32_t gpm2_ui_character_width(int32_t character,
                                int32_t font,
                                const gpm2_ui_character_width_in_t *in,
                                gpm2_ui_character_width_out_t *out) {
    uint32_t case_index;
    int32_t width = 0;
    int32_t helper_result = 0;
    if (out == 0) {
        return -1;
    }
    (void)in;
    memset(out, 0, sizeof(*out));
    case_index = (uint32_t)font - 2u;
    out->case_index = (int32_t)case_index;
    if (case_index > 8u) {
        return 0;
    }
    out->helper_arg = (uint32_t)(uint8_t)character;
    if (case_index == 2u) {
        width = (int32_t)((uint32_t)width + 1u);
        out->pre_increment = 1;
    }
    if (case_index == 0u || case_index == 2u || case_index == 3u || case_index == 4u) {
        out->selected_helper = 0x404530;
        helper_result = gpm2_ui_font_width_404530(character);
    } else if (case_index == 1u) {
        out->selected_helper = 0x404210;
        helper_result = gpm2_ui_font_width_404210(character);
    } else if (case_index == 5u) {
        out->selected_helper = 0x404890;
        helper_result = gpm2_ui_font_width_404890(character);
    } else if (case_index == 6u) {
        out->selected_helper = 0x404ba0;
        helper_result = gpm2_ui_font_width_404ba0(character);
    } else {
        out->selected_helper = 0x403e30;
        helper_result = gpm2_ui_font_width_403e30(character);
    }
    out->helper_calls = 1;
    out->helper_result = helper_result;
    return (int32_t)((uint32_t)width + (uint32_t)helper_result);
}

int32_t gpm2_ui_text_width(const char *text,
                           int32_t font,
                           const gpm2_ui_character_width_in_t *in,
                           gpm2_ui_text_width_out_t *out) {
    int32_t sum = 0;
    const uint8_t *scan;
    if (text == 0 || out == 0) {
        return -1;
    }
    (void)in;
    memset(out, 0, sizeof(*out));
    scan = (const uint8_t *)text;
    while (*scan != 0u) {
        uint32_t encoded = ((uint32_t)font & 0xffffff00u) | (uint32_t)*scan;
        gpm2_ui_character_width_out_t character_out;
        int32_t width = gpm2_ui_character_width((int32_t)encoded, font, in, &character_out);
        if (out->width_call_count < GPM2_UI_TEXT_WIDTH_EVENT_CAP) {
            int32_t slot = out->width_call_count;
            out->encoded_args[slot] = encoded;
            out->fonts[slot] = font;
            out->helper_ids[slot] = character_out.selected_helper;
            out->width_results[slot] = width;
        }
        sum = (int32_t)((uint32_t)sum + (uint32_t)width);
        out->character_count++;
        out->width_call_count++;
        scan++;
    }
    out->width_sum = sum;
    return sum;
}

static int32_t ui_arithmetic_shift_one(int32_t value) {
    int32_t result = value / 2;
    if (value < 0 && (value & 1) != 0) {
        result--;
    }
    return result;
}

int32_t gpm2_ui_centered_text_draw(int32_t arg1,
                                   int32_t arg2,
                                   int32_t arg3,
                                   int32_t arg4,
                                   const gpm2_ui_centered_text_draw_in_t *in,
                                   gpm2_ui_centered_text_draw_out_t *out) {
    int32_t adjustment;
    int32_t adjusted_arg2;
    int32_t measure_result;
    if (in == 0 || out == 0) {
        return -1;
    }
    if (in->draw_text != 0 && in->text_render == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    measure_result = in->measure_result;
    if (in->measure_text != 0) {
        measure_result = gpm2_ui_text_width(in->measure_text, arg4,
                                            in->character_width,
                                            &out->text_width);
        out->measure_reconstructed = 1;
    }
    adjustment = ui_arithmetic_shift_one(measure_result);
    adjusted_arg2 = (int32_t)((uint32_t)arg2 - (uint32_t)adjustment);
    out->measure_calls = 1;
    out->measure_args[0] = arg1;
    out->measure_args[1] = arg4;
    out->center_adjustment = adjustment;
    out->draw_calls = 1;
    out->draw_args[0] = arg1;
    out->draw_args[1] = adjusted_arg2;
    out->draw_args[2] = arg3;
    out->draw_args[3] = arg4;
    if (in->draw_text != 0) {
        int32_t draw_result = gpm2_ui_text_render(in->draw_text, adjusted_arg2,
                                                  arg3, arg4, in->text_render,
                                                  &out->text_render);
        out->draw_reconstructed = 1;
        return draw_result;
    }
    return in->draw_result;
}

int32_t gpm2_ui_glyph_effect_dispatch(int32_t color,
                                      int32_t mode,
                                      const gpm2_ui_glyph_effect_dispatch_in_t *in,
                                      gpm2_ui_glyph_effect_dispatch_out_t *out) {
    int32_t selected_mode;
    int32_t width;
    int32_t height;
    uint32_t encoded_color;
    if (in == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    if (in->character_index < 0) {
        out->skipped_negative_index = 1;
        return (int32_t)in->framebuffer_6dd4f4;
    }
    if (in->character_index == 0x83) {
        out->skipped_index_83 = 1;
        return (int32_t)in->framebuffer_6dd4f4;
    }
    selected_mode = (int32_t)(int8_t)mode;
    out->selected_mode = selected_mode;
    width = 0x10;
    height = 0x10;
    if (selected_mode == 4) {
        width = 0x10;
        height = 0x18;
    } else if (selected_mode == 6) {
        width = 0x14;
        height = 0x10;
    } else if (selected_mode == 9 || selected_mode == 10) {
        width = 0x1a;
        height = 0x1a;
    }
    encoded_color = ((uint32_t)selected_mode & 0xffffff00u) |
                    (uint32_t)(uint8_t)color;
    out->inner_calls = 1;
    out->inner_args[0] = encoded_color;
    out->inner_args[1] = (uint32_t)selected_mode;
    out->inner_args[2] = (uint32_t)width;
    out->inner_args[3] = (uint32_t)height;
    out->inner_width = width;
    out->inner_height = height;
    if (in->glyph_blit != 0) {
        gpm2_ui_glyph_blit_in_t blit_in = *in->glyph_blit;
        gpm2_ui_glyph_blit_out_t blit_out;
        int32_t blit_result;
        memset(&blit_out, 0, sizeof(blit_out));
        blit_in.x_6e5714 = in->x_6e5714;
        blit_in.y_6e5718 = in->y_6e5718;
        blit_in.character_index = in->character_index;
        blit_result = gpm2_ui_glyph_blit((int32_t)encoded_color, selected_mode,
                                         width, height, &blit_in, &blit_out);
        out->inner_reconstructed = 1;
        out->blit_write_count = blit_out.write_count;
        out->blit_clip_call_count = blit_out.clip_call_count;
        out->blit_selected_font_id = blit_out.selected_font_id;
        return blit_result;
    }
    return in->inner_result;
}

int32_t gpm2_ui_line_draw(int32_t x1,
                          int32_t y1,
                          int32_t x2,
                          int32_t y2,
                          int32_t color,
                          const gpm2_ui_line_draw_in_t *in,
                          gpm2_ui_line_draw_out_t *out) {
    int32_t dx;
    int32_t dy;
    int32_t direction;
    if (in == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    out->character_index_write = (uint32_t)color;
    if (y1 == y2) {
        if (x2 < x1) {
            int32_t swap = x1;
            x1 = x2;
            x2 = swap;
            out->swapped_x = 1;
        }
        out->primitive_calls = 1;
        out->primitive_helper = 0x405230;
        out->primitive_args[0] = x1;
        out->primitive_args[1] = y1;
        out->primitive_args[2] = (int32_t)((uint32_t)x2 - (uint32_t)x1);
        out->horizontal_lane = 1;
        if (in->raster != 0) {
            gpm2_ui_raster_in_t raster_in = *in->raster;
            gpm2_ui_raster_out_t raster_out;
            int32_t raster_result;
            raster_in.color_6dfb08 = (uint8_t)color;
            raster_result = gpm2_ui_line_horizontal(
                out->primitive_args[0], out->primitive_args[1],
                out->primitive_args[2], &raster_in, &raster_out);
            if (raster_result < 0) {
                return -1;
            }
            out->primitive_reconstructed = 1;
            out->raster_write_count = raster_out.write_count;
            return raster_result;
        }
        return in->horizontal_result;
    }
    if (x1 == x2) {
        if (y2 < y1) {
            int32_t swap = y1;
            y1 = y2;
            y2 = swap;
            out->swapped_y = 1;
        }
        out->primitive_calls = 1;
        out->primitive_helper = 0x405280;
        out->primitive_args[0] = x1;
        out->primitive_args[1] = y1;
        out->primitive_args[2] = (int32_t)((uint32_t)y2 - (uint32_t)y1);
        out->vertical_lane = 1;
        if (in->raster != 0) {
            gpm2_ui_raster_in_t raster_in = *in->raster;
            gpm2_ui_raster_out_t raster_out;
            int32_t raster_result;
            raster_in.color_6dfb08 = (uint8_t)color;
            raster_result = gpm2_ui_line_vertical(
                out->primitive_args[0], out->primitive_args[1],
                out->primitive_args[2], &raster_in, &raster_out);
            if (raster_result < 0) {
                return -1;
            }
            out->primitive_reconstructed = 1;
            out->raster_write_count = raster_out.write_count;
            return raster_result;
        }
        return in->vertical_result;
    }
    if (y2 < y1) {
        int32_t swap = y1;
        y1 = y2;
        y2 = swap;
        swap = x1;
        x1 = x2;
        x2 = swap;
        out->swapped_points = 1;
    }
    dx = (int32_t)((uint32_t)x2 - (uint32_t)x1);
    dy = (int32_t)((uint32_t)y2 - (uint32_t)y1);
    direction = 1;
    if (dx <= 0) {
        dx = (int32_t)(0u - (uint32_t)dx);
        direction = -1;
    }
    out->primitive_calls = 1;
    out->primitive_args[0] = x1;
    out->primitive_args[1] = y1;
    out->primitive_args[2] = dx;
    out->primitive_args[3] = dy;
    out->primitive_args[4] = direction;
    out->diagonal_lane = 1;
    if (in->raster != 0) {
        gpm2_ui_raster_in_t raster_in = *in->raster;
        gpm2_ui_raster_out_t raster_out;
        int32_t raster_result;
        raster_in.color_6dfb08 = (uint8_t)color;
        if (dy < dx) {
            out->primitive_helper = 0x405410;
            raster_result = gpm2_ui_line_shallow(
                x1, y1, dx, dy, direction, &raster_in, &raster_out);
        } else {
            out->primitive_helper = 0x4054a0;
            raster_result = gpm2_ui_line_steep(
                x1, y1, dx, dy, direction, &raster_in, &raster_out);
        }
        if (raster_result < 0) {
            return -1;
        }
        out->primitive_reconstructed = 1;
        out->raster_write_count = raster_out.write_count;
        return raster_result;
    }
    if (dy < dx) {
        out->primitive_helper = 0x405410;
        return in->diagonal_405410_result;
    }
    out->primitive_helper = 0x4054a0;
    return in->diagonal_4054a0_result;
}

static void ui_text_render_effect_event(const gpm2_ui_text_render_in_t *in,
                                        gpm2_ui_text_render_out_t *out,
                                        uint32_t *eax,
                                        uint32_t arg1,
                                        uint32_t arg2,
                                        int32_t x,
                                        int32_t y,
                                        uint32_t character_index) {
    int32_t slot = out->effect_call_count;
    if (slot < GPM2_UI_TEXT_RENDER_EVENT_CAP) {
        out->effect_args[slot][0] = arg1;
        out->effect_args[slot][1] = arg2;
        out->effect_x[slot] = x;
        out->effect_y[slot] = y;
        out->effect_character_index[slot] = character_index;
    }
    out->effect_call_count++;
    {
        gpm2_ui_glyph_effect_dispatch_in_t dispatch_in;
        gpm2_ui_glyph_effect_dispatch_out_t dispatch_out;
        int32_t dispatch_result;
        memset(&dispatch_in, 0, sizeof(dispatch_in));
        dispatch_in.character_index = (int32_t)character_index;
        dispatch_in.inner_result = (int32_t)in->effect_result;
        dispatch_in.framebuffer_6dd4f4 = in->framebuffer_6dd4f4;
        dispatch_in.x_6e5714 = x;
        dispatch_in.y_6e5718 = y;
        dispatch_in.glyph_blit = in->glyph_blit;
        dispatch_result = gpm2_ui_glyph_effect_dispatch((int32_t)arg1,
                                                        (int32_t)arg2,
                                                        &dispatch_in,
                                                        &dispatch_out);
        out->glyph_dispatch_calls++;
        out->glyph_blit_write_count += dispatch_out.blit_write_count;
        out->glyph_clip_call_count += dispatch_out.blit_clip_call_count;
        if (dispatch_out.inner_calls != 0) {
            int32_t inner_slot = out->glyph_inner_call_count;
            if (inner_slot < GPM2_UI_TEXT_RENDER_EVENT_CAP) {
                out->glyph_inner_args[inner_slot][0] = dispatch_out.inner_args[0];
                out->glyph_inner_args[inner_slot][1] = dispatch_out.inner_args[1];
                out->glyph_inner_args[inner_slot][2] = dispatch_out.inner_args[2];
                out->glyph_inner_args[inner_slot][3] = dispatch_out.inner_args[3];
            }
            out->glyph_inner_call_count++;
        } else {
            out->glyph_skipped_count++;
        }
        *eax = (uint32_t)dispatch_result;
    }
}

static void ui_text_render_color_effect(const gpm2_ui_text_render_in_t *in,
                                        gpm2_ui_text_render_out_t *out,
                                        uint32_t *eax,
                                        uint32_t mode,
                                        int32_t x,
                                        int32_t y,
                                        uint32_t character_index) {
    uint32_t color_arg = (*eax & 0xffffff00u) | (uint32_t)in->color_6dd4f8;
    ui_text_render_effect_event(in, out, eax, color_arg, mode, x, y,
                                character_index);
}

static void ui_text_render_constant_effect(const gpm2_ui_text_render_in_t *in,
                                           gpm2_ui_text_render_out_t *out,
                                           uint32_t *eax,
                                           uint32_t color,
                                           uint32_t mode,
                                           int32_t x,
                                           int32_t y,
                                           uint32_t character_index) {
    ui_text_render_effect_event(in, out, eax, color, mode, x, y,
                                character_index);
}

static int32_t ui_i32_add(int32_t left, int32_t right) {
    return (int32_t)((uint32_t)left + (uint32_t)right);
}

static int32_t ui_i32_sub(int32_t left, int32_t right) {
    return (int32_t)((uint32_t)left - (uint32_t)right);
}

static int32_t ui_raster_write(int32_t x,
                               int32_t y,
                               const gpm2_ui_raster_in_t *in,
                               gpm2_ui_raster_out_t *out) {
    int64_t offset;
    if (x < 0 || y < 0) {
        return -1;
    }
    offset = (int64_t)y * (int64_t)GPM2_UI_FRAMEBUFFER_WIDTH + x;
    if (offset < 0 || (uint64_t)offset >= (uint64_t)in->framebuffer_size) {
        return -1;
    }
    in->framebuffer[offset] = in->color_6dfb08;
    if (out->write_count < GPM2_UI_RASTER_EVENT_CAP) {
        int32_t slot = out->write_count;
        out->write_offsets[slot] = (uint32_t)offset;
        out->write_x[slot] = x;
        out->write_y[slot] = y;
    }
    out->write_count++;
    return 0;
}

static int32_t ui_raster_input_valid(const gpm2_ui_raster_in_t *in,
                                     gpm2_ui_raster_out_t *out) {
    return in != 0 && out != 0 && in->framebuffer != 0 &&
           in->framebuffer_size != 0;
}

int32_t gpm2_ui_pixel_plot(int32_t x,
                           int32_t y,
                           const gpm2_ui_raster_in_t *in,
                           gpm2_ui_raster_out_t *out) {
    if (!ui_raster_input_valid(in, out)) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    if (ui_raster_write(x, y, in, out) != 0) {
        return -1;
    }
    return out->write_count;
}

int32_t gpm2_ui_line_horizontal(int32_t x,
                                int32_t y,
                                int32_t length,
                                const gpm2_ui_raster_in_t *in,
                                gpm2_ui_raster_out_t *out) {
    int32_t remaining = length;
    if (!ui_raster_input_valid(in, out)) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    for (;;) {
        if (ui_raster_write(x, y, in, out) != 0) {
            return -1;
        }
        x = ui_i32_add(x, 1);
        remaining = ui_i32_sub(remaining, 1);
        if (remaining <= 0) {
            break;
        }
    }
    return out->write_count;
}

int32_t gpm2_ui_line_vertical(int32_t x,
                              int32_t y,
                              int32_t length,
                              const gpm2_ui_raster_in_t *in,
                              gpm2_ui_raster_out_t *out) {
    int32_t remaining = length;
    if (!ui_raster_input_valid(in, out)) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    for (;;) {
        if (ui_raster_write(x, y, in, out) != 0) {
            return -1;
        }
        y = ui_i32_add(y, 1);
        remaining = ui_i32_sub(remaining, 1);
        if (remaining <= 0) {
            break;
        }
    }
    return out->write_count;
}

int32_t gpm2_ui_line_shallow(int32_t x,
                             int32_t y,
                             int32_t dx,
                             int32_t dy,
                             int32_t direction,
                             const gpm2_ui_raster_in_t *in,
                             gpm2_ui_raster_out_t *out) {
    int32_t increment_y;
    int32_t increment_both;
    int32_t error;
    int32_t remaining;
    if (!ui_raster_input_valid(in, out) || dx < 0 || dy < 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    increment_y = ui_i32_add(dy, dy);
    increment_both = ui_i32_sub(increment_y, ui_i32_add(dx, dx));
    error = ui_i32_sub(increment_y, dx);
    if (ui_raster_write(x, y, in, out) != 0) {
        return -1;
    }
    remaining = dx;
    for (;;) {
        int32_t old_remaining = remaining;
        remaining = ui_i32_sub(remaining, 1);
        if (old_remaining == 0) {
            break;
        }
        if (error >= 0) {
            y = ui_i32_add(y, 1);
            error = ui_i32_add(error, increment_both);
        } else {
            error = ui_i32_add(error, increment_y);
        }
        x = ui_i32_add(x, direction);
        if (ui_raster_write(x, y, in, out) != 0) {
            return -1;
        }
    }
    return out->write_count;
}

int32_t gpm2_ui_line_steep(int32_t x,
                           int32_t y,
                           int32_t dx,
                           int32_t dy,
                           int32_t direction,
                           const gpm2_ui_raster_in_t *in,
                           gpm2_ui_raster_out_t *out) {
    int32_t increment_x;
    int32_t increment_both;
    int32_t error;
    int32_t remaining;
    if (!ui_raster_input_valid(in, out) || dx < 0 || dy < 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    increment_x = ui_i32_add(dx, dx);
    increment_both = ui_i32_sub(increment_x, ui_i32_add(dy, dy));
    error = ui_i32_sub(increment_x, dy);
    if (ui_raster_write(x, y, in, out) != 0) {
        return -1;
    }
    remaining = dy;
    for (;;) {
        int32_t old_remaining = remaining;
        remaining = ui_i32_sub(remaining, 1);
        if (old_remaining == 0) {
            break;
        }
        if (error >= 0) {
            x = ui_i32_add(x, direction);
            error = ui_i32_add(error, increment_both);
        } else {
            error = ui_i32_add(error, increment_x);
        }
        y = ui_i32_add(y, 1);
        if (ui_raster_write(x, y, in, out) != 0) {
            return -1;
        }
    }
    return out->write_count;
}

int32_t gpm2_ui_glyph_clip_blit(int32_t color,
                                int32_t width,
                                int32_t height,
                                const gpm2_ui_glyph_clip_blit_in_t *in,
                                gpm2_ui_glyph_clip_blit_out_t *out) {
    uint32_t glyph_offset = 0;
    uint32_t framebuffer_offset;
    int32_t row;
    if (in == 0 || out == 0 || in->framebuffer == 0 ||
        in->framebuffer_size < GPM2_UI_FRAMEBUFFER_BYTES ||
        width < 0 || height < 0 || in->character_index < 0 ||
        in->x_6e5714 < 0 || in->y_6e5718 < 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    out->initial_x_clipped = in->x_6e5714 >= GPM2_UI_FRAMEBUFFER_WIDTH;
    if (width != 0 && height != 0 && !out->initial_x_clipped) {
        uint64_t needed = (uint64_t)(uint32_t)width * (uint64_t)(uint32_t)height *
                          (uint64_t)((uint32_t)in->character_index + 1u);
        uint64_t final_target;
        if (in->font == 0 || (uint64_t)in->font_size < needed) {
            return -1;
        }
        glyph_offset = (uint32_t)needed - (uint32_t)((uint32_t)width * (uint32_t)height);
        final_target = ((uint64_t)(uint32_t)in->y_6e5718 +
                        (uint64_t)(uint32_t)height - 1u) * GPM2_UI_FRAMEBUFFER_WIDTH +
                       (uint64_t)(uint32_t)in->x_6e5714 +
                       (uint64_t)(uint32_t)width - 1u;
        if (final_target >= (uint64_t)in->framebuffer_size) {
            return -1;
        }
    }
    framebuffer_offset = (uint32_t)in->y_6e5718 * GPM2_UI_FRAMEBUFFER_WIDTH +
                         (uint32_t)in->x_6e5714;
    out->glyph_source_offset = glyph_offset;
    out->framebuffer_offset = framebuffer_offset;

    for (row = 0; row < height; row++) {
        int32_t column;
        int32_t x_position = in->x_6e5714;
        for (column = 0; column < width; column++) {
            uint32_t source_offset;
            uint32_t target_offset;
            uint8_t pixel;
            uint8_t written = 0;
            uint8_t color_replacement = 0;
            if (x_position >= GPM2_UI_FRAMEBUFFER_WIDTH) {
                break;
            }
            source_offset = glyph_offset + (uint32_t)row * (uint32_t)width +
                            (uint32_t)column;
            target_offset = framebuffer_offset + (uint32_t)row * GPM2_UI_FRAMEBUFFER_WIDTH +
                            (uint32_t)column;
            pixel = in->font[source_offset];
            if (pixel == 0x0fu) {
                written = (uint8_t)color;
                color_replacement = 1;
            } else if (pixel != 0u) {
                written = pixel;
            } else {
                continue;
            }
            in->framebuffer[target_offset] = written;
            if (out->write_count < GPM2_UI_GLYPH_WRITE_EVENT_CAP) {
                int32_t slot = out->write_count;
                out->write_framebuffer_offsets[slot] = target_offset;
                out->write_source_offsets[slot] = source_offset;
                out->write_pixels[slot] = pixel;
                out->write_values[slot] = written;
                out->write_color_replacements[slot] = color_replacement;
            }
            out->write_count++;
        }
    }
    return row;
}

int32_t gpm2_ui_glyph_blit(int32_t color,
                           int32_t mode,
                           int32_t width,
                           int32_t height,
                           const gpm2_ui_glyph_blit_in_t *in,
                           gpm2_ui_glyph_blit_out_t *out) {
    const uint8_t *font;
    uint32_t font_size;
    int32_t font_id = 0;
    int32_t selected_mode;
    int32_t character_index;
    uint32_t case_index;
    int32_t right;
    int32_t bottom;
    uint32_t glyph_offset = 0;
    uint32_t framebuffer_offset;
    int32_t row;
    if (in == 0 || out == 0 || in->framebuffer == 0 ||
        in->framebuffer_size < GPM2_UI_FRAMEBUFFER_BYTES ||
        width < 0 || height < 0 || in->character_index < 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    selected_mode = (int32_t)(int8_t)mode;
    character_index = in->character_index;
    font = in->font_sources[0];
    font_size = in->font_source_sizes[0];
    case_index = (uint32_t)selected_mode - 2u;
    if (case_index <= 8u) {
        if (case_index == 0u) {
            font = in->font_sources[2];
            font_size = in->font_source_sizes[2];
            font_id = 2;
        } else if (case_index == 1u) {
            font = in->font_sources[3];
            font_size = in->font_source_sizes[3];
            font_id = 3;
        } else if (case_index == 2u) {
            font = in->font_sources[4];
            font_size = in->font_source_sizes[4];
            font_id = 4;
        } else if (case_index == 3u) {
            font = in->font_sources[5];
            font_size = in->font_source_sizes[5];
            font_id = 5;
        } else if (case_index == 5u) {
            font = in->font_sources[7];
            font_size = in->font_source_sizes[7];
            font_id = 7;
        } else if (case_index == 6u) {
            font = in->font_sources[8];
            font_size = in->font_source_sizes[8];
            font_id = 8;
        } else if (case_index == 7u || case_index == 8u) {
            int32_t extended_mode = case_index == 7u ? 9 : 10;
            const uint8_t *low = in->font_sources[extended_mode];
            uint32_t low_size = in->font_source_sizes[extended_mode];
            const uint8_t *high = extended_mode == 9 ? in->font9_extended : in->font10_extended;
            uint32_t high_size = extended_mode == 9 ? in->font9_extended_size : in->font10_extended_size;
            font_id = extended_mode;
            if (character_index >= 0x9f) {
                character_index = (int32_t)((uint32_t)character_index - 0x9fu);
                font = high;
                font_size = high_size;
                font_id = extended_mode + 100;
            } else {
                font = low;
                font_size = low_size;
            }
            if (character_index > 0x5a) {
                out->selected_font_id = font_id;
                out->final_character_index = character_index;
                out->skipped_extended_index = 1;
                return 0;
            }
        }
    }
    out->selected_font_id = font_id;
    out->final_character_index = character_index;

    if (in->x_6e5714 < 0 || in->y_6e5718 < 0) {
        out->skipped_negative_position = 1;
        return 0;
    }
    bottom = ui_i32_add(in->y_6e5718, height);
    if (bottom > 0x1cb) {
        out->skipped_bottom = 1;
        return 0;
    }
    right = ui_i32_add(in->x_6e5714, width);
    if (right > 0x27f) {
        gpm2_ui_glyph_clip_blit_in_t clip_in;
        gpm2_ui_glyph_clip_blit_out_t clip_out;
        int32_t clip_result;
        int32_t copy_count;
        int32_t copy_index;
        memset(&clip_in, 0, sizeof(clip_in));
        memset(&clip_out, 0, sizeof(clip_out));
        clip_in.x_6e5714 = in->x_6e5714;
        clip_in.y_6e5718 = in->y_6e5718;
        clip_in.character_index = character_index;
        clip_in.framebuffer = in->framebuffer;
        clip_in.framebuffer_size = in->framebuffer_size;
        clip_in.font = font;
        clip_in.font_size = font_size;
        out->clip_call_count = 1;
        out->clip_args[0] = (uint32_t)(uintptr_t)font;
        out->clip_args[1] = (uint32_t)(uint8_t)color;
        out->clip_args[2] = (uint32_t)width;
        out->clip_args[3] = (uint32_t)height;
        clip_result = gpm2_ui_glyph_clip_blit((int32_t)(uint8_t)color,
                                              width, height,
                                              &clip_in, &clip_out);
        if (clip_result < 0) {
            return -1;
        }
        copy_count = clip_out.write_count;
        if (copy_count > GPM2_UI_GLYPH_WRITE_EVENT_CAP) {
            copy_count = GPM2_UI_GLYPH_WRITE_EVENT_CAP;
        }
        for (copy_index = 0; copy_index < copy_count; copy_index++) {
            out->write_framebuffer_offsets[copy_index] =
                clip_out.write_framebuffer_offsets[copy_index];
            out->write_source_offsets[copy_index] =
                clip_out.write_source_offsets[copy_index];
            out->write_pixels[copy_index] = clip_out.write_pixels[copy_index];
            out->write_values[copy_index] = clip_out.write_values[copy_index];
            out->write_color_replacements[copy_index] =
                clip_out.write_color_replacements[copy_index];
        }
        out->write_count = clip_out.write_count;
        return clip_result;
    }

    if (font == 0) {
        return -1;
    }
    if (width != 0 && height != 0) {
        uint64_t needed = (uint64_t)(uint32_t)width * (uint64_t)(uint32_t)height *
                          (uint64_t)((uint32_t)character_index + 1u);
        if ((uint64_t)font_size < needed) {
            return -1;
        }
        glyph_offset = (uint32_t)needed - (uint32_t)((uint32_t)width * (uint32_t)height);
    }
    framebuffer_offset = (uint32_t)in->y_6e5718 * GPM2_UI_FRAMEBUFFER_WIDTH +
                         (uint32_t)in->x_6e5714;
    out->glyph_source_offset = glyph_offset;
    out->framebuffer_offset = framebuffer_offset;

    for (row = 0; row < height; row++) {
        int32_t column;
        for (column = 0; column < width; column++) {
            uint32_t source_offset = glyph_offset +
                (uint32_t)row * (uint32_t)width + (uint32_t)column;
            uint32_t target_offset = framebuffer_offset +
                (uint32_t)row * GPM2_UI_FRAMEBUFFER_WIDTH + (uint32_t)column;
            uint8_t pixel = font[source_offset];
            uint8_t written = 0;
            uint8_t color_replacement = 0;
            if (pixel == 0x0fu) {
                written = (uint8_t)color;
                color_replacement = 1;
            } else if (pixel != 0u) {
                written = pixel;
            } else {
                continue;
            }
            in->framebuffer[target_offset] = written;
            if (out->write_count < GPM2_UI_GLYPH_WRITE_EVENT_CAP) {
                int32_t slot = out->write_count;
                out->write_framebuffer_offsets[slot] = target_offset;
                out->write_source_offsets[slot] = source_offset;
                out->write_pixels[slot] = pixel;
                out->write_values[slot] = written;
                out->write_color_replacements[slot] = color_replacement;
            }
            out->write_count++;
        }
    }
    return row;
}

int32_t gpm2_ui_text_render(const char *text,
                            int32_t x,
                            int32_t y,
                            int32_t font,
                            const gpm2_ui_text_render_in_t *in,
                            gpm2_ui_text_render_out_t *out) {
    const uint8_t *scan;
    int32_t initial_x;
    int32_t underline = 0;
    int32_t global_x = 0;
    int32_t global_y = 0;
    uint32_t character_index = 0;
    if (text == 0 || in == 0 || out == 0) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    scan = (const uint8_t *)text;
    initial_x = x;
    while (*scan != 0u) {
        uint8_t character = *scan;
        uint32_t case_index;
        uint32_t eax;
        uint32_t encoded;
        int32_t width;
        gpm2_ui_character_width_out_t character_out;

        if (character == 0x7eu) {
            y = ui_i32_add(y, 15);
            scan++;
            x = initial_x;
            out->newline_count++;
            character = *scan;
            if (character == 0u) {
                break;
            }
            goto process_character;
        }
        if (character == 0x5cu && scan[1] == 0x26u) {
            underline = 1;
            scan += 2;
            out->marker_count++;
            character = *scan;
            if (character == 0u) {
                out->unsafe_marker_at_end = 1;
                return -1;
            }
        }

process_character:
        out->character_count++;
        global_x = x;
        global_y = y;
        character_index = (uint32_t)character - 0x20u;
        case_index = (uint32_t)font - 1u;
        eax = case_index;
        switch (case_index) {
        case 0:
            ui_text_render_color_effect(in, out, &eax, 0, global_x, global_y,
                                        character_index);
            global_x = ui_i32_add(global_x, 1);
            ui_text_render_color_effect(in, out, &eax, 0, global_x, global_y,
                                        character_index);
            break;
        case 1:
            ui_text_render_color_effect(in, out, &eax, 1, global_x, global_y,
                                        character_index);
            break;
        case 2:
            global_x = ui_i32_add(global_x, 1);
            global_y = ui_i32_add(global_y, 1);
            ui_text_render_constant_effect(in, out, &eax, 10, 0, global_x,
                                           global_y, character_index);
            global_x = ui_i32_add(global_x, 1);
            global_y = ui_i32_add(global_y, 1);
            ui_text_render_color_effect(in, out, &eax, 0, global_x, global_y,
                                        character_index);
            break;
        case 3:
            ui_text_render_color_effect(in, out, &eax, 5, global_x, global_y,
                                        character_index);
            global_x = ui_i32_add(global_x, 1);
            ui_text_render_color_effect(in, out, &eax, 5, global_x, global_y,
                                        character_index);
            break;
        case 4:
            global_x = ui_i32_add(global_x, -1);
            global_y = ui_i32_add(global_y, -1);
            ui_text_render_constant_effect(in, out, &eax, 10, 5, global_x,
                                           global_y, character_index);
            global_x = ui_i32_add(global_x, 1);
            global_y = ui_i32_add(global_y, 1);
            ui_text_render_color_effect(in, out, &eax, 5, global_x, global_y,
                                        character_index);
            break;
        case 5:
            ui_text_render_color_effect(in, out, &eax, 5, global_x, global_y,
                                        character_index);
            break;
        case 6:
            ui_text_render_color_effect(in, out, &eax, 2, global_x, global_y,
                                        character_index);
            break;
        case 7:
            ui_text_render_color_effect(in, out, &eax, 7, global_x, global_y,
                                        character_index);
            break;
        case 8:
        case 9:
            eax = (uint32_t)font;
            ui_text_render_color_effect(in, out, &eax, (uint32_t)font, global_x,
                                        global_y, character_index);
            break;
        case 10:
            global_x = ui_i32_add(global_x, -1);
            global_y = ui_i32_add(global_y, -1);
            ui_text_render_constant_effect(in, out, &eax, 10, 0, global_x,
                                           global_y, character_index);
            global_x = ui_i32_add(global_x, 2);
            ui_text_render_constant_effect(in, out, &eax, 10, 0, global_x,
                                           global_y, character_index);
            global_y = ui_i32_add(global_y, 2);
            ui_text_render_constant_effect(in, out, &eax, 10, 0, global_x,
                                           global_y, character_index);
            global_x = ui_i32_add(global_x, -1);
            ui_text_render_constant_effect(in, out, &eax, 10, 0, global_x,
                                           global_y, character_index);
            ui_text_render_constant_effect(in, out, &eax, 10, 0, global_x,
                                           global_y, character_index);
            global_y = ui_i32_add(global_y, -1);
            ui_text_render_constant_effect(in, out, &eax, 10, 0, global_x,
                                           global_y, character_index);
            global_y = ui_i32_add(global_y, -1);
            ui_text_render_constant_effect(in, out, &eax, 10, 0, global_x,
                                           global_y, character_index);
            global_y = ui_i32_add(global_y, 2);
            global_y = ui_i32_add(global_y, -1);
            ui_text_render_color_effect(in, out, &eax, 0, global_x, global_y,
                                        character_index);
            break;
        default:
            ui_text_render_color_effect(in, out, &eax, 0, global_x, global_y,
                                        character_index);
            break;
        }

        encoded = ((uint32_t)(uintptr_t)scan & 0xffffff00u) | (uint32_t)character;
        width = gpm2_ui_character_width((int32_t)encoded, font, 0,
                                        &character_out);
        if (out->width_call_count < GPM2_UI_TEXT_RENDER_EVENT_CAP) {
            int32_t slot = out->width_call_count;
            out->width_encoded_args[slot] = encoded;
            out->width_results[slot] = width;
        }
        out->width_call_count++;
        x = ui_i32_add(x, width);

        if (underline != 0) {
            int32_t line_y = ui_i32_add(y, 12);
            int32_t slot = out->line_call_count;
            int32_t signed_color = (int32_t)(int8_t)in->color_6dd4f8;
            if (slot < GPM2_UI_TEXT_RENDER_EVENT_CAP) {
                out->line_args[slot][0] = initial_x;
                out->line_args[slot][1] = line_y;
                out->line_args[slot][2] = x;
                out->line_args[slot][3] = line_y;
                out->line_args[slot][4] = signed_color;
            }
            out->line_call_count++;
            {
                gpm2_ui_line_draw_in_t line_in;
                gpm2_ui_line_draw_out_t line_out;
                memset(&line_in, 0, sizeof(line_in));
                line_in.raster = in->line_raster;
                if (gpm2_ui_line_draw(initial_x, line_y, x, line_y,
                                      signed_color, &line_in, &line_out) == -1) {
                    return -1;
                }
                out->line_dispatch_calls++;
                out->line_raster_write_count += line_out.raster_write_count;
                if (line_out.primitive_calls != 0) {
                    int32_t primitive_slot = out->line_primitive_call_count;
                    if (primitive_slot < GPM2_UI_TEXT_RENDER_EVENT_CAP) {
                        int32_t arg_index;
                        out->line_primitive_helpers[primitive_slot] = line_out.primitive_helper;
                        for (arg_index = 0; arg_index < 5; arg_index++) {
                            out->line_primitive_args[primitive_slot][arg_index] =
                                line_out.primitive_args[arg_index];
                        }
                    }
                    out->line_primitive_call_count++;
                }
            }
        }
        scan++;
    }
    out->final_x = x;
    out->final_y = y;
    out->final_global_x = global_x;
    out->final_global_y = global_y;
    out->final_character_index = character_index;
    return x;
}

int32_t gpm2_ui_palette_rect_fill(int32_t x,
                                  int32_t y,
                                  int32_t width,
                                  int32_t height,
                                  int32_t palette_index,
                                  const gpm2_ui_palette_rect_fill_in_t *in,
                                  gpm2_ui_palette_rect_fill_out_t *out) {
    uint8_t entries[0x400];
    const uint8_t *entry;
    uint32_t palette;
    uint32_t colorref;
    uint32_t brush;
    int32_t delete_result;
    if (in == 0 || out == 0 ||
        (in->system_palette_entries == 0 && in->get_palette_entries_hook == 0) ||
        palette_index < 0 || palette_index >= 0x100) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    memset(entries, 0, sizeof(entries));
    palette = in->field_713cf4_ptr != 0 ? *in->field_713cf4_ptr : in->field_713cf4;
    out->get_palette_entries_calls = 1;
    out->get_palette_entries_args[0] = palette;
    out->get_palette_entries_args[1] = 0u;
    out->get_palette_entries_args[2] = 0x100u;
    if (in->get_palette_entries_hook != 0) {
        out->get_palette_entries_result = in->get_palette_entries_hook(
            palette, 0, 0x100, entries, in->hook_user);
    } else {
        memcpy(entries, in->system_palette_entries, sizeof(entries));
    }
    entry = entries + (uint32_t)palette_index * 4u;
    colorref = (uint32_t)entry[0] |
               ((uint32_t)entry[1] << 8) |
               ((uint32_t)entry[2] << 16);
    out->colorref = colorref;
    out->create_solid_brush_calls = 1;
    out->create_solid_brush_arg = colorref;
    brush = in->create_solid_brush_hook != 0 ?
        in->create_solid_brush_hook(colorref, in->hook_user) :
        in->create_brush_result;
    out->create_solid_brush_result = brush;
    out->rect[0] = x;
    out->rect[1] = y;
    out->rect[2] = (int32_t)((uint32_t)width + (uint32_t)x);
    out->rect[3] = (int32_t)((uint32_t)height + (uint32_t)y);
    out->fill_rect_calls = 1;
    out->fill_rect_target = in->wing_target_6f7380;
    out->fill_rect_brush = brush;
    if (in->fill_rect_hook != 0) {
        out->fill_rect_result = in->fill_rect_hook(in->wing_target_6f7380, out->rect, brush, in->hook_user);
    }
    out->delete_object_calls = 1;
    out->delete_object_arg = brush;
    delete_result = in->delete_object_hook != 0 ?
        in->delete_object_hook(brush, in->hook_user) :
        in->delete_object_result;
    return delete_result;
}

int32_t gpm2_ui_palette_select(uint32_t device_context,
                               uint32_t palette,
                               int32_t flags,
                               const gpm2_ui_palette_select_in_t *in,
                               gpm2_ui_palette_select_out_t *out) {
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (in == 0 || out == 0) {
        return -1;
    }
    if (palette == 0u || device_context == 0u) {
        return 0;
    }
    out->main_entered = 1;
    out->select_palette_calls = 1;
    out->select_palette_args[0] = (int32_t)device_context;
    out->select_palette_args[1] = (int32_t)palette;
    out->select_palette_args[2] = flags;
    out->select_palette_result = in->select_palette_hook != 0 ?
        in->select_palette_hook(device_context, palette, flags, in->hook_user) :
        in->select_palette_result;
    if (out->select_palette_result != palette) {
        out->delete_object_calls = 1;
        out->delete_object_arg = out->select_palette_result;
        if (in->delete_object_hook != 0) {
            in->delete_object_hook(out->select_palette_result, in->hook_user);
        }
    }
    out->realize_palette_calls = 1;
    out->realize_palette_arg = device_context;
    return in->realize_palette_hook != 0 ?
        in->realize_palette_hook(device_context, in->hook_user) :
        in->realize_palette_result;
}

int32_t gpm2_ui_rectangle_blit_forward(int32_t arg1,
                                       int32_t arg2,
                                       int32_t arg3,
                                       int32_t arg4,
                                       gpm2_ui_rectangle_blit_forward_out_t *out) {
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (out == 0) {
        return -1;
    }
    out->helper4f8630_calls = 1;
    out->helper4f8630_args[0] = arg1;
    out->helper4f8630_args[1] = arg2;
    out->helper4f8630_args[2] = arg3;
    out->helper4f8630_args[3] = arg4;
    return 1;
}

int32_t gpm2_ui_window_blit(int32_t x,
                            int32_t y,
                            int32_t width,
                            int32_t height,
                            const gpm2_ui_window_blit_in_t *in,
                            gpm2_ui_window_blit_out_t *out) {
    const uint8_t *record;
    uint32_t handle;
    uint32_t dc;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (in == 0 || out == 0) {
        return -1;
    }
    if (in->selected_window_index < 0) {
        return 1;
    }
    if (in->ui_records == 0 || in->selected_window_index >= in->ui_record_count) {
        return -1;
    }
    record = in->ui_records + (uint32_t)in->selected_window_index * GPM2_UI_RECORD_STRIDE;
    handle = ui_record_read_u32(record, 0x0c);
    out->entered = 1;
    out->record_handle = handle;
    out->getdc_calls = 1;
    out->getdc_arg = handle;
    dc = in->getdc_hook != 0 ? in->getdc_hook(handle, in->device_user) : in->getdc_result;
    out->getdc_result = dc;
    out->helper408740_calls = 1;
    out->helper408740_args[0] = (int32_t)dc;
    out->helper408740_args[1] = (int32_t)in->field_713cf4;
    out->helper408740_args[2] = 0;
    if (in->palette_select != 0) {
        out->palette_select_result = gpm2_ui_palette_select(dc,
                                                            in->field_713cf4,
                                                            0,
                                                            in->palette_select,
                                                            &out->palette_select);
    }
    out->bitblt_calls = 1;
    out->bitblt_args[0] = (int32_t)dc;
    out->bitblt_args[1] = x;
    out->bitblt_args[2] = y;
    out->bitblt_args[3] = width;
    out->bitblt_args[4] = height;
    out->bitblt_args[5] = (int32_t)in->wing_source_6f7380;
    out->bitblt_args[6] = x;
    out->bitblt_args[7] = y;
    if (in->bitblt_hook != 0) {
        in->bitblt_hook(dc, x, y, width, height,
                        in->wing_source_6f7380, x, y, in->bitblt_user);
    }
    out->releasedc_calls = 1;
    out->releasedc_args[0] = handle;
    out->releasedc_args[1] = dc;
    if (in->release_dc_hook != 0) {
        in->release_dc_hook(handle, dc, in->device_user);
    }
    return 1;
}

int32_t gpm2_ui_rectangle_forward(int32_t arg1,
                                  int32_t arg2,
                                  int32_t arg3,
                                  int32_t arg4,
                                  const gpm2_ui_window_blit_in_t *blit_in,
                                  gpm2_ui_rectangle_forward_out_t *out) {
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (out == 0) {
        return -1;
    }
    out->helper44d6a0_calls = 1;
    out->helper44d6a0_args[0] = arg1;
    out->helper44d6a0_args[1] = arg2;
    out->helper44d6a0_args[2] = arg3;
    out->helper44d6a0_args[3] = arg4;
    out->helper4f8630_calls = 1;
    out->helper4f8630_args[0] = arg1;
    out->helper4f8630_args[1] = arg2;
    out->helper4f8630_args[2] = arg3;
    out->helper4f8630_args[3] = arg4;
    if (blit_in != 0) {
        int32_t blit_result = gpm2_ui_window_blit(arg1, arg2, arg3, arg4,
                                                  blit_in, &out->window_blit);
        out->window_blit_result = blit_result;
        if (blit_result < 0) {
            return -1;
        }
    }
    return 1;
}

int32_t gpm2_ui_callback_mode_dispatch(int32_t flags,
                                       const gpm2_ui_callback_mode_dispatch_in_t *in,
                                       gpm2_ui_callback_mode_dispatch_out_t *out) {
    int32_t masked;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
        out->first_callback_arg = -1;
        out->second_callback_arg = -1;
    }
    if (in == 0 || out == 0) {
        return -1;
    }
    out->local_mode = (flags & 2) != 0 ? 2 : 4;
    masked = flags & ~2;
    if (masked == 0) {
        if (in->enable_715068 != 0u) {
            if (in->callback_713d38 == 0u) {
                return -1;
            }
            out->first_callback_calls = 1;
            out->first_callback_arg = out->local_mode;
            out->first_callback_value = in->callback_713d38;
        }
    } else if (masked == 1) {
        if (in->enable_71506c != 0u) {
            if (in->callback_713d3c == 0u) {
                return -1;
            }
            out->second_callback_calls = 1;
            out->second_callback_arg = out->local_mode;
            out->second_callback_value = in->callback_713d3c;
        }
    }
    return 1;
}

int32_t gpm2_ui_palette_entry_probe(const gpm2_ui_palette_entry_probe_in_t *in,gpm2_ui_palette_entry_probe_out_t *out){
 if(out)memset(out,0,sizeof(*out));if(!in||!out)return -1;
 if(in->palette_713cf4){out->get_entries_calls=1;out->get_entries_args[0]=in->palette_713cf4;out->get_entries_args[1]=0x68;out->get_entries_args[2]=1;out->get_entries_args[3]=0x713cf4;}
 out->result=in->pe_red==0;return out->result;
}

int32_t gpm2_ui_blit(int32_t image,
                     int32_t x,
                     int32_t y,
                     int32_t width,
                     int32_t height,
                     uint32_t source_base_offset,
                     const gpm2_ui_blit_in_t *in,
                     gpm2_ui_blit_out_t *out) {
    uint32_t source_index;
    uint32_t dest_index;
    int32_t row;
    if (out != 0) memset(out, 0, sizeof(*out));
    if (in == 0 || out == 0 || in->framebuffer_base_6dd4f4 == 0 || in->source_base == 0) return -1;
    (void)source_base_offset;
    if (image < 0) {
        out->negative_image_exit = 1;
        return 0;
    }
    out->global_base_writes = 2;
    if (x < 0 || width + x > 0x27f || y < 0 || height + y > 0x1cb) {
        out->clipped = 1;
        return 0;
    }
    source_index = (uint32_t)(height * width * image);
    dest_index = (uint32_t)(y * 640 + x);
    out->first_source_offset = source_index;
    out->first_destination_offset = dest_index;
    if (width > 0 && height > 0) {
        uint64_t cells = (uint64_t)(uint32_t)width * (uint32_t)height;
        uint64_t last_source = (uint64_t)source_index + cells;
        uint64_t last_dest = (uint64_t)dest_index + (uint64_t)(height - 1) * 640u + (uint32_t)width;
        if (last_source > in->source_size || last_dest > in->framebuffer_size) return -1;
    }
    for (row = 0; row < height; row++) {
        int32_t column;
        for (column = 0; column < width; column++) {
            uint8_t value = in->source_base[source_index];
            if (value != 0) {
                in->framebuffer_base_6dd4f4[dest_index] = value;
                out->write_count++;
            } else {
                out->transparent_count++;
            }
            source_index++;
            dest_index++;
        }
        dest_index += (uint32_t)(640 - width);
    }
    return 1;
}

int32_t gpm2_ui_sprite_draw(int32_t image,
                            int32_t x,
                            int32_t y,
                            int32_t width,
                            int32_t height,
                            uint32_t sprite_base_offset,
                            const gpm2_ui_sprite_draw_in_t *in,
                            gpm2_ui_sprite_draw_out_t *out) {
    static const uint32_t offsets[13] = {
        0, 0, 0x100, 0x400, 0x500, 0x600, 0x700,
        0x800, 0x900, 0xc00, 0xd00, 0xe00, 0xf00
    };
    const uint32_t *selected = offsets;
    uint32_t screen_index;
    uint32_t sprite_index;
    uint32_t staging_index = 0;
    int32_t row;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (in == 0 || out == 0 || in->screen_base_6b75f0 == 0 ||
        in->sprite_base == 0 || in->remap_6bd6e0 == 0 || in->staging_6ba800 == 0) {
        return -1;
    }
    (void)sprite_base_offset;
    out->helper4112e0_calls = 1;
    if(in->palette_probe){gpm2_ui_palette_entry_probe(in->palette_probe,&out->palette_probe);out->palette_probe_reconstructed=1;}
    if ((in->palette_probe?out->palette_probe.result:in->helper4112e0_result) != 0) {
        selected = offsets + 6;
        out->alternate_offsets = 1;
    }
    if (width > 0 && height > 0) {
        uint64_t cells = (uint64_t)(uint32_t)width * (uint32_t)height;
        uint64_t sprite_start = (uint64_t)(uint32_t)image * cells;
        if (image < 0 || x < 0 || y < 0 || x + width > 640 ||
            (uint64_t)y * 640u + (uint64_t)x + cells + (uint64_t)(height - 1) * (640u - (uint32_t)width) > in->screen_size ||
            cells > in->staging_size || sprite_start + cells > in->sprite_size) {
            return -1;
        }
    }
    screen_index = (uint32_t)(y * 640 + x);
    sprite_index = (uint32_t)(image * width * height);
    for (row = 0; row < height; row++) {
        int32_t column;
        for (column = 0; column < width; column++) {
            uint8_t sprite = in->sprite_base[sprite_index];
            uint8_t value = sprite;
            if (sprite < 7u && sprite != 0u) {
                uint32_t remap_index = (uint32_t)in->screen_base_6b75f0[screen_index] + selected[sprite];
                if (remap_index >= in->remap_size) {
                    return -1;
                }
                value = in->remap_6bd6e0[remap_index];
                out->remap_write_count++;
            } else {
                out->copy_write_count++;
            }
            in->staging_6ba800[staging_index] = value;
            if (out->write_count < GPM2_UI_SPRITE_WRITE_CAP) {
                out->write_offsets[out->write_count] = staging_index;
                out->write_values[out->write_count] = value;
            }
            out->write_count++;
            screen_index++;
            sprite_index++;
            staging_index++;
        }
        screen_index += (uint32_t)(640 - width);
    }
    out->blit_calls = 1;
    out->blit_args[0] = 0;
    out->blit_args[1] = x;
    out->blit_args[2] = y;
    out->blit_args[3] = width;
    out->blit_args[4] = height;
    out->blit_args[5] = 0x6ba800;
    if (in->blit != 0) {
        out->blit_result = gpm2_ui_blit(0, x, y, width, height, 0x6ba800,
                                        in->blit, &out->blit);
        out->blit_reconstructed = 1;
        if (out->blit_result < 0) return -1;
    }
    return 1;
}

int32_t gpm2_ui_control_icon_draw(int32_t control_index,
                                  uint32_t flags,
                                  const gpm2_ui_control_icon_draw_in_t *in,
                                  gpm2_ui_control_icon_draw_out_t *out) {
    const uint8_t *record;
    const gpm2_ui_sprite_draw_in_t *sprite_in;
    int32_t sprite;
    int32_t doubled;
    int32_t result;
    if (out != 0) memset(out, 0, sizeof(*out));
    if (in == 0 || out == 0 || in->control_records == 0 ||
        control_index < 0 || control_index >= GPM2_UI_CONTROL_MAX_ENTRIES) {
        return -1;
    }
    record = in->control_records + (uint32_t)control_index * 64u;
    out->x = (int32_t)ui_record_read_u32(record, 4);
    out->y = (int32_t)ui_record_read_u32(record, 8);
    out->metadata = (int32_t)ui_record_read_u32(record, 0x2c);
    doubled = ui_i32_add(out->metadata, out->metadata);
    out->doubled_metadata = doubled;
    sprite = doubled;
    if (sprite < 0) {
        sprite = -ui_i32_add(sprite, 2);
    }
    out->pressed = (flags & 0x40u) != 0u;
    if (!out->pressed) {
        sprite = ui_i32_add(sprite, 1);
    }
    out->sprite = sprite;
    out->workspace_source = doubled < 0;
    sprite_in = out->workspace_source ? in->workspace_sprite_draw : in->active_sprite_draw;
    if (sprite_in == 0) return -1;
    out->sprite_draw_calls = 1;
    result = gpm2_ui_sprite_draw(sprite, out->x, out->y, 0x3c, 0x2c,
                                 out->workspace_source ? 0x006f7378u : 0x00692f6cu,
                                 sprite_in, &out->sprite_draw);
    out->sprite_draw_result = result;
    if (result < 0) return -1;
    if ((flags & 2u) != 0u) {
        out->present = 1;
        out->rectangle_calls = 1;
        result = gpm2_ui_rectangle_forward(out->x, out->y, 0x3c, 0x2c,
                                           in->window_blit, &out->rectangle);
        if (result < 0) return -1;
    }
    return 1;
}

static int32_t ui_fill_rect_valid(int32_t x, int32_t y,
                                  int32_t width_delta, int32_t height_delta,
                                  uint32_t size) {
    int64_t base;
    int64_t last;
    if (x < 0 || y < 0) return 0;
    base = (int64_t)y * 640 + x;
    last = base + (int64_t)height_delta * 640 + width_delta;
    return base < (int64_t)size && last < (int64_t)size;
}

int32_t gpm2_ui_remap_fill(int32_t x,
                           int32_t y,
                           int32_t width,
                           int32_t height,
                           uint32_t remap_offset,
                           const gpm2_ui_fill_blit_in_t *in,
                           gpm2_ui_fill_blit_out_t *out) {
    int32_t row;
    int32_t col;
    int32_t base;
    if (out != 0) memset(out, 0, sizeof(*out));
    if (in == 0 || out == 0 || in->screen_6b75f0 == 0 ||
        in->dest_6dd4f4 == 0 || in->remap_6bd6e0 == 0) {
        return -1;
    }
    if (width <= 0 || height <= 0) return 1;
    if (!ui_fill_rect_valid(x, y, width - 1, height - 1, in->screen_size) ||
        !ui_fill_rect_valid(x, y, width - 1, height - 1, in->dest_size) ||
        remap_offset + 255u >= in->remap_size) {
        return -1;
    }
    base = y * 640 + x;
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            int32_t offset = base + row * 640 + col;
            uint8_t value = in->screen_6b75f0[offset];
            in->dest_6dd4f4[offset] = in->remap_6bd6e0[value + remap_offset];
            if (out->bytes_written == 0) out->first_offset = offset;
            out->last_offset = offset;
            out->bytes_written++;
        }
        out->rows++;
    }
    out->columns = width;
    return 1;
}

int32_t gpm2_ui_framebuffer_copy(int32_t x,
                                 int32_t y,
                                 int32_t width,
                                 int32_t height,
                                 const gpm2_ui_fill_blit_in_t *in,
                                 gpm2_ui_fill_blit_out_t *out) {
    int32_t row_count;
    int32_t col_count;
    int32_t offset;
    if (out != 0) memset(out, 0, sizeof(*out));
    if (in == 0 || out == 0 || in->screen_6b75f0 == 0 ||
        in->dest_6dd4f4 == 0) {
        return -1;
    }
    if (height < 0) return 1;
    if (width >= 0 &&
        (!ui_fill_rect_valid(x, y, width, height, in->screen_size) ||
         !ui_fill_rect_valid(x, y, width, height, in->dest_size))) {
        return -1;
    }
    offset = y * 640 + x;
    row_count = height;
    while (row_count >= 0) {
        col_count = width;
        while (col_count >= 0) {
            uint8_t value = in->screen_6b75f0[offset];
            in->dest_6dd4f4[offset] = value;
            if (out->bytes_written == 0) out->first_offset = offset;
            out->last_offset = offset;
            out->bytes_written++;
            offset++;
            col_count--;
        }
        offset += 0x27f - width;
        out->rows++;
        row_count--;
    }
    out->columns = width + 1;
    return 1;
}

int32_t gpm2_ui_mode_activate(int32_t flags,const gpm2_ui_mode_activate_in_t *in,gpm2_ui_mode_activate_out_t *out){
 int32_t r;if(!in||!out||!in->mode_6e8ef0||!in->color_6dd4f8||!in->field_6e8eec||!in->field_6be744||!in->source_6e8b00||!in->dest_7153fc)return -1;memset(out,0,sizeof(*out));
 if(*in->mode_6e8ef0!=10)return 0;out->entered=1;if((flags&8)==0&&(in->flags_71508c&8)==0){out->helper408280_calls=1;if(in->helper408280_hook!=0)in->helper408280_hook(2,in->helper408280_user);}
 *in->mode_6e8ef0=11;*in->color_6dd4f8=10;out->helper407980_calls=1;*in->field_6e8eec=0;*in->field_6be744=0;*in->dest_7153fc=*in->source_6e8b00;
 if((flags&4)==0){out->rectangle_calls=1;r=gpm2_ui_rectangle_forward(0,0,0x280,0x1cb,in->window_blit,&out->rectangle);if(r<0)return -1;}
 return 1;
}

int32_t gpm2_ui_horizontal_line_strip(int32_t x,int32_t y,int32_t x2,int32_t y_end,int32_t color,const gpm2_ui_line_strip_in_t *in,gpm2_ui_line_strip_out_t *out){
 gpm2_ui_line_draw_in_t li;gpm2_ui_line_draw_out_t lo;if(!in||!out)return -1;memset(out,0,sizeof(*out));memset(&li,0,sizeof(li));if(in->line_draw)li=*in->line_draw;
 while(y<=y_end){int32_t n=out->line_calls;if(n<8){out->line_args[n][0]=x;out->line_args[n][1]=y;out->line_args[n][2]=x2;out->line_args[n][3]=y;out->line_args[n][4]=color;out->line_results[n]=gpm2_ui_line_draw(x,y,x2,y,color,&li,&lo);}out->line_calls++;y++;}
 return 1;
}

int32_t gpm2_ui_border_draw(int32_t left,int32_t top,int32_t right,int32_t bottom,int32_t color_a,int32_t color_b,uint32_t flags,const gpm2_ui_border_draw_in_t *in,gpm2_ui_border_draw_out_t *out){
 gpm2_ui_line_draw_in_t li;gpm2_ui_line_draw_out_t lo;int32_t args[4][5];int32_t i;int32_t bottom_plus;
 if(!in||!out)return -1;memset(out,0,sizeof(*out));memset(&li,0,sizeof(li));if(in->line_draw)li=*in->line_draw;
 bottom_plus=ui_i32_add(bottom,1);out->inverted_colors=(flags&1u)!=0u?1:0;
 if(out->inverted_colors){
  args[0][0]=left;args[0][1]=top;args[0][2]=right;args[0][3]=top;args[0][4]=color_a;
  args[1][0]=right;args[1][1]=top;args[1][2]=right;args[1][3]=bottom_plus;args[1][4]=color_b;
  args[2][0]=right;args[2][1]=bottom;args[2][2]=left;args[2][3]=bottom;args[2][4]=color_b;
  args[3][0]=left;args[3][1]=bottom;args[3][2]=left;args[3][3]=top;args[3][4]=color_a;
 }else{
  args[0][0]=left;args[0][1]=top;args[0][2]=right;args[0][3]=top;args[0][4]=color_b;
  args[1][0]=right;args[1][1]=top;args[1][2]=right;args[1][3]=bottom_plus;args[1][4]=color_a;
  args[2][0]=right;args[2][1]=bottom;args[2][2]=left;args[2][3]=bottom;args[2][4]=color_a;
  args[3][0]=left;args[3][1]=bottom;args[3][2]=left;args[3][3]=top;args[3][4]=color_b;
 }
 for(i=0;i<4;i++){out->line_args[i][0]=args[i][0];out->line_args[i][1]=args[i][1];out->line_args[i][2]=args[i][2];out->line_args[i][3]=args[i][3];out->line_args[i][4]=args[i][4];out->line_results[i]=gpm2_ui_line_draw(args[i][0],args[i][1],args[i][2],args[i][3],args[i][4],&li,&lo);out->line_calls++;}
 return 1;
}

static void ui_type3_text_line(gpm2_ui_type3_text_draw_out_t *out,
                               const gpm2_ui_type3_text_draw_in_t *in,
                               int32_t x1, int32_t y1,
                               int32_t x2, int32_t y2,
                               int32_t color) {
    int32_t slot = out->line_calls;
    gpm2_ui_line_draw_in_t line_in;
    gpm2_ui_line_draw_out_t line_out;
    if (slot < 5) {
        out->line_args[slot][0] = x1;
        out->line_args[slot][1] = y1;
        out->line_args[slot][2] = x2;
        out->line_args[slot][3] = y2;
        out->line_args[slot][4] = color;
    }
    memset(&line_in, 0, sizeof(line_in));
    if (in->line_draw != 0) {
        line_in = *in->line_draw;
    }
    if (slot < 5) {
        out->line_results[slot] = gpm2_ui_line_draw(x1, y1, x2, y2, color,
                                                     &line_in, &line_out);
    }
    out->line_calls++;
}

int32_t gpm2_ui_type3_text_draw(const char *text,
                                uint32_t flags,
                                const gpm2_ui_type3_text_draw_in_t *in,
                                gpm2_ui_type3_text_draw_out_t *out) {
    const gpm2_ui_type3_draw_state_t *g;
    int32_t x0;
    int32_t y0;
    int32_t x1;
    int32_t y1;
    int32_t text_x;
    int32_t image_y;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (text == 0 || in == 0 || out == 0 || in->draw_state == 0 ||
        in->color_6dd4f8 == 0) {
        return -1;
    }
    g = in->draw_state;
    x0 = (int32_t)g->field_6803a0;
    y0 = (int32_t)g->field_6803a4;
    x1 = (int32_t)g->field_6803a8;
    y1 = (int32_t)g->field_6803ac;
    text_x = (int32_t)g->field_6803b0;
    image_y = (int32_t)g->field_6803b4;
    out->unused_height = (flags & 0x200u) != 0u ? 0x1c : 0x0e;

    if ((flags & 0x100u) != 0u) {
        out->fill49_args[out->fill49_calls][0] = x0 + 1;
        out->fill49_args[out->fill49_calls][1] = y0;
        out->fill49_args[out->fill49_calls][2] = x1 - x0;
        out->fill49_args[out->fill49_calls][3] = y1 - y0;
        out->fill49_calls++;
        if (in->fill_blit != 0) {
            out->framebuffer_copy_reconstructed++;
            if (gpm2_ui_framebuffer_copy(x0 + 1, y0, x1 - x0, y1 - y0,
                                         in->fill_blit, &out->fill_results[0]) < 0) return -1;
        }
    } else if ((flags & 0x20u) == 0u) {
        out->fill40_args[out->fill40_calls][0] = x0 + 1;
        out->fill40_args[out->fill40_calls][1] = y0;
        out->fill40_args[out->fill40_calls][2] = x1 - x0;
        out->fill40_args[out->fill40_calls][3] = y1 - y0;
        out->fill40_args[out->fill40_calls][4] = 0x700;
        out->fill40_calls++;
        if (in->fill_blit != 0) {
            out->remap_fill_reconstructed++;
            if (gpm2_ui_remap_fill(x0 + 1, y0, x1 - x0, y1 - y0, 0x700,
                                   in->fill_blit, &out->fill_results[0]) < 0) return -1;
        }
    }

    if ((flags & 0x80u) == 0u) {
        int32_t outer = (flags & 1u) != 0u ? 0x0b : 0x0a;
        int32_t inner = (flags & 1u) != 0u ? 0x0a : 0x0b;
        ui_type3_text_line(out, in, x0, y0, x1, y0, outer);
        ui_type3_text_line(out, in, x1, y0, x1, y1, outer);
        ui_type3_text_line(out, in, x1, y1, x0, y1, inner);
        ui_type3_text_line(out, in, x0, y1, x0, y0, inner);
    }

    if ((flags & 0x100u) != 0u) {
        out->fill49_args[out->fill49_calls][0] = text_x;
        out->fill49_args[out->fill49_calls][1] = image_y + 0x0c;
        out->fill49_args[out->fill49_calls][2] = x1 - x0;
        out->fill49_args[out->fill49_calls][3] = 1;
        out->fill49_calls++;
        if (in->fill_blit != 0) {
            out->framebuffer_copy_reconstructed++;
            if (gpm2_ui_framebuffer_copy(text_x, image_y + 0x0c, x1 - x0, 1,
                                         in->fill_blit, &out->fill_results[1]) < 0) return -1;
        }
    } else if ((flags & 0x20u) == 0u) {
        out->fill40_args[out->fill40_calls][0] = text_x;
        out->fill40_args[out->fill40_calls][1] = image_y;
        out->fill40_args[out->fill40_calls][2] = x1 - text_x;
        out->fill40_args[out->fill40_calls][3] = 1;
        out->fill40_args[out->fill40_calls][4] = 0x700;
        out->fill40_calls++;
        if (in->fill_blit != 0) {
            out->remap_fill_reconstructed++;
            if (gpm2_ui_remap_fill(text_x, image_y, x1 - text_x, 1, 0x700,
                                   in->fill_blit, &out->fill_results[1]) < 0) return -1;
        }
    }

    if ((flags & 4u) != 0u) {
        int32_t caret_x = text_x;
        uint32_t remaining = g->field_68039c;
        uint32_t index = 0;
        size_t length = strlen(text);
        if (remaining > (uint32_t)length + 1u) {
            return -1;
        }
        while (remaining != 0u) {
            int32_t width;
            unsigned char ch = (unsigned char)text[index];
            width = gpm2_ui_font_width_404210(ch);
            if (out->width_calls < 8) {
                out->width_args[out->width_calls] = ch;
                out->width_results[out->width_calls] = width;
            }
            out->width_calls++;
            caret_x = ui_i32_add(caret_x, width);
            index++;
            remaining--;
        }
        out->strlen_result = (int32_t)length;
        if ((uint32_t)length <= g->field_68039c) {
            out->extra_width = 5;
        } else {
            unsigned char ch = (unsigned char)text[g->field_68039c];
            out->extra_width = gpm2_ui_font_width_404210(ch);
            if (out->width_calls < 8) {
                out->width_args[out->width_calls] = ch;
                out->width_results[out->width_calls] = out->extra_width;
            }
            out->width_calls++;
        }
        ui_type3_text_line(out, in, caret_x, image_y + 0x0c,
                           caret_x + out->extra_width, image_y + 0x0c, 0x0b);
    }

    *in->color_6dd4f8 = 0x0b;
    out->color_writes = 1;
    if (in->text_render != 0) {
        out->text_render_result = gpm2_ui_text_render(text, text_x, image_y, 0,
                                                       in->text_render,
                                                       &out->text_render);
    }
    if ((flags & 2u) != 0u) {
        int32_t rectangle_result;
        out->rectangle_calls = 1;
        rectangle_result = gpm2_ui_rectangle_forward(x0, y0, x1, y1,
                                                     in->window_blit,
                                                     &out->rectangle);
        if (rectangle_result < 0) {
            return -1;
        }
    }
    return 1;
}

int32_t gpm2_ui_window_type3_draw(int32_t control_index,uint32_t arg2,uint32_t text_arg,uint32_t arg4,const uint8_t *window_records,uint32_t window_record_count,const gpm2_ui_type3_draw_in_t *in,gpm2_ui_type3_draw_out_t *out){
 const uint8_t *r;gpm2_ui_type3_draw_state_t *g;if(!window_records||!in||!out||!in->draw_state||control_index<0||(uint32_t)control_index>=window_record_count)return -1;memset(out,0,sizeof(*out));r=window_records+(uint32_t)control_index*64u;g=in->draw_state;
 g->field_6803a0=ui_record_read_u32(r,4);g->field_6803a4=ui_record_read_u32(r,8);g->field_6803a8=ui_record_read_u32(r,0xc);g->field_6803ac=ui_record_read_u32(r,0x10);g->field_6803b0=g->field_6803a0+5u;g->field_6803b4=ui_record_read_u32(r,0x24);g->field_6803bc=arg2;g->field_6803c8=0;
 out->state_writes=8;out->values[0]=g->field_6803a0;out->values[1]=g->field_6803a4;out->values[2]=g->field_6803a8;out->values[3]=g->field_6803ac;out->values[4]=g->field_6803b0;out->values[5]=g->field_6803b4;out->values[6]=g->field_6803bc;out->values[7]=g->field_6803c8;out->helper470430_calls=1;out->helper470430_args[0]=text_arg;out->helper470430_args[1]=arg4;if(in->text_draw!=0&&in->text!=0){out->type3_text_reconstructed=1;if(gpm2_ui_type3_text_draw(in->text,arg4,in->text_draw,&out->type3_text)<0)return -1;}return 1;
}

int32_t gpm2_ui_type3_draw(int32_t control_index,uint32_t arg2,uint32_t text_arg,uint32_t arg4,gpm2_ui_state_t *state,const gpm2_ui_type3_draw_in_t *in,gpm2_ui_type3_draw_out_t *out){
 uint8_t *r;gpm2_ui_type3_draw_state_t *g;if(!state||!in||!out||!in->draw_state||control_index<0||control_index>=GPM2_UI_CONTROL_MAX_ENTRIES)return -1;memset(out,0,sizeof(*out));r=state->control_records+(uint32_t)control_index*64u;g=in->draw_state;
 g->field_6803a0=ui_record_read_u32(r,0x24);g->field_6803a4=ui_record_read_u32(r,0x28);g->field_6803a8=ui_record_read_u32(r,0x2c);g->field_6803ac=ui_record_read_u32(r,0x30);g->field_6803b0=g->field_6803a0+5u;g->field_6803b4=ui_record_read_u32(r,0x44);g->field_6803bc=arg2;g->field_6803c8=0;
 out->state_writes=8;out->values[0]=g->field_6803a0;out->values[1]=g->field_6803a4;out->values[2]=g->field_6803a8;out->values[3]=g->field_6803ac;out->values[4]=g->field_6803b0;out->values[5]=g->field_6803b4;out->values[6]=g->field_6803bc;out->values[7]=g->field_6803c8;out->helper470430_calls=1;out->helper470430_args[0]=text_arg;out->helper470430_args[1]=arg4;if(in->text_draw!=0&&in->text!=0){out->type3_text_reconstructed=1;if(gpm2_ui_type3_text_draw(in->text,arg4,in->text_draw,&out->type3_text)<0)return -1;}return 1;
}

static void ui_control_draw_sprite(gpm2_ui_control_draw_out_t *out,
                                   const gpm2_ui_control_draw_in_t *in,
                                   int32_t image, int32_t x, int32_t y,
                                   int32_t width, int32_t height,
                                   uint32_t font_base) {
    int32_t slot = out->sprite_call_count;
    if (slot < GPM2_UI_CONTROL_DRAW_SPRITE_CAP) {
        out->sprite_args[slot][0] = (uint32_t)image;
        out->sprite_args[slot][1] = (uint32_t)x;
        out->sprite_args[slot][2] = (uint32_t)y;
        out->sprite_args[slot][3] = (uint32_t)width;
        out->sprite_args[slot][4] = (uint32_t)height;
        out->sprite_args[slot][5] = font_base;
    }
    out->sprite_call_count++;
    if (in->sprite_draw != 0) {
        out->last_sprite_result = gpm2_ui_sprite_draw(image, x, y, width, height,
                                                       font_base, in->sprite_draw,
                                                       &out->last_sprite);
        out->sprite_draw_reconstructed = 1;
    }
}

static int32_t ui_control_draw_border(const uint8_t *record,
                                      const gpm2_ui_control_draw_in_t *in,
                                      gpm2_ui_control_draw_out_t *out) {
    int32_t x = (int32_t)ui_record_read_u32(record, 0x24);
    int32_t y = (int32_t)ui_record_read_u32(record, 0x28);
    int32_t right = (int32_t)ui_record_read_u32(record, 0x58);
    int32_t bottom = (int32_t)ui_record_read_u32(record, 0x30) + 1;
    int32_t result;
    out->rectangle_calls++;
    out->rectangle_args[0] = x;
    out->rectangle_args[1] = y;
    out->rectangle_args[2] = right;
    out->rectangle_args[3] = bottom;
    result = gpm2_ui_rectangle_forward(x, y, right, bottom,
                                       in->window_blit, &out->rectangle);
    return result < 0 ? -1 : 1;
}

int32_t gpm2_ui_control_draw(int32_t control_index,
                             uint32_t mode,
                             gpm2_ui_state_t *state,
                             const gpm2_ui_control_draw_in_t *in,
                             gpm2_ui_control_draw_out_t *out) {
    uint8_t *record;
    const char *text;
    int32_t x, y, repeat_count, type, image;
    int32_t x_adjust = 0, y_adjust = 0, text_x;
    uint8_t low_mode = (uint8_t)mode;
    if (state == 0 || in == 0 || out == 0 ||
        control_index < -1 || control_index >= GPM2_UI_CONTROL_MAX_ENTRIES) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    if (control_index == -1) {
        out->skipped_negative_one = 1;
        return 0;
    }
    record = state->control_records + (uint32_t)control_index * 64u;
    x = (int32_t)ui_record_read_u32(record, 0x24);
    y = (int32_t)ui_record_read_u32(record, 0x28);
    repeat_count = (int32_t)ui_record_read_u32(record, 0x48);
    if ((ui_record_read_u32(record, 0x5c) & 1u) != 0u) {
        out->skipped_hidden = 1;
        return 0;
    }
    type = (int32_t)ui_record_read_u32(record, 0x20);
    if (type != 4 && type != 9 && type != 10) {
        if ((low_mode & 0x40u) != 0u) {
            image = (int32_t)ui_record_read_u32(record, 0x40);
            x_adjust = 1;
            y_adjust = 1;
        } else {
            image = (int32_t)ui_record_read_u32(record, 0x44);
        }
        out->selected_image = image;
        out->x_adjust = x_adjust;
        out->y_adjust = y_adjust;
        if (type == 8 || type == 0x10 || type == 0x20) {
            ui_control_draw_sprite(out, in, image, x, y, 0x14, 0x14, 0x6db300);
            if ((low_mode & 4u) != 0u) return 1;
            return ui_control_draw_border(record, in, out);
        }
        if (type == 2 && repeat_count == -2) {
            ui_control_draw_sprite(out, in, image, x, y, 0x20, 0x20, 0x6dfb10);
            if ((low_mode & 4u) != 0u) return 1;
            return ui_control_draw_border(record, in, out);
        }
        text = (const char *)state->control_text + (uint32_t)control_index * 50u;
        if (type == 3) {
            uint32_t control_arg = ui_record_read_u32(record, 0x40);
            if ((low_mode & 4u) == 0u) control_arg |= 2u;
            out->control3_call_count = 1;
            out->control3_args[0] = (uint32_t)control_index;
            out->control3_args[1] = ui_record_read_u32(record, 0x3c);
            out->control3_args[2] = (uint32_t)(uintptr_t)text;
            out->control3_args[3] = control_arg;
            if(in->type3_draw){gpm2_ui_type3_draw_in_t type3_in=*in->type3_draw;type3_in.text=text;out->type3_reconstructed=1;if(gpm2_ui_type3_draw(control_index,ui_record_read_u32(record,0x3c),(uint32_t)(uintptr_t)text,control_arg,state,&type3_in,&out->type3)<0)return -1;}
            return 1;
        }
        if (ui_record_read_u32(record, 0x34) == 0u) {
            int32_t loop_x = x, sprite_image = image, sprite_index;
            ui_control_draw_sprite(out, in, sprite_image, x, y, 0x20, 0x20, 0x6dfb10);
            sprite_image = ui_i32_add(sprite_image, 1);
            for (sprite_index = 0; sprite_index < repeat_count; sprite_index++) {
                loop_x = ui_i32_add(loop_x, 0x20);
                ui_control_draw_sprite(out, in, sprite_image, loop_x, y, 0x20, 0x20, 0x6dfb10);
            }
            sprite_image = ui_i32_add(sprite_image, 1);
            loop_x = ui_i32_add(loop_x, 0x20);
            ui_control_draw_sprite(out, in, sprite_image, loop_x, y, 0x20, 0x20, 0x6dfb10);
        } else if (type == (int32_t)0xffff8000) {
            ui_control_draw_sprite(out, in, image, x, y, 0x14, 0x14, in->image_6f7350);
        } else {
            ui_control_draw_sprite(out, in, image, x, y, 0x3c, 0x2c, in->image_6f7374);
        }
        if (in->color_6dd4f8 == 0) return -1;
        *in->color_6dd4f8 = 0x0b;
        out->color_write_count = 1;
        if (type == 2) {
            text_x = ui_i32_add(x, 0x28);
            out->text_render_calls = 1;
            if (in->text_render != 0) {
                out->text_render_result = gpm2_ui_text_render(
                    text, text_x, ui_i32_add(y, 8), 0x0b,
                    in->text_render, &out->text_render);
            }
        } else {
            int32_t text_y = y + y_adjust + 8;
            text_x = (int32_t)ui_record_read_u32(record, 0x3c) + x_adjust;
            out->text_render_calls = 1;
            if (in->text_render != 0) {
                out->text_render_result = gpm2_ui_text_render(
                    text, text_x, text_y, 0x0b,
                    in->text_render, &out->text_render);
            }
        }
        if (ui_record_read_u32(record, 0x50) != 0u) {
            int32_t prefix = (int32_t)ui_record_read_u32(record, 0x54);
            int32_t truncated = (int32_t)ui_record_read_u32(record, 0x50);
            int32_t line_index;
            for (line_index = 0; line_index < 2; line_index++) {
                int32_t subtract = line_index == 0 ? 1 : 0;
                int32_t x1 = prefix + text_x - subtract;
                int32_t x2 = truncated + prefix + text_x - subtract;
                int32_t line_y = y + y_adjust + (line_index == 0 ? 0x13 : 0x14);
                int32_t color = line_index == 0 ? 10 : 0x0b;
                gpm2_ui_line_draw_in_t line_in;
                gpm2_ui_line_draw_out_t line_out;
                memset(&line_in, 0, sizeof(line_in));
                line_in.raster = in->line_raster;
                out->line_args[line_index][0] = x1;
                out->line_args[line_index][1] = line_y;
                out->line_args[line_index][2] = x2;
                out->line_args[line_index][3] = line_y;
                out->line_args[line_index][4] = color;
                out->line_results[line_index] = gpm2_ui_line_draw(
                    x1, line_y, x2, line_y, color, &line_in, &line_out);
            }
            out->line_call_count = 2;
        }
    }
    if ((low_mode & 4u) != 0u) return 1;
    return ui_control_draw_border(record, in, out);
}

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
                               gpm2_ui_control_create_out_t *out) {
    uint32_t index;
    uint8_t *record;
    int32_t height = 0x1a;
    int32_t text_width = 0;
    int32_t width_scaled;
    int32_t width;
    int32_t type;
    const uint8_t *scan;
    int32_t remaining;
    if (state == 0 || in == 0 || out == 0 || text == 0 ||
        state->control_count >= (uint32_t)GPM2_UI_CONTROL_MAX_ENTRIES ||
        strlen(text) >= 50u ||
        (key != 0 && text_limit != 0 && ((uint32_t)key & 0x4000u) == 0u &&
         (text_limit < 0 || (size_t)text_limit > strlen(text) + 1u))) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    index = state->control_count;
    record = state->control_records + index * 64u;
    out->control_index = (int32_t)index;

    ui_record_write_u32(record, 0x48,
                        (uint32_t)ui_i32_sub(width_units, 2));
    ui_record_write_u32(record, 0x4c, (uint32_t)arg1);
    ui_record_write_u32(record, 0x5c, 0);
    width_scaled = ui_i32_sub(width_units, 2);
    width_scaled = (int32_t)((uint32_t)width_scaled << 5);
    width = (int32_t)((uint32_t)width_units << 5);
    ui_record_write_u32(record, 0x58,
                        ui_record_read_u32(record, 0x24) + (uint32_t)width);

    if (((uint32_t)flags & 0x80u) != 0u) {
        x = 0x10;
    } else if (((uint32_t)flags & 0x100u) != 0u) {
        x = ui_i32_sub(ui_i32_sub(in->screen_width_6f734c, 0x50), width_scaled);
    } else if (((uint32_t)flags & 0x200u) != 0u) {
        uint32_t centered = (uint32_t)ui_i32_sub(ui_i32_sub(in->screen_width_6f734c, 0x40), width_scaled);
        x = (int32_t)(centered >> 1);
    } else if (((uint32_t)flags & 0x1000u) != 0u) {
        x = ui_i32_sub(ui_i32_sub(ui_i32_sub(in->screen_width_6f734c, 0x50), width_scaled), 0x4a);
    } else if (((uint32_t)flags & 0x2000u) != 0u) {
        x = ui_i32_sub(ui_i32_sub(ui_i32_sub(in->screen_width_6f734c, 0x50), width_scaled), 0x94);
    } else if (((uint32_t)flags & 0x400u) != 0u) {
        uint32_t third_width = (uint32_t)ui_i32_sub(in->screen_width_6f734c,
                                                    ui_i32_add(width, width));
        x = (int32_t)(third_width / 3u);
    } else if (((uint32_t)flags & 0x800u) != 0u) {
        uint32_t third_width = (uint32_t)ui_i32_sub(in->screen_width_6f734c,
                                                    ui_i32_add(width, width));
        x = ui_i32_add((int32_t)((third_width / 3u) * 2u), width);
    }
    if (((uint32_t)flags & 0x4000u) != 0u) {
        y = ui_i32_sub(in->y_base_6e9330, 0x2d);
    }

    if (((uint32_t)flags & 4u) != 0u) {
        type = 4;
    } else if (((uint32_t)flags & 2u) != 0u) {
        type = 2;
        width = 0x20;
    } else if (((uint32_t)flags & 8u) != 0u) {
        type = 8;
        width = 0x14;
        height = 0x14;
    } else if (((uint32_t)flags & 0x10u) != 0u) {
        type = 0x10;
        width = 0x14;
        height = 0x14;
    } else if (((uint32_t)flags & 0x20u) != 0u) {
        type = 0x20;
        width = 0x14;
        height = 0x14;
    } else if (((uint32_t)flags & 0xffff8000u) != 0u) {
        type = (int32_t)0xffff8000;
        width = 0x14;
        height = 0x14;
    } else {
        type = 1;
    }
    ui_record_write_u32(record, 0x20, (uint32_t)type);
    ui_record_write_u32(record, 0x34, (uint32_t)image);
    if (image != 0 && type != (int32_t)0xffff8000) {
        width = 0x3c;
        height = 0x2c;
    }
    if (((uint32_t)flags & 2u) == 0u) {
        ui_record_write_u32(record, 0x58,
                            ui_record_read_u32(record, 0x24) + (uint32_t)width);
    }

    ui_record_write_u32(record, 0x24,
                        (uint32_t)ui_i32_add(x, in->x_offset_6e8eec));
    ui_record_write_u32(record, 0x28,
                        (uint32_t)ui_i32_add(y, in->y_offset_6be744));
    ui_record_write_u32(record, 0x2c,
                        ui_record_read_u32(record, 0x24) + (uint32_t)width);
    ui_record_write_u32(record, 0x30,
                        ui_record_read_u32(record, 0x28) + (uint32_t)height);

    if (key != 0 && text_limit != 0 &&
        ((uint32_t)key & 0x4000u) == 0u) {
        int32_t key_character = (int32_t)(int8_t)text[text_limit - 1];
        out->tolower_calls = 1;
        out->tolower_arg = (uint32_t)key_character;
        key = in->tolower_result;
    }
    ui_record_write_u32(record, 0x38, (uint32_t)key);
    ui_record_write_u32(record, 0x50, 0);
    ui_record_write_u32(record, 0x54, 0);

    scan = (const uint8_t *)text;
    remaining = text_limit;
    while (scan != 0 && (int32_t)(int8_t)*scan != 0) {
        int32_t character;
        remaining = ui_i32_sub(remaining, 1);
        if (remaining == 0) {
            int32_t truncated_width = gpm2_ui_font_width_404210(*scan);
            out->width_call_count++;
            ui_record_write_u32(record, 0x50,
                                (uint32_t)ui_i32_sub(truncated_width, 1));
            ui_record_write_u32(record, 0x54, (uint32_t)text_width);
        }
        character = (int32_t)*scan;
        scan++;
        text_width = ui_i32_add(text_width,
                                gpm2_ui_font_width_404210(character));
        out->width_call_count++;
    }

    ui_record_write_u32(record, 0x3c,
                        ui_record_read_u32(record, 0x24) +
                        (uint32_t)(ui_i32_sub(width, text_width) >> 1));
    if (type == 1) {
        ui_record_write_u32(record, 0x40, 0x0c);
        ui_record_write_u32(record, 0x44, 9);
    } else if (type == 2) {
        ui_record_write_u32(record, 0x40, 0x12);
        ui_record_write_u32(record, 0x44, 0x0f);
    } else if (type == 8) {
        ui_record_write_u32(record, 0x40, 3);
        ui_record_write_u32(record, 0x44, 2);
    } else if (type == 0x10) {
        ui_record_write_u32(record, 0x40, 5);
        ui_record_write_u32(record, 0x44, 4);
    } else if (type == 0x20) {
        ui_record_write_u32(record, 0x40, 1);
        ui_record_write_u32(record, 0x44, 0);
    }

    ui_record_write_u32(record, 0x34, (uint32_t)image);
    if (image != 0) {
        if (type == (int32_t)0xffff8000) {
            ui_record_write_u32(record, 0x2c,
                                ui_record_read_u32(record, 0x24) + 0x14u);
            ui_record_write_u32(record, 0x30,
                                ui_record_read_u32(record, 0x28) + 0x14u);
            ui_record_write_u32(record, 0x58,
                                ui_record_read_u32(record, 0x24) + 0x14u);
        } else {
            ui_record_write_u32(record, 0x2c,
                                ui_record_read_u32(record, 0x24) + 0x3cu);
            ui_record_write_u32(record, 0x30,
                                ui_record_read_u32(record, 0x28) + 0x2cu);
            ui_record_write_u32(record, 0x58,
                                ui_record_read_u32(record, 0x24) + 0x3cu);
        }
        ui_record_write_u32(record, 0x40, (uint32_t)ui_i32_sub(image, 1));
        ui_record_write_u32(record, 0x44, (uint32_t)image);
        ui_record_write_u32(record, 0x34, 1);
    }

    out->width = width;
    out->height = height;
    out->control_type = type;
    out->text_width = text_width;
    out->strcpy_calls = 1;
    out->strcpy_destination_offset = index * 50u;
    memcpy((char *)state->control_text + index * 50u, text, strlen(text) + 1u);
    state->control_count++;
    out->control_count_after = state->control_count;
    return 1;
}

int32_t gpm2_ui_control_create_wrapper(int32_t arg1,
                                       int32_t arg2,
                                       int32_t arg3,
                                       int32_t arg4,
                                       int32_t arg5,
                                       const gpm2_ui_control_create_wrapper_in_t *in,
                                       gpm2_ui_control_create_wrapper_out_t *out) {
    uint8_t *entry;
    uint32_t first;
    uint32_t second;
    uint32_t count_after_create;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
        out->control_index = -1;
        out->position_write_offsets[0] = -1;
        out->position_write_offsets[1] = -1;
    }
    if (in == 0 || out == 0 || in->ui_state == 0) {
        return -1;
    }
    count_after_create = in->control_count_after_create;
    if (in->create_text != 0 && in->create_input != 0) {
        if (gpm2_ui_control_create(arg1, in->create_text, arg2, arg3,
                                   0, 0, 0, 0, 4, in->ui_state,
                                   in->create_input, &out->creation) < 0) {
            return -1;
        }
        out->creation_reconstructed = 1;
        count_after_create = in->ui_state->control_count;
    }
    if (count_after_create == 0u ||
        count_after_create > (uint32_t)GPM2_UI_CONTROL_MAX_ENTRIES) {
        return -1;
    }
    out->helper405f00_calls = 1;
    out->helper405f00_args[0] = arg1;
    out->helper405f00_args[1] = 0x7152c8;
    out->helper405f00_args[2] = arg2;
    out->helper405f00_args[3] = arg3;
    out->helper405f00_args[4] = 0;
    out->helper405f00_args[5] = 0;
    out->helper405f00_args[6] = 0;
    out->helper405f00_args[7] = 0;
    out->helper405f00_args[8] = 4;

    out->control_index = (int32_t)count_after_create - 1;
    entry = in->ui_state->control_records + (uint32_t)out->control_index * 64u;
    first = ui_record_read_u32(entry, 0x24);
    second = ui_record_read_u32(entry, 0x28);
    out->position_sources[0] = first;
    out->position_sources[1] = second;
    first += (uint32_t)arg4;
    second += (uint32_t)arg5;
    ui_record_write_u32(entry, 0x2c, first);
    ui_record_write_u32(entry, 0x30, second);
    out->position_write_offsets[0] = 0x2c;
    out->position_write_offsets[1] = 0x30;
    out->position_write_values[0] = first;
    out->position_write_values[1] = second;
    return 1;
}

int32_t gpm2_ui_control_redraw_update(uint32_t flags,
                                      const gpm2_ui_control_redraw_update_in_t *in,
                                      gpm2_ui_control_redraw_update_out_t *out) {
    int32_t index;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
        out->helper4079d0_arg = -1;
    }
    if (in == 0 || out == 0 || in->mode_6e8ef0 == 0 || in->field_71508c == 0 || in->callback_6be6f0 == 0 ||
        in->control_count > GPM2_UI_CONTROL_MAX_ENTRIES) {
        return -1;
    }
    *in->mode_6e8ef0 = 0x0b;
    out->mode_writes = 1;
    if ((*in->field_71508c & 0x20u) == 0u) {
        out->helper405830_calls = 1;
        out->helper405830_args[0] = (int32_t)in->field_6e8eec;
        out->helper405830_args[1] = (int32_t)in->field_6be744;
        out->helper405830_args[2] = (int32_t)(in->field_6f734c >> 5);
        out->helper405830_args[3] = (int32_t)(in->field_6e9330 >> 5);
        out->helper405830_args[4] = 0x713d00;
    }
    *in->mode_6e8ef0 = 0x0a;
    out->mode_writes = 2;
    out->callback_calls = 1;
    out->callback_value = in->callback_6be6f0;
    for (index = 0; index < in->control_count; index++) {
        out->control_indexes[out->control_helper_calls] = index;
        out->control_modes[out->control_helper_calls] = 4;
        out->control_helper_calls++;
        if (in->control_state != 0 && in->control_draw != 0) {
            int32_t draw_result = gpm2_ui_control_draw(index, 4, in->control_state,
                                                       in->control_draw,
                                                       &out->last_control_draw);
            out->control_draw_reconstructed = 1;
            if (draw_result < 0) {
                return -1;
            }
        }
    }
    out->helper4079d0_calls = 1;
    out->helper4079d0_arg = 5;
    if (in->mode_dispatch != 0) {
        int32_t dispatch_result = gpm2_ui_callback_mode_dispatch(5, in->mode_dispatch,
                                                                 &out->callback_mode_dispatch);
        out->callback_mode_dispatch_result = dispatch_result;
        if (dispatch_result < 0) {
            return -1;
        }
    }
    if ((flags & 4u) == 0u) {
        int32_t rectangle_result;
        out->helper44d670_calls = 1;
        out->helper44d670_args[0] = 0;
        out->helper44d670_args[1] = 0;
        out->helper44d670_args[2] = 0x280;
        out->helper44d670_args[3] = 0x1cb;
        rectangle_result = gpm2_ui_rectangle_forward(0, 0, 0x280, 0x1cb,
                                                     in->window_blit,
                                                     &out->rectangle_forward);
        out->rectangle_forward_result = rectangle_result;
        if (rectangle_result < 0) {
            return -1;
        }
    }
    return 1;
}

int32_t gpm2_ui_715a28_update(int32_t arg,
                              gpm2_ui_715a28_update_out_t *out) {
    if (out != 0) {
        memset(out, 0, sizeof(*out));
        out->helper40fae0_args[0] = -1;
        out->helper40fae0_args[1] = -1;
    }
    if (out == 0) {
        return -1;
    }
    out->helper40fae0_calls = 1;
    out->helper40fae0_args[0] = 0x715a28;
    out->helper40fae0_args[1] = arg;
    return 1;
}

static int16_t ui_pcx_s16(const uint8_t *bytes) {
    uint16_t value = (uint16_t)(bytes[0] | ((uint16_t)bytes[1] << 8));
    return (int16_t)value;
}

static void ui_palette44dae0_event(gpm2_ui_logical_palette_create44dae0_out_t *out, char event) {
    if (out->event_count < (int32_t)sizeof(out->events)) {
        out->events[out->event_count] = event;
    }
    out->event_count++;
}

uint32_t gpm2_ui_logical_palette_create44dae0(const uint8_t *bgr0_entries,
                                               int32_t count,
                                               const gpm2_ui_logical_palette_create44dae0_in_t *in,
                                               gpm2_ui_logical_palette_create44dae0_out_t *out) {
    uint8_t entries[256 * 4];
    uint32_t dc;
    uint32_t use;
    uint32_t palette;
    int32_t index;
    int32_t half;
    int32_t dynamic_count;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (bgr0_entries == 0 || in == 0 || out == 0 || count < 0) {
        return 0;
    }
    memset(entries, 0, sizeof(entries));
    ui_palette44dae0_event(out, 'G');
    dc = in->getdc_hook != 0 ? in->getdc_hook(0, in->hook_user) : in->getdc_result;
    out->dc = dc;
    ui_palette44dae0_event(out, 'U');
    use = in->system_palette_use_hook != 0 ?
        in->system_palette_use_hook(dc, in->hook_user) : in->system_palette_use_result;
    out->system_palette_use = use;
    if (use == 2) {
        for (index = 0; index < count && index < 0x100; index++) {
            entries[index * 4 + 0] = bgr0_entries[index * 4 + 2];
            entries[index * 4 + 1] = bgr0_entries[index * 4 + 1];
            entries[index * 4 + 2] = bgr0_entries[index * 4 + 0];
            entries[index * 4 + 3] = 1;
        }
        for (; index < 0x100; index++) {
            entries[index * 4 + 3] = 1;
        }
        entries[0xff * 4 + 0] = 0xff;
        entries[0xff * 4 + 1] = 0xff;
        entries[0xff * 4 + 2] = 0xff;
        entries[0xff * 4 + 3] = 0;
        entries[0] = 0;
        entries[1] = 0;
        entries[2] = 0;
        entries[3] = 0;
    }
    else {
        ui_palette44dae0_event(out, 'C');
        out->device_caps = in->device_caps_hook != 0 ?
            in->device_caps_hook(dc, 0x18, in->hook_user) : in->device_caps_result;
        ui_palette44dae0_event(out, 'E');
        if (in->system_palette_entries_hook != 0) {
            in->system_palette_entries_hook(dc, 0, 0x100, entries, in->hook_user);
        }
        half = out->device_caps / 2;
        index = 0;
        for (; index < half && index < 0x100; index++) {
            entries[index * 4 + 3] = 0;
        }
        dynamic_count = count - half;
        for (; index < dynamic_count && index < 0x100; index++) {
            entries[index * 4 + 0] = bgr0_entries[index * 4 + 2];
            entries[index * 4 + 1] = bgr0_entries[index * 4 + 1];
            entries[index * 4 + 2] = bgr0_entries[index * 4 + 0];
            entries[index * 4 + 3] = 1;
        }
        for (; index < 0x100 - half && index < 0x100; index++) {
            entries[index * 4 + 3] = 1;
        }
        index = 0x100 - half;
        if (index < 0) {
            index = 0;
        }
        for (; index < 0x100; index++) {
            entries[index * 4 + 3] = 0;
        }
    }
    memcpy(out->entries, entries, sizeof(entries));
    ui_palette44dae0_event(out, 'R');
    if (in->release_dc_hook != 0) {
        in->release_dc_hook(0, dc, in->hook_user);
    }
    ui_palette44dae0_event(out, 'P');
    palette = in->create_palette_hook != 0 ?
        in->create_palette_hook(entries, 0x100, in->hook_user) : in->create_palette_result;
    return palette;
}

int32_t gpm2_ui_palette_apply127b0(const uint8_t *bgr0_target_entries,
                                    const gpm2_ui_palette_apply127b0_in_t *in,
                                    gpm2_ui_palette_apply127b0_out_t *out) {
    uint8_t work[256 * 4];
    uint32_t dc;
    uint32_t palette;
    int32_t iteration;
    int32_t index;
    int32_t channel;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (bgr0_target_entries == 0 || in == 0 || out == 0) {
        return -1;
    }
    memset(work, 0, sizeof(work));
    dc = in->getdc_hook != 0 ? in->getdc_hook(in->window, in->hook_user) : in->getdc_result;
    out->dc = dc;
    palette = in->palette_handle != 0 ? *in->palette_handle : 0;
    for (iteration = 0; iteration < 0x3c; iteration++) {
        if (palette != 0 && in->palette_select.delete_object_hook != 0) {
            in->palette_select.delete_object_hook(palette, in->palette_select.hook_user);
        }
        {
            gpm2_ui_logical_palette_create44dae0_out_t create_out;
            palette = gpm2_ui_logical_palette_create44dae0(work, 0x100,
                                                            &in->logical_palette, &create_out);
        }
        {
            gpm2_ui_palette_select_out_t select_out;
            (void)gpm2_ui_palette_select(in->memory_context, palette, 0,
                                         &in->palette_select, &select_out);
        }
        for (index = 0; index < 0x100; index++) {
            static const int32_t channel_order[3] = {2, 0, 1};
            for (channel = 0; channel < 3; channel++) {
                int32_t at = channel_order[channel];
                uint32_t adjusted = (uint32_t)work[index * 4 + at] + 5u;
                work[index * 4 + at] = (uint8_t)adjusted;
                if ((uint32_t)work[index * 4 + at] > (uint32_t)bgr0_target_entries[index * 4 + at]) {
                    work[index * 4 + at] = bgr0_target_entries[index * 4 + at];
                }
            }
            work[index * 4 + 3] = 0;
        }
        out->iterations++;
    }
    memcpy(out->final_entries, work, sizeof(work));
    out->palette_handle = palette;
    if (in->palette_handle != 0) {
        *in->palette_handle = palette;
    }
    if (in->release_dc_hook != 0) {
        in->release_dc_hook(in->window, dc, in->hook_user);
    }
    out->releasedc_calls = 1;
    if (in->window_blit != 0) {
        gpm2_ui_window_blit_in_t final_blit = *in->window_blit;
        final_blit.field_713cf4 = palette;
        return gpm2_ui_rectangle_forward(0, 0, 0x280, 0x1cc,
                                         &final_blit, &out->rectangle) < 0 ? -1 : 1;
    }
    return gpm2_ui_rectangle_forward(0, 0, 0x280, 0x1cc,
                                     0, &out->rectangle) < 0 ? -1 : 1;
}

int32_t gpm2_ui_pcx_draw411de0(const char *path,
                               int32_t x,
                               int32_t y,
                               int32_t width,
                               int32_t height,
                               uint32_t flags,
                               const gpm2_ui_pcx_draw411de0_in_t *in,
                               gpm2_ui_pcx_draw411de0_out_t *out) {
    FILE *file;
    uint8_t header[0x80];
    uint8_t *payload;
    uint8_t *framebuffer;
    long file_size;
    size_t payload_size;
    int32_t rows;
    int32_t row_width;
    int32_t xstart;
    int32_t xend;
    int32_t decoded = 0;
    uint8_t system_palette[256 * 4];
    uint8_t logical_palette[256 * 4];
    uint32_t created_palette = 0;
    int32_t invalid_file_closed = 0;
    int32_t index;

    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (path == 0 || in == 0 || out == 0 || in->framebuffer == 0) {
        return -1;
    }

    file = fopen(path, "rb");
    if (file == 0) {
        char fallback[512];
        const char *prefix = in->fallback_prefix != 0 ? in->fallback_prefix : "c:\\gpm\\";
        fallback[0] = 0;
        strncat(fallback, prefix, sizeof(fallback) - 1);
        strncat(fallback, path, sizeof(fallback) - strlen(fallback) - 1);
        file = fopen(fallback, "rb");
        out->fallback_used = 1;
    }
    if (file == 0) {
        if ((flags & 0x20u) == 0) {
            memset(in->framebuffer, 0x11, 0x47b80u);
        }
        return 0;
    }

    (void)fread(header, 1, sizeof(header), file);
    if ((int32_t)(int8_t)header[0] != 0xa0 && header[1] != 5) {
        fclose(file);
        invalid_file_closed = 1;
        out->invalid_header = 1;
        if ((flags & 8u) == 0) {
            return 0;
        }
        out->error_dialog_calls = 1;
        if (in->error_dialog_hook != 0) {
            if (in->error_dialog_hook(in->window,
                                      "I don`t think this is a real PCX file. Do you still wish to try and load it?",
                                      "PCX loader", 0x31, in->hook_user) == 2) {
                return 0;
            }
        }
        else if (in->error_dialog_result == 2) {
            return 0;
        }
    }

    if (invalid_file_closed) {
        return 0;
    }

    if (height == 0) {
        height = 0x1cc;
    }
    if (width == 0) {
        width = 0x280;
    }
    rows = ui_pcx_s16(header + 0x0a);
    if (height < rows) {
        rows = height;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return 0;
    }
    file_size = ftell(file);
    if (file_size < 0x80) {
        fclose(file);
        return 0;
    }

    framebuffer = in->framebuffer;
    if ((flags & 2u) != 0) {
        framebuffer += ((height - 1 - rows) / 2) * 0x280;
    }
    framebuffer += y * 0x280;

    row_width = ui_pcx_s16(header + 0x42);
    if ((flags & 1u) != 0) {
        xstart = (width - row_width) / 2;
        xend = xstart + row_width;
    }
    else if ((flags & 0x40u) != 0) {
        xstart = 0x280 - row_width;
        xend = 0x280;
    }
    else {
        xstart = 0;
        xend = row_width;
    }
    xstart += x;
    xend += x;
    out->rows = rows;
    out->row_width = row_width;
    out->xstart = xstart;
    out->xend = xend;

    payload = (uint8_t *)malloc((size_t)file_size);
    if (payload == 0) {
        fclose(file);
        return 0;
    }
    (void)fseek(file, 0x80, SEEK_SET);
    payload_size = (size_t)file_size - 0x80u;
    (void)fread(payload, 1, payload_size, file);
    fclose(file);

    if ((flags & 0x10u) == 0 || (flags & 0x80u) != 0) {
        const uint8_t *packed_palette = payload + payload_size - 0x300u;
        memset(system_palette, 0, sizeof(system_palette));
        out->get_palette_entries_calls = 1;
        if (in->get_palette_entries_hook != 0) {
            in->get_palette_entries_hook(in->current_palette != 0 ? *in->current_palette : 0,
                                          0, 0x100, system_palette, in->hook_user);
        }
        for (index = 0; index < 0x100; index++) {
            logical_palette[index * 4 + 2] = packed_palette[0];
            logical_palette[index * 4 + 1] = packed_palette[1];
            logical_palette[index * 4 + 0] = packed_palette[2];
            logical_palette[index * 4 + 3] = 0;
            packed_palette += 3;
        }
        for (index = 0; index < 0x0a; index++) {
            logical_palette[index * 4 + 2] = system_palette[index * 4 + 0];
            logical_palette[index * 4 + 1] = system_palette[index * 4 + 1];
            logical_palette[index * 4 + 0] = system_palette[index * 4 + 2];
            logical_palette[index * 4 + 3] = 0;
        }
        for (index = 0xf5; index < 0x100; index++) {
            logical_palette[index * 4 + 2] = system_palette[index * 4 + 0];
            logical_palette[index * 4 + 1] = system_palette[index * 4 + 1];
            logical_palette[index * 4 + 0] = system_palette[index * 4 + 2];
            logical_palette[index * 4 + 3] = 0;
        }
        {
            gpm2_ui_logical_palette_create44dae0_in_t logical_in;
            gpm2_ui_logical_palette_create44dae0_out_t logical_out;
            logical_in = in->logical_palette;
            if (logical_in.create_palette_hook == 0) {
                logical_in.create_palette_hook = in->create_palette_hook;
            }
            if (logical_in.hook_user == 0) {
                logical_in.hook_user = in->hook_user;
            }
            out->create_palette_calls = 1;
            created_palette = gpm2_ui_logical_palette_create44dae0(logical_palette, 0x100,
                                                                    &logical_in, &logical_out);
            out->created_palette = created_palette;
            if (in->current_palette != 0) {
                *in->current_palette = created_palette;
            }
        }
        {
            gpm2_ui_palette_select_in_t select_in;
            gpm2_ui_palette_select_out_t select_out;
            select_in = in->palette_select;
            if (select_in.select_palette_hook == 0) {
                select_in.select_palette_hook = (gpm2_ui_select_palette_hook08740)in->select_palette_hook;
            }
            if (select_in.hook_user == 0) {
                select_in.hook_user = in->hook_user;
            }
            out->select_palette_calls = 1;
            (void)gpm2_ui_palette_select(in->memory_context, created_palette, 0,
                                         &select_in, &select_out);
        }
        out->set_dib_color_table_calls = 1;
        if (in->set_dib_color_table_hook != 0) {
            in->set_dib_color_table_hook(in->dib_context, 0, 0x100,
                                         logical_palette, in->hook_user);
        }
    }

    if ((flags & 0x100u) == 0) {
        decoded = gpm2_pcx_decode_rle(framebuffer, payload, (uint32_t)payload_size,
                                      xstart, xend, rows, flags, 0, 0);
        out->decode_calls = 1;
    }
    free(payload);
    if ((flags & 0x80u) != 0) {
        out->palette_apply_calls = 1;
        (void)gpm2_ui_palette_apply127b0(logical_palette, &in->palette_apply,
                                         &out->palette_apply_result);
    }
    else if ((flags & 4u) == 0) {
        out->repaint_calls = 1;
        out->repaint_args[0] = x;
        out->repaint_args[1] = y;
        out->repaint_args[2] = row_width;
        out->repaint_args[3] = rows;
        if (in->repaint_hook != 0) {
            in->repaint_hook(x, y, row_width, rows, in->hook_user);
        }
    }
    (void)decoded;
    return 1;
}

int32_t gpm2_ui_window_region_update(int32_t arg1,
                                     int32_t arg2,
                                     const gpm2_ui_window_region_update_in_t *in,
                                     gpm2_ui_window_region_update_out_t *out) {
    if (out != 0) {
        memset(out, 0, sizeof(*out));
        out->strncmp_args[0] = -1;
        out->strncmp_args[1] = -1;
        out->strncmp_args[2] = -1;
    }
    if (in == 0 || out == 0) {
        return -1;
    }
    if (in->mode_6e9328 == 0x0b) {
        out->strncmp_calls = 1;
        out->strncmp_args[0] = arg1;
        out->strncmp_args[1] = 0x715c44;
        out->strncmp_args[2] = 3;
        if (in->strncmp_result != 0) {
            if (in->field_7153fc == 0) {
                return -1;
            }
            *in->field_7153fc = 0;
            out->field7153fc_writes = 1;
        }
    }
    out->helper411de0_calls = 1;
    out->helper411de0_args[0] = arg1;
    out->helper411de0_args[1] = 0;
    out->helper411de0_args[2] = 0;
    out->helper411de0_args[3] = 0x280;
    out->helper411de0_args[4] = 0x1cc;
    out->helper411de0_args[5] = arg2;
    if (in->pcx_draw != 0) {
        const char *path = 0;
        if (in->path_hook != 0) {
            path = in->path_hook(arg1, in->path_user);
        }
        if (path != 0) {
            out->pcx_draw_result = gpm2_ui_pcx_draw411de0(path, 0, 0, 0x280, 0x1cc,
                                                          (uint32_t)arg2, in->pcx_draw,
                                                          &out->pcx_draw);
        }
    }
    return 1;
}

int32_t gpm2_ui_record_index_from_id(uint32_t identity,
                                     const uint8_t *records,
                                     int32_t record_count) {
    int32_t index;
    if (records == 0 || record_count < 7) {
        return -2;
    }
    for (index = 0; index < 7; index++) {
        const uint8_t *record = records + (uint32_t)index * GPM2_UI_RECORD_STRIDE;
        if (ui_record_read_u32(record, 0x0008) != 0 &&
            ui_record_read_u32(record, 0x0000) == identity) {
            return index;
        }
    }
    return -1;
}

int32_t gpm2_ui_record_index_active(int32_t index,
                                    const uint8_t *records,
                                    int32_t record_count) {
    const uint8_t *record;
    if (index < 0 || index >= 7) {
        return 0;
    }
    if (records == 0 || record_count < 7) {
        return -1;
    }
    record = records + (uint32_t)index * GPM2_UI_RECORD_STRIDE;
    if (ui_record_read_u32(record, 0x000c) == 0 ||
        ui_record_read_u32(record, 0x0008) == 0) {
        return 0;
    }
    return 1;
}

int32_t gpm2_ui_record_id_active(uint32_t identity,
                                 const uint8_t *records,
                                 int32_t record_count) {
    int32_t index = gpm2_ui_record_index_from_id(identity, records, record_count);
    if (index == -2) {
        return -1;
    }
    return gpm2_ui_record_index_active(index, records, record_count);
}
