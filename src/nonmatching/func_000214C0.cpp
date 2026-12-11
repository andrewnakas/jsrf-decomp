/* fuzzy: 87.9 */
struct Vector3 {
    float x;
    float y;
    float z;
};

float func_0014C890(float from, float to, float t);

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// The object 0x1ddc (table 0x1C4C88).
struct Object_00023A90 {
    void func_00023A30(const Vector3 *vector);
    void func_00023A60(const Vector3 *vector);
    void func_00023A90(int value);
    void func_00023AA0(int value);
    void func_00023AC0(int value);
};

// A keyed track of an entry's info: values at keys (frames), each key blended into from the one before when its
// smooth flag is set.
struct Track_000214C0 {
    unsigned int count;
    int *values;
    unsigned int *keys;
    int *smooth;
};

struct Info_000214C0 {
    char unknown_00[0xa4];
    Track_000214C0 tracks[2];

    // The value of a track at the time, turned from degrees into the 0x10000-step angle: the value of the last key
    // at or before the time (`initial` before the first key or without keys), blended (func_0014C890) towards the
    // next key's value when that key is smooth.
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
        unsigned int start;
        if (i == 0) {
            values[0] = initial;
            start = 0;
        } else {
            values[0] = (float)tracks[track].values[i - 1];
            start = tracks[track].keys[i - 1];
        }
        if (i >= tracks[track].count)
            return (int)(values[0] * 182.04445f);
        if (!tracks[track].smooth[i])
            return (int)(values[0] * 182.04445f);
        values[1] = (float)tracks[track].values[i];
        float span = (float)(tracks[track].keys[i] - start);
        if (span != 0.0f)
            return (int)(func_0014C890(values[0], values[1], (time - (float)start) / span) * 182.04445f);
        return (int)(values[1] * 182.04445f);
    }
};

struct Entry_000214C0 {
    char unknown_00[8];
    Info_000214C0 *info;
};

// Node child with the table at 0x1C4BA8.
struct Object_00022990 {
    char unknown_00[0x94];
    unsigned int key;
    char unknown_98[0x48];
    Entry_000214C0 **entries;
    Vector3 target;
    int unknown_f0;
    int unknown_f4;
    int flags;

    int func_0001F340(unsigned int index, unsigned int key, Vector3 *position, int *value, Vector3 *direction,
                      int *out, int extra);

    // func_0001F340 for a caller that does not need the value.
    int pose(unsigned int index, Vector3 *position, Vector3 *direction, int *out, int extra)
    {
        int value;
        return func_0001F340(index, key, position, &value, direction, out, extra);
    }

    void func_000214C0();
};

// Sets up the object 0x1ddc (func_00023AC0 1) from entry 0 at the key: its position (func_0001F340 kind 1) and
// the first angle track sampled at the key; then the target, from entry 1's pose (or the origin), and the second
// angle track (75 degrees before its first key). With a camera range (kind 2), the flags at +0xf8 take the angle
// (4: +0xf0), the target (8: +0xe4) and the second angle (1: +0xf4) from this object instead.
void Object_00022990::func_000214C0()
{
    Vector3 origin = {0.0f, 0.0f, 0.0f};
    Object_00023A90 *object = (Object_00023A90 *)data_0022FCE0->func_000128C0(0x1ddc);
    object->func_00023AC0(1);
    int out;
    Vector3 position;
    Vector3 direction;
    int kind = pose(0, &position, &direction, &out, 1);
    object->func_00023A30(&position);
    if (kind == 2 && (flags & 4))
        object->func_00023A90(unknown_f0);
    else
        object->func_00023A90(entries[0]->info->sample(0, (float)(int)key, 0.0f));
    if (kind == 2 && (flags & 8))
        object->func_00023A60(&target);
    else if (pose(1, &position, &direction, &out, 0))
        object->func_00023A60(&position);
    else
        object->func_00023A60(&origin);
    if (kind == 2 && (flags & 1))
        object->func_00023AA0(unknown_f4);
    else
        object->func_00023AA0(entries[0]->info->sample(1, (float)(int)key, 75.0f));
}
