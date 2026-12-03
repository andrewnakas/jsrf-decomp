// A motion: its frame count at +0x2.
struct Motion_0001F450 {
    short unknown_00;
    short frames;
};

// The block at +0xdc: the motions at +0x60.
struct State_0001F450 {
    char unknown_00[0x60];
    Motion_0001F450 **motions;
};

// What +0x8 of an entry points at: per range (count at +0x34) its motion (+0x38), its low and high keys (+0x3c,
// +0x40), whether it loops (+0x44), its first frame (+0x48) and its speed (+0x54).
struct Ranges_0001F450 {
    char unknown_00[0x34];
    unsigned int count;
    int *motions;
    unsigned int *lows;
    unsigned int *highs;
    int *loops;
    unsigned int *starts;
    char unknown_4c[8];
    float *speeds;
};

struct Entry_0001F450 {
    char unknown_00[8];
    Ranges_0001F450 *ranges;
    char unknown_0c[0x60];
    float blend;
};

// Node child with the table at 0x1C4BA8 (destructor 0x22990).
struct Object_00022990 {
    char unknown_00[0xdc];
    State_0001F450 *state;
    Entry_0001F450 **entries;

    unsigned int func_0001ED60(unsigned int index, unsigned int value, int *found);
    int func_0001F450(unsigned int index, int key, int *found, float *frames);
};

// Called by func_00022AF0: for the (up to two) ranges of entry `index` that hold the key (func_0001ED60), the frame
// of the range's motion at the key (looped or held at its end, at the range's speed), the blend between two ranges
// at +0x6c of the entry, and the ranges replaced by their motions. Returns 0 without a range or a motion.
int Object_00022990::func_0001F450(unsigned int index, int key, int *found, float *frames)
{
    Ranges_0001F450 *ranges = entries[index]->ranges;
    Motion_0001F450 **motions = state->motions;
    if (ranges->count == 0 || motions == 0) {
        found[1] = -1;
        found[0] = -1;
        *frames = 0.0f;
        return 0;
    }
    int count = func_0001ED60(index, key, found);
    if (count <= 0)
        return 0;
    for (int i = 0; i < count; i++) {
        int range = found[i];
        if (range < 0)
            continue;
        float speed = ranges->speeds[range];
        if (speed <= 0.0f)
            speed = 0.0001f;
        Motion_0001F450 *motion = motions[ranges->motions[range]];
        if (motion == 0)
            return 0;
        unsigned int start = ranges->starts[range];
        unsigned int low = ranges->lows[range];
        int frame = start - low + key;
        if (ranges->loops[range]) {
            if (low == ranges->highs[range])
                frames[i] = (float)start;
            else
                frames[i] = (float)(frame % (int)((float)(motion->frames * 2) / speed)) * speed * 0.5f;
        } else {
            float value = speed * frame * 0.5f;
            float last = (float)motion->frames;
            if (!(value < last))
                value = last - 1.0f;
            frames[i] = value;
        }
        int last = motions[ranges->motions[range]]->frames;
        if (last <= frames[i])
            frames[i] = (float)(last - 1);
    }
    if (count >= 2) {
        unsigned int second = ranges->lows[found[1]];
        unsigned int first = ranges->lows[found[0]];
        int order;
        if (second == first)
            order = 2;
        else if (second < first)
            order = ranges->highs[found[1]] < ranges->highs[found[0]] ? 1 : 2;
        else
            order = ranges->highs[found[0]] < ranges->highs[found[1]] ? 0 : 2;
        switch (order) {
        case 0:
            entries[index]->blend = (key - (float)second) / ((float)ranges->highs[found[0]] - (float)second);
            break;
        case 1:
            entries[index]->blend = 1.0f - (key - (float)first) / ((float)ranges->highs[found[1]] - (float)first);
            break;
        default:
            entries[index]->blend = 0.5f;
            break;
        }
    }
    if (found[0] >= 0)
        found[0] = ranges->motions[found[0]];
    if (found[1] >= 0)
        found[1] = ranges->motions[found[1]];
    return 1;
}
