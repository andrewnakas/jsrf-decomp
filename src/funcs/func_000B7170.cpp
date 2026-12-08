/* sym: ??0Object_000B7440@@QAE@PAUNode@@HIPAUParams_000BAC60@@@Z = 0x000B7170 */
/* sym: ??0Node@@QAE@PAU0@HI@Z = 0x00012100 */
/* sym: ??1Node@@UAE@XZ = 0x00011000 */
/* sym: ??1Object_000B7440@@UAE@XZ = 0x000B7440 */
/* sym: ?func_00011C90@Object_000B7440@@UAEXXZ = 0x000B7870 */
/* sym: ?func_00011C90_1@Object_000B7440@@UAEXXZ = 0x000B7FE0 */
/* sym: ?func_00011C80@Object_000B7440@@UAEXH@Z = 0x000B74B0 */
/* sym: ?func_00011C90_2@Object_000B7440@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_3@Object_000B7440@@UAEXXZ = 0x000AEE80 */
/* sym: ?func_00011C80_1@Object_000B7440@@UAEXH@Z = 0x000AE660 */
/* sym: ?func_00011C80_3@Object_000B7440@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C80_4@Object_000B7440@@UAEXH@Z = 0x000B3DE0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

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

void *func_00025700(unsigned int index, int first, int second, int third);
int func_0005E790(void *source, int flags);

struct Params_000BAC60 {
    Vector3 position;
    int angles[3];
    float scale[3];
    unsigned int key;
};

struct TableEntry_000B7170 {
    unsigned int flags;
    int modelId;
    int motionA;
    int motionB;
    char unknown_10[0x1c];
    float rotSpeed[3];
    char unknown_38[0x14];
};

struct Shape_000B7170 {
    char unknown_00[0x60];
    float radius;
};

struct Model_000B7170 {
    char unknown_00[8];
    Shape_000B7170 *shape;
    char unknown_0c[0x10];
    int poseFlags;
};

struct Buffer_000B7170 {
    char unknown_00[0xc];
    float radius;
    char unknown_10[0xc];
    int kind;
    int value_20;
};

// One of 17 direct children of Node (table 0x1CD950, destructor func_000B7440).
struct Object_000B7440 : Node {
    Object_000B7440(Node *owner, int id, unsigned int flags, Params_000BAC60 *record);
    virtual ~Object_000B7440();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C80_4(int argument);

    int unknown_040;
    unsigned int flags_044;
    int value_048;
    int value_04c;
    Params_000BAC60 record;
    TableEntry_000B7170 entry;
    int value_0c4;
    int value_0c8;
    Model_000B7170 *model;
    void *motionCur;
    void *motionA;
    void *motionB;
    int pose;
    int motionTime;
    char unknown_0e4[8];
    Vector3 position;
    int value_0f8;
    int angles[3];
    float scale[3];
    char unknown_114[0x18];
    int rotA;
    int rotB;
    int rotC;
    float radius;
    int rotStep[3];
    int alpha;
    char unknown_14c[0x9c];
    Buffer_000B7170 *buffer;
    int value_1ec;
    __forceinline void setRotSpeed(float x, float y, float z)
    {
        rotStep[0] = (int)(x * (65536.0f / 360.0f));
        rotStep[1] = (int)(y * (65536.0f / 360.0f));
        rotStep[2] = (int)(z * (65536.0f / 360.0f));
    }
};

// Constructs an animated prop Object_000B7440 from Params_000BAC60: looks up its 0x4c-byte definition in bank 6 slot 5,
// copies transform and converts rotation speeds (deg -> 16-bit), loads model (slot 2) and optional motions (slot 3),
// allocates a pose when both motions exist (func_0005E790), and allocates a 0x24-byte culling buffer at 0x1e8.
Object_000B7440::Object_000B7440(Node *owner, int id, unsigned int flags, Params_000BAC60 *record)
    : Node(owner, id, flags)
{
    if (!record) {
        func_00011BE0(this);
        func_00011C20(child);
        return;
    }
    this->record = *record;
    unsigned int group = record->key >> 10;
    unsigned int bank;
    if (group < 5) {
        bank = group + 1;
    } else {
        bank = 0;
    }
    unsigned int index = record->key - (group << 10);
    TableEntry_000B7170 *table = (TableEntry_000B7170 *)func_00025700(6, bank, 5, 0x10);
    entry = table[index];
    model = 0;
    motionCur = 0;
    motionA = 0;
    motionB = 0;
    pose = 0;
    buffer = 0;
    value_0c8 = 0;
    value_0c4 = -1;
    for (int i = 0; i < 3; i++) {
        angles[i] = this->record.angles[i];
        scale[i] = this->record.scale[i];
    }
    position.x = this->record.position.x;
    position.y = this->record.position.y;
    position.z = this->record.position.z;
    rotA = 0;
    rotB = 0;
    rotC = 0;
    value_04c = 0;
    value_048 = 0;
    flags_044 = 0;
    alpha = 0xff;
    radius = 0.0f;
    value_0f8 = 0;
    setRotSpeed(entry.rotSpeed[0], entry.rotSpeed[1], entry.rotSpeed[2]);
    if (entry.flags & 0x40000000) {
        flags_044 = 0x80000000;
    }
    model = (Model_000B7170 *)func_00025700(6, bank, 2, entry.modelId);
    if (model) {
        radius = model->shape->radius;
        if (entry.motionA != -1) {
            motionA = func_00025700(6, bank, 3, entry.motionA);
        }
        motionCur = motionA;
        if (entry.motionB != -1) {
            motionB = func_00025700(6, bank, 3, entry.motionB);
        }
        motionTime = 0;
        if (entry.motionA != -1 && entry.motionB != -1) {
            pose = func_0005E790(motionA, model->poseFlags);
        }
        buffer = new Buffer_000B7170;
        buffer->kind = 0;
        buffer->value_20 = 0;
        buffer->radius = radius;
        value_1ec = 1;
    } else {
        func_00011BE0(this);
        func_00011C20(child);
    }
}
