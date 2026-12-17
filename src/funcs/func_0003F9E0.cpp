struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BADB0(Vector3 *position);
void func_001BB3D0();

struct Device_00251D6C {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual void __stdcall slot22();
    virtual void __stdcall slot23();
    virtual void __stdcall slot24();
    virtual void __stdcall slot25();
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28();
    virtual void __stdcall slot29();
    virtual void __stdcall slot30();
    virtual void __stdcall slot31();
    virtual void __stdcall slot32();
    virtual void __stdcall slot33();
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36();
    virtual void __stdcall slot37();
    virtual void __stdcall slot38();
    virtual void __stdcall slot39();
    virtual void __stdcall slot40();
    virtual void __stdcall slot41();
    virtual void __stdcall slot42();
    virtual void __stdcall slot43();
    virtual void __stdcall slot44();
    virtual void __stdcall slot45();
    virtual void __stdcall slot46();
    virtual void __stdcall slot47();
    virtual void __stdcall slot48();
    virtual void __stdcall slot49();
    virtual void __stdcall slot50();
    virtual void __stdcall slot51();
    virtual void __stdcall slot52();
    virtual void __stdcall slot53();
    virtual void __stdcall slot54();
    virtual void __stdcall slot55();
    virtual void __stdcall slot56();
    virtual void __stdcall slot57();
    virtual void __stdcall slot58();
    virtual void __stdcall slot59();
    virtual void __stdcall slot60();
    virtual void __stdcall slot61();
    virtual void __stdcall slot62();
    virtual void __stdcall slot63();
    virtual void __stdcall slot64();
    virtual void __stdcall slot65();
    virtual void __stdcall slot66();
    virtual void __stdcall slot67();
    virtual void __stdcall slot68();
    virtual void __stdcall slot69();
    virtual void __stdcall slot70();
    virtual void __stdcall slot71(int value);
};

extern Device_00251D6C *data_00251D6C;
extern int data_001FA1CC;

// Sets the render state at 0x1FA1CC when it changes.
inline void setState_0003F9E0(int value)
{
    if (data_001FA1CC != value) {
        data_001FA1CC = value;
        data_00251D6C->slot71(value);
    }
}

struct Game {
    char unknown_0000[0x87f0];
    int player;
};

extern Game *data_0022FCE0;

// One part of an effect entry (0xb8 bytes).
struct Part_0003EE90 {
    char unknown_00[0x90];
    float scale;
    char unknown_94[0x24];
};

// An effect entry: its parts (+0x94) and their count (+0x98), its key (+0x9c), three bits per part (+0xa4) and the
// ones wanted (+0xa8) and the next entry of its bucket (+0x104).
struct Entry_0003E720 {
    char unknown_00[0x94];
    Part_0003EE90 *parts;
    unsigned int count;
    int key;
    int unknown_a0;
    unsigned int slots;
    unsigned int wanted;
    char unknown_ac[0x58];
    Entry_0003E720 *next;
};

// The table at 0x2314B0: entries hashed by the low byte of their key (heads at +0x8).
struct Object_0003E750 {
    void *vtable;
    unsigned int count;
    Entry_0003E720 *buckets[0x100];

    __forceinline Entry_0003E720 *find(int key)
    {
        int index = key & 0xff;
        for (Entry_0003E720 *entry = buckets[index]; entry; entry = entry->next) {
            if (entry->key == key)
                return entry;
        }
        return 0;
    }
};

extern Object_0003E750 data_002314B0;

// A batch in the shared buffers with two tables of eleven pairs (func_00042EE0 draws it).
struct Object_00042E80 {
    unsigned int count;
    int first;
    void *ids;
    float a[11][2];
    float b[11][2];

    void func_00042EE0();
};

// A point of the owner (0xa8 bytes).
struct Point_0003F9E0 {
    char unknown_00[0x90];
    Vector3 position;
    char unknown_9c[0xc];
};

// The owner at +0x54: its position and points.
struct Owner_0003F9E0 {
    char unknown_00[0x90];
    Vector3 position;
    Point_0003F9E0 *points;
};

struct Item_0003F4E0 {
    char unknown_00[8];
    int kind;
    char unknown_0c[4];
    Vector3 position;
};

