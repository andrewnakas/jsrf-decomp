/* fuzzy: 99.3 */
/* sym: ??0Object_000A1C50@@QAE@PAUNode@@HIPAUDesc_000A6B10@@@Z = 0x00084200 */
/* sym: ??1Object_000A1C50@@UAE@XZ = 0x0007E830 */
/* sym: ??0Object_000121E0@@QAE@PAUNode@@HI@Z = 0x000121E0 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ?func_00011C90@Object_000A1C50@@UAEXXZ = 0x00080340 */
/* sym: ?func_00011C90_1@Object_000A1C50@@UAEXXZ = 0x00080BD0 */
/* sym: ?func_00011C80@Object_000A1C50@@UAEXH@Z = 0x00082770 */
/* sym: ?func_00011C90_3@Object_000A1C50@@UAEXXZ = 0x0007EA00 */
/* sym: ?func_00011C80_1@Object_000A1C50@@UAEXH@Z = 0x00082790 */
/* sym: ?func_00011C80_3@Object_000A1C50@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C80_4@Object_000A1C50@@UAEXH@Z = 0x000B3DE0 */
/* sym: ??0Object_000947F0@@QAE@PAUNode@@HI@Z = 0x000947F0 */
/* sym: ??0Object_00095FC0@@QAE@PAUNode@@HI@Z = 0x00095FC0 */
/* sym: ??0Object_000963E0@@QAE@PAUNode@@HI@Z = 0x000963E0 */
/* sym: ??0Object_000969E0@@QAE@PAUNode@@HI@Z = 0x000969E0 */
/* sym: ??0Object_0009C3C0@@QAE@PAUNode@@HIH@Z = 0x0009C3C0 */
/* sym: ??0Object_000A4D80@@QAE@PAUNode@@HIPAUParams_000A4D80@@@Z = 0x000A4D80 */
extern "C" void *memcpy(void *destination, const void *source, unsigned int size);
extern "C" void *memset(void *destination, int value, unsigned int size);

// A point or direction.
struct Vector3 {
    float x;
    float y;
    float z;
};

int func_0004EA70();
void *func_00025700(unsigned int index, int first, int second, int third);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);

// The scene node base class (0x44 bytes).
struct Node {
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

// The class whose table is at 0x1C4418 (constructor 0x121E0): two words at +0x44.
struct Object_000121E0 : Node {
    Object_000121E0(Node *owner, int id, unsigned int flags);

