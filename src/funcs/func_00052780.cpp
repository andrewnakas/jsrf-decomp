/* sym: ??0Object_0006CEE0@@QAE@PAUNode@@HIHHHH@Z = 0x0006D9A0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Matrix_001BA950 {
    float m[4][4];
};

void __fastcall func_001BA9C0();
void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAA50();
void func_000FEB30(unsigned int value, int argument);
void func_000F7AF0(float value);

struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();

    char unknown_04[0x40];
};

struct Game {
    void func_000127C0(int index, unsigned int value);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// Lane 2's object the ids name: the object it holds at +0x8d4.
struct Object_000A6340 {
    char unknown_000[0x8d4];
    int holder;

    void func_000A6270(Vector3 *target, int first, int second);
};

// The node class whose table is at 0x1CC158.
struct Object_0006CE00 {
    void func_0006CB20(Vector3 *target);
};

// The node made at 0x6D9A0 (0x188 bytes).
struct Object_0006CEE0 : Node {
    Object_0006CEE0(Node *owner, int id, unsigned int flags, int kind, int first, int second, int third);

    char unknown_044[0x144];
};

// A course entry (0x170 bytes): a value at +0x4 and its matrix at +0x8.
struct Course_00052780 {
    char unknown_000[4];
    int value;
    Matrix_001BA950 matrix;
    char unknown_048[0x128];
};

// The level: its course entries at +0xa4.
struct Level_00052780 {
    char unknown_00[0xa4];
    Course_00052780 *courses;
};

// The stage: a kind (+0x14) and the course entry it uses (+0x18).
struct Stage_00052780 {
    char unknown_00[0x14];
    int kind;
    int course;
};

struct Object_0004ABA0 : Node {
    char unknown_044[0x18];
    int state;
    char unknown_060[0x240];
    char unknown_2a0[0xd18];
    Stage_00052780 *stage;
    char unknown_fbc[4];
    int unknown_fc0;
    char unknown_fc4[0x7c];
    Level_00052780 *level;
    int *ids;

    void func_0004C9C0();
    void func_0004D880();
    void func_00052780();
};

// State handler 30 of the table at 0x1F9888: runs func_0004C9C0 and func_000FEB30(-1, 0), sets the game's entries
// 0x193 to 0x196 to -1 and 0x197 to 0; with object 0xc, has the node named for the stage's course aim at what object
// 0xc holds (+0xca4, func_0006CB20) and turns object 0xc towards the course entry's matrix position (func_000A6270, 7).
// Then makes node 0x1dde (Object_0006CEE0) for the stage, runs func_000F7AF0(0) and func_0004D880, sets +0xfc0 to 2
// and goes to state 0x1f.
void Object_0004ABA0::func_00052780()
{
    func_0004C9C0();
    func_000FEB30(-1, 0);
    data_0022FCE0->func_000127C0(0x193, -1);
    data_0022FCE0->func_000127C0(0x194, -1);
    data_0022FCE0->func_000127C0(0x195, -1);
    data_0022FCE0->func_000127C0(0x196, -1);
    data_0022FCE0->func_000127C0(0x197, 0);
    Object_000A6340 *player = (Object_000A6340 *)data_0022FCE0->func_000128C0(0xc);
    if (player) {
        char *held = (char *)data_0022FCE0->func_000128C0(player->holder);
        if (held) {
            Object_0006CE00 *node = (Object_0006CE00 *)data_0022FCE0->func_000128C0(ids[stage->course]);
            if (node)
                node->func_0006CB20((Vector3 *)(held + 0xca4));
        }
        Vector3 position;
        func_001BA9C0();
        func_001BA8F0(&level->courses[stage->course].matrix);
        func_001BAB20(&position, 0);
        func_001BAA50();
        player->func_000A6270(&position, 7, 0);
    }
    new Object_0006CEE0(this, 0x1dde, 0x10, stage->kind, level->courses[stage->course].value,
                        (int)&level->courses[stage->course].matrix, (int)unknown_2a0);
    func_000F7AF0(0.0f);
    func_0004D880();
    unknown_fc0 = 2;
    state = 0x1f;
}
