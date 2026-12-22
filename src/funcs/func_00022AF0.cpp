struct Vector3 {
    float x;
    float y;
    float z;
};

float func_0014C890(float from, float to, float t);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
int func_0014C770(float sine);

// A keyed track of an entry's info: values at keys (frames), each key blended into from the one before when its
// smooth flag is set.
struct Track_00022AF0 {
    unsigned int count;
    int *values;
    unsigned int *keys;
    int *smooth;
};

struct Info_00022AF0 {
    char unknown_00[0x94];
    Track_00022AF0 tracks[2];

    // The value at the time, turned from degrees into the 0x10000-step angle: the value of the last key at or before
    // the time (0 before the first key), blended (func_0014C890) towards the next key's value when that key is smooth.
    __forceinline int sample(int track, float time, float initial)
    {
        if (tracks[track].count <= 0)
            return (int)(initial * 182.04445f);
        unsigned int i;
        for (i = 0; i < tracks[track].count; i++) {
            if ((float)tracks[track].keys[i] > time)
                break;
        }
        float values[2];
        unsigned int keys[2];
        if (i == 0) {
            values[0] = initial;
            keys[0] = 0;
        } else {
            values[0] = (float)tracks[track].values[i - 1];
            keys[0] = tracks[track].keys[i - 1];
        }
        if (i >= tracks[track].count)
            return (int)(values[0] * 182.04445f);
        if (!tracks[track].smooth[i])
            return (int)(values[0] * 182.04445f);
        values[1] = (float)tracks[track].values[i];
        keys[1] = tracks[track].keys[i];
        float span = (float)(keys[1] - keys[0]);
        float angle;
        if (span != 0.0f)
            angle = func_0014C890(values[0], values[1], (time - (float)keys[0]) / span);
        else
            angle = values[1];
        return (int)(angle * 182.04445f);
    }
};

struct Entry_00022AF0 {
    char unknown_00[8];
    Info_00022AF0 *info;
    char unknown_0c[4];
    Vector3 direction;
    Vector3 position;
    Vector3 previous;
    int out;
    int value;
    int angle_3c;
    int angle_40;
    int angle_44;
    int angle_48;
    char unknown_4c[8];
    int found[2];
    float frames[2];
};

// What +0xdc points at: the entry count (+0x18) and a flag per value (+0x2c).
struct Data_00022AF0 {
    char unknown_00[0x18];
    unsigned int count;
    char unknown_1c[0x10];
    int *flags;
};

// Node child with the table at 0x1C4BA8.
struct Object_00022990 {
    char unknown_00[0x94];
    unsigned int key;
    char unknown_98[0x44];
    Data_00022AF0 *data;
    Entry_00022AF0 **entries;

    __forceinline int sampleTrack(unsigned int index, int track, float initial)
    {
        return entries[index]->info->sample(track, (float)(int)key, initial);
    }
    __forceinline int sampleTrack2(unsigned int index, int at, int track, float initial)
    {
        return entries[index]->info->sample(track, (float)at, initial);
    }
    int func_0001F340(unsigned int index, unsigned int key, Vector3 *position, int *value, Vector3 *direction,
                      int *out, int extra);
    int func_0001F450(unsigned int index, int key, int *found, float *frames);
    int func_0001F750(unsigned int index);
    void func_00022AF0();
};

// Called by func_00023790: poses every entry from the third on at the key (func_0001F340), keeping the position it
// had (all of it on key 0), samples its two angle tracks, its heading (func_0001F750), its pitch from the normalised
// direction (func_0014C770) when the data flags its value, and its motion frames (func_0001F450).
void Object_00022990::func_00022AF0()
{
    Vector3 direction;
    for (unsigned int i = 2; i < data->count; i++) {
        Entry_00022AF0 *entry = entries[i];
        entry->previous = entry->position;
        func_0001F340(i, key, &entry->position, &entry->value, &entry->direction, &entry->out, 0);
        if (key == 0)
            entry->previous = entry->position;
        entry->angle_3c = entries[i]->info->sample(0, (float)(int)key, 0.0f);
        entry->angle_40 = entries[i]->info->sample(1, (float)(int)key, 0.0f);
        entry->angle_48 = func_0001F750(i);
        if (data->flags[entry->value]) {
            direction = entry->direction;
            func_0014C410(&direction, &direction);
            entry->angle_44 = func_0014C770(direction.y);
        }
        func_0001F450(i, key, entry->found, entry->frames);
    }
}
