/* sym: ??0Object_001128B0@@QAE@PAUNode@@HI@Z = 0x00112680 */
/* sym: ??0Object_00113280@@QAE@PAUNode@@HI@Z = 0x00113040 */
/* sym: ??0Object_00115E20@@QAE@PAUNode@@HIMMMH@Z = 0x00115DD0 */
/* sym: ??0Object_00115900@@QAE@PAUNode@@HI@Z = 0x00115770 */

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

struct Object_001128B0 : Node {
    Object_001128B0(Node *owner, int id, unsigned int flags);
    char unknown_44[0x174];
};

struct Object_00113280 : Node {
    Object_00113280(Node *owner, int id, unsigned int flags);
    char unknown_44[0x15c];
};

struct Object_00115E20 : Node {
    Object_00115E20(Node *owner, int id, unsigned int flags, float a, float b, float c, int count);
    char unknown_44[0x30];
};

struct Object_00115900 : Node {
    Object_00115900(Node *owner, int id, unsigned int flags);
    char unknown_44[0xa4];
};

struct Entry_00078210 {
    int unknown_00;
    int value;
};

struct Object_000780F0 : Node {
    void func_00077C30(int index, int selected);
    void func_00078210(int first, int second);

    char unknown_044[0x7c];
    int id_c0;
    char unknown_0c4[8];
    int id_cc;
    int unknown_0d0;
    int id_d4;
    char unknown_0d8[0x70];
    int selection;
    char unknown_14c[0x78];
    Entry_00078210 *entry;
    char unknown_1c8[0x28c];
    int mode;
};

// Shows or hides the child UI nodes for page 0 (Object_001128B0 or Object_00113280 plus optional Object_00115E20) or
// page 1 (Object_00115900), allocating ids in 0x1208..0x1288 on show and detaching them on hide.
void Object_000780F0::func_00078210(int first, int second)
{
    switch (first) {
    case 0:
        if (second) {
            func_00077C30(selection, 1);
            if (!id_c0) {
                id_c0 = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                if (mode != 2) {
                    new Object_001128B0(this, id_c0, 0x100);
                } else {
                    new Object_00113280(this, id_c0, 0x100);
                }
            }
            if (!id_cc && entry && entry->value) {
                id_cc = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_00115E20(this, id_cc, 0x100, 5.0f, 50.0f, 2.0f, entry->value);
            }
        } else {
            func_00077C30(selection, 0);
            if (id_c0) {
                if (data_0022FCE0->func_000128C0(id_c0)) {
                    Node *node = (Node *)data_0022FCE0->func_000128C0(id_c0);
                    if (node) {
                        node->func_00011BE0(node);
                        node->func_00011C20(node->child);
                    }
                }
                id_c0 = 0;
            }
            if (id_cc) {
                if (data_0022FCE0->func_000128C0(id_cc)) {
                    Node *node = (Node *)data_0022FCE0->func_000128C0(id_cc);
                    if (node) {
                        node->func_00011BE0(node);
                        node->func_00011C20(node->child);
                    }
                }
                id_cc = 0;
            }
        }
        break;
    case 1:
        if (second) {
            if (!id_d4) {
                id_d4 = data_0022FCE0->func_000128E0(0x1208, 0x1288);
                new Object_00115900(this, id_d4, 0x100);
            }
        } else {
            if (id_d4) {
                if (data_0022FCE0->func_000128C0(id_d4)) {
                    Node *node = (Node *)data_0022FCE0->func_000128C0(id_d4);
                    if (node) {
                        node->func_00011BE0(node);
                        node->func_00011C20(node->child);
                    }
                }
                id_d4 = 0;
            }
        }
        break;
    }
}
