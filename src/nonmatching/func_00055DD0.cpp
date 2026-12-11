/* fuzzy: 93.2 */
/* sym: ?func_00011C90_2@Object_00050B70@@UAEXXZ = 0x00055DD0 */
/* sym: ??0Object_00050C90@@QAE@PAUNode@@HIPBUVector3@@1PBH@Z = 0x00050BD0 */
/* sym: ??0Object_00012170@@QAE@PAUNode@@HI@Z = 0x00012170 */
/* sym: ??1Object_00050D20@@UAE@XZ = 0x00050D20 */
/* sym: ?func_00011C80_1@Object_00050D20@@UAEXH@Z = 0x00050D30 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void *func_000128C0(int id);
    int func_000128E0(int first, int last);
};

extern Game *data_0022FCE0;

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);

struct Node {
    Node(Node *owner, int id, unsigned int flags);
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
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

struct Object_00050D20 : Object_00012170 {
    Object_00050D20(Node *owner, int id, unsigned int flags) : Object_00012170(owner, id, flags)
    {
        unknown_98 = 0;
    }
    virtual ~Object_00050D20();
    virtual void func_00011C80_1(int argument);

    int unknown_98;
};

struct Object_00050C90 : Node {
    Object_00050C90(Node *owner, int id, unsigned int flags, const Vector3 *first, const Vector3 *second, const int *angles);

    char unknown_44[0x34];
};

struct Object_000800D0 {
    void *vtable;
    void *block;
    int id;

    void func_000800D0(int mode);
    void func_00080150(int first, int second, int third);
    int func_000801F0();
};

struct Holder_00055DD0 {
    char unknown_000[0x8d4];
    int playerId;
};

struct Player_00055DD0 {
    char unknown_000[0xca4];
    float position[3];
    char unknown_cb0[0x18];
    int angles[3];
    char unknown_cd4[0x30];
    Vector3 point;
};

struct Object_00050B70 : Node {
    virtual ~Object_00050B70();
    virtual void func_00011C90_2();

    int step;
    Object_000800D0 *part;
    int spawnedId;
    Vector3 *position;
    int *rotation;
};

// Slot 4 of Object_00050B70: 3-step sequence driving the part at +0x48 (mode 0xbf/0xc0), creating an
// Object_00050D20 child in step 0, spawning an Object_00050C90 in step 1, and unlinking itself in step 2.
void Object_00050B70::func_00011C90_2()
{
    switch (step) {
    case 0:
        part->func_000800D0(0xbf);
        part->func_00080150(1, 5, 0xc);
        new Object_00050D20(this, -1, 1);
        step++;
        break;
    case 1:
        if (part->func_000801F0()) {
            spawnedId = data_0022FCE0->func_000128E0(0xd2, 0xe6);
            Vector3 a;
            a = *position;
            Vector3 b;
            b.x = 0.0f;
            b.y = 1.0f;
            b.z = 1.0f;
            Vector3 offset;
            offset.x = 0.0f;
            offset.y = 1.38888884f;
            offset.z = 0.0f;
            Holder_00055DD0 *holder = (Holder_00055DD0 *)data_0022FCE0->func_000128C0(part->id);
            if (holder) {
                Player_00055DD0 *player = (Player_00055DD0 *)data_0022FCE0->func_000128C0(holder->playerId);
                if (player) {
                    a.x = player->point.x;
                    a.y = player->point.y;
                    a.z = player->point.z;
                    func_001BAA00();
                    func_001BAAA0(player->position);
                    func_001BB2E0(player->angles[0]);
                    func_001BB380(player->angles[2]);
                    func_001BB330(player->angles[1] + 0x8000);
                    func_001BAC00(&b, &offset);
                    func_001BAA50();
                    new Object_00050C90(this, spawnedId, 0, &a, &b, player->angles);
                }
            }
            part->func_000800D0(0xc0);
            part->func_00080150(1, 5, 9);
            step++;
        } else {
            part->func_000800D0(0xbf);
        }
        break;
    case 2:
        if (part->func_000801F0()) {
            func_00011BE0(this);
            func_00011C20(child);
        }
        part->func_000800D0(0xc0);
        break;
    }
}
