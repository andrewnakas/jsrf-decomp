/* sym: ?func_00011C80@Object_000C7910@@UAEXH@Z = 0x000C74B0 */
/* const: 0x40000 */
struct Node {
    virtual ~Node();
    virtual void func_00011C80(int argument);

    char unknown_04[0xc];
    float depth;
    char unknown_14[0x30];
};

struct Desc_000E5380;

// The second base (table 0x1CE1B8), two slots.
struct Object_000C60C0 {
    virtual void func_000C6090(Object_000C60C0 *previous, Desc_000E5380 *owner, int index);
    virtual void func_000C60C0();
};

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Sphere_0005BCE0 {
    Vector3 center;
    float radius;
};

// The model's frame data: a point at 0x54.
struct Frame_000C7720 {
    char unknown_00[0x54];
    Vector3 point;
};

// A model: slot 5 draws it; flags at 0x24, the fade at 0x58, the colour at 0x5c and two words at 0x74 and 0x7c.
struct Object_00047470 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void draw(void *motion, int value);

    char unknown_04[8];
    Frame_000C7720 *frame;
    char unknown_10[0x14];
    unsigned int flags;
    char unknown_28[0x30];
    float fade;
    int colour;
    char unknown_60[0x14];
    int value_74;
    char unknown_78[4];
    int value_7c;
};

struct Object_000C1440 {
};

// The object at data_00257CE8 (func_00157F10 is the engine's).
struct Object_00157F10 : Object_000C1440 {
    int func_000C1340(Object_00047470 *model, Sphere_0005BCE0 *sphere, float close, float middle, float distant);
    void func_000C1690(int key);
    void func_000C1730(int *key);
    void func_000C1770(int key);
};

extern Object_00157F10 *data_00257CE8;

// The camera object at data_00257CE4: its turn at 0xc8.
struct Object_000C1270 {
    char unknown_00[0xc8];
    int angle;
};

extern Object_000C1270 *data_00257CE4;

struct Device_00251D6C {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual void __stdcall slot22();
    virtual void __stdcall slot23();
    virtual void __stdcall slot24();
    virtual void __stdcall slot25();
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28();
    virtual void __stdcall slot29();
    virtual void __stdcall slot30();
    virtual void __stdcall slot31();
    virtual void __stdcall slot32();
    virtual void __stdcall slot33();
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36();
    virtual void __stdcall slot37();
    virtual void __stdcall slot38();
    virtual void __stdcall slot39();
    virtual void __stdcall slot40();
    virtual void __stdcall slot41();
    virtual void __stdcall slot42();
    virtual void __stdcall slot43();
    virtual void __stdcall slot44();
    virtual void __stdcall slot45();
    virtual void __stdcall slot46();
    virtual void __stdcall slot47();
    virtual void __stdcall slot48();
    virtual void __stdcall slot49();
    virtual void __stdcall slot50();
    virtual void __stdcall slot51();
    virtual void __stdcall slot52();
    virtual void __stdcall slot53();
    virtual void __stdcall slot54();
    virtual void __stdcall slot55();
    virtual void __stdcall slot56();
    virtual void __stdcall slot57();
    virtual void __stdcall slot58();
    virtual void __stdcall slot59();
    virtual void __stdcall slot60();
    virtual void __stdcall slot61();
    virtual void __stdcall slot62();
    virtual void __stdcall slot63();
    virtual void __stdcall slot64();
    virtual void __stdcall slot65();
    virtual void __stdcall slot66();
    virtual void __stdcall slot67();
    virtual void __stdcall slot68();
    virtual void __stdcall slot69();
    virtual void __stdcall slot70();
    virtual void __stdcall slot71();
    virtual void __stdcall slot72();
    virtual void __stdcall slot73();
    virtual void __stdcall slot74(int source, int destination);
};

extern Device_00251D6C *data_00251D6C;

