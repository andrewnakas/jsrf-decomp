/* sym: ?func_00011C90@Object_000B7440@@UAEXXZ = 0x000B7870 */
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

struct Box_00017CC0 {
    Vector3 min;
    Vector3 max;
};

struct Item_00016260 {
    int unknown_00;
    int value;
    Box_00017CC0 box;
    int unknown_20[8];
    Item_00016260 *next;
};

struct Part_00017F60 {
    Vector3 center;
    float radius;
    Vector3 extent;
    char unknown_1c[8];
};

struct Object_00016200 {
    void func_00016260(Item_00016260 *item, int value);
    void func_00017D90(Box_00017CC0 *box, const Vector3 *points, unsigned int count, float radius);
};

extern Object_00016200 data_0022FCE8;

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Motion_0005F060 {
    short unknown_00;
    short frames;
};

void func_0005EC20(void *target, int first, int second, int third, int fourth, Motion_0005F060 *blend,
                   float blendFrame, float weight);
float __fastcall func_0014C640(int angle);
unsigned int func_0014C690(float value);
float func_0014C7F0(float value);

struct Model_00101A70 {
    char unknown_00[8];
    void *target;
};

struct Params_000BAC60 {
    Vector3 position;
    int angles[3];
    float scale[3];
    unsigned int model;
};

// The object the id at 0x200 names (only the fields used here).
struct Target_000B76A0 {
    char unknown_000[0x31c];
    Vector3 position;
    float distance;
    int pitch[3];
};

struct Object_000B7440 : Node {
    virtual void func_00011C90();

    char unknown_040[4];
    unsigned int flags_44;
    unsigned int ticks;
    unsigned int state;
    Params_000BAC60 placement;
    unsigned int flags_78;
    char unknown_07c[4];
    int link;
    char unknown_084[4];
    float gravity;
    char unknown_08c[4];
    float slowZ;
    float slowX;
    char unknown_098[0xc];
    float degrees[3];
    float tilt[3];
    unsigned int duration;
    char unknown_0c0[0xc];
    Model_00101A70 *model;
    Motion_0005F060 *active;
    Motion_0005F060 *first;
    Motion_0005F060 *second;
    Motion_0005F060 *third;
    float time;
    float blendFrame;
    float weight;
    Vector3 position;
    float height;
    int angles[3];
    float scale[3];
    Vector3 previous;
    Vector3 center;
    Vector3 velocity;
    float size;
    int turn[3];
    int alpha;
    char unknown_14c[0x40];
    int value_18c;
    char unknown_190[4];
    Item_00016260 shape;
    char unknown_1d8[0x10];
    Part_00017F60 *parts;
    char unknown_1ec[0x14];
    int targetId;

    void func_000B76A0();
};

