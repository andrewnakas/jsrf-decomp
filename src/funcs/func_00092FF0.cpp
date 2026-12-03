/* sym: ??0Object_00097350@@QAE@PAUNode@@HIHH@Z = 0x00097190 */
struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

    char unknown_04[0x3c];
};

struct Object_00097350 : Node {
    Object_00097350(Node *owner, int id, unsigned int flags, int kind, int point);
    char unknown_40[0x10];
};

struct Params_00092FF0 {
    char unknown_00[0x20];
    int threshold;
};

struct Stats_00092FF0 {
    int invulnerable;
};

// The player (object 0x2c).
struct Object_000A1C50 : Node {
    char unknown_040[0x25c];
    int value_29c;
    Stats_00092FF0 *stats;
    char unknown_2a4[0x9a0];
    int dead;
    char unknown_c48[0x48];
    Params_00092FF0 *params;
    char unknown_c94[0xc];
    int value_ca0;
    char unknown_ca4[0x17c];
    int timer_e20;
    int timer_e24;
    char unknown_e28[0x38];
    int value_e60;
    char unknown_e64[0xb0];
    int flag_f14;
    char unknown_f18[0x80];
    int health;

    void func_00092810();
    void func_0009BD90();
    void func_0009BDF0();
    void func_000A1C20();
    void func_000A2060();
    void func_000A2080();
    void func_000A20A0();
    void func_000A20F0();
    void func_000A2110();
    void func_00092FF0(int value, int kind, int mode, int flag);
};

// Applies damage to the player when timer_e20 <= 0: clears value_e60, dispatches reaction by kind (0..4), spawns a
// hit mark Object_00097350 by mode (1..6), subtracts value from health (calling func_0009BD90 when crossing
// params->threshold and setting dead at 0xc44 when health <= 0), and starts invulnerability timers from stats.
void Object_000A1C50::func_00092FF0(int value, int kind, int mode, int flag)
{
    value_e60 = 0;
    if (timer_e20 > 0) {
        return;
    }
    if (flag) {
        func_00092810();
    }
    switch (kind) {
    case 0:
        func_000A2060();
        func_000A1C20();
        break;
    case 1:
        func_000A2080();
        func_000A1C20();
        break;
    case 2:
        func_000A20A0();
        func_000A1C20();
        break;
    case 3:
        func_000A20F0();
        func_000A1C20();
        break;
    case 4:
        func_000A2110();
        func_000A1C20();
        func_0009BDF0();
        break;
    }
    switch (mode) {
    case 1:
        new Object_00097350(this, -1, 0, 0xe, 0xb);
        break;
    case 2:
        new Object_00097350(this, -1, 0, 0xf, 0xb);
        break;
    case 3:
        new Object_00097350(this, -1, 0, 0x10, 0xb);
        break;
    case 4:
        new Object_00097350(this, -1, 0, 0x11, 0xb);
        break;
    case 5:
        new Object_00097350(this, -1, 0, 0x12, 0xb);
        break;
    case 6:
        new Object_00097350(this, -1, 0, 0x11, 0xb);
        break;
    }
    if (!flag_f14 && value_ca0 != value_29c) {
        int previous = health;
        health -= value;
        if (previous > params->threshold && health <= params->threshold) {
            func_0009BD90();
        }
        if (health <= 0) {
            health = 0;
            dead = 1;
        } else {
            timer_e24 = stats->invulnerable;
        }
    }
    timer_e20 = stats->invulnerable;
}
