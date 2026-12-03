/* sym: ??0Object_00101BE0@@QAE@PAUNode@@HIHH@Z = 0x00101BE0 */
/* sym: ??0Object_001047B0@@QAE@PAUNode@@HIHH@Z = 0x001047B0 */
/* sym: ??0Object_001044F0@@QAE@PAUNode@@HIH@Z = 0x00104490 */
/* sym: ??0Object_000FFB90@@QAE@PAUNode@@HIHH@Z = 0x000FFB90 */
/* const: 0x100000 */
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

struct Object_00101BE0 : Node {
    Object_00101BE0(Node *owner, int id, unsigned int flags, int value, int ownerId);

    char unknown_40[0x100];
};

struct Object_001047B0 : Node {
    Object_001047B0(Node *owner, int id, unsigned int flags, int value, int ownerId);

    char unknown_40[0xf8];
};

struct Object_001044F0 : Node {
    Object_001044F0(Node *owner, int id, unsigned int flags, int value);

    char unknown_40[0x28];
};

struct Object_000FFB90 : Node {
    Object_000FFB90(Node *owner, int id, unsigned int flags, int value, int ownerId);

    char unknown_40[0xe4];
};

// The objects with ids 0x115e to 0x1162 (table 0x1D2020).
struct Object_00107FE0 : Node {
    char unknown_0040[0x54];
    int id_94;
    int id_98;
    int id_9c;
    int id_a0;
    char unknown_00a4[0x1608];
    unsigned int maskFlags;

    void func_001077D0(unsigned int kind);
};

// Creates one of four child HUD nodes by kind (0: Object_001044F0, 1: Object_00101BE0, 2: Object_000FFB90,
// 3: Object_001047B0) when the corresponding flag at 0x16ac is set, unlinking any previous node for kinds 0 and 3.
void Object_00107FE0::func_001077D0(unsigned int kind)
{
    switch (kind) {
    case 1:
        if (maskFlags & 0x20000000) {
            if (!data_0022FCE0->func_000128C0(id_98)) {
                id_98 = data_0022FCE0->func_000128E0(0x116a, 0x117a);
                new Object_00101BE0(this, id_98, 0x100, 1, id);
            }
        }
        break;
    case 3:
        if (maskFlags & 0x100000) {
            if (data_0022FCE0->func_000128C0(id_a0)) {
                Node *node = (Node *)data_0022FCE0->func_000128C0(id_a0);
                if (node) {
                    node->func_00011BE0(node);
                    node->func_00011C20(node->child);
                }
            }
            id_a0 = data_0022FCE0->func_000128E0(0x117b, 0x118b);
            new Object_001047B0((Node *)data_0022FCE0->func_000128C0(0x1163), id_a0, 0x100, 3, id);
        }
        break;
    case 0:
        if (maskFlags & 0x10000000) {
            if (data_0022FCE0->func_000128C0(id_94)) {
                Node *node = (Node *)data_0022FCE0->func_000128C0(id_94);
                if (node) {
                    node->func_00011BE0(node);
                    node->func_00011C20(node->child);
                }
            }
            id_94 = data_0022FCE0->func_000128E0(0x118c, 0x119c);
            new Object_001044F0(this, id_94, 0x100, 0);
        }
        break;
    case 2:
        if (maskFlags & 0x100) {
            if (!data_0022FCE0->func_000128C0(id_9c)) {
                id_9c = data_0022FCE0->func_000128E0(0x119d, 0x11ad);
                new Object_000FFB90(this, id_9c, 0x100, 2, id);
            }
        }
        break;
    }
}
