/* sym: ??0Object_0010E8F0@@QAE@PAUNode@@HIIHHHH@Z = 0x0010E8F0 */
/* sym: ??0Object_0010C2B0@@QAE@PAUNode@@HIH@Z = 0x0010C2B0 */
/* sym: ??0Object_0010BA40@@QAE@PAUNode@@HIH@Z = 0x0010B740 */
/* sym: ??0Object_0010AF00@@QAE@PAUNode@@HIH@Z = 0x0010ABD0 */
/* sym: ??0Object_000F7280@@QAE@PAUNode@@HI@Z = 0x000F7280 */
void func_00077F70(int which, int set);
void func_000FE590();

struct Game {
    int func_000127E0(int id);
    void *func_000128C0(int id);
    int func_000128E0(int first, int last);
};

extern Game *data_0022FCE0;

struct Node {
    virtual ~Node();

    int unknown_04;
    int id;
    char unknown_0c[0x1c];
    Node *child;
    char unknown_2c[0x18];

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
};

struct Object_0010E8F0 {
    Object_0010E8F0(Node *owner, int id, unsigned int flags, unsigned int a, int b, int c, int d, int e);
    char unknown_000[0x174];
};

struct Object_0010C2B0 {
    Object_0010C2B0(Node *owner, int id, unsigned int flags, int ownerId);
    char unknown_000[0x490];
};

struct Object_0010BA40 {
    Object_0010BA40(Node *owner, int id, unsigned int flags, int ownerId);
    char unknown_000[0x120];
};

struct Object_0010AF00 {
    Object_0010AF00(Node *owner, int id, unsigned int flags, int ownerId);
    char unknown_000[0x128];
};

struct Object_000F7280 {
    Object_000F7280(Node *owner, int id, unsigned int flags);
    char unknown_00[0x5c];
};

struct Object_000FEDB0 : Node {
    char unknown_044[0xe0];
    int id_124;
    int id_128;
    int unknown_12c;
    int id_130;
    int id_134;

    void func_000FF100();
    void func_000FF390(unsigned int mask, int value, int flag);
};

// Shows (flag != 0) or hides (flag == 0) the HUD child nodes and flags selected by `mask`.
void Object_000FEDB0::func_000FF390(unsigned int mask, int value, int flag)
{
    if (flag) {
        if ((mask & 0x80000000) && !id_124) {
            id_124 = data_0022FCE0->func_000128E0(0x1208, 0x1288);
            new Object_0010E8F0(this, id_124, 0x100, 0, 2, 0, id, 0);
        }
        if ((mask & 0x40000000) && !id_128) {
            id_128 = data_0022FCE0->func_000128E0(0x1208, 0x1288);
            new Object_0010E8F0(this, id_128, 0x100, 0, 3, 0, id, 0);
        }
        if (mask & 0x6600000) {
            func_000FF100();
            if (!id_134) {
                id_134 = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_0010C2B0(this, id_134, 0x100, id);
            }
        }
        if (mask & 0x1100000) {
            func_000FF100();
            if (!id_134) {
                id_134 = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_0010BA40(this, id_134, 0x100, id);
            }
        }
        if (mask & 0x880000) {
            func_000FF100();
            if (!id_134) {
                id_134 = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_0010AF00(this, id_134, 0x100, id);
            }
        }
        if ((mask & 2) && !id_130) {
            id_130 = data_0022FCE0->func_000128E0(0x1208, 0x1288);
            new Object_000F7280((Node *)data_0022FCE0->func_000128C0(9), id_130, 4);
        }
        if (mask & 0x20000000) {
            func_00077F70(0, 1);
        }
        if (mask & 0x10000000) {
            func_00077F70(2, 1);
        }
        if (mask & 0x8000000) {
            func_00077F70(3, 1);
        }
    } else {
        if ((mask & 0x80000000) && id_124) {
            if (data_0022FCE0->func_000128C0(id_124)) {
                Node *node = (Node *)data_0022FCE0->func_000128C0(id_124);
                if (node) {
                    node->func_00011BE0(node);
                    node->func_00011C20(node->child);
                }
            }
            id_124 = 0;
        }
        if ((mask & 0x40000000) && id_128) {
            if (data_0022FCE0->func_000128C0(id_128)) {
                Node *node = (Node *)data_0022FCE0->func_000128C0(id_128);
                if (node) {
                    node->func_00011BE0(node);
                    node->func_00011C20(node->child);
                }
            }
            id_128 = 0;
        }
        if ((mask & 0x7f80000) && id_134) {
            if (data_0022FCE0->func_000128C0(id_134)) {
                Node *node = (Node *)data_0022FCE0->func_000128C0(id_134);
                if (node) {
                    node->func_00011BE0(node);
                    node->func_00011C20(node->child);
                }
            }
            id_134 = 0;
        }
        if ((mask & 2) && id_130) {
            if (data_0022FCE0->func_000127E0(id_130)) {
                Node *node = (Node *)data_0022FCE0->func_000128C0(id_130);
                if (node) {
                    node->func_00011BE0(node);
                    node->func_00011C20(node->child);
                }
            }
            id_130 = 0;
        }
        if (mask & 0x20000000) {
            func_00077F70(0, 0);
        }
        if (mask & 0x10000000) {
            func_00077F70(2, 0);
        }
        if (mask & 0x8000000) {
            func_00077F70(3, 0);
        }
        if (mask & 1) {
            func_000FE590();
        }
    }
}
