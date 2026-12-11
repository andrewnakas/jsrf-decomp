/* sym: ?func_00011C90_1@Object_000AA4B0@@UAEXXZ = 0x000AAB90 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();

    char unknown_04[0x3c];
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Object_000607B0 {
    void func_000607B0(int key);
    int func_000651E0(int kind, void *position, Vector3 *direction);
};

struct Object_00066980 {
    float func_00066950();
};

extern Object_00066980 data_00257C80;

struct Shape_000EC910 {
    void *faces;
    unsigned int first;
    char unknown_08[0xc];
    unsigned int second;
    char unknown_18[0xc];
};

struct Sphere_000EC910;

struct Contact_000C4A90 {
    char unknown_00[0x3c];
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

float __fastcall func_0014C6B0(const Vector3 *v);
int func_000BA800(int bank, int kind, int sound, void *position, int handle);
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC50(int *angles, int order);

struct Touch_000AAB90 {
    int busy;
    char unknown_04[4];
    Vector3 motion;
    char unknown_14[0x18];
    union {
        Vector3 direction;
        unsigned int dirBits[3];
    };
    Touch_000AAB90 *next;
};

struct RadiusInfo_000AAB90 {
    char unknown_00[0xc];
    int radius;
};

struct Item_000AAB90 {
    unsigned int flags_00;
    int unknown_04;
    int state;
    int seen;
    int posed;
    char unknown_14[0x2c];
    int fxKind_40;
    int fxKind_44;
    int sound_48;
    char unknown_4c[0xc];
    unsigned int flags_58;
    Vector3 offset_5c;
    char unknown_68[0x10];
    int fxKey_78;
    int fxKey_7c;
    int bank;
    int soundHandle;
    Vector3 position;
    int angles[3];
    char unknown_a0[0xc];
    Vector3 center;
    Vector3 previous;
    Vector3 velocity;
    char unknown_d0[0x7c];
    Shape_000EC910 shape;
    Hits_000C4C60 hits;
    char unknown_180[0xc];
    Touch_000AAB90 *touches;
    char unknown_190[0x14];
    RadiusInfo_000AAB90 *info;
    char unknown_1a8[0x14];
};

struct Object_000AA4B0 : Node {
    virtual void func_00011C90_1();

    char unknown_40[4];
    Item_000AAB90 *items;
    unsigned int count;
};

// Slot 2 of Object_000AA4B0: steps each destructible/launchable item (state 1 reacts to touches with
// speed > 0.1 and spawns effects; state 3 resolves world collision, spawns break effect/sound, and enters state 4).
void Object_000AA4B0::func_00011C90_1()
{
    for (unsigned int i = 0; i < count; i++) {
        switch (items[i].state) {
        case 1:
            if (items[i].seen && items[i].posed) {
                for (Touch_000AAB90 *touch = items[i].touches; touch; touch = touch->next) {
                    if (touch->busy == 0 || touch->busy == 1) {
                        float speed = func_0014C6B0(&touch->motion);
                        if (speed > 0.1f) {
                            if (touch->dirBits[0] != 0xffc00000) {
                                items[i].velocity.x = speed * touch->direction.x * -2.0f;
                                if (items[i].velocity.x >= 2.0f) {
                                    items[i].velocity.x = 2.0f;
                                }
                            }
                            if (touch->dirBits[1] != 0xffc00000) {
                                items[i].velocity.y = speed;
                                if (items[i].velocity.y >= 2.0f) {
                                    items[i].velocity.y = 2.0f;
                                }
                                float scale = data_00257C80.func_00066950();
                                items[i].velocity.y *= scale;
                            }
                            if (touch->dirBits[2] != 0xffc00000) {
                                items[i].velocity.z = speed * touch->direction.z * -2.0f;
                                if (items[i].velocity.z >= 2.0f) {
                                    items[i].velocity.z = 2.0f;
                                }
                            }
                            if (items[i].flags_58 & 0x80000000) {
                                items[i].flags_00 |= 0x80000000;
                                Object_000607B0 *fx = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
                                items[i].fxKey_78 = fx->func_000651E0(items[i].fxKind_40, &items[i].position, 0);
                                items[i].state = 4;
                            } else {
                                if (items[i].fxKind_44 != -1) {
                                    Vector3 point;
                                    func_001BA9C0();
                                    func_001BAAA0(&items[i].position.x);
                                    func_001BAC50(items[i].angles, 0);
                                    func_001BAB20(&point, &items[i].offset_5c);
                                    func_001BAA50();
                                    Object_000607B0 *fx = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
                                    if (fx) {
                                        items[i].fxKey_7c = fx->func_000651E0(items[i].fxKind_44, &point, 0);
                                    }
                                }
                                items[i].state = 3;
                            }
                            break;
                        }
                    }
                }
            }
            break;
        case 3:
            if ((items[i].shape.first > 0 || items[i].shape.second > 0) &&
                data_0022FCE8.func_0001B5C0(&items[i].shape, (Sphere_000EC910 *)&items[i].center, items[i].info->radius,
                                            (int *)&items[i].hits, 0xffff, -1)) {
                Contact_000C4A90 *nearest;
                if (data_0022FCE8.func_000194B0(&items[i].hits, &nearest)) {
                    Contact_000C4A90 *contact = nearest;
                    items[i].position.x += contact->edgePush.x;
                    items[i].position.y += contact->edgePush.y;
                    items[i].position.z += contact->edgePush.z;
                } else {
                    Contact_000C4A90 *contact = nearest;
                    items[i].position.x += contact->push.x;
                    items[i].position.y += contact->push.y;
                    items[i].position.z += contact->push.z;
                }
                items[i].velocity.x = 0.0f;
                items[i].velocity.y = 0.0f;
                items[i].velocity.z = 0.0f;
                items[i].flags_00 |= 0x80000000;
                Object_000607B0 *fx = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
                if (fx && items[i].fxKey_7c != -1) {
                    fx->func_000607B0(items[i].fxKey_7c);
                }
                fx->func_000651E0(items[i].fxKind_40, &items[i].position, 0);
                if (items[i].sound_48 != -1) {
                    items[i].soundHandle = func_000BA800(items[i].bank, 0, 0, &items[i].position, items[i].soundHandle);
                }
                items[i].state = 4;
            }
            items[i].previous = items[i].center;
            break;
        }
        items[i].seen = 0;
        items[i].posed = 0;
    }
}
