/* sym: ??0Object_00102480@@QAE@PAUNode@@HIHHHPAUVector3@@@Z = 0x001022C0 */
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

struct Node {
    virtual ~Node();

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

struct Object_000FC4A0 {
    int func_000FC4A0(int value);
};

struct Object_001022C0 {
    void func_001026B0();
};

struct Object_00102480 : Node {
    Object_00102480(Node *owner, int id, unsigned int flags, int ownerId, int kind, int value, Vector3 *position);

    char unknown_40[0x74];
};

struct Object_00107FE0 : Node {
    char unknown_0040[4];
    int ids[24];
    char unknown_00a4[0x1604];
    int current_16a8;

    __forceinline void sendMode(int index, unsigned int mode)
    {
        Object_000FC4A0 *object = (Object_000FC4A0 *)data_0022FCE0->func_000128C0(ids[index]);
        if (object) {
            object->func_000FC4A0(mode);
            if (mode >= 6 && mode <= 7) {
                ids[index] = -1;
            }
        }
    }

    void func_00108080(int kind, int value, int position, int on);
};

// Shows (on != 0) or hides (on == 0) the slot-9 (0x68) or slot-15 (0x80) Object_00102480 indicator node.
void Object_00107FE0::func_00108080(int kind, int value, int position, int on)
{
    if (on) {
        switch (kind) {
        case 0:
            if (ids[9] != -1) {
                if (current_16a8 == value) {
                    return;
                }
                sendMode(9, 6);
            }
            ids[9] = data_0022FCE0->func_000128E0(0x1208, 0x1288);
            new Object_00102480(this, ids[9], 0x100, id, 0, value + 0xf, (Vector3 *)position);
            current_16a8 = value;
            break;
        case 1:
            if (ids[15] != -1) {
                Object_001022C0 *obj = (Object_001022C0 *)data_0022FCE0->func_000128C0(ids[15]);
                if (obj) {
                    obj->func_001026B0();
                }
            }
            ids[15] = data_0022FCE0->func_000128E0(0x1208, 0x1288);
            new Object_00102480(this, ids[15], 0x100, id, 1, value, (Vector3 *)position);
            break;
        }
    } else {
        switch (kind) {
        case 0:
            if (ids[9] != -1) {
                Object_001022C0 *obj = (Object_001022C0 *)data_0022FCE0->func_000128C0(ids[9]);
                if (obj) {
                    obj->func_001026B0();
                }
                ids[9] = -1;
            }
            break;
        case 1:
            if (ids[15] != -1) {
                Object_001022C0 *obj = (Object_001022C0 *)data_0022FCE0->func_000128C0(ids[15]);
                if (obj) {
                    obj->func_001026B0();
                }
                ids[15] = -1;
            }
            break;
        }
    }
}
