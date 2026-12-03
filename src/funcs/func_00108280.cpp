/* sym: ??0Object_0010E2C0@@QAE@PAUNode@@HIHH@Z = 0x0010E120 */
/* sym: ??0Object_00103D60@@QAE@PAUNode@@HIHHH@Z = 0x00103D60 */
/* sym: ??0Object_000FBFD0@@QAE@PAUNode@@HIHPAHIH@Z = 0x000FBFD0 */
/* const: 0x10000 */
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

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
};

struct Object_0010E2C0 : Node {
    Object_0010E2C0(Node *owner, int id, unsigned int flags, int first, int second);

    char unknown_40[0x78];
};

struct Object_00103D60 : Node {
    Object_00103D60(Node *owner, int id, unsigned int flags, int ownerId, int first, int second);

    char unknown_40[0xfc];
};

struct Object_000FBFD0 : Node {
    Object_000FBFD0(Node *owner, int id, unsigned int flags, int value, int *result, unsigned int color, int mode);

    char unknown_40[0x6c];
};

// The objects with ids 0x115e to 0x1162 (table 0x1D2020).
struct Object_00107FE0 : Node {
    char unknown_0040[0x34];
    int id_74;
    char unknown_0078[0xc];
    int id_84;
    int id_88;
    char unknown_008c[0x1620];
    unsigned int maskFlags;

    void func_00108280(int kind, int first, int second, int third);
};

// Replaces one of three child HUD nodes by kind (0: Object_0010E2C0, 1: Object_00103D60, 2: Object_000FBFD0 when
// flag 0x10000 is set), unlinking the previous node if present.
void Object_00107FE0::func_00108280(int kind, int first, int second, int third)
{
    switch (kind) {
    case 0:
        if (id_88 != -1 && data_0022FCE0->func_000128C0(id_88)) {
            Node *node = (Node *)data_0022FCE0->func_000128C0(id_88);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
        }
        id_88 = data_0022FCE0->func_000128E0(0x11bf, 0x11cf);
        new Object_0010E2C0(this, id_88, 0x100, first, (int)0x80000000);
        break;
    case 1:
        if (id_74 != -1 && data_0022FCE0->func_000128C0(id_74)) {
            Node *node = (Node *)data_0022FCE0->func_000128C0(id_74);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
        }
        id_74 = data_0022FCE0->func_000128E0(0x11d0, 0x11e0);
        new Object_00103D60(this, id_74, 0x100, id, first, second);
        break;
    case 2:
        if (maskFlags & 0x10000) {
            if (id_84 != -1 && data_0022FCE0->func_000128C0(id_84)) {
                Node *node = (Node *)data_0022FCE0->func_000128C0(id_84);
                if (node) {
                    node->func_00011BE0(node);
                    node->func_00011C20(node->child);
                }
            }
            id_84 = data_0022FCE0->func_000128E0(0x11e1, 0x11e5);
            new Object_000FBFD0(this, id_84, 0x100, 0x2c, 0, 0x19000000, 0x78);
        }
        break;
    }
}
