/* sym: ??0Object_00012170@@QAE@PAUNode@@HI@Z = 0x00012170 */
/* sym: ??1Object_00050850@@UAE@XZ = 0x00050850 */
/* sym: ?func_00011C90@Object_00050850@@UAEXXZ = 0x00050860 */
/* sym: ?func_00011C80@Object_00050850@@UAEXH@Z = 0x00050A30 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void func_000127C0(int index, unsigned int value);
    int func_000127E0(int index);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Node {
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C90_5();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C90_7();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C90_9();
    virtual void func_00011C80_4(int argument);

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    int sortKey;
    char unknown_18[0xc];
    Node *parent;
    Node *child;
    Node *previous;
    Node *next;
    char unknown_34[0x10];
};

struct Object_00012170 : Node {
    Object_00012170(Node *owner, int id, unsigned int flags);

    char unknown_44[0x50];
    int unknown_94;
};

struct Object_00050850 : Object_00012170 {
    Object_00050850(Node *owner, int id, unsigned int flags)
        : Object_00012170(owner, id, flags)
    {
        time = 0.0f;
        found = 0;
    }
    virtual ~Object_00050850();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);

    int found;
    float time;
};

struct Member_00055A80 : Node {
    char unknown_044[0x890];
    int holder;
};

struct Object_000A1C50 {
    void func_000A2000();
};

struct Record_00055A80 {
    int unknown_00;
    int unknown_04;
    int unknown_08;
    int values[6];
    char unknown_24[0x8];
    int unknown_2c;
    int unknown_30;
};

struct Holder_00055A80 {
    char unknown_000[0x544];
    Record_00055A80 records[32];
};

struct Entry_00055A80 {
    unsigned int mode;
    int unknown_04;
    int values[6];
    Vector3 point;
};

struct Object_0004FC40 : Node {
    char unknown_044[0x4];
    Entry_00055A80 *entries;
    char unknown_04c[0xc];
    Record_00055A80 records[32];
    Vector3 points[32];
    char unknown_858[0x34];
    int *ids;
    unsigned int count;
    int *slots;

    void func_00055A80(int value);
};

static __forceinline unsigned int findPicked(int *ids, unsigned int count, int current)
{
    for (unsigned int i = 0; i < count; i++) {
        if (ids[i] == current) {
            return i;
        }
    }
    return 0;
}
// Switches the active member in Object_0004FC40 to the slot matching global 0x1ac: copies record/point data
// from entry `value`, notifies the player, removes all other members, and spawns an Object_00050850 child.
void Object_0004FC40::func_00055A80(int value)
{
    int current = data_0022FCE0->func_000127E0(0x1ac);
    unsigned int picked = findPicked(ids, count, current);
    for (unsigned int j = 0; j < count; j++) {
        if (slots[j] < 0) {
            continue;
        }
        Member_00055A80 *member = (Member_00055A80 *)data_0022FCE0->func_000128C0(slots[j] + 0xc);
        if (!member) {
            continue;
        }
        if (j == picked) {
            int slot = slots[j];
            Holder_00055A80 *source = (Holder_00055A80 *)data_0022FCE0->func_000128C0(0xb);
            Record_00055A80 *dest = &records[slot];
            *dest = source->records[slot];
            dest->unknown_00 = 10;
            dest->unknown_04 = 0;
            dest->unknown_08 = 0;
            Entry_00055A80 *entry = &entries[value];
            Vector3 *point = 0;
            switch (entry->mode) {
            case 0:
            case 2:
                dest->values[0] = entry->values[0];
                dest->values[1] = entry->values[1];
                dest->values[2] = entry->values[2];
                dest->values[3] = entry->values[3];
                dest->values[4] = entry->values[4];
                dest->values[5] = entry->values[5];
                break;
            }
            switch (entry->mode) {
            case 1:
            case 2:
                points[slot] = entry->point;
                point = &points[slot];
                break;
            }
            dest->unknown_2c = 0;
            dest->unknown_30 = 0;
            data_0022FCE0->func_000127C0(slot + 0x6d, (int)dest);
            data_0022FCE0->func_000127C0(slot + 0x8d, (int)point);
            Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(member->holder);
            if (player) {
                player->func_000A2000();
            }
        } else {
            member->func_00011BE0(member);
            member->func_00011C20(member->child);
        }
    }
    new Object_00050850(this, -1, 1);
}