// A model drawn for each kind of item: slot 5 draws it with a motion and time.
struct Model_0003F9E0 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *motion, float time);

    char unknown_04[0x54];
    float weight;
};

// One player's record (0x3c bytes): the player, a blend and a weight per part.
struct Record_0003F9E0 {
    int unknown_00;
    int player;
    int unknown_08;
    float blend;
    int unknown_10;
    float weights[10];
};

struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();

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

// The class whose table is at 0x1CA558 (destructor 0x3F760).
struct Object_0003F760 : Node {
    char unknown_44[0x10];
    Owner_0003F9E0 *owner;
    int key;
    char unknown_5c[8];
    Model_0003F9E0 *models[6];
    void *motion;
    float time;
    char unknown_84[8];
    Item_0003F4E0 *item;
    Object_00042E80 *batch;
    Record_0003F9E0 records[4];
    unsigned int recordCount;

    __forceinline Record_0003F9E0 *record(int player)
    {
        for (unsigned int i = 0; i < recordCount; i++) {
            if (records[i].player == player)
                return &records[i];
        }
        return 0;
    }

    void func_0003F9E0(int pass);

    Owner_0003F9E0 * read_owner() const { return owner; }
};

// Pass 6: when the effect entry (key +0x58) has parts to show, fills the batch's tables from the entry's three bits
// per part and draws it at the item; then, with render state 0x1FA1CC on and when the entry is flagged (+0xa0), draws
// the model for the item's kind for the current player's record: once per part with a weight, moved toward that
// part's point by the record's blend, or once at the owner when the blend is 0 and some weight is 1.
void Object_0003F760::func_0003F9E0(int pass)
{
    if (pass == 6) {
        Entry_0003E720 *entry = data_002314B0.find(key);
        if (entry && (entry->slots != -1 || entry->wanted != -1) && batch && item) {
            for (unsigned int i = 0; i < entry->count; i++) {
                unsigned int bits = entry->slots >> (i * 3) & 7;
                if (bits == 7) {
                    batch->a[i][1] = 0.0f;
                    batch->b[i][1] = 1.75f;
                } else {
                    batch->a[i][1] = entry->parts[i].scale;
                    batch->b[i][1] = bits * 0.25f;
                }
                bits = entry->wanted >> (i * 3) & 7;
                if (bits == 7) {
                    batch->a[i][0] = 0.0f;
                    batch->b[i][0] = 1.75f;
                } else {
                    batch->a[i][0] = 1.5f;
                    batch->b[i][0] = bits * 0.25f;
                }
            }
            func_001BA9C0();
            func_001BADB0(&item->position);
            batch->func_00042EE0();
            func_001BAA50();
        }
        setState_0003F9E0(1);
        entry = data_002314B0.find(key);
        if (entry && entry->unknown_a0) {
            Record_0003F9E0 *record = this->record(data_0022FCE0->player);
            if (record) {
                Entry_0003E720 *shown = data_002314B0.find(key);
                if (shown) {
                    if (record->blend != 0.0f) {
                        for (unsigned int j = 0; j < shown->count; j++) {
                            if (record->weights[j] > 0.0f) {
                                Vector3 position;
                                position.x = (read_owner()->points[j].position.x - read_owner()->position.x) * record->blend +
                                             read_owner()->position.x;
                                position.y = (read_owner()->points[j].position.y - read_owner()->position.y) * record->blend +
                                             read_owner()->position.y;
                                position.z = (read_owner()->points[j].position.z - read_owner()->position.z) * record->blend +
                                             read_owner()->position.z;
                                func_001BA9C0();
                                func_001BAAA0(&position.x);
                                func_001BB3D0();
                                models[item->kind]->weight = record->weights[j];
                                models[item->kind]->slot5(motion, time);
                                func_001BAA50();
                            }
                        }
                    } else {
                        unsigned int full = 0;
                        for (unsigned int j = 0; j < shown->count; j++) {
                            if (*(int *)&record->weights[j] == 0x3f800000)
                                full++;
                        }
                        if (full > 0) {
                            func_001BA9C0();
                            func_001BAAA0(&owner->position.x);
                            func_001BB3D0();
                            models[item->kind]->slot5(motion, time);
                            func_001BAA50();
                        }
                    }
                }
            }
        }
        setState_0003F9E0(0);
    }
}