// The three distances a model is drawn at.
struct Distances_000C7720 {
    char unknown_00[0x30];
    float close;
    float middle;
    float distant;
};

struct Owner_000C7720 {
    char unknown_00[0x30];
    Distances_000C7720 *distances;
};

struct Holder_000C74B0 {
    char unknown_00[0x9c];
    int kind_9c;
};

void __fastcall func_001BA9C0();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAA50();

// The class whose tables are at 0x1CE1C8 (Node) and 0x1CE1C0 (Object_000C60C0 at +0x44).
struct Object_000C7910 : Node, Object_000C60C0 {
    virtual void func_00011C80(int argument);

    Vector3 position;
    int angles[3];
    char unknown_060[0x18];
    Sphere_0005BCE0 bounds;
    int colour;
    char unknown_08c[4];
    unsigned int flags;
    char unknown_094[4];
    int key_098;
    int pending_09c;
    char unknown_0a0[0x10];
    Holder_000C74B0 *holder_0b0;
    char unknown_0b4[8];
    int mode;
    char unknown_0c0[0xb0];
    int level;
    char unknown_174[4];
    float fade;
    char unknown_17c[8];
    Object_00047470 *model;
    Object_00047470 *shadow;
    char unknown_18c[0x10];
    void *motion_19c;
    char unknown_1a0[0x214];
    Owner_000C7720 *owner;
    int effect_3b8;
    int value_3bc;
    int value_3c0;
};

// Slot 3 (draw pass): pass 7 transforms the model bounds point and updates depth; pass 8 updates the sound key,
// evaluates LOD via func_000C1340, toggles model flag 0x10 unless holder kind is 0x1c, applies effect/fade/colour,
// draws the model and optionally its camera-aligned shadow.
void Object_000C7910::func_00011C80(int argument)
{
    func_001BAAA0(&position.x);
    switch (argument) {
    case 8: {
        if (pending_09c) {
            data_00257CE8->func_000C1730(&key_098);
            pending_09c = 0;
            key_098 = -1;
        }
        data_00257CE8->func_000C1690(key_098);
        if (flags & 0x100) {
            level = 0;
            return;
        }
        func_001BA9C0();
        func_001BB330(angles[1] + 0x8000);
        if ((flags & 0x2000000) || mode == 0x17) {
            func_001BB2E0(angles[0]);
            func_001BB380(angles[2]);
        }
        level = data_00257CE8->func_000C1340(model, &bounds, owner->distances->close, owner->distances->middle,
                                             owner->distances->distant);
        if (level == 0) {
            flags |= 0x40000;
            func_001BAA50();
            return;
        }
        flags &= ~0x40000;
        if (holder_0b0->kind_9c != 0x1c) {
            if (level == 1) {
                model->flags &= ~0x10;
                model->flags |= 0x10;
            } else if (level == 2) {
                model->flags &= ~0x10;
                model->flags |= 0x10;
            } else {
                model->flags &= ~0x10;
            }
        }
        if ((flags & 0x8000) && !(flags & 0x1000)) {
            data_00257CE8->func_000C1770(effect_3b8);
        }
        model->fade = fade * model->fade;
        model->colour = colour;
        Object_00047470 *drawn = model;
        if (!(flags & 0x1000)) {
            drawn->value_74 = value_3bc;
            drawn->value_7c = value_3c0;
            drawn->draw(motion_19c, 0);
        } else {
            drawn->draw(motion_19c, 0);
        }
        func_001BAA50();
        if (shadow && (level == 1 || level == 2) && !(flags & 0x2000000) && mode != 0x17) {
            func_001BB330(data_00257CE4->angle);
            data_00251D6C->slot74(0x306, 0);
            shadow->draw(0, 0);
            data_00251D6C->slot74(0x302, 0x303);
        }
        break;
    }
    case 7:
        func_001BAB20(&bounds.center, &model->frame->point);
        depth = bounds.center.z;
        break;
    }
}
