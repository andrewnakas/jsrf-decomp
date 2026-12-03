void func_000FEA80(int kind, int first, int second, int sound, int flags);
void func_000FE5E0(int index);
int func_000FE620(int index);
void func_00117140(int sound);

struct Object_00039BE0 {
    void func_00039D80(int *values, unsigned int count);
};

extern Object_00039BE0 data_001EFFB0;

struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;

// A cue of the first two sound channels (0x54 bytes): values for func_00039D80, the sound per func_00043700 entry, the
// two numbers for func_000FEA80, the repeat count, the next mode, the delay and a sound for func_00117140.
struct Cue_0004C400 {
    char unknown_00[8];
    int *values;
    unsigned int count;
    char unknown_10[4];
    int sounds[7];
    int first;
    int second;
    unsigned int repeats;
    int other;
    int mode;
    unsigned int delay;
    int sound;
    char unknown_4c[8];
};

// A cue of the third sound channel (0x54 bytes): like Cue_0004C400 without the first number.
struct Cue2_0004C400 {
    char unknown_00[8];
    int *values;
    unsigned int count;
    char unknown_10[4];
    int sounds[7];
    int second;
    unsigned int repeats;
    int other;
    int mode;
    unsigned int delay;
    char unknown_44[0x10];
};

// A sound channel (0x1c bytes): playing, a cue pending, the repeat count and its countdown, the cue, its mode and
// the delay before it.
template <class Cue> struct Channel_0004C400 {
    int playing;
    int pending;
    unsigned int repeats;
    unsigned int left;
    Cue *cue;
    int mode;
    unsigned int delay;
};

struct Object_0004ABA0 {
    char unknown_000[0x248];
    Channel_0004C400<Cue_0004C400> first;
    Channel_0004C400<Cue_0004C400> second;
    Channel_0004C400<Cue2_0004C400> third;

    void func_0004C400();
};

// Runs the three sound channels (+0x248, +0x264, +0x280; func_000FEA80 kinds 1, 0 and 2). A pending channel waits
// out its delay, then by its mode stops (0), steps to the next cue (1), runs func_00039D80 with the cue's values and
// steps (2), or runs it and stops (3); a step to a cue of mode 4 runs it and stops too, otherwise it plays the
// cue's sound.
// A playing channel follows func_000FE620: 0 stops it, 1 replays the sound (func_000FE5E0) after the countdown, 3
// ends the repeats (func_000FE5E0) and takes the next cue.
void Object_0004ABA0::func_0004C400()
{
    if (first.pending) {
        if (first.delay > 0) {
            first.delay--;
        } else {
            switch (first.mode) {
            case 2:
                data_001EFFB0.func_00039D80(first.cue->values, first.cue->count);
            case 1:
                first.cue++;
                if (first.cue->mode == 4) {
                    data_001EFFB0.func_00039D80(first.cue->values, first.cue->count);
                    first.playing = 0;
                } else {
                    if (!data_001FC724.func_00043700())
                        func_000FEA80(1, first.cue->first, first.cue->second,
                                      first.cue->sounds[data_001FC724.func_00043700()], 0);
                    else
                        func_000FEA80(1, first.cue->first, first.cue->other,
                                      first.cue->sounds[data_001FC724.func_00043700()], 0);
                    first.playing = 1;
                    first.left = first.repeats = first.cue->repeats;
                    first.mode = first.cue->mode;
                    first.delay = first.cue->delay;
                }
                break;
            case 3:
                data_001EFFB0.func_00039D80(first.cue->values, first.cue->count);
            case 0:
                first.playing = 0;
            }
            first.pending = 0;
        }
    } else if (first.playing) {
        switch (func_000FE620(1)) {
        case 0:
            first.playing = 0;
            break;
        case 1:
            if (first.left > 0) {
                first.left--;
            } else {
                func_000FE5E0(1);
                first.left = first.repeats;
            }
            break;
        case 3:
            if (first.repeats > 0) {
                first.repeats--;
            } else {
                func_000FE5E0(1);
                first.pending = 1;
            }
            break;
        }
    }

    if (second.pending) {
        if (second.delay > 0) {
            second.delay--;
        } else {
            switch (second.mode) {
            case 2:
                data_001EFFB0.func_00039D80(second.cue->values, second.cue->count);
            case 1:
                second.cue++;
                if (second.cue->mode == 4) {
                    data_001EFFB0.func_00039D80(second.cue->values, second.cue->count);
                    second.playing = 0;
                } else {
                    if (!data_001FC724.func_00043700())
                        func_000FEA80(0, second.cue->first, second.cue->second,
                                      second.cue->sounds[data_001FC724.func_00043700()], 0);
                    else
                        func_000FEA80(0, second.cue->first, second.cue->other,
                                      second.cue->sounds[data_001FC724.func_00043700()], 0);
                    second.playing = 1;
                    second.left = second.repeats = second.cue->repeats;
                    second.mode = second.cue->mode;
                    second.delay = second.cue->delay;
                    if (second.cue->sound > 0)
                        func_00117140(second.cue->sound);
                }
                break;
            case 3:
                data_001EFFB0.func_00039D80(second.cue->values, second.cue->count);
            case 0:
                second.playing = 0;
            }
            second.pending = 0;
        }
    } else if (second.playing) {
        switch (func_000FE620(0)) {
        case 0:
            second.playing = 0;
            break;
        case 1:
            if (second.left > 0) {
                second.left--;
            } else {
                func_000FE5E0(0);
                second.left = second.repeats;
            }
            break;
        case 3:
            if (second.repeats > 0) {
                second.repeats--;
            } else {
                func_000FE5E0(0);
                second.pending = 1;
            }
            break;
        }
    }

    if (third.pending) {
        if (third.delay > 0) {
            third.delay--;
        } else {
            switch (third.mode) {
            case 2:
                data_001EFFB0.func_00039D80(third.cue->values, third.cue->count);
            case 1:
                third.cue++;
                if (third.cue->mode == 4) {
                    data_001EFFB0.func_00039D80(third.cue->values, third.cue->count);
                    third.playing = 0;
                } else {
                    if (!data_001FC724.func_00043700())
                        func_000FEA80(2, 0, third.cue->second, third.cue->sounds[data_001FC724.func_00043700()], 0);
                    else
                        func_000FEA80(2, 0, third.cue->other, third.cue->sounds[data_001FC724.func_00043700()], 0);
                    third.playing = 1;
                    third.left = third.repeats = third.cue->repeats;
                    third.mode = third.cue->mode;
                    third.delay = third.cue->delay;
                }
                break;
            case 3:
                data_001EFFB0.func_00039D80(third.cue->values, third.cue->count);
            case 0:
                third.playing = 0;
            }
            third.pending = 0;
        }
    } else if (third.playing) {
        switch (func_000FE620(2)) {
        case 0:
            third.playing = 0;
            break;
        case 1:
            if (third.left > 0) {
                third.left--;
            } else {
                func_000FE5E0(2);
                third.left = third.repeats;
            }
            break;
        case 3:
            if (third.repeats > 0) {
                third.repeats--;
            } else {
                func_000FE5E0(2);
                third.pending = 1;
            }
            break;
        }
    }
}
