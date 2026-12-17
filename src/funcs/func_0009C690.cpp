/* const: 0x20000 */
/* sym: ??0Object_00097350@@QAE@PAUNode@@HIHH@Z = 0x00097190 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Node {
    virtual ~Node();

    char unknown_04[0x3c];
};

struct Object_00097350 : Node {
    Object_00097350(Node *owner, int id, unsigned int flags, int kind, int point);
    char unknown_40[0x10];
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// An entry of data_00251F78: its kind at 0xc, a player id at 0x18 and a group at 0x20.
struct Entry_0006DB80 {
    char unknown_00[0xc];
    int kind;
    char unknown_10[8];
    int target;
    char unknown_1c[4];
    int group;
};

struct Object_0006DB80 {
    Entry_0006DB80 *func_0006DB80(int key);
};

extern Object_0006DB80 data_00251F78;

// What func_000128C0 returns for a pad (ids 0xc to 0xf): the id of its player at 0x8d4.
struct Pad_0009C690 {
    char unknown_000[0x8d4];
    int player;
};

// What func_000128C0 returns for the player's id at 0xc98: its id at 0x23c.
struct Object_0009C690 {
    char unknown_000[0x23c];
    unsigned int id;
};

struct Stats_0009C690 {
    char unknown_00[0x20];
    int value_20;
};

struct Params_0009C690 {
    char unknown_00[0x4c];
    int value_4c;
};

int func_0014C7D0(float x, float z);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);
void func_00107160(unsigned int id, int amount);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB380(int angle);
void func_001BB5E0();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);

struct Object_0007F570 : Node {
    int func_0007F570();
};

struct Object_0007EBB0 : Object_0007F570 {
    int func_0007EBB0();
};

struct Object_0007FC90 : Object_0007EBB0 {
    int func_0007FC90(int value);
};

// The player.
struct Object_000A1C50 : Object_0007FC90 {
    char unknown_040[0xe0];
    int value_120;
    char unknown_124[0x17c];
    Stats_0009C690 * stats;
    char unknown_2a4[0x7a4];
    int value_a48;
    unsigned int value_a4c;
    char unknown_a50[0x10];
    int value_a60;
    char unknown_a64[0x1a0];
    int value_c04;
    int value_c08;
    int value_c0c;
    char unknown_c10[0x38];
    unsigned int value_c48;
    char unknown_c4c[0x44];
    Params_0009C690 * params;
    char unknown_c94[0x4];
    int id_c98;
    int value_c9c;
    int value_ca0;
    Vector3 position;
    char unknown_cb0[0xc];
    int angle_cbc;
    int yaw;
    int angle_cc4;
    char unknown_cc8[0x188];
    int value_e50;
    char unknown_e54[0xc];
    int value_e60;
    int value_e64;
    char unknown_e68[0xc];
    int value_e74;
    char unknown_e78[0x13c];
    int value_fb4;
    char unknown_fb8[0x1c];
    int value_fd4;
    int key_fd8;
    Vector3 point;
    int value_fe8;
    char unknown_fec[0x9c];
    int value_1088;
    char unknown_108c[0xdc];
    int value_1168;
    int value_116c;

    int func_0007F880();
    void func_0007FC60(int amount);
    int func_0009B4E0(int arg0, int arg1);
    int func_0009B9B0();
    void func_000A2410();
    void func_000A2430();
    int func_0009C690(int allow);

    int valueE50() const
    {
        return value_e50;
    }
};

int Object_000A1C50::func_0009C690(int allow)
{
    int result = 0;
    if (value_fb4 < 0) {
        if (allow &&
            ((func_0007F880() & 0x20000) ||
             (func_0007F570() && value_a4c > 300 && value_a48 == 0 && (func_0007EBB0() & 1))) &&
            value_e60 == 0 && value_c0c == 0 && func_0007FC90(params->value_4c)) {
            func_0007FC60(params->value_4c);
            value_e60 = stats->value_20;
            result = 1;
            value_e74 = 0;
            value_120 = 0;
            value_e64 = -1;
            if (value_fd4 != 0 && key_fd8 != -1 && (value_e50 == 1 || value_e50 == 0)) {
                Entry_0006DB80 *entry = data_00251F78.func_0006DB80(key_fd8);
                if (entry) {
                    switch (entry->kind) {
                    case 0:
                        value_e64 = key_fd8;
                    case 1: {
                        Vector3 offset;
                        offset.x = point.x - position.x;
                        offset.y = point.y - position.y;
                        offset.z = point.z - position.z;
                        func_001BAA00();
                        func_001BB2E0(angle_cbc);
                        func_001BB380(angle_cc4);
                        func_001BB5E0();
                        Vector3 turned;
                        func_001BAC00(&turned, &offset);
                        func_001BAA50();
                        yaw = func_0014C7D0(turned.x, turned.z);
                        value_1088 = 1;
                        break;
                    }
                    }
                    if (func_0007F570()) {
                        value_a48 = 600;
                    }
                }
            }
        }
    } else {
        int found = 0;
        int target = -1;
        if (value_fb4 == 10 && func_0007F570() && value_fe8 != 0 && (func_0007EBB0() & 8) && value_c48 > 180) {
            for (int i = 0; i < 4; i++) {
                Pad_0009C690 *pad = (Pad_0009C690 *)data_0022FCE0->func_000128C0(i + 0xc);
                if (pad) {
                    Object_000A1C50 *other = (Object_000A1C50 *)data_0022FCE0->func_000128C0(pad->player);
                    if (other && other->value_ca0 == value_ca0 && other->value_c9c != value_c9c && other->valueE50() != 0x15 &&
                        func_0014C530(&other->position, &position) < 350.0f) {
                        target = pad->player;
                        found = 1;
                        break;
                    }
                }
            }
        }
        if (value_fb4 == 10 && func_0007F570() && (func_0007EBB0() & 8) && value_c48 > 180 && key_fd8 != -1) {
            Entry_0006DB80 *entry = data_00251F78.func_0006DB80(key_fd8);
            if (entry && value_ca0 == entry->group) {
                target = entry->target;
                found = 1;
            }
        }
        if (found) {
            if (func_0009B4E0(1, target)) {
                value_fb4 = -1;
            }
        } else if (((func_0007F880() & 0x20000) || (value_a60 == 0 && func_0007F570() && (func_0007EBB0() & 0x20))) &&
                   value_c04 == 0) {
        switch (value_fb4) {
        case 0:
        case 1:
            value_fb4 = -1;
            break;
        case 2:
            new Object_00097350(this, -1, 0, 0x15, 0xb);
            value_c08 = 600;
            value_1168 = 1;
            value_116c = 0;
            value_fb4 = -1;
            func_000A2430();
            break;
        case 3:
            if (func_0009B9B0()) {
                value_fb4 = -1;
            }
            break;
        case 4:
            if (func_0009B4E0(0, -1)) {
                value_fb4 = -1;
            }
            break;
        case 5:
            if (func_0009B4E0(0, -1)) {
                value_fb4 = 4;
                if (func_0007F570()) {
                    value_a60 = 0x78;
                }
            }
            break;
        case 6:
            if (func_0009B4E0(0, -1)) {
                value_fb4 = 5;
                if (func_0007F570()) {
                    value_a60 = 0x78;
                }
            }
            break;
        case 7:
            value_c08 = 600;
            value_1168 = 0;
            value_116c = 1;
            value_fb4 = -1;
            func_000A2410();
            break;
        case 8: {
            Object_0009C690 *object = (Object_0009C690 *)data_0022FCE0->func_000128C0(id_c98);
            if (object) {
                func_00107160(object->id, 1);
            }
            value_fb4 = -1;
            break;
        }
        case 9: {
            Object_0009C690 *object = (Object_0009C690 *)data_0022FCE0->func_000128C0(id_c98);
            if (object) {
                func_00107160(object->id, 0x14);
            }
            value_fb4 = -1;
            break;
        }
        case 10:
            if (!func_0007F570()) {
                if (func_0009B4E0(1, -1)) {
                    value_fb4 = -1;
                }
            }
            break;
        }
        }
    }
    return result;
}
