/* fuzzy: 89.1 */
/* sym: ??0Object_0004FC40@@QAE@PAUNode@@HIPAUList_00058240@@HHHH@Z = 0x00058240 */
/* sym: ??0Object_00050170@@QAE@PAUNode@@HI@Z = 0x00055CA0 */
/* sym: ??0Object_00050320@@QAE@PAUNode@@HI@Z = 0x00050270 */
struct Vector3 {
    float x;
    float y;
    float z;
};

// Ids of the nodes made for one list.
struct Ids_000585E0 {
    int *ids;
    unsigned int count;
};

struct Game {
    void func_000127C0(int index, unsigned int value);
    int func_000127E0(int index);
    void *func_000128C0(int id);
    int func_00012910(int index);
};

extern Game *data_0022FCE0;

struct Object_00039BE0 {
    void func_00039CB0(unsigned int value);
    void func_00039CF0(unsigned int value);
    int func_0003A510();
    void func_0003A520(unsigned int value);
    void func_0003A890(unsigned int value);
    void func_00039E10(unsigned int key);
    int func_00039E40(unsigned int key);
    void func_00039F40();
    void func_00039F60();
    void func_0003A400(unsigned int first, unsigned int id, int second, int third);
    void func_0003A750(int kind);
    void func_0003A7B0(int kind, int value);
    int func_00039D10(unsigned int value);
    int func_00039D40(int *values, unsigned int count);
    void func_00039D80(int *values, unsigned int count);
};

extern Object_00039BE0 data_001EFFB0;

struct Object_0004D8C0 {
    void func_0004D900(int channel, int argument);
};

extern Object_0004D8C0 data_001FA05C;

int func_00025680();
int func_000256A0(unsigned int channel, int argument);

void *__cdecl operator new(unsigned int size);

struct Node {
    Node(Node *owner, int id, unsigned int flags);
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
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

// The six values a place takes from its spot.
struct Area_000585E0 {
    int values[6];
};

// One of the 0x34-byte places at +0x2b8 (a copy of the one in object 0xb at +0x544).
struct Place_000585E0 {
    int kind;
    int unknown_04;
    int unknown_08;
    Area_000585E0 area;
    int unknown_24;
    int unknown_28;
    int unknown_2c;
    void *finish;
};

struct Places_000585E0 {
    char unknown_000[0x544];
    Place_000585E0 places[1];
};

// A spot of the stage (0x2c bytes): kinds 0 and 2 carry an area, kinds 1 and 2 a position.
struct Spot_000585E0 {
    unsigned int kind;
    int unknown_04;
    Area_000585E0 area;
    Vector3 position;
};

struct Item_00065730;

struct Quad_0001DE00 {
    char unknown_00[0x30];
};

struct Mesh_00066D80;
struct Source_00066BB0;
struct Item_00066CB0;

struct Object_00065730 {
    Item_00065730 *func_000656D0(const Quad_0001DE00 *quad);
    void func_00065730(Item_00065730 *item);
    Mesh_00066D80 *func_00066BB0(Source_00066BB0 *source, int argument);
    void func_00066CB0(Item_00066CB0 *item);
};

extern Object_00065730 data_001FB804;

struct Info_00043C00 {
    char unknown_0[0x8];
};

int func_00044740(Node *owner, Info_00043C00 *info);

struct Info_000B9E70 {
    char unknown_00[0x30];
};

struct Shapes_000585E0 {
    Info_000B9E70 *items;
    unsigned int count;
};

// What func_000BB440 takes: a list of 0x30-byte items and its count.
struct Pairs_000585E0 {
    Info_000B9E70 *items;
    unsigned int count;
};

struct Data_000C2700;

struct Link_000585E0 {
    Data_000C2700 *data;
    int unknown_4;
};

// Object 0xeb (its two makers as their units name them).
struct Object_000BAC20 {
    int func_000BAC30(Info_000B9E70 *info, int flags, int first, int second);
};

struct Object_000BB440 {
    int func_000BB440(Info_000B9E70 *infos, unsigned int count);
};

void __cdecl operator delete(void *memory) throw();

// A light of the stage (0xcc bytes).
struct Source_00039920 {
    char unknown_00[0xcc];
};

struct Item_000399C0;
struct Item_00066A00;
struct Item_0001DCA0;
struct Source_00066990;
struct Source_0001DC20;

// The lists at 0x1EFC74, 0x1FB8CC and 0x1EBAA8.
struct Object_00039A10 {
    Item_000399C0 *func_00039920(const Source_00039920 *source);
    void func_000399C0(Item_000399C0 *item);
    Item_00066A00 *func_00066990(const Source_00066990 *source);
    void func_00066A00(Item_00066A00 *item);
    Item_0001DCA0 *func_0001DC20(const Source_0001DC20 *source);
    void func_0001DCA0(Item_0001DCA0 *item);
};

extern Object_00039A10 data_001EFC74;

struct Thing_000585E0 {
    char unknown_000[0x170];
};

struct Finish_000585E0 {
    char unknown_00[0x10];
};

// A follow-up of an event (0x20 bytes).
struct Follow_000585E0 {
    int key;
    int kind;
    int index;
    int finish;
    int spot;
    int argument;
    char unknown_18[0x8];
};

struct List_00058240 {
    Follow_000585E0 *items;
    unsigned int count;
};

struct Data08_000585E0 {
    int values[2];
};

// The 0x14-byte spawn description func_000C0B30 reads (its unit names the fields).
struct Desc_000C0B30 {
    int values[5];
};

struct Data10_000585E0 {
    int values[4];
};

struct Data30_000585E0 {
    int values[3];
    int key;
    int unknown_10[8];
};

struct Data60_000585E0 {
    int values[24];
};

struct DataA0_000585E0 {
    int values[40];
};

// A list of 12-byte items whose second word is a flag id.
struct Flag_000585E0 {
    int unknown_0;
    int id;
    int unknown_8;
};

struct Group_000585E0 {
    Flag_000585E0 *items;
    unsigned int count;
};

struct Entry_00014ED0;

struct Object_00015130 {
    Entry_00014ED0 *func_00014ED0(int value);
    void func_00014F20(Entry_00014ED0 *entry);
};

extern Object_00015130 data_001EB994;

struct Mesh_00024AE0;
struct Shape_00024970;
struct Item_00024A70;
struct Item_0001DEA0;

// The lists at 0x1EC050 and 0x1EBABC.
struct Object_0001DEF0 {
    Mesh_00024AE0 *func_00024970(Shape_00024970 *shape);
    void func_00024A70(Item_00024A70 *item);
    Item_0001DEA0 *func_0001DE00(const Quad_0001DE00 *quad);
    void func_0001DEA0(Item_0001DEA0 *item);
};

extern Object_0001DEF0 data_001EC050;

extern Object_00039A10 data_001FB8CC;

extern Object_00039A10 data_001EBAA8;

extern Object_00065730 data_001FB8E8;

extern Object_0001DEF0 data_001EBABC;

struct Object_00014A80 {
    void func_00014A40(const Vector3 *position);
};

// func_000149B0's unit names the object at 0x1EB938 after it.
struct Object_000149B0 {
    void func_000149B0();
};

extern Object_00014A80 data_001EB938;

struct Info_00044250;
struct Info_00043710;
struct Info_0003B940;
struct Info_00040330;

int func_000447C0(Node *owner, Info_00044250 *info);
int func_00043B80(Node *owner, Info_00043710 *info);
void func_0003BDD0(Node *owner, Info_0003B940 *info);
void func_0003BE60();
int func_000404C0(Node *owner, int first, int second, Info_00040330 *info);
void func_0003EDF0(int id, int mode);
void func_00042C40(Node *owner, void *data);

// Object 0x12b1 (under the names its units give it).
struct Object_000C0A20 {
    int func_000C0B30(Node *parent, Desc_000C0B30 *desc, int flag);
};

struct Object_000C05A0 {
    void func_000C05A0(void *flag);
};

struct Object_000C0650 {
    void func_000C05C0(int id);
    void func_000C0650(int id);
};

struct Object_000C0700 {
    int func_000C0700(Node *owner, Data_000C2700 *data);
};

struct Level_000585E0 {
    char unknown_000[0x1c];
    int unknown_1c;
    char unknown_020[0x1c];
    Spot_000585E0 *spots;
    char unknown_040[0x4];
    Group_000585E0 *groups;
    char unknown_048[0x4];
    Desc_000C0B30 *data4c;
    char unknown_050[0x4];
    Flag_000585E0 *data54;
    char unknown_058[0x4];
    Ids_000585E0 *data5c;
    unsigned int data5cCount;
    Quad_0001DE00 *quads;
    char unknown_068[0xc];
    Data60_000585E0 *data74;
    char unknown_078[0x4];
    Data08_000585E0 *data7c;
    char unknown_080[0x4];
    Info_00043C00 *infos;
    char unknown_088[0x4];
    Pairs_000585E0 *pairs;
    char unknown_090[0x4];
    Shapes_000585E0 *shapes;
    char unknown_098[0x4];
    Link_000585E0 *links;
    char unknown_0a0[0x4];
    Thing_000585E0 *things;
    char unknown_0a8[0x4];
    Data30_000585E0 *dataAC;
    char unknown_0b0[0x4];
    Data08_000585E0 *dataB4;
    char unknown_0b8[0xc];
    DataA0_000585E0 *dataC4;
    char unknown_0c8[0x4];
    Data08_000585E0 *dataCC;
    char unknown_0d0[0x4];
    Source_00039920 *lights;
    char unknown_0d8[0x4];
    Finish_000585E0 *finishes;
    char unknown_0e0[0x4];
    Place_000585E0 **presets;
    char unknown_0e8[0xc];
    Data30_000585E0 *dataF4;
    char unknown_0f8[0xc];
    Data08_000585E0 *data104;
    char unknown_108[0x4];
    Data10_000585E0 *data10C;
    char unknown_110[0x4];
    Data10_000585E0 *data114;
    char unknown_118[0x4];
    List_00058240 *follows;
};

// One script event (0x54 bytes): the condition flags, the flags to set, the kind and its arguments.
struct Entry_0005BA00 {
    int *conditions;
    unsigned int conditionCount;
    int *values;
    unsigned int count;
    int kind;
    int a;
    int b;
    int c;
    int d;
    unsigned int e;
    // Two 16-bit values in one word: retail reads the word and masks the low half (`and eax, 0xffff`), shifts
    // for the high half (`movzx [+0x2a]`), and some kinds pass the whole word.
    unsigned int halves;
    int unknown_2c;
    int f30;
    int f34;
    int f38;
    unsigned int f3c;
    unsigned int f40;
    int f44;
    int f48;
    char unknown_4c[0x8];
};

// A sound channel started by kinds 0xbe-0xc3 (0x1c bytes).
struct Channel_000585E0 {
    int active;
    int unknown_04;
    int unknown_08;
    int unknown_0c;
    Entry_0005BA00 *entry;
    int unknown_14;
    int unknown_18;
};

struct Object_0004ABA0;
struct Setup_0004CA20;
struct Command_000585E0;

// func_0004C8E0-func_0004C940's units name the object (this one) after this function.
struct Object_000585E0 {
    void func_0004C8E0(Command_000585E0 *command);
    void func_0004C900(Command_000585E0 *command);
    void func_0004C920(Command_000585E0 *command);
    void func_0004C940(Command_000585E0 *command);
};

// Objects 0xc-0xf: the player's id at +0x8d4.
struct Owner_000585E0 {
    char unknown_000[0x8d4];
    int player;
};

struct Object_000A1C50 {
    char unknown_000[0xfbc];
    int unknown_fbc;

