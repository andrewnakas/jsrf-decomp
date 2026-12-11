// A slot of the table at +0xe8 (0x28 bytes): four linked slots from +0x10.
struct Slot_00071680 {
    int first;
    int second;
    int unknown_08;
    int owner;
    int links[4];
    char unknown_20[0x8];
};

struct Object_00070850 {
    char unknown_000[0x9c];
    unsigned int count_9c;
    char unknown_0a0[0x10];
    int firsts[4];
    int seconds[4];
    char unknown_0d0[0x18];
    Slot_00071680 slots[24];
    char unknown_4a8[0x4c];
    unsigned int limit_4f4;

    int func_00071140(int id, int kind, unsigned int flags);
    int func_00071250(int id, int start, int dir);

    // Inlined copy of func_000706C0.
    inline int stepLink3(int owner, int slot, unsigned int flags)
    {
        int link = slots[slot].links[3];
        if (slots[link].owner == owner) {
            return link;
        }
        if (!(flags & 0x40000000)) {
            slots[slot].owner = -1;
            slots[link].owner = owner;
            firsts[owner] = slots[link].first;
            seconds[owner] = slots[link].second;
        }
        return link;
    }
};

// Scans columns in `dir` (+1 or -1, wrapping 0..6) starting from `start` until it finds a valid slot
// via func_00071140 (or inline func_000706C0 when count_9c >= limit_4f4), returning the slot or -1.
int Object_00070850::func_00071250(int id, int start, int dir)
{
    int step = dir ? 1 : -1;
    int col = start + step;
    while (col != start) {
        int kind;
        switch (col) {
        case 0:
            kind = 9;
            break;
        case 1:
            kind = 0xf;
            break;
        case 2:
            kind = 0x14;
            break;
        case 3:
            kind = 0x17;
            break;
        case 4:
            kind = 0x16;
            break;
        case 5:
            kind = 0x13;
            break;
        case 6:
            kind = 0xe;
            break;
        default:
            kind = -1;
            break;
        }
        int slot;
        if (count_9c < limit_4f4) {
            slot = func_00071140(id, kind, 0xc0000000);
        } else {
            slot = stepLink3(id, kind, 0xc0000000);
        }
        if (slot >= 0) {
            return slot;
        }
        col += step;
        if (dir) {
            if (col > 6) {
                col = 0;
            }
        } else {
            if (col < 0) {
                col = 6;
            }
        }
    }
    return -1;
}
