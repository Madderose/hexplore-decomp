#include "hexplore_types.h"

typedef struct Fun0042ad50Track {
    s32 field00;
    s32 field04;
    u32 sounds[3];
    u32 min_delay;
    u32 max_delay;
    u32 volume;
} Fun0042ad50Track;

typedef struct Fun0042ad50Sequence {
    Fun0042ad50Track tracks[5];
} Fun0042ad50Sequence;

typedef struct Fun0042ad50Entry {
    s32 field00;
    s32 offset;
} Fun0042ad50Entry;

typedef struct Fun0042ad50Bank {
    u8 *data;
    s32 field04;
} Fun0042ad50Bank;

typedef struct Fun0042ad50Voice {
    s32 bank;
    s32 channel;
    s32 sequence;
    u32 track_count;
    s32 current[5];
    s32 handles[5];
    u32 next_time[5];
    u32 volume;
    s32 active;
} Fun0042ad50Voice;

// @sym _DAT_004eb2b8 0x004eb2b8
extern Fun0042ad50Voice DAT_004eb2b8[10];
extern Fun0042ad50Bank DAT_004eb268[];

extern s32 FUN_00416b10(void);
extern s32 FUN_00421d70(s32 low, s32 high);
extern s32 FUN_00421da0(s32 channel, s32 sound, s32 volume);
extern void FUN_00422970(s32 handle);
extern s32 FUN_00422ac0(s32 handle);
extern s32 FUN_00422b00(s32 channel, u32 sound);
extern s32 FUN_0042ac40(Fun0042ad50Track *track, s32 current);

// @hexplore 0x0042ad50
// src: EXE 0x0042ad50
s32 FUN_0042ad50(void)
{
    s32 i;
    u32 j;
    u8 *data;
    Fun0042ad50Sequence *sequence;
    Fun0042ad50Track *track;
    s32 next;

    for (i = 0; i < 10; i++) {
        if (DAT_004eb2b8[i].active == 1) {
            for (j = 0; j < DAT_004eb2b8[i].track_count; j++) {
                data = DAT_004eb268[DAT_004eb2b8[i].bank].data;
                sequence = (Fun0042ad50Sequence *)(data + ((Fun0042ad50Entry *)data)[DAT_004eb2b8[i].sequence].offset);
                if (FUN_00422b00(DAT_004eb2b8[i].channel, sequence->tracks[j].sounds[DAT_004eb2b8[i].current[j]])) {
                    if (FUN_00416b10() >= DAT_004eb2b8[i].next_time[j]) {
                        if (DAT_004eb2b8[i].handles[j] == -1) {
                            track = &sequence->tracks[j];
                            next = FUN_0042ac40(track, DAT_004eb2b8[i].current[j]);
                            DAT_004eb2b8[i].current[j] = next;
                            if (DAT_004eb2b8[i].volume != 0) {
                                DAT_004eb2b8[i].handles[j] = FUN_00421da0(DAT_004eb2b8[i].channel,
                                    sequence->tracks[j].sounds[next] | 0x80000000,
                                    sequence->tracks[j].volume * DAT_004eb2b8[i].volume / 100);
                            } else {
                                DAT_004eb2b8[i].handles[j] = -1;
                            }
                            DAT_004eb2b8[i].next_time[j] = sequence->tracks[j].max_delay + FUN_00416b10();
                        } else {
                            FUN_00422970(DAT_004eb2b8[i].handles[j]);
                            track = &sequence->tracks[j];
                            DAT_004eb2b8[i].handles[j] = -1;
                            DAT_004eb2b8[i].current[j] = FUN_0042ac40(track, DAT_004eb2b8[i].current[j]);
                            DAT_004eb2b8[i].next_time[j] = track->min_delay + FUN_00416b10();
                        }
                    }
                } else {
                    if (FUN_00422ac0(DAT_004eb2b8[i].handles[j]) == -1 && FUN_00416b10() >= DAT_004eb2b8[i].next_time[j]) {
                        track = &sequence->tracks[j];
                        next = FUN_0042ac40(track, DAT_004eb2b8[i].current[j]);
                        DAT_004eb2b8[i].current[j] = next;
                        if (DAT_004eb2b8[i].volume != 0) {
                            DAT_004eb2b8[i].handles[j] = FUN_00421da0(DAT_004eb2b8[i].channel,
                                sequence->tracks[j].sounds[next] | 0x80000000,
                                sequence->tracks[j].volume * DAT_004eb2b8[i].volume / 100);
                        } else {
                            DAT_004eb2b8[i].handles[j] = -1;
                        }
                        DAT_004eb2b8[i].next_time[j] = FUN_00421d70(sequence->tracks[j].min_delay, sequence->tracks[j].max_delay) + FUN_00416b10();
                    }
                }
            }
        }
    }
    return 0;
}
