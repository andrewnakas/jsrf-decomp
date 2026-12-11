/* fuzzy: 73.2 */
// What +0xc of an entry points at.
struct Object_000800D0 {
    void func_000800D0(int value);
    int func_000801F0();
};

struct Entry_00022200 {
    char unknown_00[0xc];
    Object_000800D0 *object;
    char unknown_10[0x10];
    float unknown_20;
    char unknown_24[8];
    float unknown_2c;
    char unknown_30[4];
    int mode;
    char unknown_38[0x4c];
    int state;
    int timer;
    char unknown_8c[0x18];
    float distance;
};

// Node child with the table at 0x1C4BA8.
struct Object_00022990 {
    char unknown_00[0xe0];
    Entry_00022200 **entries;

    void func_00022200(unsigned int index);
};

// Called by func_00022530 for an entry with no key range current: steps the entry's state (+0x84, -1 picks the
// state its mode +0x34 asks for: 1, 4, 13, or 1 or 9 by its distance) towards that state, handing the values of
// each step to its object's func_000800D0 and waiting for the object's func_000801F0 or the timer (+0x88).
void Object_00022990::func_00022200(unsigned int index)
{
    Entry_00022200 *entry = entries[index];
    int target;
    if (entry->mode == 0)
        target = 1;
    if (entry->mode == 1)
        target = 4;
    if (entry->mode == 3)
        target = 13;
    if (entry->mode == 2) {
        target = 1;
        if (entry->distance != 0.0f)
            target = 9;
    }
    if (entry->state == -1)
        entry->state = target;
    switch (entry->state) {
    case 0:
        if (!entry->object->func_000801F0()) {
            entry->state = 1;
            return;
        }
        break;
    case 1:
        entry->object->func_000800D0(6);
        entry->state = 2;
        return;
    case 2:
        if (entry->distance == 0.0f)
            entry->object->func_000800D0(0);
        else
            entry->object->func_000800D0(6);
        if (target == 4) {
            entry->state = 4;
            return;
        }
        if (target == 13) {
            entry->state = 13;
            return;
        }
        if (target == 9) {
            entry->state = 9;
            return;
        }
        break;
    case 3:
        if (!entry->object->func_000801F0()) {
            entry->state = 4;
            return;
        }
        break;
    case 4:
        entry->object->func_000800D0(0x6a);
        entry->state = 5;
        return;
    case 5:
        if (entry->unknown_2c > entry->unknown_20) {
            entry->state = 6;
            entry->timer = 10;
            return;
        }
        if (target == 1) {
            entry->object->func_000800D0(0x6c);
            entry->state = 0;
            return;
        }
        if (target == 9) {
            entry->state = 9;
            return;
        }
        if (target == 13)
            entry->state = 13;
        break;
    case 6:
        if (--entry->timer <= 0) {
            entry->object->func_000800D0(0x6b);
            entry->state = 7;
            entry->timer = 60;
            return;
        }
    case 7:
        if (target == 1) {
            entry->object->func_000800D0(0x6c);
            entry->state = 0;
            return;
        }
        if (target == 9) {
            entry->state = 9;
            return;
        }
        if (target == 13)
            entry->state = 13;
        break;
    case 12:
        if (!entry->object->func_000801F0()) {
            entry->state = 13;
            return;
        }
        break;
    case 13:
        entry->object->func_000800D0(0x18);
        entry->state = 14;
        return;
    case 14:
        if (target == 1) {
            entry->object->func_000800D0(0x1f);
            entry->state = 0;
            return;
        }
        if (target == 4) {
            entry->object->func_000800D0(0x1d);
            entry->state = 3;
            return;
        }
        if (target == 9) {
            entry->object->func_000800D0(0x1f);
            entry->state = 8;
            return;
        }
        break;
    case 8:
        if (!entry->object->func_000801F0()) {
            entry->state = 9;
            return;
        }
        break;
    case 9:
        entry->object->func_000800D0(0x7e);
        entry->state = 10;
        entry->timer = 180;
        return;
    case 10:
        if (--entry->timer <= 0) {
            entry->object->func_000800D0(0x80);
            entry->state = 11;
            return;
        }
    case 11:
        if (target == 1) {
            entry->object->func_000800D0(0x7f);
            entry->state = 0;
            return;
        }
        if (target == 4) {
            entry->state = 4;
            return;
        }
        if (target == 13)
            entry->state = 13;
        break;
    }
}
