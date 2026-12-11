struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Entry_0006DB80 {
    Vector3 position;
    char unknown_0c[8];
    int unknown_14;
    char unknown_18[4];
    int unknown_1c;
    int unknown_20;
    char unknown_24[0x24];
    unsigned int unknown_48;
};

struct Object_0006DB80 {
    Entry_0006DB80 *func_0006DB80(int key);
};

extern Object_0006DB80 data_00251F78;

struct Node {
    Node *func_00011BD0();

    char unknown_00[0x44];
};

struct Parent_0008B200 {
    char unknown_000[0x8b0];
    int unknown_8b0;
};

struct Object_000A1C50 : Node {
    int func_0007F880();
    void func_000A23B0();
    void func_0008B200();

    char unknown_044[0x2e0];
    int id_324;
    char unknown_328[0x58];
    int itemTargetId;
    char unknown_384[0x6c8];
    int counter_a4c;
    char unknown_a50[0x248];
    int cameraId;
    char unknown_c9c[4];
    int value_ca0;
    char unknown_ca4[0x1b4];
    int state;
    int stateTimer;
    char unknown_e60[0x174];
    int lockedOn;
    int targetId;
    Vector3 targetPos;
    int flag_fe8;
};

// Updates player target lock-on state from the active camera/target entries in data_00251F78
// and refreshes flag_fe8 from id_324.
void Object_000A1C50::func_0008B200()
{
    Parent_0008B200 *parent = (Parent_0008B200 *)func_00011BD0();
    if (parent->unknown_8b0)
        return;

    if (data_0022FCE0->func_000128C0(cameraId)) {
        targetId = itemTargetId;
        if (targetId != -1) {
            Entry_0006DB80 *entry = data_00251F78.func_0006DB80(targetId);
            if (entry)
                targetPos = entry->position;
        }
        Entry_0006DB80 *entry;
        if (targetId != -1 && (entry = data_00251F78.func_0006DB80(targetId)) != 0 && entry->unknown_1c) {
            if (!lockedOn) {
                lockedOn = 1;
                stateTimer = 0;
                state = 9;
            }
        } else if (lockedOn && state != 9) {
            lockedOn = 0;
            state = 3;
        } else if (func_0007F880() & 0x400000) {
            if (lockedOn) {
                lockedOn = 0;
                state = 3;
            } else if (targetId != -1 && data_00251F78.func_0006DB80(targetId)) {
                lockedOn = 1;
                stateTimer = 0;
                state = 9;
                func_000A23B0();
            }
        } else if (lockedOn && targetId == -1) {
            lockedOn = 0;
            state = 3;
        }
    } else {
        Entry_0006DB80 *entry;
        if (targetId == itemTargetId && targetId != -1 && (entry = data_00251F78.func_0006DB80(targetId)) != 0) {
            targetPos = entry->position;
            if (entry->unknown_20 != value_ca0)
                counter_a4c++;
            else
                counter_a4c = 0;
        } else {
            counter_a4c = 0;
        }
        targetId = itemTargetId;
    }

    flag_fe8 = 0;
    Entry_0006DB80 *other = data_00251F78.func_0006DB80(id_324);
    if (other && other->unknown_14 && other->unknown_48 > 0)
        flag_fe8 = 1;
}
