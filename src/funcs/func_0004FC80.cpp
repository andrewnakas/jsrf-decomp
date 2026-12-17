struct Game {
    int func_00012910(int id);
    int func_000127E0(int index);
    void func_000127C0(int index, unsigned int value);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Vector3 {
    float x;
    float y;
    float z;
};

// A record of object 0xb's table at +0x544 (0x34 bytes).
struct Record_000556D0 {
    int kind;
    int unknown_04;
    int unknown_08;
    Vector3 first;
    Vector3 second;
    int unknown_24;
    int size;
    int offset;
    int unknown_30;
};

// Object 0xb.
struct Object_000556D0 {
    char unknown_000[0x544];
    Record_000556D0 records[0x20];
};

// An entry of the table at +0x44 (0x20 bytes): its id and the place it starts from.
struct Entry_0004FC80 {
    int id;
    char unknown_04[0xc];
    int place;
    char unknown_14[0xc];
};

struct Table_0004FC80 {
    Entry_0004FC80 *entries;
};

// A place (0x2c bytes): its kind, two vectors and a direction.
struct Place_0004FC80 {
    unsigned int kind;
    int unknown_04;
    Vector3 first;
    Vector3 second;
    Vector3 direction;
};

// Object 0x12ac (destructor 0x4FBC0).
struct Object_0004FC40 {
    char unknown_000[0x44];
    Table_0004FC80 *table;
    Place_0004FC80 *places;
    int values[3];
    Record_000556D0 records[0x20];
    Vector3 directions[0x20];
    char unknown_858[0x34];
    int *ids;
    char unknown_890[0xc];
    int *kinds;

    int func_0004FC80(unsigned int index);
};

// Called by func_00055820: finds the first slot from 4 to 0x1f whose object (0xc + slot) exists and whose game value
// 0x6d + slot is 0 (returns 0 when there is none), then fills that slot's record from object 0xb's from the entry of
// ids[index] (its place's vectors and direction, the value of kinds[index]) and stores it back, and sets the game
// values 0x2d / 0x6d / 0x8d / 0xad / 0xed / 0x10d / 0xcd + slot (the entry's id, the record, the direction, -1, -1,
// 0, 1). Returns the slot.
int Object_0004FC40::func_0004FC80(unsigned int index)
{
    for (int slot = 4; slot < 0x20; slot++) {
        if (data_0022FCE0->func_00012910(slot + 0xc) && !data_0022FCE0->func_000127E0(slot + 0x6d)) {
            int id = ids[index];
            data_0022FCE0->func_000127C0(slot + 0x2d, table->entries[id].id);
            Object_000556D0 *object = (Object_000556D0 *)data_0022FCE0->func_000128C0(0xb);
            Record_000556D0 *record = &records[slot];
            *record = object->records[slot];
            int place = table->entries[id].place;
            Vector3 *direction = 0;
            record->kind = 4;
            record->unknown_04 = 0;
            record->unknown_08 = 0;
            if (place >= 0) {
                Place_0004FC80 *p = &places[place];
                switch (p->kind) {
                case 0:
                case 2:
                    record->first.x = p->first.x;
                    record->first.y = p->first.y;
                    record->first.z = p->first.z;
                    record->second.x = p->second.x;
                    record->second.y = p->second.y;
                    record->second.z = p->second.z;
                    break;
                }
                if (p->kind > 0 && p->kind <= 2) {
                    direction = &directions[slot];
                    *direction = p->direction;
                }
            }
            int value = values[kinds[index]];
            record->unknown_24 = 0;
            record->offset = 0;
            record->unknown_30 = value;
            object->records[slot] = *record;
            data_0022FCE0->func_000127C0(slot + 0x6d, (int)record);
            data_0022FCE0->func_000127C0(slot + 0x8d, (int)direction);
            data_0022FCE0->func_000127C0(slot + 0xad, -1);
            data_0022FCE0->func_000127C0(slot + 0xed, -1);
            data_0022FCE0->func_000127C0(slot + 0x10d, 0);
            data_0022FCE0->func_000127C0(slot + 0xcd, 1);
            return slot;
        }
    }
    return 0;
}
