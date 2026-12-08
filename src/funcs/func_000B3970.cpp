/* sym: ?func_00011C90_1@Object_000B3200@@UAEXXZ = 0x000B3970 */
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

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Touch_000B94B0 {
    int busy;
    char unknown_04[4];
    Vector3 motion;
    char unknown_14[0x18];
    Vector3 direction;
    Touch_000B94B0 *next;
};

struct Info_000B99E0 {
    char unknown_00[0xc];
    int heading;
    Vector3 motion;
    float speed;
    Vector3 direction;
    float cross;
};

struct Face_000BFA20 {
    char unknown_00[0x24];
    unsigned char kind;
    char unknown_25[0xe3];
};

struct Shape_000EC910 {
    Face_000BFA20 *faces;
    unsigned int first;
    char unknown_08[0xc];
    unsigned int second;
    char unknown_18[0xc];
};

struct Sphere_000EC910;

struct Contact_000C4A90 {
    char unknown_00[0x24];
    unsigned char kind;
    char unknown_25[0x17];
    Vector3 push;
    char unknown_48[0x18];
    Vector3 edgePush;
};

struct Hits_000C4C60 {
    Contact_000C4A90 *contacts;
    unsigned int count;
    Contact_000C4A90 *others;
    unsigned int otherCount;
};

struct Object_00016200 {
    int func_0001B5C0(Shape_000EC910 *shape, Sphere_000EC910 *sphere, int radius, int *hit, int mask, int limit);
    int func_000194B0(Hits_000C4C60 *hits, Contact_000C4A90 **nearest);
};

extern Object_00016200 data_0022FCE8;

int func_000B99E0(Touch_000B94B0 **touches, Info_000B99E0 *info);
void __fastcall func_0014CCF0(Vector3 *out, const Vector3 *in, int angle);
float func_0014C7F0(float value);
int func_000BA800(int bank, int kind, int sound, void *position, int handle);

struct Object_000B3200 : Node {
    virtual void func_00011C90_1();

    char unknown_040[4];
    unsigned int flags_44;
    char unknown_048[4];
    unsigned int state;
    int seen;
    int posed;
    char unknown_058[0x34];
    int sound;
    char unknown_090[4];
    float lift;
    float push;
    char unknown_09c[0x24];
    int bank;
    int soundHandle;
    char unknown_0c8[4];
    void *active;
    void *first;
    char unknown_0d4[0x20];
    Vector3 position;
    char unknown_100[0x18];
    Vector3 center;
    Vector3 previous;
    Vector3 velocity;
    int radius;
    char unknown_140[0x6c];
    Shape_000EC910 shape;
    Hits_000C4C60 hits;
    char unknown_1e0[0xc];
    Touch_000B94B0 *touches;
};

// Slot 2 of Object_000B3200: state 1 launches on touch speed > 0.4 with sideways velocity and sound;
// states 3 and 5 resolve world collision via func_0001B5C0/func_000194B0, zeroing velocity on kind&3 hits.
void Object_000B3200::func_00011C90_1()
{
    switch (state) {
    case 1:
        if (seen && posed) {
            Vector3 side;
            Info_000B99E0 info;
            if (func_000B99E0(&touches, &info) == 1 && info.speed > 0.4f) {
                if (info.cross < 0.0f) {
                    func_0014CCF0(&side, &info.motion, 0x4000);
                } else {
                    func_0014CCF0(&side, &info.motion, -0x4000);
                }
                float up = 1.0f - info.cross;
                float vx = side.x * up * info.speed;
                velocity.x = vx * push;
                if (info.speed > 0.5f) {
                    velocity.y = func_0014C7F0(up * lift * info.speed);
                } else {
                    velocity.y = func_0014C7F0(up * info.speed);
                }
                float vz = side.z * up * info.speed;
                velocity.z = vz * push;
                state = 3;
                if (flags_44 & 0x20000000) {
                    flags_44 &= ~0x20000000;
                    active = first;
                }
                if (sound != -1) {
                    soundHandle = func_000BA800(bank, 0, sound, &position, soundHandle);
                }
            }
        }
        break;
    case 3:
    case 5:
        if ((shape.first > 0 || shape.second > 0) &&
            data_0022FCE8.func_0001B5C0(&shape, (Sphere_000EC910 *)&center, radius, (int *)&hits, 0xffff, -1)) {
            Contact_000C4A90 *nearest;
            if (data_0022FCE8.func_000194B0(&hits, &nearest)) {
                Contact_000C4A90 *contact = nearest;
                position.x += contact->edgePush.x;
                position.y += func_0014C7F0(contact->edgePush.y);
                position.z += contact->edgePush.z;
            } else {
                Contact_000C4A90 *contact = nearest;
                position.x += contact->push.x;
                if (contact->kind & 3) {
                    position.y += func_0014C7F0(contact->push.y);
                }
                position.z += contact->push.z;
            }
            for (unsigned int i = 0; i < shape.first; i++) {
                if (shape.faces[i].kind & 3) {
                    velocity.x = 0.0f;
                    velocity.y = 0.0f;
                    velocity.z = 0.0f;
                    if (state == 3) {
                        state = 5;
                    }
                    if (state == 5) {
                        state = 1;
                    }
                }
            }
        }
        previous = center;
        break;
    }
    seen = 0;
    posed = 0;
}