    int unknown_44[2];
};

// What func_000A8370 hands func_000A6980 / func_000A6B10: an entry, the character bank, two values for the entry,
// the index the player takes, two keys and the camera flag at +0x24.
struct Entry_000A61C0;

struct Desc_000A6B10 {
    Entry_000A61C0 *entry;
    int bank;
    char unknown_08[4];
    int value_0c;
    int kind;
    int value;
    int index;
    int first;
    int second;
    int camera;
};

// The game object at data_0022FCE0.
struct Game {
    int func_000127E0(int id);
    void *func_000128C0(int id);
    int func_000128E0(int first, int last);
};

extern Game *data_0022FCE0;

// The trail settings (0x2c bytes) func_00014680 hands the trail constructor.
struct Settings_000141E0 {
    Vector3 point;
    float width;
    int count;
    int link;
    void *model;
    float unknown_1c;
    float unknown_20;
    float fade_24;
    float fade_28;
};

struct Object_00014280 {
    void func_00014840(int enabled);
};

void func_00014680(Node *owner, int id, const Settings_000141E0 *settings);

// The character table from func_00025700(1, bank, 6, 0): counts at +0 and +0xc, a value at +0xb8, a mesh at +0xb40 and
// the effect scale at +0x1dc.
struct Mesh_00017F60;
struct Mesh_00017FD0;

struct Table_00084200 {
    int count_00;
    char unknown_04[8];
    int limit_0c;
    char unknown_10[0xa8];
    int value_b8;
    char unknown_bc[0x120];
    float scale_1dc;
    char data_1e0[0x960];
    char mesh_b40[0x18];
    char data_b58[0x7d0];
    char look_1328[0x320];
    char parts_1648[4];
};

// The table from func_00025700(1, bank, 7, 0): blocks at +0x40, +0x240 (points), +0x300 and +0x900.
struct Table7_00084200 {
    char data_000[0x40];
    char data_040[0x200];
    Vector3 points_240[16];
    char data_300[0x600];
    char data_900[4];
};

// The look records at +0x4c of the player: points at +0xf0, +0x100, +0x110, +0x120 and +0x130.
struct Look_00084200 {
    char unknown_000[0xf0];
    Vector3 point_f0;
    char unknown_0fc[4];
    Vector3 point_100;
    char unknown_10c[4];
    Vector3 point_110;
    char unknown_11c[4];
    Vector3 point_120;
    char unknown_12c[4];
    Vector3 point_130;
};

// A camera setting: six points and two 3x3 matrices (0x90 bytes).
struct View_00084200 {
    Vector3 points[6];
    float axes[3][3];
    float basis[3][3];
};

struct Default_00084200 {
    View_00084200 view;
    int unknown_90;
    float distance_94;
    int unknown_98;
    int unknown_9c;
    float distance_a0;
    int unknown_a4;
};

// The camera made when the descriptor asks for one (0x160 bytes): the current view, a pointer to the default at +0xb8.
struct Camera_00084200 {
    View_00084200 view;
    int unknown_90;
    float distance_94;
    int unknown_98;
    Default_00084200 *defaults;
    int unknown_a0;
    int unknown_a4;
    int unknown_a8;
    int unknown_ac;
    int unknown_b0;
    int unknown_b4;
    Default_00084200 defaults_b8;
};

struct Settings_00215790;

extern Settings_00215790 data_00215790;
extern Mesh_00017FD0 data_00215CF0;

struct Object_00016200 {
    Mesh_00017F60 *func_00019680(const Mesh_00017F60 *mesh);
    Mesh_00017FD0 *func_000196F0(const Mesh_00017FD0 *mesh);
};

extern Object_00016200 data_0022FCE8;

struct Item_0006F860;
struct Item_0001DEF0;
struct Item_00024AB0;
struct Item_0001DCF0;
struct Item_00066D40;
struct Entry_00014F90;

// What func_00065770 hands out: a key at +0x38.
struct Item_00065770 {
    char unknown_00[0x38];
    int key;
};

// What func_00066A40 hands out: two words at +0xc.
struct Item_00066A40 {
    char unknown_00[0xc];
    int unknown_0c;
    int unknown_10;
};

struct Item_00039A10;

struct Object_0001DEF0 {
    Item_0006F860 *func_0006F860();
    Item_0001DEF0 *func_0001E0D0();
    Item_00024AB0 *func_00024AB0();
};

struct Object_00065730 {
    Item_00065770 *func_00065770();
    Item_00066D40 *func_00066D00(int value);
};

struct Object_00039A10 {
    Item_00066A40 *func_00066A40();
    Item_00039A10 *func_00065E90(int first, int second);
    Item_0001DCF0 *func_0001DCF0();
    Item_00039A10 *func_00039A10();
};

struct Object_00015130 {
    Entry_00014F90 *func_00014F90(int value);
};

extern Object_0001DEF0 data_0020CC58;
extern Object_0001DEF0 data_001EBABC;
extern Object_0001DEF0 data_001EC050;
extern Object_00065730 data_001FB804;
extern Object_00065730 data_001FB8E8;
extern Object_00039A10 data_001EBAA8;
extern Object_00039A10 data_001EFC74;
extern Object_00039A10 data_001FB820;
extern Object_00039A10 data_001FB8CC;
extern Object_00015130 data_001EB994;

struct Object_0006DB80 {
    int func_0006DAE0(int first, int second, int third, int fourth);
};

extern Object_0006DB80 data_00251F78;

struct Object_0003E750 {
    int func_0003EE90(void *effect, int first, int second, int third, float scale, int kind, int owner, int fourth);
};

extern Object_0003E750 data_002314B0;

// The player's child objects made with `new`.
struct Object_000947F0 : Node {
    Object_000947F0(Node *owner, int id, unsigned int flags);

    char unknown_44[0xa8];
};

struct Object_00095FC0 : Node {
    Object_00095FC0(Node *owner, int id, unsigned int flags);

    char unknown_44[0x10];
};

struct Object_000963E0 : Node {
    Object_000963E0(Node *owner, int id, unsigned int flags);

    char unknown_44[0x1e58];
};

struct Object_000969E0 : Node {
    Object_000969E0(Node *owner, int id, unsigned int flags);

