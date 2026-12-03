/* sym: ??0Object_0011E2A0@@QAE@PAUNode@@HIH@Z = 0x0011E100 */
/* sym: ??0Object_0011DC20@@QAE@PAUNode@@HIHH@Z = 0x0011DA60 */
/* sym: ??0Object_0011E9D0@@QAE@PAUNode@@HI@Z = 0x0011E8E0 */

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

struct Object_0011E2A0 : Node {
    Object_0011E2A0(Node *owner, int id, unsigned int flags, int kind);
    char unknown_44[0x94];
};

struct Object_0011DC20 : Node {
    Object_0011DC20(Node *owner, int id, unsigned int flags, int kind, int mode);
    char unknown_44[0x5c];
};

struct Object_0011E9D0 : Node {
    Object_0011E9D0(Node *owner, int id, unsigned int flags);
    char unknown_44[0x40];
};

struct Settings_000676A0 {
    int unknown_00;
    int unknown_04;
    int unknown_08;
};

struct Object_00067980 : Node {
    char unknown_044[0x60];
    int unknown_a4;
    char unknown_0a8[0x294];
    Settings_000676A0 *settings;
    char unknown_340[0x32c];
    int id_66c;
    int id_670;
    int id_674;

    void func_000673D0(int kind, int enable);
};

// Shows or hides one of the three child dialog nodes (0: Object_0011E2A0, 1: Object_0011DC20, 2: Object_0011E9D0),
// allocating an id in 0x128b..0x12ab on enable or detaching and clearing the tracked id on disable.
void Object_00067980::func_000673D0(int kind, int enable)
{
    switch (kind) {
    case 0:
        if (enable) {
            if (!id_66c) {
                id_66c = data_0022FCE0->func_000128E0(0x128b, 0x12ab);
                new Object_0011E2A0(this, id_66c, 0x100, unknown_a4);
            }
        } else {
            Node *node = (Node *)data_0022FCE0->func_000128C0(id_66c);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
            id_66c = 0;
        }
        break;
    case 1:
        if (enable) {
            if (!id_670) {
                id_670 = data_0022FCE0->func_000128E0(0x128b, 0x12ab);
                if (!settings->unknown_08) {
                    new Object_0011DC20(this, id_670, 0x100, unknown_a4, 0);
                } else {
                    new Object_0011DC20(this, id_670, 0x100, unknown_a4, 1);
                }
            }
        } else {
            Node *node = (Node *)data_0022FCE0->func_000128C0(id_670);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
            id_670 = 0;
        }
        break;
    case 2:
        if (enable) {
            if (!id_674) {
                id_674 = data_0022FCE0->func_000128E0(0x128b, 0x12ab);
                new Object_0011E9D0(this, id_674, 0x100);
            }
        } else {
            Node *node = (Node *)data_0022FCE0->func_000128C0(id_674);
            if (node) {
                node->func_00011BE0(node);
                node->func_00011C20(node->child);
            }
            id_674 = 0;
        }
        break;
    }
}
