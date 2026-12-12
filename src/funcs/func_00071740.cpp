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

    int func_00070730(int value);
    int func_000715A0(int id, int start, int dir);
    int func_00071740(int id, int kind, unsigned int flags);
};

// Follows link 2 of the slot `kind` round its ring for a used (+0x08) slot without an owner; unless the flags have
// 0x40000000 it moves the owner `id` there from `kind` and notes the slot's +0x00/+0x04 at +0xb0/+0xc0. Without one
// and unless the flags' sign bit is set, func_000715A0 scans the rows from func_00070730(kind) downwards for one
// and moves `id` there. Otherwise `kind` itself (the ring has come back to it) when it is used and free or already
// `id`'s; -1 when not. Retail keeps `this` in ecx across the call to func_00070730 and calls func_000715A0 with it:
// it was compiled seeing that the callee leaves ecx alone. With func_00070730's body in this file (it rides along
// below) the compiler knows that too; with a plain declaration it reloads `this`.
int Object_00070850::func_00071740(int id, int kind, unsigned int flags)
{
    int link = slots[kind].links[2];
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
        link = slots[link].links[2];
    } while (link != kind);
    if (!(flags & 0x80000000)) {
        int slot = func_000715A0(id, func_00070730(kind), 0);
        if (slot >= 0) {
            slots[kind].owner = -1;
            slots[slot].owner = id;
            firsts[id] = slots[slot].first;
            seconds[id] = slots[slot].second;
            return slot;
        }
    }
    if (slots[link].unknown_08 != 0 && (slots[link].owner == -1 || slots[link].owner == id)) {
        return link;
    }
    return -1;
}

// Rides along: the body of src/funcs/func_00070730.cpp. Sorts 0 to 23 into seven bands: 0, 1-3, 4-8, 9-14, 15-19,
// 20-22 and 23 give 0 to 6; anything else -1.
int Object_00070850::func_00070730(int value)
{
    switch (value) {
    case 0:
        return 0;
    case 1:
    case 2:
    case 3:
        return 1;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        return 2;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
        return 3;
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        return 4;
    case 20:
    case 21:
    case 22:
        return 5;
    case 23:
        return 6;
    }
    return -1;
}
