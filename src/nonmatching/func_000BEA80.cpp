/* fuzzy: 98.9 */
/* sym: ??0Object_000BE1B0@@QAE@PAUNode@@HIPAUParams_000BAC60@@@Z = 0x000BEA80 */
/* sym: ??1Object_000BE1B0@@UAE@XZ = 0x000BE1B0 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ??0Object_00012170@@QAE@PAUNode@@HI@Z = 0x00012170 */
/* sym: ?func_00011C90@Object_000BE1B0@@UAEXXZ = 0x000BE280 */
/* sym: ?func_00011C90_1@Object_000BE1B0@@UAEXXZ = 0x000BE480 */
/* sym: ?func_00011C80@Object_000BE1B0@@UAEXH@Z = 0x000BE4E0 */
/* sym: ?func_00011C90_2@Object_000BE1B0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_3@Object_000BE1B0@@UAEXXZ = 0x000AEE80 */
/* sym: ?func_00011C80_1@Object_000BE1B0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C80_3@Object_000BE1B0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ??1Object_000BE900@@UAE@XZ = 0x000BE8F0 */
/* sym: ?func_00011C90_1@Object_000BE900@@UAEXXZ = 0x000BE900 */
/* sym: ?func_00011C80@Object_000BE900@@UAEXH@Z = 0x000BE930 */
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
    Node *drawNext;
    Node **drawLink;
    Node ***drawTail;

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
};

// A node with no virtual functions of its own (table 0x1C43D8 repeats Node's slots 1 to 15) and mask 7.
struct Object_00012170 : Node {
    Object_00012170(Node *owner, int id, unsigned int flags);

    char unknown_40[0x54];
    int unknown_94;
};

// The child whose table is at 0x1CDB60 (destructor func_000BE8F0): overrides slots 2 and 3.
struct Object_000BE900 : Object_00012170 {
    Object_000BE900(Node *owner) : Object_00012170(owner, -1, 0x400001)
    {
    }
    virtual ~Object_000BE900();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
};

struct Vector3 {
    float x;
    float y;
    float z;
};

// Where func_000BAC60 places the object: position, angles, scale and a model code (bank << 10 | index).
struct Params_000BAC60 {
    Vector3 position;
    int angles[3];
    Vector3 scale;
    unsigned int model;
};

// An entry of table 15 of the set (0x34 bytes): the model (table 2), the sound (table 4, -1 = none), whether the
// object draws its quad, and how many boxes (table 7, from first) it has.
struct Entry_000BEA80 {
    int unknown_00;
    int model;
    int sound;
    int active;
    int count;
    int first;
    int values[5];
    char unknown_2c[8];
};

extern Entry_000BEA80 data_00257CA0;
extern unsigned int data_00257CD4;
// Retail's bytes come out exactly when this word is a file-static of this unit (retail reloads it two stores
// earlier than ours, at 0xBEC12); units define no data, so it is extern here.
extern int data_00257CD8;
extern unsigned int data_00257CDC;

struct Mesh_000BEA80 {
    char unknown_00[0x54];
    Vector3 center;
};

// What table 2 holds for the entry.
struct Model_000BEA80 {
    int unknown_00;
    int value_04;
    Mesh_000BEA80 *mesh;
    char unknown_0c[0x54];
    Vector3 *offset;
};

// Eight corners and a centre (0x74 bytes).
struct Box_000BEA80 {
    Vector3 corners[8];
    Vector3 center;
    int kind;
    int count;
};

struct Buffer_000BEA80 {
    Box_000BEA80 *data;
    int count;
    char unknown_08[0x10];
};

struct Slot_000BEA80 {
    int kind;
    int count;
    Buffer_000BEA80 *buffer;
    char unknown_0c[0x18];
};

struct Vertex_000BEA80 {
    float x;
    float y;
    float z;
    unsigned int color;
    float u;
    float v;
};

struct Shape_000BEA80 {
    Vertex_000BEA80 *vertices;
    int vertexCount;
    int format;
    int stride;
    unsigned short *indices;
    int indexCount;
    int unknown_18;
    int unknown_1c;
};

struct Interface_000BE1B0 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual int __stdcall slot3(int format, Shape_000BEA80 *shape, int flags);
};

struct Interface_00251D74 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4(int kind, int flags, Interface_000BE1B0 **result);
};

extern Interface_00251D74 *data_00251D74;

struct Item_00016200 {
    int unknown_00;
};

struct Object_00016200 {
    void func_00016240(Item_00016200 *item);
    void func_0001D940(void **handle);
    int func_0001D950(void *data, int id);
};

extern Object_00016200 data_0022FCE8;

struct Object_0006A960 {
    int func_0006AAA0(Vector3 *position, int hint);
};

extern Object_0006A960 data_0020C6C0;

struct Object_0006E130 {
    int func_0006E360(int size);
};

extern Object_0006E130 data_00252790;

void *func_00025700(unsigned int index, int first, int second, int third);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC50(int *angles, int order);

// The child of Node whose table is at 0x1CDB20.
struct Object_000BE1B0 : Node {
    Object_000BE1B0(Node *owner, int id, unsigned int flags, Params_000BAC60 *record);
    virtual ~Object_000BE1B0();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C80_3(int argument);

    char unknown_040[4];
    Params_000BAC60 record;
    Model_000BEA80 *model;
    Vector3 *offset;
    float offsetY;
    float offsetZ;
    float matrix[6];
    int value_94;
    Mesh_000BEA80 *mesh;
    Params_000BAC60 *params;
    Entry_000BEA80 *entries;
    int handle;
    Vector3 position;
    int angles[3];
    Vector3 scale;
    int values[5];
    Vector3 base;
    char unknown_0ec[0x84];
    Interface_000BE1B0 *player;
    int shape;
    void *sound;
    void **item;
    Item_00016200 touch;
    char unknown_184[4];
    Box_000BEA80 *corners;
    Slot_000BEA80 slots[6];
    Buffer_000BEA80 buffers[6];
    int count;
    char unknown_2f8[0x14];
    int texture;
    int active;
};

