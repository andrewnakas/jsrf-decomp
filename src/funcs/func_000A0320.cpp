// A move half of the pairs at data_002104A0: flags at 0x2c.
struct Entry_002104A0 {
    char unknown_00[0x2c];
    unsigned int flags;
};

struct Pair_002104A0 {
    Entry_002104A0 first;
    Entry_002104A0 second;
};

extern Pair_002104A0 data_002104A0[];

// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0xe6c];
    int index;
    int alternate;

    Entry_002104A0 *func_000A0120(int index)
    {
        if (alternate) {
            return &data_002104A0[index].second;
        }
        return &data_002104A0[index].first;
    }
    int func_000A0320();
};

// Whether the current move's entry has flag 8, or, for the alternate half (0xe70), lacks flag 0x20.
int Object_000A1C50::func_000A0320()
{
    if ((alternate && !(func_000A0120(index)->flags & 0x20)) || (func_000A0120(index)->flags & 8)) {
        return 1;
    }
    return 0;
}