    char unknown_44[0x1e58];
};

struct Object_0009C3C0 : Node {
    Object_0009C3C0(Node *owner, int id, unsigned int flags, int key);

    char unknown_44[4];
};

// The player's camera object (0x240 bytes); it takes the descriptor as its parameters.
struct Params_000A4D80;

struct Object_000A4D80 : Node {
    Object_000A4D80(Node *owner, int id, unsigned int flags, Params_000A4D80 *params);

    char unknown_44[0x1fc];
};

// The player (table 0x1CCFF8, 0x1178 bytes).
struct Object_000A1C50 : Object_000121E0 {
    Object_000A1C50(Node *owner, int id, unsigned int flags, Desc_000A6B10 *desc);
    virtual ~Object_000A1C50();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C80_4(int argument);

    Look_00084200 *look_4c;
    void *data_50;
    void *parts_54;
    Table7_00084200 *table_58;
    void *data_5c;
    Vector3 *points_60;
    void *data_64;
    void *data_68;
    int value_6c;
    char unknown_0070[0x1d8];
    Mesh_00017F60 *mesh_248;
    char unknown_024c[0x8];
    Mesh_00017F60 *mesh_254;
    char unknown_0258[0x18];
    Mesh_00017FD0 *mesh_270;
    int value_274;
    int value_278;
    Mesh_00017FD0 *mesh_27c;
    char unknown_0280[0x18];
    int value_298;
    int value_29c;
    Settings_00215790 *settings_2a0;
    Table_00084200 *table_2a4;
    void *data_2a8;
    Mesh_00017F60 *mesh_2ac;
    Mesh_00017FD0 *mesh_2b0;
    int values_2b4[7];
    Item_0006F860 *item_2d0;
    Item_00065770 *item_2d4;
    Item_00066A40 *item_2d8;
    char unknown_02dc[0xc];
    int values_2e8[14];
    Item_00039A10 *item_320;
    int key_324;
    char unknown_0328[0x6c];
    Item_0001DCF0 *item_394;
    char unknown_0398[0x14];
    int value_3ac;
    int value_3b0;
    int value_3b4;
    char unknown_03b8[0xc];
    Item_00039A10 *item_3c4;
    Item_00024AB0 *item_3c8;
    char unknown_03cc[0x54];
    Entry_00014F90 *entry_420;
    int trail_424;
    int id_428;
    int trails_42c;
    int id_430;
    int id_434;
    char unknown_0438[0x1c];
    int value_454;
    char unknown_0458[0x4];
    int value_45c;
    char unknown_0460[0xc];
    Camera_00084200 *camera_46c;
    char unknown_0470[0x5d0];
    int hint_a40;
    char unknown_0a44[0x200];
    int value_c44;
    char unknown_0c48[0x28];
    void *data_c70;
    void *data_c74;
    int value_c78;
    int ids_c7c[5];
    Table_00084200 *table_c90;
    int value_c94;
    int index_c98;
    int key_c9c;
    int key_ca0;
    char unknown_0ca4[0x34];
    int value_cd8;
    char unknown_0cdc[0x1ec];
    int value_ec8;
    int value_ecc;
    int value_ed0;
    int value_ed4;
    int value_ed8;
    int values_edc[8];
    char unknown_0efc[0x4];
    Item_0001DEF0 *item_f00;
    int value_f04;
    char unknown_0f08[0x10];
    int value_f18;
    int value_f1c;
    char unknown_0f20[0x78];
    int count_f98;
    int count_f9c;
    int count_fa0;
    int limit_fa4;
    int value_fa8;
    char unknown_0fac[0x8];
    int state_fb4;
    char unknown_0fb8[0x4];
    int bank_fbc;
    char unknown_0fc0[0x4];
    int value_fc4;
    int value_fc8;
    int value_fcc;
    int value_fd0;
    char unknown_0fd4[0x48];
    Item_00066D40 *item_101c;
    char unknown_1020[0x1c];
    int camera_103c;
    int effect_1040;
    float scale_1044;
    int value_1048;
    char unknown_104c[0x12c];

