/* sym: ??0Object_0010F950@@QAE@PAUNode@@HIHH@Z = 0x0010F870 */
/* sym: ??0Object_0010FD30@@QAE@PAUNode@@HIHH@Z = 0x0010FD30 */
/* const: 0x20000 */
struct Game {
    void *func_000128C0(int id);
    int func_000128E0(int first, int last);
};

extern Game *data_0022FCE0;

struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();

    char unknown_04[0x40];
};

struct Object_0010FCE0 {
    void func_0010FCE0();
};

struct Object_0010F950 : Node {
    Object_0010F950(Node *owner, int id, unsigned int flags, int value, int mode);

    char unknown_44[0x40];
};

struct Object_0010FD30 : Node {
    Object_0010FD30(Node *owner, int id, unsigned int flags, int kind, int mode);

    char unknown_044[0x1d4];

    void func_00110150();
};

struct Object_00073AD0 : Node {
    char unknown_44[0x4];
    unsigned int flags_48;
    char unknown_4c[0x28];
    int value_74;
    int value_78;
    char unknown_7c[0x2c];
    int id_a8;
    int id_ac;
    unsigned int flags_b0;

    void func_000729B0();
};

void Object_00073AD0::func_000729B0()
{
    flags_b0 |= 0x40000000;
    if (id_a8) {
        Object_0010FCE0 *object = (Object_0010FCE0 *)data_0022FCE0->func_000128C0(id_a8);
        if (object) {
            object->func_0010FCE0();
        }
    } else if (flags_48 & 0x800000) {
        id_a8 = data_0022FCE0->func_000128E0(0x1208, 0x1288);
        new Object_0010F950(this, id_a8, 0x300, value_78, 0);
    } else if (flags_48 & 0x20000) {
        id_a8 = data_0022FCE0->func_000128E0(0x1208, 0x1288);
        new Object_0010F950(this, id_a8, 0x300, value_74, 0);
    }

    if (id_ac) {
        Object_0010FD30 *object = (Object_0010FD30 *)data_0022FCE0->func_000128C0(id_ac);
        if (object) {
            object->func_00110150();
        }
    } else if (flags_48 & 0x400) {
        id_ac = data_0022FCE0->func_000128E0(0x1208, 0x1288);
        new Object_0010FD30(this, id_ac, 0x300, 0, 0);
    } else if (flags_48 & 0x200) {
        id_ac = data_0022FCE0->func_000128E0(0x1208, 0x1288);
        new Object_0010FD30(this, id_ac, 0x300, 1, 0);
    }
}
