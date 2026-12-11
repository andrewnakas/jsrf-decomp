struct Frame_000479D0;
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Sphere_0005BCE0 {
    Vector3 center;
    float radius;
};

// The part at 0xc of a model: a point at 0x54.
struct Part_000E7790 {
    char unknown_00[0x54];
    Vector3 point;
};

struct Object_00047470 {
    virtual ~Object_00047470();
    virtual void slot1();
    virtual void func_00047470(void *first, void *second, Frame_000479D0 *frame);
    virtual void slot3();
    virtual void func_00047540();
    virtual void func_00047690(int first, int second);

    char unknown_04[8];
    Part_000E7790 *part;
    char unknown_10[0x14];
    unsigned int flags;
    char unknown_28[0x34];
    int value_5c;
};

// The object at data_00257CE8 (func_00157F10 is the engine's).
struct Object_00157F10 {
    int func_000C1340(Object_00047470 *model, Sphere_0005BCE0 *sphere, float nearDepth, float farDepth, float scale);
    void func_000C1690(int key);
    void func_000C1730(int *key);
};

extern Object_00157F10 *data_00257CE8;

void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);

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

struct Desc_000E5380;

// The second base (table 0x1CE1B8), two slots.
struct Object_000C60C0 {
    virtual void func_000C6090(Object_000C60C0 *previous, Desc_000E5380 *owner, int index);
    virtual void func_000C60C0();
};

// The class whose tables are at 0x1CEDF0 (Node) and 0x1CEDE8 (Object_000C60C0 at +0x44); the objects are chained

// The class with Node and Object_000C60C0 (at +0x44) bases that func_000E7A60 builds.
struct Object_000E7770 : Node, Object_000C60C0 {
    virtual void func_00011C90();
    void func_000E7790();

    Vector3 position;
    int angles[3];
    char unknown_060[0x18];
    Sphere_0005BCE0 sphere;
    int value_88;
    char unknown_08c[0x3c];
    Object_00047470 *model;
    char unknown_0cc[4];
    int value_d0;
    int value_d4;
    char unknown_0d8[0x24];
    int key;
    int pending;
};

// In the frame placed at the position: releases a pending key (0xfc, 0x100) and hands it to data_00257CE8
// (func_000C1690); the sphere at 0x78 is centred on the model's point; when func_000C1340 finds it visible, the
// model's flag 0x10 is cleared and set again for 1 and 2 and cleared otherwise, and the model is drawn (slot 5,
// with 0xd0 and 0xd4) turned by the angles at 0x54 with 0x88 at its 0x5c.
void Object_000E7770::func_000E7790()
{
    func_001BAAA0(&position.x);
    if (pending) {
        data_00257CE8->func_000C1730(&key);
        pending = 0;
    }
    data_00257CE8->func_000C1690(key);
    func_001BAB20(&sphere.center, &model->part->point);
    int visible = data_00257CE8->func_000C1340(model, &sphere, 100.0f, 300.0f, 500.0f);
    if (visible) {
        if (visible == 1) {
            model->flags &= ~0x10;
            model->flags |= 0x10;
        } else if (visible == 2) {
            model->flags &= ~0x10;
            model->flags |= 0x10;
        } else {
            model->flags &= ~0x10;
        }
        func_001BB330(angles[1] + 0x8000);
        func_001BB2E0(angles[0]);
        func_001BB380(angles[2]);
        model->value_5c = value_88;
        model->func_00047690(value_d0, value_d4);
    }
}
