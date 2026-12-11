/* sym: ?func_000C3D90@Object_000F2AA0@@UAEXXZ = 0x000F2C10 */
struct Game {
    void *func_000128C0(int id);
};

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Object_000607B0 {
    void func_00060810(int key);
};

struct Object_00047470 {
    void func_00047970(void *data, int argument);
    void func_000480C0(unsigned int index);
};

struct Motion_0005F060;

int func_0005E030(Motion_0005F060 *motion, float *time, float speed, int loop);
void func_001BAA00();
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAA50();

extern unsigned int data_0021B1EC[];
extern Vector3 data_0021B1E0;

struct Object_000F1820 {
    char unknown_000[0x78];
    Object_00047470 *part;
    char unknown_07c[8];
    Motion_0005F060 **keys;
    Motion_0005F060 *blends[8];
    void *motion;
    char unknown_0ac[8];
    float times[8];
};

extern Game *data_0022FCE0;

struct Object_000C5B50 {
    char unknown_00[0x70];
    float distance;
    char unknown_74[0x30];
    unsigned int flags;

    int func_000C5B10(int message, void *data);
    void func_000C5B40(int id, void *position);
    void func_000C5B50(int *handle);
    int func_000C5B70(int handle);
};

struct Object_000C4070 {
    virtual void func_000C3D90() = 0;
    virtual void func_00011C90() = 0;
    virtual void func_00011C80(int argument);
    virtual void func_00011C80_1(int argument);
    virtual ~Object_000C4070() {}

    Object_000C5B50 *owner;
};

struct Object_000F2AA0 : Object_000C4070 {
    Object_000F2AA0(Object_000C5B50 *owner);
    virtual void func_000C3D90();
    virtual void func_00011C90();
    virtual ~Object_000F2AA0();

    void func_000F25E0();
    void func_000F2970(int index, int closing);
    void func_000F2AA0(int index, int closing);

    int state;
    char unknown_0c[0xc];
    int busy[4];
    int pairs[2];
    char unknown_30[8];
    int ids[4][3];
    int first;
    int second;
    int handles_70[4];
    Object_000F1820 *machine;
    int handles_84[4];
    int handles_94[4];
    int handles_a4[2];
};

typedef void (Object_000F2AA0::*StateHandler_000F2AA0)();
extern StateHandler_000F2AA0 data_0021B0F0[];

// Slot 0 of Object_000F2AA0: when the owner's flag 0x2000 is set, releases all 12 effects and owner handles and
// returns; otherwise steps the four single blends and two paired blends (advancing motions, swapping to open/closed
// states, and updating the pair effects), runs the current state handler from data_0021B0F0, and if the owner is
// beyond distance 300 without flags 0x80002000 sets flag 0x80000000 and closes the active blends for the state.
void Object_000F2AA0::func_000C3D90()
{
    if (owner->flags & 0x2000) {
        Object_000607B0 *target = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
        if (target) {
            for (unsigned int i = 0; i < 4; i++) {
                for (int j = 0; j < 3; j++) {
                    target->func_00060810(ids[i][j]);
                }
                owner->func_000C5B50(&handles_84[i]);
                owner->func_000C5B50(&handles_94[i]);
            }
        }
        owner->func_000C5B50(&handles_a4[0]);
        owner->func_000C5B50(&handles_a4[1]);
        return;
    }

    for (unsigned int i = 0; i < 4; i++) {
        if (machine->blends[i]) {
            if (busy[i] == 1) {
                if (func_0005E030(machine->blends[i], &machine->times[i], 0.5f, 1)) {
                    machine->blends[i] = machine->keys[i + 6];
                    machine->times[i] = 0.0f;
                    busy[i] = 2;
                }
            } else if (busy[i] == 3) {
                if (func_0005E030(machine->blends[i], &machine->times[i], -0.5f, 1)) {
                    machine->blends[i] = 0;
                    machine->times[i] = 0.0f;
                    busy[i] = 0;
                    Object_000607B0 *target = (Object_000607B0 *)data_0022FCE0->func_000128C0(0xe8);
                    if (target) {
                        target->func_00060810(ids[i][0]);
                        target->func_00060810(ids[i][1]);
                        target->func_00060810(ids[i][2]);
                    }
                }
                owner->func_000C5B50(&handles_94[i]);
            }
        }
    }

    machine->part->func_00047970(machine->motion, 0);
    func_000F25E0();

    for (unsigned int j = 0; j < 2; j++) {
        if (machine->blends[j + 4]) {
            func_001BAA00();
            machine->part->func_000480C0(data_0021B1EC[j]);
            Vector3 point;
            func_001BAB20(&point, &data_0021B1E0);
            func_001BAA50();
            if (owner->func_000C5B70(handles_a4[j])) {
                owner->func_000C5B40(handles_a4[j], &point);
            } else {
                handles_a4[j] = owner->func_000C5B10(0x3c, &point);
            }
            if (pairs[j] == 1) {
                if (func_0005E030(machine->blends[j + 4], &machine->times[j + 4], 0.5f, 1)) {
                    machine->blends[j + 4] = machine->keys[j + 12];
                    machine->blends[j + 6] = machine->keys[j + 16];
                    machine->times[j + 4] = 0.0f;
                    pairs[j] = 2;
                    owner->func_000C5B50(&handles_a4[j]);
                }
            } else if (pairs[j] == 3) {
                if (func_0005E030(machine->blends[j + 4], &machine->times[j + 4], -0.5f, 1)) {
                    machine->blends[j + 4] = 0;
                    machine->blends[j + 6] = 0;
                    machine->times[j + 4] = 0.0f;
                    pairs[j] = 0;
                    owner->func_000C5B50(&handles_a4[j]);
                }
            }
        }
    }

    (this->*data_0021B0F0[state])();

    if (!(owner->flags & 0x80002000) && owner->distance > 300.0f) {
        owner->flags |= 0x80000000;
        switch (state) {
        case 0:
        case 1:
            state = 0;
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            func_000F2970(0, 1);
            func_000F2970(1, 1);
            func_000F2970(2, 1);
            func_000F2970(3, 1);
            owner->flags &= ~0x2000000;
        case 7:
            state = 7;
            break;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            func_000F2970(0, 1);
            func_000F2970(1, 1);
            func_000F2970(2, 1);
            func_000F2970(3, 1);
            owner->flags &= ~0x2000000;
        case 13:
            state = 13;
            break;
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            func_000F2970(0, 1);
            func_000F2970(1, 1);
            func_000F2970(2, 1);
            func_000F2970(3, 1);
            owner->flags &= ~0x2000000;
        case 19:
            state = 19;
            break;
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
            func_000F2AA0(0, 1);
            func_000F2AA0(1, 1);
            owner->flags &= ~0x2000000;
        case 25:
            state = 25;
            break;
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
            func_000F2AA0(0, 1);
            func_000F2AA0(1, 1);
            owner->flags &= ~0x2000000;
        case 31:
            state = 31;
            break;
        }
    }
}
