struct Matrix_001BA950 {
    float m[4][4];
};

struct Motion_0005F060 {
    short unknown_00;
    short frames;
};

void *func_00025700(unsigned int index, int first, int second, int third);
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);
void __fastcall func_001BAAA0(float *vector);

extern float data_001EBEE4[3];

// An effect (constructor 0x15420, size 0x118).
struct Object_00015D50 {
    virtual ~Object_00015D50();

    void func_00015F90();
};

// The slot's objects: slot 5 starts a motion, slot 6 follows another object.
struct Item_00020A90 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);
    virtual void slot6(Item_00020A90 *item);

    char unknown_04[0x70];
    float unknown_74;
    char unknown_78[0xc];
    int unknown_84;
};

struct Items_00020A90 {
    Item_00020A90 *body;
    char unknown_04[4];
    Item_00020A90 *head;
    char unknown_0c[8];
    Item_00020A90 *first;
    char unknown_18[8];
    Item_00020A90 *second;
    Item_00020A90 *third;
};

// A part of the object func_00025700 finds: slot 5 draws a motion at a time.
struct Part_00020A90 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(Motion_0005F060 *motion, float time);
};

// What func_00025700 (5, ...) returns: its parts at +0 and motions at +0x18.
struct Sprite_00020A90 {
    Part_00020A90 **parts;
    char unknown_04[0x14];
    Motion_0005F060 **motions;
};

struct Info_0001FED0 {
    int unknown_00;
    int slot;
};

struct Entry_0001FED0 {
    char unknown_00[8];
    Info_0001FED0 *info;
    char unknown_0c[0x68];
    Object_00015D50 *first;
    Object_00015D50 *second;
};

struct State_0001FED0 {
    char unknown_00[0x80];
    int *active;
    char unknown_84[0x18];
    Items_00020A90 **items;
    Item_00020A90 **others;
};

// Node child with the table at 0x1C4BA8 (destructor 0x22990); 0x21320 runs the member-pointer table at 0x1EBD60
// by each entry's kind.
struct Object_00022990 {
    char unknown_00[0x48];
    Matrix_001BA950 matrix;
    char unknown_88[0x44];
    float times[4];
    State_0001FED0 *state;
    Entry_0001FED0 **entries;

    void func_00020A90(int index, unsigned int message, int first, int second);
};

// A handler of the member-pointer table at 0x1EBD60: for message 8, sets +0x74 = 2 and +0x84 = 0x102 on the slot's item
// 2 and starts its motion (first, second; or 0, 0), has items 5, 8 and 9 follow it, runs func_00015F90 of the entry's
// two effects and, when func_00025700 (5, 20) finds its object, draws the object's four parts with motions 0 to 3 at
// the times at +0xcc under the matrix at +0x48 moved to 0x1EBEE4; for 0xf and 0x10, gives 0, 0 to slot 5 of the slot's
// other item (+0xa0) when the slot is active and has one.
void Object_00022990::func_00020A90(int index, unsigned int message, int first, int second)
{
    State_0001FED0 *state = this->state;
    Entry_0001FED0 *entry = entries[index];
    Sprite_00020A90 *sprite = (Sprite_00020A90 *)func_00025700(5, 0x14, 0, 0);
    int slot = entry->info->slot;
    switch (message) {
    case 8: {
        Item_00020A90 *head = state->items[slot]->head;
        // Stored through the full path, not through head: retail loads head's vptr after this store.
        state->items[slot]->head->unknown_74 = 2.0f;
        head->unknown_84 = 0x102;
        if (first)
            head->slot5(first, second);
        else
            head->slot5(0, 0);
        state->items[slot]->first->slot6(head);
        state->items[slot]->second->slot6(head);
        state->items[slot]->third->slot6(head);
        func_001BAA50();
        entry->first->func_00015F90();
        entry->second->func_00015F90();
        func_001BA9C0();
        if (sprite) {
            func_001BA9C0();
            func_001BA8F0(&matrix);
            func_001BAAA0(data_001EBEE4);
            for (int i = 0; i < 4; i++) {
                Part_00020A90 *part = sprite->parts[i];
                Motion_0005F060 *motion = sprite->motions[i];
                part->slot5(motion, times[i]);
            }
            func_001BAA50();
        }
        break;
    }
    case 0xf:
    case 0x10:
        if (state->active[slot] && state->others[slot])
            state->others[slot]->slot5(0, 0);
        break;
    }
}