// Copies the record, looks up the entry of its model code in table 15 of the set (kept in data_00257CA0), the
// entry's model (table 2; with none the object unlinks itself) and sound (table 4, posed at the object), and finds
// the floor zone of the mesh centre. Active entries get a texture, an Object_000BE900 child and a 50 by 50 quad
// from the device; entries of mode 1 get their boxes (table 7), posed at the object.
Object_000BE1B0::Object_000BE1B0(Node *owner, int id, unsigned int flags, Params_000BAC60 *record)
    : Node(owner, id, flags)
{
    this->record = *record;
    params = &this->record;
    position.x = params->position.x;
    position.y = params->position.y;
    position.z = params->position.z;
    angles[0] = params->angles[0];
    angles[1] = params->angles[1];
    angles[2] = params->angles[2];
    scale.x = params->scale.x;
    scale.y = params->scale.y;
    scale.z = params->scale.z;
    matrix[0] = 1.0f;
    matrix[1] = 0.0f;
    matrix[2] = 0.0f;
    matrix[3] = 0.0f;
    matrix[4] = 1.0f;
    matrix[5] = 0.0f;
    for (int i = 0; i < 6; i++) {
        buffers[i].data = 0;
    }
    unsigned int model = params->model;
    data_00257CDC = model >> 10;
    data_00257CD8 = data_00257CDC < 5 ? data_00257CDC + 1 : 0;
    data_00257CD4 = model - (data_00257CDC << 10);
    Entry_000BEA80 *table = (Entry_000BEA80 *)func_00025700(6, data_00257CD8, 5, 0xf);
    unsigned int index = data_00257CD4;
    entries = table;
    data_00257CA0 = table[index];
    values[0] = data_00257CA0.values[0];
    values[1] = data_00257CA0.values[1];
    values[2] = data_00257CA0.values[2];
    values[3] = data_00257CA0.values[3];
    values[4] = data_00257CA0.values[4];
    active = data_00257CA0.active;
    sound = 0;
    this->model = (Model_000BEA80 *)func_00025700(6, data_00257CD8, 2, data_00257CA0.model);
    if (this->model) {
        value_94 = this->model->value_04;
        mesh = this->model->mesh;
        offset = this->model->offset;
        base = *offset;
        offsetY = base.y;
        offsetZ = base.z;
        sound = 0;
        if (data_00257CA0.sound != -1) {
            sound = func_00025700(6, data_00257CD8, 4, data_00257CA0.sound);
            if (sound) {
                *(void ***)&touch = item = (void **)data_0022FCE8.func_0001D950(sound, -1);
            }
        }
        if (data_00257CA0.sound != -1 && sound) {
            func_001BAA00();
            func_001BAAA0(&position.x);
            func_001BAC50(angles, 0);
            data_0022FCE8.func_0001D940(item);
            data_0022FCE8.func_0001D940(item);
            func_001BAA50();
            data_0022FCE8.func_00016240(&touch);
        }
        Vector3 center;
        center.x = this->model->mesh->center.x;
        center.y = this->model->mesh->center.y;
        center.z = this->model->mesh->center.z;
        func_001BAA00();
        func_001BAAA0(&center.x);
        func_001BAAA0(&position.x);
        func_001BAC50(angles, 0);
        func_001BAB20(&center, &center);
        handle = data_0020C6C0.func_0006AAA0(&center, handle);
        func_001BAA50();
        if (active) {
            texture = data_00252790.func_0006E360(0x100);
            new Object_000BE900(this);
            Vertex_000BEA80 vertices[4] = {
                {-25.0f, 0.0f, -25.0f, 0x80ffffff, 0.0f, 0.0f},
                {-25.0f, 0.0f, 25.0f, 0x80ffffff, 0.0f, 256.0f},
                {25.0f, 0.0f, -25.0f, 0x80ffffff, 256.0f, 0.0f},
                {25.0f, 0.0f, 25.0f, 0x80ffffff, 256.0f, 256.0f},
            };
            unsigned short indices[6] = {0, 1, 2, 1, 3, 2};
            Shape_000BEA80 quad;
            quad.vertices = vertices;
            quad.vertexCount = 4;
            quad.format = 0x142;
            quad.stride = 0x18;
            quad.indices = indices;
            quad.indexCount = 6;
            data_00251D74->slot4(1, 0, &player);
            shape = player->slot3(0x142, &quad, 0);
        }
        if (data_00257CA0.active == 1) {
            count = data_00257CA0.count;
            for (int i = 0; i < data_00257CA0.count; i++) {
                Vector3 zero;
                zero.x = 0.0f;
                zero.y = 0.0f;
                zero.z = 0.0f;
                corners = (Box_000BEA80 *)func_00025700(6, data_00257CD8, 7, i + data_00257CA0.first);
                buffers[i].data = new Box_000BEA80;
                buffers[i].data->kind = 3;
                buffers[i].data->count = 0;
                buffers[i].count = 1;
                func_001BAA00();
                func_001BAAA0(&position.x);
                func_001BAC50(angles, 0);
                for (int k = 0; k < 8; k++) {
                    func_001BAB20(&buffers[i].data->corners[k], &corners->corners[k]);
                }
                func_001BAA50();
                buffers[i].data->center = zero;
                slots[i].count = 1;
                slots[i].kind = 8;
                slots[i].buffer = &buffers[i];
            }
        }
    } else {
        func_00011BE0(this);
        func_00011C20(child);
    }
}
