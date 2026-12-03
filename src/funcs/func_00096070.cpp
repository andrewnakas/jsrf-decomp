/* sym: ?func_00011C90_1@Object_00095FC0@@UAEXXZ = 0x00096070 */

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);

struct Object_000607B0 {
    void func_000606C0(int key, Vector3 *value);
    void func_00060730(int key, Vector3 *value);
    void func_000607B0(int key);
    int func_000609A0(int key);
    int func_000651E0(int kind, void *position, Vector3 *direction);
};

struct Player_00096070 {
    char unknown_000[0xcc8];
    int angle_cc8;
    int angle_ccc;
    int angle_cd0;
    char unknown_cd4[0x90];
    Vector3 position_d64;
    char unknown_d70[0xe0];
    int mode_e50;
    char unknown_e54[0x18];
    int state_e6c;
    int side_e70;
};

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();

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

    Node *func_00011BD0();
};

struct Object_00095FC0 : Node {
    virtual void func_00011C90_1();

    int unknown_40;
    int active;
    int tag;
    int side;
    int key;
};

// Slot 2: tracks the parent player's trick/grind state (+0xe6c/+0xe70), transforms the player's up vector, and starts,
// updates, or stops the particle effect on object 0xe8 (kind 4 or 5) while player mode (+0xe50) is 3.
void Object_00095FC0::func_00011C90_1()
{
    Player_00096070 *player = (Player_00096070 *)func_00011BD0();
    int kind = 0;
    switch (player->state_e6c) {
    case 0x1b:
        if (player->side_e70) {
            kind = 1;
            side = 1;
        } else {
            kind = 2;
            side = 0;
        }
        break;
    case 0x23:
        if (player->side_e70) {
            kind = 3;
            side = 1;
        } else {
            kind = 4;
            side = 0;
        }
        break;
    case 0x2b:
        if (player->side_e70) {
            kind = 5;
            side = 1;
        } else {
            kind = 6;
            side = 0;
        }
        break;
    case 0x33:
        if (player->side_e70) {
            kind = 7;
            side = 1;
        } else {
            kind = 8;
            side = 0;
        }
        break;
    case 0x3b:
        if (player->side_e70) {
            kind = 9;
            side = 1;
        } else {
            kind = 10;
            side = 0;
        }
        break;
    case 0x43:
        if (player->side_e70) {
            kind = 11;
            side = 1;
        } else {
            kind = 12;
            side = 0;
        }
        break;
    case 0x1c:
        if (player->side_e70) {
            kind = 13;
            side = 1;
        } else {
            kind = 14;
            side = 0;
        }
        break;
    case 0x24:
        if (player->side_e70) {
            kind = 15;
            side = 1;
        } else {
            kind = 16;
            side = 0;
        }
        break;
    case 0x2c:
        if (player->side_e70) {
            kind = 17;
            side = 1;
        } else {
            kind = 18;
            side = 0;
        }
        break;
    case 0x34:
        if (player->side_e70) {
            kind = 19;
            side = 1;
        } else {
            kind = 20;
            side = 0;
        }
        break;
    case 0x3c:
        if (player->side_e70) {
            kind = 21;
            side = 1;
        } else {
            kind = 22;
            side = 0;
        }
        break;
    case 0x44:
        if (player->side_e70) {
            kind = 23;
            side = 1;
        } else {
            kind = 24;
            side = 0;
        }
        break;
    }

    Vector3 up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Vector3 dir;
    func_001BAA00();
    func_001BB2E0(player->angle_cc8);
    func_001BB380(player->angle_cd0);
    func_001BB330(player->angle_ccc + 0x8000);
    func_001BAC00(&dir, &up);
    func_001BAA50();

    Object_000607B0 *effects = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
    if (!effects) {
        return;
    }
    if (kind) {
        if (tag == kind) {
            if (effects->func_000609A0(key) == 1) {
                active = 0;
            } else {
                effects->func_000606C0(key, &player->position_d64);
                effects->func_00060730(key, &dir);
            }
        } else {
            if (active) {
                effects->func_000607B0(key);
            }
            if (side) {
                key = effects->func_000651E0(4, &player->position_d64, &dir);
            } else {
                key = effects->func_000651E0(5, &player->position_d64, &dir);
            }
            active = 1;
        }
        tag = kind;
    } else if (active) {
        effects->func_000607B0(key);
        active = 0;
    }

    if (player->mode_e50 != 3 && active) {
        effects->func_000607B0(key);
        active = 0;
    }
}
