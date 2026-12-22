/* sym: ??0Object_001118F0@@QAE@PAUNode@@HII@Z = 0x00111DF0 */
/* sym: ??1Object_001118F0@@UAE@XZ = 0x001118F0 */
/* sym: ??0Object_00012170@@QAE@PAUNode@@HI@Z = 0x00012170 */
/* sym: ??1Object_00012170@@UAE@XZ = 0x000121D0 */
/* sym: ?func_00011C90@Object_001118F0@@UAEXXZ = 0x00112110 */
/* sym: ?func_00011C80@Object_001118F0@@UAEXH@Z = 0x00112470 */
/* sym: ?func_00011C90_2@Object_001118F0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_1@Object_001118F0@@UAEXH@Z = 0x000B3DE0 */
/* sym: ?func_00011C90_4@Object_001118F0@@UAEXXZ = 0x000AECC0 */
/* sym: ?func_00011C80_2@Object_001118F0@@UAEXH@Z = 0x000B3DE0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Piece_00111DF0 {
    int kind;
    char unknown_04[0xc];
};

struct Layout_00111DF0 {
    char unknown_00[8];
    unsigned int count;
    Piece_00111DF0 *pieces;
};

struct Info_0004D460 {
    char unknown_000[0x114];
    Layout_00111DF0 *layout;
};

struct Model_00111DF0 {
    char unknown_00[0x24];
    unsigned int flags;
};

void func_0004EA50(Info_0004D460 *info);
int func_000F7BE0(unsigned int stage);
void *func_00025700(unsigned int index, int first, int second, int third);

extern Vector3 data_0021BD98[];
extern Vector3 data_0021BC78[];
extern Vector3 data_0021BEB8[];
extern int data_0021BFD8[];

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
};

// The camera node (constructor func_00012170): its table repeats Node's slots; its destructor is at 0x121D0.
struct Object_00012170 : Node {
    Object_00012170(Node *owner, int id, unsigned int flags);
    virtual ~Object_00012170();

    char unknown_040[0x58];
};

// The class whose table is at 0x1D27C8 (destructor 0x1118F0): map/stage preview node.
struct Object_001118F0 : Object_00012170 {
    Object_001118F0(Node *owner, int id, unsigned int flags, unsigned int stage);
    virtual ~Object_001118F0();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C80_2(int argument);

    Model_00111DF0 *holder;
    Model_00111DF0 *models[35];
    float scale;
    Vector3 position;
    Vector3 eye;
    int angles[3];
    Vector3 offset;
    int unknown_15c;
    int unknown_160;
    union {
        unsigned int stage;
        struct {
            unsigned short stageLow;
            unsigned short stageHigh;
        };
    };
    unsigned int area;
    int kind;
    int found;
    int unknown_174;
    int value_178;
    int unknown_17c;
    Model_00111DF0 *model_180;
    Layout_00111DF0 *layout;
};

// Initializes the stage map preview node for `stage`: reads stage layout via func_0004EA50,
// loads camera position/eye/angles from the stage tables (data_0021BD98/BC78/BEB8), fetches
// the stage holder model and 35 marker models via func_00025700, computes preview scale from
// eye height relative to stage 2, and loads the extra model when layout has a piece of kind 4.
Object_001118F0::Object_001118F0(Node *owner, int id, unsigned int flags, unsigned int stage)
    : Object_00012170(owner, id, flags)
{
    this->stage = stage;
    area = stageHigh;
    unsigned int subStage = stage & 0xffff;
    kind = func_000F7BE0(stage);
    holder = 0;

    Info_0004D460 info;
    func_0004EA50(&info);
    layout = info.layout;

    int idx = func_000F7BE0(this->stage);
    position.x = data_0021BD98[idx].x;
    position.y = data_0021BD98[idx].y;
    position.z = data_0021BD98[idx].z;
    eye.x = data_0021BC78[idx].x;
    eye.y = data_0021BC78[idx].y;
    eye.z = data_0021BC78[idx].z;
    float angleX = data_0021BEB8[idx].x;
    angles[0] = (int)(angleX * 182.04445f);
    float angleY = data_0021BEB8[idx].y;
    angles[1] = (int)(angleY * 182.04445f);
    float angleZ = data_0021BEB8[idx].z;
    angles[2] = (int)(angleZ * 182.04445f);
    offset.x = -32.0f;
    offset.y = 24.0f;
    offset.z = 42.0f;
    unknown_15c = 0;
    unknown_160 = 0;

    holder = (Model_00111DF0 *)func_00025700(0xf, area, 1, subStage + 2);
    if (holder) {
        holder->flags &= ~1;
        holder->flags |= 1;
    }

    int i;
    for (i = 0; i < 12; i++) {
        models[i] = (Model_00111DF0 *)func_00025700(0xa, 0, 1, i + 0x6c);
        models[i]->flags &= ~1;
        models[i]->flags |= 1;
    }
    for (i = 12; i < 35; i++) {
        models[i] = (Model_00111DF0 *)func_00025700(0xa, 0, 1, i + 0xb2);
        if (models[i]) {
            models[i]->flags &= ~1;
            models[i]->flags |= 1;
        }
    }

    sortKey = 0x16;
    scale = (1.0f - ((data_0021BD98[2].z - data_0021BC78[2].z) - (data_0021BD98[kind].z - data_0021BC78[kind].z)) *
                        0.014f) * 0.7f;
    found = 0;
    unknown_174 = 0;
    value_178 = 0;
    unknown_17c = 0;
    model_180 = 0;
    if (layout) {
        for (unsigned int n = 0; n < layout->count; n++) {
            if (layout->pieces[n].kind == 4) {
                found = 1;
                value_178 = data_0021BFD8[kind];
                model_180 = (Model_00111DF0 *)func_00025700(0xf, area, 3, subStage + 1);
                break;
            }
        }
    }
}