    void func_0007FDA0();
    void func_0007FE70(int first, int second, int third);
};

struct Mode_000585E0 {
    char unknown_000[0x8b4];
    int mode;
};

unsigned int func_0014C2B0();
void func_000FEA80(int kind, int first, int second, int third, int fourth);
void func_00117140(int id);
void func_00117350(int id, int flag);
void func_00107260(void *arguments);
void func_00107320(int *arguments);

struct Object_00043700 {
    int func_00043700();
};

extern Object_00043700 data_001FC724;
void func_000FE4E0(int kind, int value, int extra);

struct Desc_0006C540;

int func_0006CD00(Node *owner, Desc_0006C540 *desc, int index, int argument);

struct Object_0004FC40 : Node {
    Object_0004FC40(Node *owner, int id, unsigned int flags, List_00058240 *list, int spots, int first, int second,
                    int third);
    char unknown_0044[0x85c];
};

struct Object_00050170 : Node {
    Object_00050170(Node *owner, int id, unsigned int flags);
    char unknown_0044[0x64];
};

struct Object_00050320 : Node {
    Object_00050320(Node *owner, int id, unsigned int flags);
    char unknown_0044[0x60];
};

struct Object_0004ABA0 : Node {
    char unknown_0044[0x14];
    int unknown_58;
    char unknown_005c[0x1c];
    Item_00065730 **sounds;
    Item_00066A00 **handles7c;
    Item_0001DCA0 **handles80;
    Mesh_00066D80 **handles84;
    Item_000399C0 **lights;
    Mesh_00024AE0 **handles8c;
    Item_0001DEA0 **handles90;
    Entry_00014ED0 **handles94;
    Vector3 positions[32];
    Ids_000585E0 *ids218;
    Ids_000585E0 *pairIds;
    Ids_000585E0 *shapeIds;
    int *nodes;
    int *nodes228;
    int *nodes22c;
    int *links;
    int *nodes234;
    int loading;
    int loadIndex;
    char unknown_0240[0x8];
    Channel_000585E0 channels[3];
    char unknown_029c[0x1c];
    Place_000585E0 places[32];
    char unknown_0938[0x6a8];
    int unknown_fe0;
    Entry_0005BA00 *unknown_fe4;
    char unknown_0fe8[0x58];
    Level_000585E0 *level;
    int *handles;
    unsigned int timer;
    int unknown_104c;

