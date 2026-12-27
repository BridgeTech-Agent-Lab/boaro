/* SPDX-License-Identifier: MPL-2.0 */
#include "dev.h"

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

int main(void)
{
    FmDevState state;
    FmNoteTracker tracker;

    fm_note_tracker_init(&tracker);
    fm_dev_init(&state, FM_DEV_PAGE_COUNT,
                FM_DEV_CAP_MIDI | FM_DEV_CAP_KEYBED | FM_DEV_CAP_OCTAVE,
                0, 1, 0);
    CHECK(state.page == FM_DEV_PAGE_IDENTITY);
    CHECK(state.page_count == FM_DEV_PAGE_COUNT);
    CHECK(state.note == -1 && state.note_source == FM_NOTE_SOURCE_COUNT);
    CHECK(state.octave == 0);
    fm_dev_set_octave(&state, -1);
    CHECK(state.octave == 0);
    fm_dev_set_octave(&state, 1);
    CHECK(state.octave == 1);
    CHECK(fm_dev_next_page(&state) == FM_DEV_PAGE_INPUT);
    CHECK(fm_dev_next_page(&state) == FM_DEV_PAGE_IDENTITY);

    fm_note_tracker_on(&tracker, FM_NOTE_SOURCE_KEYBED, 36u);
    fm_dev_note_event(&state, &tracker, FM_NOTE_SOURCE_KEYBED, 1, 36u);
    CHECK(state.note == 36 && state.note_source == FM_NOTE_SOURCE_KEYBED);
    fm_note_tracker_on(&tracker, FM_NOTE_SOURCE_MIDI, 48u);
    fm_dev_note_event(&state, &tracker, FM_NOTE_SOURCE_MIDI, 1, 48u);
    CHECK(state.note == 48 && state.note_source == FM_NOTE_SOURCE_MIDI);
    fm_note_tracker_off(&tracker, FM_NOTE_SOURCE_MIDI, 48u);
    fm_dev_note_event(&state, &tracker, FM_NOTE_SOURCE_MIDI, 0, 48u);
    CHECK(state.note == 36 && state.gate);
    fm_note_tracker_off(&tracker, FM_NOTE_SOURCE_KEYBED, 36u);
    fm_dev_note_event(&state, &tracker, FM_NOTE_SOURCE_KEYBED, 0, 36u);
    CHECK(state.note == -1 && !state.gate);
    return 0;
}
