/* fuzzy: 35.6 */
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
    char unknown_000[0xb0];
    int firsts[4];
    int seconds[4];
    char unknown_0d0[0x18];
    Slot_00071680 slots[24];

    int func_000707C0(int value);
    int func_00071250(int id, int start, int dir);
    int func_00071490(int id, int kind, unsigned int flags);
};

// Follows link 1 of the slot `kind` round its ring for a used (+0x08) slot without an owner; unless the flags have
// 0x40000000 it moves the owner `id` there from `kind` and notes the slot's +0x00/+0x04 at +0xb0/+0xc0. Without one
// and unless the flags' sign bit is set, func_00071250 scans the columns from func_000707C0(kind) downwards for one and moves
// `id` there. Otherwise `kind` itself when it is used and free or already `id`'s; -1 when not.
// Non-matching: retail keeps `this` in ecx across the call to func_000707C0 (that callee leaves ecx alone) and calls func_00071250
// with it without reloading; the compiler cannot assume a thiscall keeps ecx, so this C++ reloads `this`.
int Object_00070850::func_00071490(int id, int kind, unsigned int flags)
{
    int link = slots[kind].links[1];
    do {
        if (slots[link].unknown_08 != 0 && slots[link].owner == -1) {
            if (!(flags & 0x40000000)) {
                slots[kind].owner = -1;
                slots[link].owner = id;
                firsts[id] = slots[link].first;
                seconds[id] = slots[link].second;
            }
            return link;
        }
        link = slots[link].links[1];
    } while (link != kind);
    if (!(flags & 0x80000000)) {
        int slot = func_00071250(id, func_000707C0(kind), 0);
        if (slot >= 0) {
            slots[kind].owner = -1;
            slots[slot].owner = id;
            firsts[id] = slots[slot].first;
            seconds[id] = slots[slot].second;
            return slot;
        }
    }
    if (slots[kind].unknown_08 != 0 && (slots[kind].owner == -1 || slots[kind].owner == id)) {
        return kind;
    }
    return -1;
}