    void func_0004C2A0(int id);
    void func_0004CA20(Setup_0004CA20 *setup);
    int func_0004D790(int kind, unsigned int mask);
    void func_000540B0(int id, int zero, int first, int second, int third);
    void func_000585E0(Entry_0005BA00 *entries, unsigned int index);

    // Takes the area and the position of spot `spot` (if any) into `place`; returns the position it stored. The six
    // area words are copied one by one (retail has six moves, a struct copy would be `rep movsd`).
    __forceinline Vector3 *placeAt(Place_000585E0 *place, unsigned int slot, int spot)
    {
        Vector3 *position = 0;
        if (spot >= 0) {
            Spot_000585E0 *from = &level->spots[spot];
            switch (from->kind) {
            case 0:
            case 2:
                place->area.values[0] = from->area.values[0];
                place->area.values[1] = from->area.values[1];
                place->area.values[2] = from->area.values[2];
                place->area.values[3] = from->area.values[3];
                place->area.values[4] = from->area.values[4];
                place->area.values[5] = from->area.values[5];
                break;
            }
            if (from->kind > 0 && from->kind <= 2) {
                position = &positions[slot];
                *position = from->position;
            }
        }
        return position;
    }
    __forceinline void placeInto(Place_000585E0 *place, unsigned int slot, int spot, Vector3 *&position)
    {
        if (spot >= 0) {
            Spot_000585E0 *from = &level->spots[spot];
            switch (from->kind) {
            case 0:
            case 2:
                place->area.values[0] = from->area.values[0];
                place->area.values[1] = from->area.values[1];
                place->area.values[2] = from->area.values[2];
                place->area.values[3] = from->area.values[3];
                place->area.values[4] = from->area.values[4];
                place->area.values[5] = from->area.values[5];
                break;
            }
            if (from->kind > 0 && from->kind <= 2) {
                position = &positions[slot];
                *position = from->position;
            }
        }
    }
};

// Runs script event `index` of `entries` once its conditions hold. Kinds 0x2c-0x39 also start a load when none runs
// (remembered at +0x238/+0x23c for func_0005B570); the main switch handles kinds 0x3a-0xd7, and every handled kind
// but a few sets the event's flags at the end.
// Not matching: retail keeps a separate func_0004D900 / func_00039D80 tail per case where ours shares one, tests
// `kind` with sub/dec chains and has a 4 byte smaller frame (it keeps locals in the dead `entries`/`index` slots).
void Object_0004ABA0::func_000585E0(Entry_0005BA00 *entries, unsigned int index)
{
    if (!data_001EFFB0.func_00039D40(entries[index].conditions, entries[index].conditionCount)) {
        return;
    }
    if (!loading) {
        switch (entries[index].kind) {
        case 0x2c:
            if (!func_00025680() && func_000256A0(1, 0)) {
                loading = 1;
                loadIndex = index;
            }
            break;
        case 0x2d:
            if (!func_00025680() && func_000256A0(2, entries[index].a)) {
                loading = 1;
                loadIndex = index;
            }
            break;
        case 0x2e:
            if (!func_00025680() && func_000256A0(5, entries[index].a)) {
                loading = 1;
                loadIndex = index;
            }
            break;
        case 0x2f:
            if (!func_00025680() && func_000256A0(6, entries[index].a)) {
                loading = 1;
                loadIndex = index;
            }
            break;
        case 0x30:
            if (!func_00025680() && func_000256A0(7, entries[index].a)) {
                loading = 1;
                loadIndex = index;
            }
            break;
        case 0x31:
            if (!func_00025680() && func_000256A0(8, entries[index].a)) {
                loading = 1;
                loadIndex = index;
            }
            break;
        case 0x32:
            if (!func_00025680() && func_000256A0(9, entries[index].a)) {
                loading = 1;
                loadIndex = index;
            }
            break;
        case 0x33:
            if (!func_00025680() && func_000256A0(10, entries[index].a)) {
                loading = 1;
                loadIndex = index;
            }
            break;
        case 0x34:
            if (!func_00025680() && func_000256A0(11, entries[index].a)) {
                loading = 1;
                loadIndex = index;
            }
            break;
        case 0x35:
            if (!func_00025680() && func_000256A0(12, entries[index].a)) {
                loading = 1;
                loadIndex = index;
            }
            break;
        case 0x36:
            if (!func_00025680() && func_000256A0(13, entries[index].a)) {
                loading = 1;
                loadIndex = index;
            }
            break;
        case 0x37:
            if (!func_00025680() && func_000256A0(14, entries[index].a)) {
                loading = 1;
                loadIndex = index;
            }
            break;
        case 0x38:
            if (!func_00025680() && func_000256A0(15, entries[index].a)) {
                loading = 1;
                loadIndex = index;
            }
            break;
        case 0x39:
            if (!func_00025680() && func_000256A0(16, 0)) {
                loading = 1;
                loadIndex = index;
            }
            break;
        }
    }
    switch (entries[index].kind) {
    case 0x3a:
        data_001FA05C.func_0004D900(1, 0);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x3b:
        data_001FA05C.func_0004D900(2, entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x3c:
        data_001FA05C.func_0004D900(5, entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x3d:
        data_001FA05C.func_0004D900(6, entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x3e:
        data_001FA05C.func_0004D900(7, entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x3f:
        data_001FA05C.func_0004D900(8, entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x40:
        data_001FA05C.func_0004D900(9, entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x41:
        data_001FA05C.func_0004D900(10, entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x42:
        data_001FA05C.func_0004D900(11, entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x43:
        data_001FA05C.func_0004D900(12, entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x44:
        data_001FA05C.func_0004D900(13, entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x45:
        data_001FA05C.func_0004D900(14, entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x46:
        data_001FA05C.func_0004D900(15, entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x47:
        data_001FA05C.func_0004D900(16, 0);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x48: {
        int mode = data_0022FCE0->func_000127E0(0xb);
        unsigned int slot = entries[index].a;
        Place_000585E0 *object = (Place_000585E0 *)data_0022FCE0->func_000127E0(slot + 0x14d);
        Places_000585E0 *all = (Places_000585E0 *)data_0022FCE0->func_000128C0(0xb);
        Place_000585E0 *place = &places[slot];
        *place = all->places[slot];
        int key = data_0022FCE0->func_000127E0(slot + 0xd);
        if (key == -1) {
            return;
        }
        switch (mode) {
        case 1:
            data_0022FCE0->func_000127E0(slot + 0x4d);
            place->unknown_04 = 0;
            if (object) {
                place = object;
                data_0022FCE0->func_000127C0(slot + 0x2d, key);
                data_0022FCE0->func_000127C0(slot + 0x6d, (int)object);
                data_0022FCE0->func_000127C0(slot + 0x8d, 0);
                data_0022FCE0->func_000127C0(slot + 0xad, -1);
                data_0022FCE0->func_000127C0(slot + 0xcd, entries[index].halves >> 16);
                data_0022FCE0->func_000127C0(slot + 0x10d, entries[index].d);
            }
            break;
        case 0:
        case 2:
        case 3: {
            int spot = data_0022FCE0->func_000127E0(slot + 0x4d);
            Vector3 *position = 0;
            place->unknown_04 = 0;
            if (object) {
                object->finish = 0;
                place = object;
                data_0022FCE0->func_000127C0(slot + 0x6d, (int)object);
                data_0022FCE0->func_000127C0(slot + 0x8d, 0);
                if (object->kind == 2) {
                    if (level->unknown_1c) {
                        data_0022FCE0->func_000127C0(slot + 0xad, entries[index].b);
                    } else if (entries[index].b < 0) {
                        data_0022FCE0->func_000127C0(slot + 0xad, entries[index].b);
                    } else {
                        data_0022FCE0->func_000127C0(slot + 0xad, entries[index].b + 4);
                    }
                } else {
                    data_0022FCE0->func_000127C0(slot + 0xad, -1);
                }
                data_0022FCE0->func_000127C0(slot + 0x2d, key);
                data_0022FCE0->func_000127C0(slot + 0x10d, entries[index].d);
                data_0022FCE0->func_000127C0(slot + 0xcd, entries[index].halves >> 16);
            } else {
                place->kind = 0;
                place->unknown_08 = 0;
                placeInto(place, slot, spot, position);
                place->unknown_24 = 0;
                place->unknown_2c = 0;
                place->finish = 0;
                data_0022FCE0->func_000127C0(slot + 0x6d, (int)place);
                data_0022FCE0->func_000127C0(slot + 0x8d, (int)position);
                if (level->unknown_1c) {
                    data_0022FCE0->func_000127C0(slot + 0xad, entries[index].b);
                } else if (entries[index].b < 0) {
                    data_0022FCE0->func_000127C0(slot + 0xad, entries[index].b);
                } else {
                    data_0022FCE0->func_000127C0(slot + 0xad, entries[index].b + 4);
                }
                data_0022FCE0->func_000127C0(slot + 0x2d, key);
                data_0022FCE0->func_000127C0(slot + 0xed, entries[index].c - 1);
                data_0022FCE0->func_000127C0(slot + 0x10d, entries[index].d);
                data_0022FCE0->func_000127C0(slot + 0x12d, entries[index].halves & 0xffff);
                data_0022FCE0->func_000127C0(slot + 0xcd, entries[index].halves >> 16);
            }
            break;
        }
        }
        all->places[slot] = *place;
        if (entries[index].e > 0) {
            List_00058240 *follows = &level->follows[entries[index].e - 1];
            for (unsigned int i = 0; i < follows->count; i++) {
                Follow_000585E0 *follow = &follows->items[i];
                if (!data_001EFFB0.func_00039D10(follow->key)) {
                    continue;
                }
                if (data_0022FCE0->func_000127E0(0xd) == follow->key) {
                    continue;
                }
                switch (follow->kind) {
                case 0:
                    if (handles[follow->index] > 0) {
                        Node *node = (Node *)data_0022FCE0->func_000128C0(handles[follow->index]);
                        if (node) {
                            node->func_00011BE0(node);
                            node->func_00011C20(node->child);
                        }
                        handles[follow->index] = 0;
                    }
                    handles[follow->index] =
                        func_0006CD00(this, (Desc_0006C540 *)&level->things[follow->index], follow->index, follow->argument);
                    break;
                case 1:
                    for (slot = 4; slot < 0x20; slot++) {
                        if (data_0022FCE0->func_00012910(slot + 0xc) && !data_0022FCE0->func_000127E0(slot + 0x6d)) {
                            data_0022FCE0->func_000127C0(slot + 0x2d, follow->key);
                            Places_000585E0 *all = (Places_000585E0 *)data_0022FCE0->func_000128C0(0xb);
                            Place_000585E0 *to = &places[slot];
                            *to = all->places[slot];
                            int spot = follow->spot;
                            Vector3 *position = 0;
                            to->kind = 4;
                            to->unknown_04 = 0;
                            to->unknown_08 = 0;
                            placeInto(to, slot, spot, position);
                            to->unknown_24 = 0;
                            to->unknown_2c = 0;
                            to->finish = &level->finishes[follow->finish];
                            all->places[slot] = *to;
                            data_0022FCE0->func_000127C0(slot + 0x6d, (int)to);
                            data_0022FCE0->func_000127C0(slot + 0x8d, (int)position);
                            data_0022FCE0->func_000127C0(slot + 0xad, -1);
                            data_0022FCE0->func_000127C0(slot + 0xcd, 1);
                            data_0022FCE0->func_000127C0(slot + 0x10d, 0);
                            break;
                        }
                    }
                    break;
                }
            }
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0x4f: {
        unsigned int slot = entries[index].a;
        data_0022FCE0->func_000127C0(slot + 0x2d, entries[index].b);
        Places_000585E0 *all = (Places_000585E0 *)data_0022FCE0->func_000128C0(0xb);
        Place_000585E0 *place = &places[slot];
        *place = all->places[slot];
        place->kind = 0;
        place->unknown_04 = 0;
        place->unknown_08 = 0;
        Vector3 *position = placeAt(place, slot, entries[index].c);
        place->unknown_24 = 0;
        place->unknown_2c = 0;
        place->finish = 0;
        all->places[slot] = *place;
        data_0022FCE0->func_000127C0(slot + 0x6d, (int)place);
        data_0022FCE0->func_000127C0(slot + 0x8d, (int)position);
        if (level->unknown_1c) {
            data_0022FCE0->func_000127C0(slot + 0xad, entries[index].d);
        } else if (entries[index].d < 0) {
            data_0022FCE0->func_000127C0(slot + 0xad, entries[index].d);
        } else {
            data_0022FCE0->func_000127C0(slot + 0xad, entries[index].d + 4);
        }
        data_0022FCE0->func_000127C0(slot + 0xed, entries[index].e - 1);
        data_0022FCE0->func_000127C0(slot + 0x10d, entries[index].halves & 0xffff);
        data_0022FCE0->func_000127C0(slot + 0x12d, 0);
        data_0022FCE0->func_000127C0(slot + 0xcd, entries[index].halves >> 16);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0x49: {
        unsigned int slot = entries[index].a;
        data_0022FCE0->func_000127C0(slot + 0x2d, entries[index].b);
        Places_000585E0 *all = (Places_000585E0 *)data_0022FCE0->func_000128C0(0xb);
        Place_000585E0 *place = &places[slot];
        *place = all->places[slot];
        place->kind = 0;
        place->unknown_04 = 0;
        place->unknown_08 = 0;
        Vector3 *position = placeAt(place, slot, entries[index].c);
        place->unknown_24 = 0;
        place->unknown_2c = 0;
        place->finish = 0;
        all->places[slot] = *place;
        data_0022FCE0->func_000127C0(slot + 0x6d, (int)place);
        data_0022FCE0->func_000127C0(slot + 0x8d, (int)position);
        data_0022FCE0->func_000127C0(slot + 0xad, -1);
        data_0022FCE0->func_000127C0(slot + 0x10d, entries[index].d);
        data_0022FCE0->func_000127C0(slot + 0x12d, entries[index].e);
        data_0022FCE0->func_000127C0(slot + 0xcd, entries[index].halves);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0x5a: {
        unsigned int slot = entries[index].a;
        int key = data_0022FCE0->func_000127E0(slot + 0xd);
        if (key == -1) {
            data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
            break;
        }
        data_0022FCE0->func_000127C0(slot + 0x2d, key);
        Places_000585E0 *all = (Places_000585E0 *)data_0022FCE0->func_000128C0(0xb);
        Place_000585E0 *place = &places[slot];
        *place = all->places[slot];
        place->kind = 0;
        place->unknown_04 = 0;
        place->unknown_08 = 0;
        Vector3 *position = placeAt(place, slot, entries[index].b);
        place->unknown_24 = 0;
        place->unknown_2c = 0;
        place->finish = 0;
        all->places[slot] = *place;
        data_0022FCE0->func_000127C0(slot + 0x6d, (int)place);
        data_0022FCE0->func_000127C0(slot + 0x8d, (int)position);
        data_0022FCE0->func_000127C0(slot + 0xad, -1);
        data_0022FCE0->func_000127C0(slot + 0xed, -1);
        data_0022FCE0->func_000127C0(slot + 0x10d, entries[index].c);
        data_0022FCE0->func_000127C0(slot + 0x12d, entries[index].d);
        data_0022FCE0->func_000127C0(slot + 0xcd, entries[index].e);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0x4a: {
        unsigned int slot = entries[index].a;
        Places_000585E0 *all = (Places_000585E0 *)data_0022FCE0->func_000128C0(0xb);
        Place_000585E0 *place = &places[slot];
        *place = all->places[slot];
        data_0022FCE0->func_000127C0(slot + 0x4d, entries[index].b);
        int spot = data_0022FCE0->func_000127E0(slot + 0x4d);
        place->kind = 0;
        place->unknown_04 = 0;
        place->unknown_08 = 0;
        Vector3 *position = placeAt(place, slot, spot);
        place->unknown_24 = 0;
        place->unknown_2c = 0;
        place->finish = 0;
        all->places[slot] = *place;
        data_0022FCE0->func_000127C0(slot + 0x6d, (int)place);
        data_0022FCE0->func_000127C0(slot + 0x8d, (int)position);
        if (entries[index].c && func_0004D790(1, 0x200)) {
            Owner_000585E0 *owner = (Owner_000585E0 *)data_0022FCE0->func_000128C0(0xc);
            if (owner) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
                if (player) {
                    if (func_0014C2B0() & 0x10) {
                        func_000FE4E0(0x31, player->unknown_fbc, 0);
                    } else {
                        func_000FE4E0(0x32, player->unknown_fbc, 0);
                    }
                }
            }
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0x4b: {
        unsigned int slot = entries[index].a;
        Places_000585E0 *all = (Places_000585E0 *)data_0022FCE0->func_000128C0(0xb);
        Place_000585E0 *place = &places[slot];
        *place = all->places[slot];
        Finish_000585E0 *finish = &level->finishes[entries[index].b];
        place->kind = 4;
        place->unknown_2c = 0;
        place->finish = finish;
        all->places[slot] = *place;
        data_0022FCE0->func_000127C0(slot + 0x6d, (int)place);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0x4c: {
        unsigned int slot = entries[index].a;
        Places_000585E0 *all = (Places_000585E0 *)data_0022FCE0->func_000128C0(0xb);
        Place_000585E0 *place = &places[slot];
        *place = all->places[slot];
        Place_000585E0 *preset = level->presets[entries[index].b];
        *place = *preset;
        all->places[slot] = *preset;
        data_0022FCE0->func_000127C0(slot + 0x6d, (int)place);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0x4d: {
        Node *node = (Node *)data_0022FCE0->func_000128C0(entries[index].a + 0xc);
        if (node) {
            node->func_00011BE0(node);
            node->func_00011C20(node->child);
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0x4e: {
        Mode_000585E0 *owner = (Mode_000585E0 *)data_0022FCE0->func_000128C0(entries[index].a + 0xc);
        if (owner) {
            switch (entries[index].b) {
            case 0:
                owner->mode = 0xb;
                break;
            case 1:
                owner->mode = 0xc;
                break;
            case 2:
                owner->mode = 0xc;
                break;
            }
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0x50: {
        Owner_000585E0 *owner = (Owner_000585E0 *)data_0022FCE0->func_000128C0(entries[index].a + 0xc);
        if (owner) {
            Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
            if (player) {
                player->func_0007FDA0();
            }
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0x51: {
        Owner_000585E0 *owner = (Owner_000585E0 *)data_0022FCE0->func_000128C0(entries[index].a + 0xc);
        if (owner) {
            Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
            if (player) {
                player->func_0007FE70(entries[index].b, entries[index].c, entries[index].d);
            }
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0x52:
        new Object_0004FC40(this, 0x12ac, 0, &level->follows[entries[index].a], (int)level->spots,
                            (int)&level->finishes[entries[index].b], (int)&level->finishes[entries[index].c],
                            (int)&level->finishes[entries[index].d]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x53:
        timer = entries[index].a * 0x3c;
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x54:
        if (timer > 0) {
            timer--;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x55:
        data_001EFFB0.func_0003A750(entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x56:
        timer++;
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x57:
        if (!unknown_fe4) {
            unknown_fe4 = &entries[index];
            unknown_fe0 = entries[index].a * 0x3c;
        }
        return;
    case 0x58:
        data_001EFFB0.func_0003A7B0(entries[index].a, entries[index].b * 0x3c);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x5c:
        if (sounds[entries[index].a]) {
            data_001FB804.func_00065730(sounds[entries[index].a]);
        }
        sounds[entries[index].a] = data_001FB804.func_000656D0(&level->quads[entries[index].a]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x5d:
        if (sounds[entries[index].a]) {
            data_001FB804.func_00065730(sounds[entries[index].a]);
            sounds[entries[index].a] = 0;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x5e:
        if (nodes[entries[index].a] > 0) {
            Node *node = (Node *)data_0022FCE0->func_000128C0(nodes[entries[index].a]);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
        }
        nodes[entries[index].a] = func_00044740(this, &level->infos[entries[index].a]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x5f:
        if (nodes[entries[index].a] > 0) {
            Node *node = (Node *)data_0022FCE0->func_000128C0(nodes[entries[index].a]);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
            nodes[entries[index].a] = 0;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x60: {
        Object_000BAC20 *maker = (Object_000BAC20 *)data_0022FCE0->func_000128C0(0xeb);
        if (!maker) {
            data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
            break;
        }
        if (shapeIds[entries[index].a].ids) {
            for (unsigned int i = 0; i < shapeIds[entries[index].a].count; i++) {
                Node *node = (Node *)data_0022FCE0->func_000128C0(shapeIds[entries[index].a].ids[i]);
                if (node) {
                    node->func_00011BE0(node);
                    node->func_00011C20(node->child);
                }
            }
        } else {
            shapeIds[entries[index].a].count = level->shapes[entries[index].a].count;
            shapeIds[entries[index].a].ids = (int *)operator new(shapeIds[entries[index].a].count * 4);
        }
        Info_000B9E70 *shape = level->shapes[entries[index].a].items;
        for (unsigned int i = 0; i < shapeIds[entries[index].a].count; i++) {
            shapeIds[entries[index].a].ids[i] = maker->func_000BAC30(shape, 0, -1, -1);
            shape++;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0x61: {
        Object_000BAC20 *maker = (Object_000BAC20 *)data_0022FCE0->func_000128C0(0xeb);
        if (maker && shapeIds[entries[index].a].ids) {
            for (unsigned int i = 0; i < shapeIds[entries[index].a].count; i++) {
                Node *node = (Node *)data_0022FCE0->func_000128C0(shapeIds[entries[index].a].ids[i]);
                if (node) {
                    node->func_00011BE0(node);
                    node->func_00011C20(node->child);
                }
            }
            operator delete(shapeIds[entries[index].a].ids);
            shapeIds[entries[index].a].ids = 0;
            shapeIds[entries[index].a].count = 0;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0x62: {
        Object_000BB440 *maker = (Object_000BB440 *)data_0022FCE0->func_000128C0(0xeb);
        if (!maker) {
            data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
            break;
        }
        if (pairIds[entries[index].a].ids) {
            for (unsigned int i = 0; i < pairIds[entries[index].a].count; i++) {
                Node *node = (Node *)data_0022FCE0->func_000128C0(pairIds[entries[index].a].ids[i]);
                if (node) {
                    node->func_00011BE0(node);
                    node->func_00011C20(node->child);
                }
            }
        } else {
            pairIds[entries[index].a].count = 1;
            pairIds[entries[index].a].ids = (int *)operator new(pairIds[entries[index].a].count * 4);
        }
        Info_000B9E70 *items = level->pairs[entries[index].a].items;
        for (unsigned int i = 0; i < pairIds[entries[index].a].count; i++) {
            pairIds[entries[index].a].ids[i] = maker->func_000BB440(items, level->pairs[entries[index].a].count);
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0x63: {
        Object_000BB440 *maker = (Object_000BB440 *)data_0022FCE0->func_000128C0(0xeb);
        if (maker && pairIds[entries[index].a].ids) {
            for (unsigned int i = 0; i < pairIds[entries[index].a].count; i++) {
                Node *node = (Node *)data_0022FCE0->func_000128C0(pairIds[entries[index].a].ids[i]);
                if (node) {
                    node->func_00011BE0(node);
                    node->func_00011C20(node->child);
                }
            }
            operator delete(pairIds[entries[index].a].ids);
            pairIds[entries[index].a].ids = 0;
            pairIds[entries[index].a].count = 0;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0x64:
        if (handles[entries[index].a] > 0) {
            Node *node = (Node *)data_0022FCE0->func_000128C0(handles[entries[index].a]);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
            handles[entries[index].a] = 0;
        }
        handles[entries[index].a] = func_0006CD00(this, (Desc_0006C540 *)&level->things[entries[index].a], entries[index].a, entries[index].b);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x65:
        if (handles[entries[index].a] > 0) {
            Node *node = (Node *)data_0022FCE0->func_000128C0(handles[entries[index].a]);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
            handles[entries[index].a] = 0;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x66: {
        Object_000C0700 *maker = (Object_000C0700 *)data_0022FCE0->func_000128C0(0x12b1);
        if (!maker) {
            data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
            break;
        }
        if (links[entries[index].a]) {
            Node *node = (Node *)data_0022FCE0->func_000128C0(links[entries[index].a]);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
        }
        links[entries[index].a] = maker->func_000C0700(this, level->links[entries[index].a].data);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0x67:
        if (links[entries[index].a]) {
            Node *node = (Node *)data_0022FCE0->func_000128C0(links[entries[index].a]);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
            links[entries[index].a] = 0;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x68:
        if (lights[entries[index].a]) {
            data_001EFC74.func_000399C0(lights[entries[index].a]);
        }
        lights[entries[index].a] = data_001EFC74.func_00039920(&level->lights[entries[index].a]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x69:
        if (lights[entries[index].a]) {
            data_001EFC74.func_000399C0(lights[entries[index].a]);
            lights[entries[index].a] = 0;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x6a:
        if (handles94[entries[index].a]) {
            data_001EB994.func_00014F20(handles94[entries[index].a]);
        }
        handles94[entries[index].a] = data_001EB994.func_00014ED0((int)&level->dataB4[entries[index].a]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x6b:
        if (handles94[entries[index].a]) {
            data_001EB994.func_00014F20(handles94[entries[index].a]);
            handles94[entries[index].a] = 0;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x6c:
        if (handles8c[entries[index].a]) {
            data_001EC050.func_00024A70((Item_00024A70 *)handles8c[entries[index].a]);
        }
        handles8c[entries[index].a] = data_001EC050.func_00024970((Shape_00024970 *)&level->dataF4[entries[index].a]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x6d:
        if (handles8c[entries[index].a]) {
            data_001EC050.func_00024A70((Item_00024A70 *)handles8c[entries[index].a]);
            handles8c[entries[index].a] = 0;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x6e:
        if (nodes228[entries[index].a] > 0) {
            Node *node = (Node *)data_0022FCE0->func_000128C0(nodes228[entries[index].a]);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
        }
        nodes228[entries[index].a] = func_000447C0(this, (Info_00044250 *)&level->dataAC[entries[index].a]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x6f:
        if (nodes228[entries[index].a] > 0) {
            Node *node = (Node *)data_0022FCE0->func_000128C0(nodes228[entries[index].a]);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
            nodes228[entries[index].a] = 0;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x70:
        if (handles7c[entries[index].a]) {
            data_001FB8CC.func_00066A00(handles7c[entries[index].a]);
        }
        handles7c[entries[index].a] = data_001FB8CC.func_00066990((const Source_00066990 *)&level->data7c[entries[index].a]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x71:
        if (handles7c[entries[index].a]) {
            data_001FB8CC.func_00066A00(handles7c[entries[index].a]);
            handles7c[entries[index].a] = 0;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x72:
        if (handles80[entries[index].a]) {
            data_001EBAA8.func_0001DCA0(handles80[entries[index].a]);
        }
        handles80[entries[index].a] = data_001EBAA8.func_0001DC20((const Source_0001DC20 *)&level->dataC4[entries[index].a]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x73:
        if (handles80[entries[index].a]) {
            data_001EBAA8.func_0001DCA0(handles80[entries[index].a]);
            handles80[entries[index].a] = 0;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x74:
        if (handles84[entries[index].a]) {
            data_001FB8E8.func_00066CB0((Item_00066CB0 *)handles84[entries[index].a]);
        }
        handles84[entries[index].a] = data_001FB8E8.func_00066BB0((Source_00066BB0 *)&level->dataCC[entries[index].a], entries[index].b);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x75:
        if (handles84[entries[index].a]) {
            data_001FB8E8.func_00066CB0((Item_00066CB0 *)handles84[entries[index].a]);
            handles84[entries[index].a] = 0;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x76:
        if (nodes234[entries[index].a] > 0) {
            Node *node = (Node *)data_0022FCE0->func_000128C0(nodes234[entries[index].a]);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
        }
        nodes234[entries[index].a] = func_00043B80(this, (Info_00043710 *)&level->data10C[entries[index].a]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x77:
        if (nodes234[entries[index].a] > 0) {
            Node *node = (Node *)data_0022FCE0->func_000128C0(nodes234[entries[index].a]);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
            nodes234[entries[index].a] = 0;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x78:
        func_0003BDD0(this, (Info_0003B940 *)&level->data104[entries[index].a]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x79:
        func_0003BE60();
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x7a:
        ((Object_000149B0 *)&data_001EB938)->func_000149B0();
        data_001EB938.func_00014A40((const Vector3 *)&level->data114[entries[index].a]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x7c:
        if (handles90[entries[index].a]) {
            data_001EBABC.func_0001DEA0(handles90[entries[index].a]);
        }
        handles90[entries[index].a] = data_001EBABC.func_0001DE00((const Quad_0001DE00 *)&level->data74[entries[index].a]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x7d:
        if (handles90[entries[index].a]) {
            data_001EBABC.func_0001DEA0(handles90[entries[index].a]);
            handles90[entries[index].a] = 0;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x84:
        if (nodes22c[entries[index].a] <= 0 || !data_0022FCE0->func_000128C0(nodes22c[entries[index].a])) {
            nodes22c[entries[index].a] = func_000404C0(this, unknown_58, unknown_104c, (Info_00040330 *)&level->groups[entries[index].a]);
        }
        func_0003EDF0(nodes22c[entries[index].a], 1);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x85:
        if (nodes22c[entries[index].a] <= 0 || !data_0022FCE0->func_000128C0(nodes22c[entries[index].a])) {
            nodes22c[entries[index].a] = func_000404C0(this, unknown_58, unknown_104c, (Info_00040330 *)&level->groups[entries[index].a]);
        }
        func_0003EDF0(nodes22c[entries[index].a], 0);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x86:
        if (nodes22c[entries[index].a] <= 0 || !data_0022FCE0->func_000128C0(nodes22c[entries[index].a])) {
            nodes22c[entries[index].a] = func_000404C0(this, unknown_58, unknown_104c, (Info_00040330 *)&level->groups[entries[index].a]);
        }
        func_0003EDF0(nodes22c[entries[index].a], 2);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x87:
        if (nodes22c[entries[index].a] > 0) {
            Node *node = (Node *)data_0022FCE0->func_000128C0(nodes22c[entries[index].a]);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
            nodes22c[entries[index].a] = 0;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x88:
        for (unsigned int i = 0; i < level->groups[entries[index].a].count; i++) {
            data_001EFFB0.func_0003A400(unknown_104c, level->groups[entries[index].a].items[i].id, entries[index].b, 7);
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x89:
        for (unsigned int i = 0; i < level->groups[entries[index].a].count; i++) {
            data_001EFFB0.func_0003A400(unknown_104c, level->groups[entries[index].a].items[i].id, entries[index].b, entries[index].c);
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x8a:
        data_001EFFB0.func_00039F40();
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x8b:
        data_001EFFB0.func_00039F60();
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0x8c:
        if (data_001EFFB0.func_00039E40(level->dataAC[entries[index].a].key)) {
            return;
        }
        data_001EFFB0.func_00039E10(level->dataAC[entries[index].a].key);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        func_00042C40(this, &level->dataAC[entries[index].a]);
        return;
    case 0xa0: {
        Object_000C05A0 *maker = (Object_000C05A0 *)data_0022FCE0->func_000128C0(0x12b1);
        if (maker) {
            maker->func_000C05A0(&level->data54[entries[index].a]);
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0xa1: {
        Object_000C05A0 *maker = (Object_000C05A0 *)data_0022FCE0->func_000128C0(0x12b1);
        if (maker) {
            maker->func_000C05A0(0);
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0xa2: {
        Object_000C0A20 *maker = (Object_000C0A20 *)data_0022FCE0->func_000128C0(0x12b1);
        if (!maker) {
            data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
            break;
        }
        if (ids218[entries[index].a].ids) {
            for (unsigned int i = 0; i < ids218[entries[index].a].count; i++) {
                Node *node = (Node *)data_0022FCE0->func_000128C0(ids218[entries[index].a].ids[i]);
                if (node) {
                    node->func_00011BE0(node);
                    node->func_00011C20(node->child);
                }
            }
        } else {
            ids218[entries[index].a].count = level->data5c[entries[index].a].count;
            ids218[entries[index].a].ids = (int *)operator new(ids218[entries[index].a].count * 4);
        }
        Ids_000585E0 *list = &level->data5c[entries[index].a];
        for (unsigned int i = 0; i < ids218[entries[index].a].count; i++) {
            if (entries[index].b) {
                ids218[entries[index].a].ids[i] = maker->func_000C0B30(this, &level->data4c[list->ids[i]], 1);
            } else {
                ids218[entries[index].a].ids[i] = maker->func_000C0B30(this, &level->data4c[list->ids[i]], 0);
            }
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0xa3: {
        Object_000C0650 *maker = (Object_000C0650 *)data_0022FCE0->func_000128C0(0x12b1);
        if (maker && ids218[entries[index].a].ids) {
            for (unsigned int i = 0; i < ids218[entries[index].a].count; i++) {
                maker->func_000C05C0(ids218[entries[index].a].ids[i]);
            }
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0xaa: {
        Object_000C0650 *maker = (Object_000C0650 *)data_0022FCE0->func_000128C0(0x12b1);
        if (maker && ids218[entries[index].a].ids) {
            for (unsigned int i = 0; i < ids218[entries[index].a].count; i++) {
                maker->func_000C0650(ids218[entries[index].a].ids[i]);
            }
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    }
    case 0xa4:
        if (ids218[entries[index].a].ids) {
            for (unsigned int i = 0; i < ids218[entries[index].a].count; i++) {
                Node *node = (Node *)data_0022FCE0->func_000128C0(ids218[entries[index].a].ids[i]);
                if (node) {
                    node->func_00011BE0(node);
                    node->func_00011C20(node->child);
                }
            }
            operator delete(ids218[entries[index].a].ids);
            ids218[entries[index].a].ids = 0;
            ids218[entries[index].a].count = 0;
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xa5:
        for (unsigned int i = 0; i < level->data5cCount; i++) {
            if (ids218[i].ids) {
                for (unsigned int k = 0; k < ids218[i].count; k++) {
                    Node *node = (Node *)data_0022FCE0->func_000128C0(ids218[i].ids[k]);
                    if (node) {
                        node->func_00011BE0(node);
                        node->func_00011C20(node->child);
                    }
                }
                operator delete(ids218[i].ids);
                ids218[i].ids = 0;
                ids218[i].count = 0;
            }
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xa6:
        func_000540B0(entries[index].a, 0, entries[index].d, entries[index].c, entries[index].b);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xa7:
        func_0004C2A0(entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xbe:
        if (entries[index].f40 > 1) {
            return;
        }
        if (!data_001FC724.func_00043700()) {
            func_000FEA80(1, entries[index].f30, entries[index].f34, (&entries[index].a)[data_001FC724.func_00043700()], 0);
        } else {
            func_000FEA80(1, entries[index].f30, entries[index].f3c, (&entries[index].a)[data_001FC724.func_00043700()], 0);
        }
        channels[0].active = 1;
        channels[0].unknown_04 = 0;
        channels[0].unknown_0c = channels[0].unknown_08 = entries[index].f38;
        channels[0].unknown_14 = entries[index].f40;
        channels[0].entry = &entries[index];
        channels[0].unknown_18 = entries[index].f44;
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xbf:
        if (entries[index].f40 > 1) {
            return;
        }
        if (!data_001FC724.func_00043700()) {
            func_000FEA80(0, entries[index].f30, entries[index].f34, (&entries[index].a)[data_001FC724.func_00043700()], 0);
        } else {
            func_000FEA80(0, entries[index].f30, entries[index].f3c, (&entries[index].a)[data_001FC724.func_00043700()], 0);
        }
        channels[1].active = 1;
        channels[1].unknown_0c = channels[1].unknown_08 = entries[index].f38;
        channels[1].entry = &entries[index];
        channels[1].unknown_14 = entries[index].f40;
        channels[1].unknown_18 = entries[index].f44;
        if (entries[index].f48 > 0) {
            func_00117140(entries[index].f48);
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xc0:
        if (entries[index].f3c > 1) {
            return;
        }
        if (!data_001FC724.func_00043700()) {
            func_000FEA80(2, 0, entries[index].f30, (&entries[index].a)[data_001FC724.func_00043700()], 0);
        } else {
            func_000FEA80(2, 0, entries[index].f38, (&entries[index].a)[data_001FC724.func_00043700()], 0);
        }
        channels[2].active = 1;
        channels[2].unknown_0c = channels[2].unknown_08 = entries[index].f34;
        channels[2].entry = &entries[index];
        channels[2].unknown_14 = entries[index].f3c;
        channels[2].unknown_18 = entries[index].f40;
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xc1:
        func_000FEA80(1, entries[index].f30, entries[index].f34, (&entries[index].a)[data_001FC724.func_00043700()], 0);
        channels[0].active = 1;
        channels[0].unknown_04 = 0;
        channels[0].unknown_0c = channels[0].unknown_08 = entries[index].f38;
        channels[0].unknown_14 = 0;
        channels[0].unknown_18 = 0;
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xc2:
        func_000FEA80(0, entries[index].f30, entries[index].f34, (&entries[index].a)[data_001FC724.func_00043700()], 0);
        channels[1].active = 1;
        channels[1].unknown_04 = 0;
        channels[1].unknown_0c = channels[1].unknown_08 = entries[index].f38;
        channels[1].unknown_14 = 0;
        channels[1].unknown_18 = 0;
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xc3:
        func_000FEA80(2, 0, entries[index].f30, (&entries[index].a)[data_001FC724.func_00043700()], 0);
        channels[2].active = 1;
        channels[2].unknown_04 = 0;
        channels[2].unknown_0c = channels[2].unknown_08 = entries[index].f34;
        channels[2].unknown_14 = 0;
        channels[2].unknown_18 = 0;
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xc4:
        func_00117140(entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xc5:
        func_00117350(entries[index].a, 0);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xc7:
        func_00117350(data_001EFFB0.func_0003A510(), 0);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xc8:
        data_001EFFB0.func_0003A520(entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xca:
        func_00107260(&entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xcb:
        func_00107320(&entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xcc:
        ((Object_000585E0 *)this)->func_0004C8E0((Command_000585E0 *)&entries[index]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xcd:
        ((Object_000585E0 *)this)->func_0004C900((Command_000585E0 *)&entries[index]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xce:
        ((Object_000585E0 *)this)->func_0004C920((Command_000585E0 *)&entries[index]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xcf:
        ((Object_000585E0 *)this)->func_0004C940((Command_000585E0 *)&entries[index]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xd0:
        func_0004CA20((Setup_0004CA20 *)&entries[index]);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xd1:
        new Object_00050170(this, 0x12ad, 1);
        new Object_00050320(this, 0x12ae, 1);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xd2:
        data_001EFFB0.func_0003A890(entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xd3:
        if (func_0004D790(0, 0x200)) {
            Owner_000585E0 *owner = (Owner_000585E0 *)data_0022FCE0->func_000128C0(0xc);
            if (owner) {
                Object_000A1C50 *player = (Object_000A1C50 *)data_0022FCE0->func_000128C0(owner->player);
                if (player) {
                    if (func_0014C2B0() & 0x10) {
                        func_000FE4E0(0x33, player->unknown_fbc, 0);
                    } else {
                        func_000FE4E0(0x34, player->unknown_fbc, 0);
                    }
                }
            }
        }
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xd6:
        data_001EFFB0.func_00039CB0(entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    case 0xd7:
        data_001EFFB0.func_00039CF0(entries[index].a);
        data_001EFFB0.func_00039D80(entries[index].values, entries[index].count);
        break;
    default:
        return;
    }
}