// Slot 1: state 0 resets the node to its placement (angles, scale, degrees turned into angle units), state 2 follows
// the object the id at 0x200 names until its duration runs out and then launches (func_000B76A0, state 3). State 3
// falls under gravity (no faster than the size), tilts towards its rest angles or rolls with its speed and, once it
// stops moving, blends from the third motion into the second (state 4) or goes straight to state 5 or 6. States 4 and
// 5 step the blend and the second motion, state 6 fades the alpha out (state 7).
void Object_000B7440::func_00011C90()
{
    Target_000B76A0 *target = (Target_000B76A0 *)data_0022FCE0->func_000128C0(targetId);
    switch (state) {
    case 0:
        state = 1;
        for (int i = 0; i < 3; i++) {
            float degree = degrees[i];
            angles[i] = placement.angles[i];
            scale[i] = placement.scale[i];
            turn[i] = (int)(degree * 182.04445f);
        }
        position.x = placement.position.x;
        position.y = placement.position.y;
        position.z = placement.position.z;
        previous.x = placement.position.x;
        previous.y = placement.position.y;
        previous.z = placement.position.z;
        center.x = placement.position.x;
        center.y = placement.position.y;
        center.z = placement.position.z;
        velocity.x = 0;
        velocity.y = 0;
        velocity.z = 0;
        height = 0;
        alpha = 0xff;
        ticks = 0;
        value_18c = 0;
        shape.unknown_00 = 0xf;
        time = 0;
        break;
    case 2:
        ticks++;
        for (int i = 0; i < 3; i++) {
            placement.angles[i] = target->pitch[i];
        }
        placement.position.x = target->position.x;
        placement.position.y = target->position.y;
        placement.position.z = target->position.z;
        placement.position.y -= target->distance;
        if (ticks >= duration - 1) {
            ticks = 0;
            state = 3;
            func_000B76A0();
            data_0022FCE8.func_00017D90(&shape.box, &previous, 1, parts->radius);
            data_0022FCE8.func_00016260(&shape, -1);
        }
        break;
    case 3: {
        velocity.y -= gravity;
        flags_44 |= 0x40000000;
        float limit = size * -1.0f;
        if (velocity.y <= limit) {
            velocity.y = limit;
        }
        position.x += velocity.x;
        position.y = velocity.y + position.y;
        position.z = velocity.z + position.z;
        if (func_0014C7F0(previous.x - position.x) <= 0.01f && func_0014C7F0(previous.y - position.y) <= 0.01f &&
            func_0014C7F0(previous.z - position.z) <= 0.01f) {
            velocity.x = 0;
            velocity.y = 0;
            velocity.z = 0;
            if (!second) {
                state = 6;
            } else if (!first) {
                active = first;
                state = 5;
            } else {
                blendFrame = time;
                active = third;
                time = 0;
                weight = 0;
                func_0005EC20(model->target, (int)third, 0, (int)first, *(int *)&blendFrame, second, 0.0f, weight);
                state = 4;
            }
            break;
        }
        if (!first) {
            if (!(flags_78 & 0x20000000)) {
                if (func_0014C7F0(velocity.z) >= slowZ) {
                    float stepZ = (int)func_0014C690(velocity.z) * 5.0f;
                angles[0] += (int)(stepZ * 182.04445f);
                } else {
                    int angle = angles[0];
                    int delta = -angle - (int)(tilt[0] * -182.04445f);
                    if (delta > 0x222) {
                        angles[0] = angle + 0x38e;
                    } else if (delta < -0x222) {
                        angles[0] = angle - 0x38e;
                    }
                }
                if (func_0014C7F0(velocity.x) >= slowX) {
                    float stepX = (int)func_0014C690(velocity.x) * -5.0f;
                    angles[2] += (int)(stepX * 182.04445f);
                } else {
                    int angle = angles[2];
                    int delta = -angle - (int)(tilt[2] * -182.04445f);
                    if (delta > 0x222) {
                        angles[2] = angle + 0x38e;
                    } else if (delta < -0x222) {
                        angles[2] = angle - 0x38e;
                    }
                }
                int angle = angles[1];
                int delta = -angle - (int)(tilt[1] * -182.04445f);
                if (delta > 0x222) {
                    angles[1] = angle + 0x38e;
                } else if (delta < -0x222) {
                    angles[1] = angle - 0x38e;
                }
            } else {
                float stepZ = (int)func_0014C690(velocity.z) * 5.0f;
                angles[0] += (int)(stepZ * 182.04445f);
                float stepX = (int)func_0014C690(velocity.x) * -5.0f;
                angles[2] += (int)(stepX * 182.04445f);
            }
        }
        previous.x = position.x;
        previous.y = position.y;
        previous.z = position.z;
        if (!(flags_78 & 0x20000000)) {
            data_0022FCE8.func_00017D90(&shape.box, &previous, 1, parts->radius);
            shape.unknown_00 = 0xffff;
            data_0022FCE8.func_00016260(&shape, -1);
        }
        height = func_0014C640(angles[0]) * func_0014C7F0(size * 0.7072136f);
        height = size - func_0014C7F0(height);
        if (link == -1) {
            break;
        }
        time += 1.0f;
        float last = active->frames - 1.0f;
        if (time >= last) {
            if (!(flags_78 & 0x80000000)) {
                time = last;
            } else {
                time = 0;
            }
        }
        break;
    }
    case 4:
        func_0005EC20(model->target, (int)third, 0, (int)first, *(int *)&blendFrame, second, 0.0f, weight);
        weight += 0.2f;
        if (weight >= 1.0f) {
            active = second;
            state = 5;
        }
        break;
    case 5: {
        time += 1.0f;
        float last = second->frames - 1.0f;
        if (time >= last) {
            time = last;
            state = 6;
        }
        break;
    }
    case 6:
        alpha -= 5;
        if (alpha < 0) {
            alpha = 0;
            state = 7;
        }
        break;
    }
}
