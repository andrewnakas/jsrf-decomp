/* sym: ??0Object_0011BCA0@@QAE@PAUNode@@HI@Z = 0x0011BAD0 */
/* sym: ??0Object_0011C4B0@@QAE@PAUNode@@HI@Z = 0x0011C310 */
/* sym: ??0Object_0011FC00@@QAE@PAUNode@@HI@Z = 0x0011FA50 */
/* sym: ??0Object_0011D420@@QAE@PAUNode@@HI@Z = 0x0011D230 */
/* sym: ??0Object_0011A210@@QAE@PAUNode@@HI@Z = 0x0011A8B0 */
/* sym: ??0Object_0011CC70@@QAE@PAUNode@@HI@Z = 0x0011CA00 */
/* sym: ??0Object_0011F530@@QAE@PAUNode@@HI@Z = 0x0011F3C0 */

struct Game {
    void *func_000128C0(int id);
    int func_000128E0(int first, int last);
};

extern Game *data_0022FCE0;

struct Node {
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);

    char unknown_00[0x28];
    Node *child;
    char unknown_2c[0x18];
};

struct Object_0011BCA0 : Node {
    Object_0011BCA0(Node *owner, int id, unsigned int flags);
    char unknown_44[0x68];
};

struct Object_0011C4B0 : Node {
    Object_0011C4B0(Node *owner, int id, unsigned int flags);
    char unknown_44[0x5c];
};

struct Object_0011FC00 : Node {
    Object_0011FC00(Node *owner, int id, unsigned int flags);
    char unknown_44[0x4c];
};

struct Object_0011D420 : Node {
    Object_0011D420(Node *owner, int id, unsigned int flags);
    char unknown_44[0x6c];
};

struct Object_0011A210 : Node {
    Object_0011A210(Node *owner, int id, unsigned int flags);
    char unknown_44[0x54];
};

struct Object_0011CC70 : Node {
    Object_0011CC70(Node *owner, int id, unsigned int flags);
    char unknown_44[0x88];
};

struct Object_0011F530 : Node {
    Object_0011F530(Node *owner, int id, unsigned int flags);
    char unknown_44[0x5c];
};

struct Object_00074D60 : Node {
    char unknown_044[0x108];
    int id_14c;
    int id_150;
    int id_154;
    int id_158;
    int id_15c;
    char unknown_160[0xc];
    int id_16c;
    int node_170;

    void func_00074F10(int page, int show);
};

// Shows (show set: allocates an id in 0x128b..0x12ab and makes the page's node under this one, unless it is
// already there) or hides (detaches the node and clears its id) the node of a page: 0 Object_0011BCA0 (+0x14c),
// 6 Object_0011C4B0 (+0x150), 1 Object_0011FC00 (+0x158), 3 Object_0011D420 (+0x15c), 8 to 11 Object_0011A210
// (+0x154), 13 Object_0011CC70 (+0x16c), 5 Object_0011F530 (+0x170). The last three are detached without checks.
void Object_00074D60::func_00074F10(int page, int show)
{
    switch (page) {
    case 0:
        if (show) {
            if (!id_14c) {
                id_14c = data_0022FCE0->func_000128E0(0x128b, 0x12ab);
                new Object_0011BCA0(this, id_14c, 0x100);
            }
        } else {
            Node *node = (Node *)data_0022FCE0->func_000128C0(id_14c);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
            id_14c = 0;
        }
        break;
    case 6:
        if (show) {
            if (!id_150) {
                id_150 = data_0022FCE0->func_000128E0(0x128b, 0x12ab);
                new Object_0011C4B0(this, id_150, 0x100);
            }
        } else {
            Node *node = (Node *)data_0022FCE0->func_000128C0(id_150);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
            id_150 = 0;
        }
        break;
    case 1:
        if (show) {
            if (!id_158) {
                id_158 = data_0022FCE0->func_000128E0(0x128b, 0x12ab);
                new Object_0011FC00(this, id_158, 0x100);
            }
        } else {
            Node *node = (Node *)data_0022FCE0->func_000128C0(id_158);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
            id_158 = 0;
        }
        break;
    case 3:
        if (show) {
            if (!id_15c) {
                id_15c = data_0022FCE0->func_000128E0(0x128b, 0x12ab);
                new Object_0011D420(this, id_15c, 0x100);
            }
        } else {
            Node *node = (Node *)data_0022FCE0->func_000128C0(id_15c);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
            id_15c = 0;
        }
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        if (show) {
            if (!id_154) {
                id_154 = data_0022FCE0->func_000128E0(0x128b, 0x12ab);
                new Object_0011A210(this, id_154, 0x100);
            }
        } else {
            Node *node = (Node *)data_0022FCE0->func_000128C0(id_154);
            node->func_00011C20(node);
            id_154 = 0;
        }
        break;
    case 13:
        if (show) {
            if (!id_16c) {
                id_16c = data_0022FCE0->func_000128E0(0x128b, 0x12ab);
                new Object_0011CC70(this, id_16c, 0x100);
            }
        } else {
            Node *node = (Node *)data_0022FCE0->func_000128C0(id_16c);
            node->func_00011C20(node);
            id_16c = 0;
        }
        break;
    case 5:
        if (show) {
            if (!node_170) {
                node_170 = data_0022FCE0->func_000128E0(0x128b, 0x12ab);
                new Object_0011F530(this, node_170, 0x100);
            }
        } else {
            Node *node = (Node *)data_0022FCE0->func_000128C0(node_170);
            node->func_00011C20(node);
            node_170 = 0;
        }
        break;
    }
}