    void func_000836F0(Entry_000A61C0 *entry, int value);
    void func_0009CC40(int bank);
    void func_000A8740();
};

// The player's constructor (func_000A6980 makes it with `new`, 0x1178 bytes). Takes the descriptor's keys, index and
// character bank, the character tables func_00025700(1, bank, 6 / 7 / 9 / 10, 0), the start counts (setting 0x172
// capped by the table, setting 0x151 + bank), the child objects (0x947F0 always; 0x95FC0, 0x963E0, 0x969E0 by
// func_0004EA70 bits 2, 0x20, 8; 0x9C3C0 with the key from func_0006DAE0; the camera object 0xA4D80 when the index is set), the pool
// items the destructor (0x7E830) hands back, the camera block at +0x46c when the descriptor asks for one (its defaults
// from the two points at +0x60, -I and I axes, distance 14) with its effect from func_0003EE90, and three trails
// (func_00014680: the look point +0x130, then the midpoints of +0xf0 / +0x100 and +0x110 / +0x120 with half their
// distance as width), which start switched off.
Object_000A1C50::Object_000A1C50(Node *owner, int id, unsigned int flags, Desc_000A6B10 *desc)
    : Object_000121E0(owner, id, flags)
{
    mask = 4;
    this->flags |= 0x805040;
    key_c9c = desc->first;
    key_ca0 = desc->second;
    bank_fbc = desc->bank;
    index_c98 = desc->index;
    settings_2a0 = &data_00215790;

    Table_00084200 *table = (Table_00084200 *)func_00025700(1, desc->bank, 6, 0);
    table_2a4 = table;
    table_c90 = table;
    data_2a8 = table->data_1e0;
    mesh_2ac = (Mesh_00017F60 *)table->mesh_b40;
    data_50 = table->data_b58;
    look_4c = (Look_00084200 *)table->look_1328;
    parts_54 = table->parts_1648;

    Table7_00084200 *table7 = (Table7_00084200 *)func_00025700(1, desc->bank, 7, 0);
    table_58 = table7;
    data_5c = table7->data_040;
    points_60 = table7->points_240;
    data_64 = table7->data_300;
    data_68 = table7->data_900;

    func_0009CC40(desc->bank);
    value_c94 = 0;
    value_6c = 1;
    value_fc4 = 1;
    value_fc8 = 0;
    value_fcc = 0;
    value_fd0 = 0;
    value_ec8 = 0;
    value_ecc = 0;
    value_ed0 = 0;
    value_ed4 = 0;
    value_ed8 = 0;
    memset(values_edc, 0, sizeof(values_edc));
    value_f04 = 0;
    value_f18 = 0;
    value_f1c = 0;
    limit_fa4 = table_c90->limit_0c;
    count_f9c = table_c90->count_00;
    count_f98 = table_c90->count_00;
    value_c44 = 0;
    count_fa0 = 0;
    state_fb4 = -1;
    if (key_c9c == 0 && index_c98 != -1) {
        count_fa0 = data_0022FCE0->func_000127E0(0x172);
        if (count_fa0 > limit_fa4) {
            count_fa0 = limit_fa4;
        }
        if (data_0022FCE0->func_000127E0(bank_fbc + 0x151) != -1) {
            count_f98 = data_0022FCE0->func_000127E0(bank_fbc + 0x151);
        }
        if (count_f98 == 0) {
            count_f98 = 1;
        }
    }
    value_fa8 = 0;
    value_cd8 = table_c90->value_b8;
    func_000A8740();

    new Object_000947F0(this, -1, 0);
    if (func_0004EA70() & 2) {
        new Object_00095FC0(this, -1, 0);
    }
    if (func_0004EA70() & 0x20) {
        new Object_000963E0(this, -1, 0);
    }
    if (func_0004EA70() & 8) {
        new Object_000969E0(this, -1, 0);
    }

    item_2d0 = data_0020CC58.func_0006F860();
    item_f00 = data_001EBABC.func_0001E0D0();
    item_2d4 = data_001FB804.func_00065770();
    item_2d4->key = key_c9c;
    item_2d8 = data_001FB8CC.func_00066A40();
    item_2d8->unknown_0c = 0;
    item_2d8->unknown_10 = 0;
    values_2e8[3] = 0;
    item_320 = data_001FB820.func_00065E90(key_c9c, key_ca0);
    item_394 = data_001EBAA8.func_0001DCF0();
    item_101c = data_001FB8E8.func_00066D00(1);
    value_3ac = 0;
    value_3b0 = 0;
    value_3b4 = 0;
    item_3c4 = data_001EFC74.func_00039A10();
    item_3c8 = data_001EC050.func_00024AB0();
    entry_420 = data_001EB994.func_00014F90(key_c9c);
    data_c70 = func_00025700(1, desc->bank, 9, 0);
    data_c74 = func_00025700(1, desc->bank, 0xa, 0);
    key_324 = data_00251F78.func_0006DAE0(0, 0, this->id, key_ca0);
    new Object_0009C3C0(this, -1, 0, key_324);

    mesh_254 = mesh_248 = data_0022FCE8.func_00019680(mesh_2ac);
    mesh_2b0 = &data_00215CF0;
    mesh_27c = mesh_270 = data_0022FCE8.func_000196F0(mesh_2b0);
    value_298 = -1;
    value_29c = -1;
    value_274 = 0x800;
    value_278 = 0x402;
    memset(values_2b4, 0, sizeof(values_2b4));
    memset(values_2e8, 0, sizeof(values_2e8));
    value_454 = 0;
    value_45c = 0;
    value_c78 = 0;
    ids_c7c[0] = -1;
    ids_c7c[1] = -1;
    ids_c7c[2] = -1;
    ids_c7c[3] = -1;
    ids_c7c[4] = -1;
    func_000836F0(desc->entry, desc->value);
    if (index_c98 >= 0) {
        new Object_000A4D80(this, index_c98, 1, (Params_000A4D80 *)desc);
    }
    hint_a40 = -1;

    camera_103c = desc->camera;
    if (camera_103c) {
        camera_46c = new Camera_00084200;
        camera_46c->defaults = &camera_46c->defaults_b8;
        camera_46c->defaults->view.points[0].x = points_60[0].x;
        camera_46c->defaults->view.points[0].y = points_60[0].y;
        camera_46c->defaults->view.points[0].z = points_60[0].z;
        camera_46c->defaults->view.points[1].x = points_60[0].x;
        camera_46c->defaults->view.points[1].y = points_60[0].y;
        camera_46c->defaults->view.points[1].z = points_60[0].z;
        camera_46c->defaults->view.points[2].x = points_60[0].x;
        camera_46c->defaults->view.points[2].y = points_60[0].y;
        camera_46c->defaults->view.points[2].z = points_60[0].z;
        camera_46c->defaults->view.points[3].x = points_60[1].x;
        camera_46c->defaults->view.points[3].y = points_60[1].y;
        camera_46c->defaults->view.points[3].z = points_60[1].z;
        camera_46c->defaults->view.points[4].x = points_60[1].x;
        camera_46c->defaults->view.points[4].y = points_60[1].y;
        camera_46c->defaults->view.points[4].z = points_60[1].z;
        camera_46c->defaults->view.points[5].x = points_60[1].x;
        camera_46c->defaults->view.points[5].y = points_60[1].y;
        camera_46c->defaults->view.points[5].z = points_60[1].z;
        camera_46c->defaults->view.axes[0][0] = -1.0f;
        camera_46c->defaults->view.axes[0][1] = 0.0f;
        camera_46c->defaults->view.axes[0][2] = 0.0f;
        camera_46c->defaults->view.axes[1][0] = 0.0f;
        camera_46c->defaults->view.axes[1][1] = -1.0f;
        camera_46c->defaults->view.axes[1][2] = 0.0f;
        camera_46c->defaults->view.axes[2][0] = 0.0f;
        camera_46c->defaults->view.axes[2][1] = 0.0f;
        camera_46c->defaults->view.axes[2][2] = -1.0f;
        camera_46c->defaults->view.basis[0][0] = 1.0f;
        camera_46c->defaults->view.basis[0][1] = 0.0f;
        camera_46c->defaults->view.basis[0][2] = 0.0f;
        camera_46c->defaults->view.basis[1][0] = 0.0f;
        camera_46c->defaults->view.basis[1][1] = 1.0f;
        camera_46c->defaults->view.basis[1][2] = 0.0f;
        camera_46c->defaults->view.basis[2][0] = 0.0f;
        camera_46c->defaults->view.basis[2][1] = 0.0f;
        camera_46c->defaults->view.basis[2][2] = 1.0f;
        camera_46c->defaults->unknown_90 = 0;
        camera_46c->defaults->distance_94 = 14.0f;
        camera_46c->defaults->unknown_98 = 0;
        camera_46c->defaults->unknown_9c = 0;
        camera_46c->defaults->distance_a0 = 14.0f;
        camera_46c->defaults->unknown_a4 = 0;
        memcpy(&camera_46c->view, &camera_46c->defaults->view, sizeof(camera_46c->view));
        camera_46c->unknown_90 = 0;
        camera_46c->distance_94 = 14.0f;
        camera_46c->unknown_98 = 0;
        camera_46c->unknown_a0 = 1;
        camera_46c->unknown_a4 = 0;
        camera_46c->unknown_a8 = -1;
        camera_46c->unknown_ac = 0;
        camera_46c->unknown_b0 = 0;
        camera_46c->unknown_b4 = 0;
        if (table_c90->scale_1dc > 0.0f) {
            effect_1040 = data_002314B0.func_0003EE90(camera_46c, -1, -1, 1, table_c90->scale_1dc, 0, this->id, key_ca0);
            scale_1044 = table_c90->scale_1dc;
        } else {
            effect_1040 = data_002314B0.func_0003EE90(camera_46c, -1, -1, 1, 5.0f, 0, this->id, key_ca0);
            scale_1044 = 5.0f;
        }
    } else {
        effect_1040 = -1;
        camera_46c = 0;
        scale_1044 = 0.0f;
    }
    value_1048 = 1;

    Settings_000141E0 settings;
    memset(&settings, 0, sizeof(settings));
    settings.point = look_4c->point_130;
    settings.width = 1.0f;
    settings.count = 30;
    settings.link = -1;
    settings.model = func_00025700(0xb, 0, 0, 2);
    settings.unknown_1c = 0.0f;
    settings.unknown_20 = 0.0f;
    settings.fade_24 = 0.98f;
    settings.fade_28 = 0.98f;
    id_428 = data_0022FCE0->func_000128E0(0x51, 0xd1);
    func_00014680(this, id_428, &settings);

    memset(&settings, 0, sizeof(settings));
    settings.point.x = (look_4c->point_f0.x + look_4c->point_100.x) * 0.5f;
    settings.point.y = (look_4c->point_100.y + look_4c->point_f0.y) * 0.5f;
    settings.point.z = (look_4c->point_100.z + look_4c->point_f0.z) * 0.5f;
    settings.width = func_0014C530(&look_4c->point_f0, &look_4c->point_100) * 0.5f;
    settings.count = 30;
    settings.link = -1;
    settings.model = func_00025700(1, bank_fbc, 5, 0);
    settings.unknown_1c = 0.0f;
    settings.unknown_20 = 0.0f;
    settings.fade_24 = 0.98f;
    settings.fade_28 = 0.98f;
    id_430 = data_0022FCE0->func_000128E0(0x51, 0xd1);
    func_00014680(this, id_430, &settings);

    memset(&settings, 0, sizeof(settings));
    settings.point.x = (look_4c->point_110.x + look_4c->point_120.x) * 0.5f;
    settings.point.y = (look_4c->point_110.y + look_4c->point_120.y) * 0.5f;
    settings.point.z = (look_4c->point_110.z + look_4c->point_120.z) * 0.5f;
    settings.width = func_0014C530(&look_4c->point_110, &look_4c->point_120) * 0.5f;
    settings.count = 30;
    settings.link = -1;
    settings.model = func_00025700(1, bank_fbc, 5, 0);
    settings.unknown_1c = 0.0f;
    settings.unknown_20 = 0.0f;
    settings.fade_24 = 0.98f;
    settings.fade_28 = 0.98f;
    id_434 = data_0022FCE0->func_000128E0(0x51, 0xd1);
    func_00014680(this, id_434, &settings);

    Object_00014280 *trail = (Object_00014280 *)data_0022FCE0->func_000128C0(id_428);
    if (trail) {
        trail->func_00014840(0);
    }
    trail_424 = 0;
    trail = (Object_00014280 *)data_0022FCE0->func_000128C0(id_430);
    if (trail) {
        trail->func_00014840(0);
    }
    trail = (Object_00014280 *)data_0022FCE0->func_000128C0(id_434);
    if (trail) {
        trail->func_00014840(0);
    }
    trails_42c = 0;
}
