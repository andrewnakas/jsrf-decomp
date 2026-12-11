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

    int func_00071380(int id, int kind, unsigned int flags);
    int func_000715A0(int id, int start, int dir);

    // Inlined copy of func_00070570.
    inline int stepLink0(int owner, int slot, unsigned int flags)
    {
        int link = slots[slot].links[0];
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

// Scans rows in `dir` (+1 or -1, wrapping 0..6) starting from `start` until it finds a valid slot
// via func_00071380 (or inline func_00070570 when count_9c >= limit_4f4), returning the slot or -1.
int Object_00070850::func_000715A0(int id, int start, int dir)
{
    int step = dir ? 1 : -1;
    int row = start + step;
    while (row != start) {
        int kind;
        switch (row) {
        case 0:
            kind = 0;
            break;
        case 1:
            kind = 3;
            break;
        case 2:
            kind = 8;
            break;
        case 3:
            kind = 0xe;
            break;
        case 4:
            kind = 0x13;
            break;
        case 5:
            kind = 0x16;
            break;
        case 6:
            kind = 0x17;
            break;
        default:
            kind = -1;
            break;
        }
        int slot;
        if (count_9c < limit_4f4) {
            slot = func_00071380(id, kind, 0xc0000000);
        } else {
            slot = stepLink0(id, kind, 0xc0000000);
        }
        if (slot >= 0) {
            return slot;
        }
        row += step;
        if (dir) {
            if (row > 6) {
                row = 0;
            }
        } else {
            if (row < 0) {
                row = 6;
            }
        }
    }
    return -1;
}
