/* sym: ??0Object_00113C40@@QAE@PAUNode@@HI@Z = 0x00114250 */
/* sym: ??0Object_00012170@@QAE@PAUNode@@HI@Z = 0x00012170 */
/* sym: ??1Object_00012170@@UAE@XZ = 0x000121D0 */
/* sym: ??1Object_00113C40@@UAE@XZ = 0x00113C40 */
/* sym: ?func_00011C90@Object_00113C40@@UAEXXZ = 0x00113CD0 */
/* sym: ?func_00011C90_2@Object_00113C40@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C90_4@Object_00113C40@@UAEXXZ = 0x001145F0 */
/* sym: ?func_00011C80_2@Object_00113C40@@UAEXH@Z = 0x00114A80 */
/* sym: ?func_00011C90_6@Object_00113C40@@UAEXXZ = 0x000AECC0 */
/* sym: ??0Object_000FBFD0@@QAE@PAUNode@@HIHPAHIH@Z = 0x000FBFD0 */
/* const: 0x40003 */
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

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);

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

struct Game {
    void *func_000128C0(int id);
    int func_000128E0(int first, int last);
};

extern Game *data_0022FCE0;

// A camera node (table 0x1C43D8).
struct Object_00012170 : Node {
    Object_00012170(Node *owner, int id, unsigned int flags);
    virtual ~Object_00012170();

    char unknown_44[0x50];
    int unknown_94;
};

// The text node func_000FBFD0 builds.
struct Object_000FBFD0 : Node {
    Object_000FBFD0(Node *owner, int id, unsigned int flags, int kind, int *values, unsigned int bits, int last);

    char unknown_44[0x68];
};

// A model: its flags at 0x24.
struct Model_00114250 {
    char unknown_00[0x24];
    unsigned int flags;
};

void *func_00025700(unsigned int index, int first, int second, int third);
int func_000F7BE0(unsigned int stage);

// A piece of the course layout.
struct Piece_00114250 {
    int kind;
    char unknown_04[0xc];
};

struct Layout_00114250 {
    int kind;
    int unknown_04;
    unsigned int count;
    Piece_00114250 *pieces;
};

// Object 0x1167, the course.
struct Course_00114250 {
    char unknown_000[0x134];
    unsigned int stage;
    int value_138;
    int value_13c;
    char unknown_140[0x84];
    Layout_00114250 *layout;
};

extern Vector3 data_0021BD98[];
extern Vector3 data_0021BC78[];
extern Vector3 data_0021BEB8[];
extern int data_0021BFD8[];

// The class whose table is at 0x1D2B28.
struct Object_00113C40 : Object_00012170 {
    Object_00113C40(Node *owner, int id, unsigned int flags);
    virtual ~Object_00113C40();
    virtual void func_00011C90();
    virtual void func_00011C90_2();
    virtual void func_00011C90_4();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_6();

    Model_00114250 *holder;
    float phase;
    float value_a0;
    float scale;
    Model_00114250 *models[35];
    int id_134;
    int kind;
    Vector3 position;
    int angles[3];
    Vector3 eye;
    Vector3 offset;
    float tilt;
    float turn;
    float value_174;
    int value_178;
    int value_17c;
    int found;
    int value_184;
    int value_188;
    int value_18c;
    Model_00114250 *model_190;
};

// Constructor: unlinks itself when the course (object 0x1167) is missing. Otherwise takes the stage kind (0x138) and
// from the stage tables the point (0x13c), the eye (0x154) and the angles (0x148, degrees to units), the models at
// 0x98 (0xf, 1) and 0xa8 (35 of kind 0xa: 0x6c.. and 0xbe..), a text node (ids 0x1208-0x1288, id at 0x134), the
// scale at 0xa4 from the eye height against stage 2, and, when the layout has a piece of kind 4, the value at 0x188
// and the model at 0x190.
Object_00113C40::Object_00113C40(Node *owner, int id, unsigned int flags) : Object_00012170(owner, id, flags)
{
    Course_00114250 *course = (Course_00114250 *)data_0022FCE0->func_000128C0(0x1167);
    if (course == 0) {
        func_00011BE0(this);
        func_00011C20(child);
        return;
    }
    holder = 0;
    kind = func_000F7BE0(course->stage);
    if (course->stage != 0x40003) {
        flags = course->value_13c;
    } else {
        flags = 2;
    }
    position.x = data_0021BD98[kind].x;
    position.y = data_0021BD98[kind].y;
    position.z = data_0021BD98[kind].z;
    eye.x = data_0021BC78[kind].x;
    eye.y = data_0021BC78[kind].y;
    eye.z = data_0021BC78[kind].z;
    angles[0] = (int)(data_0021BEB8[kind].x * 182.04445f);
    angles[1] = (int)(data_0021BEB8[kind].y * 182.04445f);
    angles[2] = (int)(data_0021BEB8[kind].z * 182.04445f);
    offset.x = -32.0f;
    offset.y = 24.0f;
    offset.z = 42.0f;
    value_178 = 0;
    value_17c = 0;
    phase = 0.0f;
    value_a0 = 1.0f;
    tilt = 0.0f;
    turn = 0.0f;
    value_174 = 0.0f;
    holder = (Model_00114250 *)func_00025700(0xf, course->value_138, 1, flags + 2);
    if (holder) {
        holder->flags &= ~1;
        holder->flags |= 1;
    }
    int i;
    for (i = 0; i < 12; i++) {
        models[i] = (Model_00114250 *)func_00025700(0xa, 0, 1, i + 0x6c);
        models[i]->flags &= ~1;
        models[i]->flags |= 1;
    }
    for (i = 12; i < 35; i++) {
        models[i] = (Model_00114250 *)func_00025700(0xa, 0, 1, i + 0xb2);
        if (models[i]) {
            models[i]->flags &= ~1;
            models[i]->flags |= 1;
        }
    }
    id_134 = data_0022FCE0->func_000128E0(0x1208, 0x1288);
    new Object_000FBFD0((Node *)course, id_134, 0x100, kind + 0xf, 0, 0x80000000, -1);
    sortKey = 0x15;
    scale = (1.0f - ((data_0021BD98[2].z - data_0021BC78[2].z) - (data_0021BD98[kind].z - data_0021BC78[kind].z)) *
                        0.014f) * 0.7f;
    found = 0;
    Layout_00114250 *layout = course->layout;
    value_184 = 0;
    value_188 = 0;
    value_18c = 0;
    model_190 = 0;
    if (layout) {
        for (unsigned int n = 0; n < layout->count; n++) {
            if (layout->pieces[n].kind == 4) {
                found = 1;
                value_188 = data_0021BFD8[kind];
                model_190 = (Model_00114250 *)func_00025700(0xf, course->value_138, 3, flags + 1);
                break;
            }
        }
    }
}
