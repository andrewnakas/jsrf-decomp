/* const: 0x200000 */
/* const: 0x100000 */
/* const: 0x80000 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Node {
    virtual ~Node();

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
    Node *drawNext;
    Node **drawLink;
    Node ***drawTail;
};

// A collision model: its part count at 0x5c.
struct Model_000178B0 {
    char unknown_00[0x5c];
    unsigned int count;
};

// A motion: its frame count at +0x2.
struct Motion_0005F060 {
    short unknown_00;
    short frames;
};

struct Item_00016200 {
    char unknown_00[4];
};

// The first part of a mesh: its place and a second point at 0x10.
struct Part_000AF860 {
    Vector3 position;
    int unknown_0c;
    Vector3 point;
};

struct Mesh_00017F60 {
    Part_000AF860 *parts;
    unsigned int count;
    float bounds[4];
};

// With an extra model: eight corner points and a centre at 0x60.
struct Mesh_000181F0 {
    Vector3 *points;
    unsigned int count;
    float bounds[4];
};

// A draw item for a mesh (kind 0x800).
struct Item_000162A0 {
    unsigned int kind;
    int value;
    void *mesh;
    char unknown_0c[0x18];
};

struct Object_00016200 {
    void func_0001D940(void **reference);
    void func_00016240(Item_00016200 *item);
    void func_000162A0(Item_000162A0 *item);
    void func_00016320(Item_000162A0 *item);
    void func_000178B0(Model_000178B0 *model, Motion_0005F060 *motion, float time);
    void func_00017F60(Mesh_00017F60 *mesh);
    void func_000181F0(Mesh_000181F0 *mesh);
};

extern Object_00016200 data_0022FCE8;

struct Object_0006A960 {
    int func_0006AAA0(Vector3 *position, int hint);
    float func_0006AC40(Vector3 *position, int hint);
};

extern Object_0006A960 data_0020C6C0;

void func_001BA8A0();
void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BB270(float *scale);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB330(int angle);
int func_000BA800(int bank, int kind, int sound, void *position, int handle);

// One of the node's entries (0x1e0 bytes).
struct Entry_000B1770 {
    int used;
    int kind;
    unsigned int flags;
    float origin[3];
    int originAngles[3];
    float scale[3];
    char unknown_030[4];
    unsigned int options;
    char unknown_038[0xc];
    int visual;
    char unknown_048[0x1c];
    int sound;
    char unknown_068[4];
    int cell;
    float height;
    int ready;
    int armed;
    char unknown_07c[4];
    int bank;
    int handle;
    float speed;
    char unknown_08c[4];
    Motion_0005F060 *motion;
    char unknown_094[4];
    float time;
    char unknown_09c[0xc];
    Vector3 position;
    int angles[3];
    float savedScale[3];
    float savedPosition[3];
    float startPosition[3];
    Vector3 turn;
    int spin;
    int alpha;
    char unknown_0f8[0x40];
    int value_138;
    int value_13c;
    int value_140;
    int state;
    char unknown_148[0xc];
    Item_000162A0 secondItem;
    Mesh_00017F60 secondMesh;
    Vector3 *extra;
    Item_000162A0 firstItem;
    Mesh_000181F0 firstMesh;
    char unknown_1d0[4];
    Model_000178B0 *model;
    Item_00016200 item;
    char unknown_1dc[4];
};

// One of 17 direct children of Node that share slots 4, 5, 6, 12 and 15 (table 0x1CD838).
struct Object_000B1130 : Node {
    char unknown_040[4];
    Entry_000B1770 *entries;
    unsigned int count;

    void func_000B1770(unsigned int index);
};

// The handler of kind-0 and kind-2 entries (entries 0 and 2 of data_00215D48). State 0 saves the scale, position and
// turn, sets 0xf4 to 255, builds the entry's collision mesh at the position (the 8-point box at 0x1b8 under the
// entry's matrix with option 0x200000, else the sphere at 0x178), draws the visual's model under the origin's matrix
// and takes the cell and height of the position, then goes on as state 1. State 1, once ready and armed, keeps the
// mesh's draw item up to date, draws the model and (option 0x800000, with model parts) starts the motion: state 3,
// flag 0x40000000 and the sound. State 3 runs the motion on by 0x88 and at its end stops (sign option), holds or
// goes to state 5, 6 or 7 by option (flag 0x40000000), or steps back into state 4; it draws a frame ahead. State 5
// waits for the parts to be gone (state 8), 6 holds, 7 waits for the arming to drop, 8 runs the motion back to 0
// and restarts it while option 0x800000 is on and 0x400000 off. State 4 fades 0xf4 out by 4 back to state 0.
void Object_000B1130::func_000B1770(unsigned int index)
{
    switch (entries[index].state) {
    case 0:
        entries[index].state = 1;
        entries[index].savedScale[0] = entries[index].scale[0];
        entries[index].savedScale[1] = entries[index].scale[1];
        entries[index].savedScale[2] = entries[index].scale[2];
        entries[index].savedPosition[0] = entries[index].position.x;
        entries[index].savedPosition[1] = entries[index].position.y;
        entries[index].savedPosition[2] = entries[index].position.z;
        entries[index].startPosition[0] = entries[index].position.x;
        entries[index].startPosition[1] = entries[index].position.y;
        entries[index].startPosition[2] = entries[index].position.z;
        entries[index].turn.x = 0.0f;
        entries[index].turn.y = 0.0f;
        entries[index].turn.z = 0.0f;
        entries[index].alpha = 0xff;
        entries[index].value_140 = 0;
        entries[index].value_138 = 0;
        entries[index].value_13c = 0;
        if (entries[index].options & 0x200000) {
            func_001BA9C0();
            func_001BAAA0(&entries[index].position.x);
            func_001BAC50(entries[index].angles, 0);
            func_001BB270(entries[index].savedScale);
            for (int i = 0; i < 8; i++) {
                func_001BAB20(&entries[index].firstMesh.points[i], &entries[index].extra[i]);
            }
            func_001BAA50();
            entries[index].firstMesh.points[8] = entries[index].turn;
            entries[index].firstItem.value = 1;
            entries[index].firstItem.kind = 0x800;
            entries[index].firstItem.mesh = &entries[index].firstMesh;
        } else {
            data_0022FCE8.func_00017F60(&entries[index].secondMesh);
            entries[index].secondMesh.parts->position.x = entries[index].savedPosition[0];
            entries[index].secondMesh.parts->position.y = entries[index].savedPosition[1];
            entries[index].secondMesh.parts->position.z = entries[index].savedPosition[2];
            entries[index].secondMesh.parts->point = entries[index].turn;
            entries[index].secondItem.value = 1;
            entries[index].secondItem.kind = 0x800;
            entries[index].secondItem.mesh = &entries[index].secondMesh;
        }
        if (entries[index].visual != -1) {
            func_001BA9C0();
            func_001BA8A0();
            func_001BAAA0(entries[index].origin);
            func_001BAC50(entries[index].originAngles, 0);
            func_001BB270(entries[index].scale);
            data_0022FCE8.func_0001D940((void **)entries[index].model);
            data_0022FCE8.func_0001D940((void **)entries[index].model);
            func_001BAA50();
        }
        entries[index].cell = data_0020C6C0.func_0006AAA0(&entries[index].position, entries[index].cell);
        entries[index].height = data_0020C6C0.func_0006AC40(&entries[index].position, entries[index].cell);
    case 1:
        if (entries[index].ready && entries[index].armed) {
            if (entries[index].options & 0x200000) {
                data_0022FCE8.func_000181F0(&entries[index].firstMesh);
                data_0022FCE8.func_00016320(&entries[index].firstItem);
            } else {
                data_0022FCE8.func_00017F60(&entries[index].secondMesh);
                data_0022FCE8.func_000162A0(&entries[index].secondItem);
            }
            if (entries[index].visual != -1) {
                func_001BAA00();
                func_001BAAA0(&entries[index].position.x);
                func_001BAC50(entries[index].angles, 0);
                func_001BB270(entries[index].scale);
                data_0022FCE8.func_000178B0(entries[index].model, entries[index].motion, entries[index].time);
                func_001BAA50();
                if (entries[index].options & 0x800000 && entries[index].model->count > 0) {
                    entries[index].time = 0.0f;
                    entries[index].state = 3;
                    entries[index].flags |= 0x40000000;
                    if (entries[index].sound != -1) {
                        entries[index].handle = func_000BA800(entries[index].bank, 0, entries[index].sound,
                                                              &entries[index].position, entries[index].handle);
                    }
                }
                data_0022FCE8.func_00016240(&entries[index].item);
            }
        }
        break;
    case 3: {
        entries[index].time += entries[index].speed;
        float frames = (float)entries[index].motion->frames;
        if (entries[index].time >= frames) {
            if (entries[index].options & 0x80000000) {
                entries[index].time = 0.0f;
                entries[index].state = 1;
            } else if (entries[index].options & 0x40000000) {
                entries[index].time = frames - 1.0f;
                if (entries[index].options & 0x1000000) {
                    entries[index].state = 5;
                } else if (entries[index].options & 0x100000) {
                    entries[index].state = 6;
                } else if (entries[index].options & 0x80000) {
                    entries[index].time = entries[index].motion->frames - 1.0f;
                    entries[index].state = 7;
                } else {
                    entries[index].state = 1;
                }
            } else {
                entries[index].time -= 1.0f;
                entries[index].state = 4;
            }
        }
        if (entries[index].options & 0x200000) {
            data_0022FCE8.func_000181F0(&entries[index].firstMesh);
            data_0022FCE8.func_00016320(&entries[index].firstItem);
        } else {
            data_0022FCE8.func_00017F60(&entries[index].secondMesh);
            data_0022FCE8.func_000162A0(&entries[index].secondItem);
        }
        if (entries[index].visual != -1) {
            float time = entries[index].time + 1.0f;
            frames = (float)entries[index].motion->frames;
            if (time >= frames) {
                if (entries[index].options & 0x80000000) {
                    time = 0.0f;
                } else if (entries[index].options & 0x40000000) {
                    time = frames - 1.0f;
                } else {
                    time = time - 1.0f;
                }
            }
            func_001BAA00();
            func_001BAAA0(&entries[index].position.x);
            func_001BAC50(entries[index].angles, 0);
            func_001BB270(entries[index].scale);
            if (entries[index].spin) {
                func_001BB330(entries[index].spin);
            }
            data_0022FCE8.func_000178B0(entries[index].model, entries[index].motion, time);
            func_001BAA50();
            data_0022FCE8.func_00016240(&entries[index].item);
        }
        break;
    }
    case 5:
        if (entries[index].options & 0x200000) {
            data_0022FCE8.func_000181F0(&entries[index].firstMesh);
            data_0022FCE8.func_00016320(&entries[index].firstItem);
        } else {
            data_0022FCE8.func_00017F60(&entries[index].secondMesh);
            data_0022FCE8.func_000162A0(&entries[index].secondItem);
        }
        if (entries[index].visual != -1) {
            if (!(entries[index].options & 0x800000) || !(entries[index].model->count > 0)) {
                entries[index].flags &= ~0x40000000;
                entries[index].state = 8;
            }
            func_001BAA00();
            func_001BAAA0(&entries[index].position.x);
            func_001BAC50(entries[index].angles, 0);
            func_001BB270(entries[index].scale);
            data_0022FCE8.func_000178B0(entries[index].model, entries[index].motion, entries[index].time);
            func_001BAA50();
            data_0022FCE8.func_00016240(&entries[index].item);
        }
        break;
    case 6:
        if (entries[index].visual != -1) {
            func_001BAA00();
            func_001BAAA0(&entries[index].position.x);
            func_001BAC50(entries[index].angles, 0);
            func_001BB270(entries[index].scale);
            data_0022FCE8.func_000178B0(entries[index].model, entries[index].motion, entries[index].time);
            func_001BAA50();
            data_0022FCE8.func_00016240(&entries[index].item);
        }
        break;
    case 7:
        if (!entries[index].armed) {
            entries[index].time = 0.0f;
            entries[index].state = 1;
            entries[index].spin = 0;
        }
        if (entries[index].visual != -1) {
            func_001BAA00();
            func_001BAAA0(&entries[index].position.x);
            func_001BAC50(entries[index].angles, 0);
            if (entries[index].spin) {
                func_001BB330(entries[index].spin);
            }
            func_001BB270(entries[index].scale);
            data_0022FCE8.func_000178B0(entries[index].model, entries[index].motion, entries[index].time);
            func_001BAA50();
            data_0022FCE8.func_00016240(&entries[index].item);
        }
        break;
    case 8:
        entries[index].time -= entries[index].speed;
        if (entries[index].time <= 0.0f) {
            entries[index].time = 0.0f;
            entries[index].state = 1;
        }
        if (entries[index].options & 0x200000) {
            data_0022FCE8.func_000181F0(&entries[index].firstMesh);
            data_0022FCE8.func_00016320(&entries[index].firstItem);
        } else {
            data_0022FCE8.func_00017F60(&entries[index].secondMesh);
            data_0022FCE8.func_000162A0(&entries[index].secondItem);
        }
        if (entries[index].visual != -1) {
            func_001BAA00();
            func_001BAAA0(&entries[index].position.x);
            func_001BAC50(entries[index].angles, 0);
            func_001BB270(entries[index].scale);
            data_0022FCE8.func_000178B0(entries[index].model, entries[index].motion, entries[index].time);
            func_001BAA50();
            if (!(entries[index].options & 0x400000) && entries[index].options & 0x800000 &&
                entries[index].model->count > 0) {
                entries[index].time = 0.0f;
                entries[index].state = 3;
                entries[index].flags |= 0x40000000;
                if (entries[index].sound != -1) {
                    entries[index].handle = func_000BA800(entries[index].bank, 0, entries[index].sound,
                                                          &entries[index].position, entries[index].handle);
                }
            }
            data_0022FCE8.func_00016240(&entries[index].item);
        }
        break;
    case 4:
        entries[index].alpha -= 4;
        if (entries[index].alpha < 0) {
            entries[index].alpha = 0;
            entries[index].state = 0;
        }
        break;
    }
}
