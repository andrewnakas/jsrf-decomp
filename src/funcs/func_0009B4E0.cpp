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
    char unknown_00[0x18];
    int id;
};

struct Object_0006DB80 {
    Entry_0006DB80 *func_0006DB80(int key);
};

extern Object_0006DB80 data_00251F78;

int func_0014C7D0(float x, float z);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB2E0(int angle);
void __fastcall func_001BB330(int angle);
void __fastcall func_001BB380(int angle);
void func_001BB460();

struct Object_000A1C50 {
    char unknown_000[0x118];
    int flag_118;
    int motion_11c;
    char unknown_120[0x908];
    int overlayMotion_a28;
    int overlayLen_a2c;
    int overlayTime_a30;
    int overlayFlag_a34;
    char unknown_a38[0x1d4];
    int timer_c0c;
    int active_c10;
    int modeA_c14;
    int modeB_c18;
    int targetId_c1c;
    int targetKind_c20;
    int argSaved_c24;
    Vector3 dir_c28;
    int flag_c34;
    int motion_c38;
    int value_c3c;
    char unknown_c40[0x5c];
    int kind_c9c;
    int unknown_ca0;
    Vector3 position;
    char unknown_cb0[0xc];
    int angles[3];
    char unknown_cc8[0x188];
    int state_e50;
    char unknown_e54[0x18];
    int prevMotion_e6c;
    char unknown_e70[0x168];
    int key_fd8;

    float func_000A0280(int index);
    int func_000A0320();
    int func_0009B4E0(int arg0, int arg1);
};

// Starts a directional spray/hit reaction toward target (key_fd8 / arg1) or straight ahead, selecting an
// 8-way direction index and full-body (0xb0..0xb7) or overlay (0x102..0x109) motion.
int Object_000A1C50::func_0009B4E0(int arg0, int arg1)
{
    if (active_c10) {
        return 0;
    }

    argSaved_c24 = arg0;
    Vector3 targetPos;
    int dir;
    if (key_fd8 == -1 && arg1 == -1) {
        if (!arg0) {
            modeA_c14 = 2;
        } else {
            modeB_c18 = 1;
        }
        targetId_c1c = -1;
        targetKind_c20 = -1;

        func_001BAA00();
        func_001BAAA0(&position.x);
        func_001BB2E0(angles[0]);
        func_001BB380(angles[2]);
        func_001BB330(angles[1]);
        Vector3 ahead;
        ahead.x = 0.0f;
        ahead.y = 0.0f;
        ahead.z = 100.0f;
        func_001BAB20(&targetPos, &ahead);
        func_001BAA50();

        dir = func_000A0320() ? 7 : 0;
    } else {
        if (!arg0) {
            modeA_c14 = 1;
        } else {
            modeB_c18 = 0;
        }
        targetId_c1c = arg1;
        Entry_0006DB80 *entry = data_00251F78.func_0006DB80(key_fd8);
        if (entry) {
            targetId_c1c = entry->id;
        }
        Object_000A1C50 *other = (Object_000A1C50 *)data_0022FCE0->func_000128C0(targetId_c1c);
        if (other) {
            targetKind_c20 = other->kind_c9c;
            targetPos = other->position;
        } else {
            targetKind_c20 = -1;
        }

        func_001BAA00();
        func_001BAAA0(&position.x);
        func_001BB2E0(angles[0]);
        func_001BB380(angles[2]);
        func_001BB330(angles[1]);
        func_001BB460();
        Vector3 localPos;
        func_001BAB20(&localPos, &targetPos);
        func_001BAA50();

        int angle = func_0014C7D0(localPos.x, localPos.z);
        if (func_000A0320()) {
            if ((angle < 0 ? -angle : angle) <= 0x1555) {
                dir = 7;
            } else if ((angle < 0 ? -angle : angle) >= 0x6aaa) {
                dir = 0;
            } else if (angle >= 0x5555) {
                dir = 2;
            } else if (angle >= 0x2aaa) {
                dir = 4;
            } else if (angle >= 0x1555) {
                dir = 6;
            } else if (angle <= -0x6aaa) {
                dir = 1;
            } else if (angle <= -0x2aaa) {
                dir = 3;
            } else if (angle <= -0xe38) {
                dir = 5;
            } else {
                dir = 7;
            }
        } else {
            if ((angle < 0 ? -angle : angle) <= 0x1555) {
                dir = 0;
            } else if ((angle < 0 ? -angle : angle) >= 0x6aaa) {
                dir = 7;
            } else if (angle >= 0x5555) {
                dir = 6;
            } else if (angle >= 0x2aaa) {
                dir = 4;
            } else if (angle >= 0x1555) {
                dir = 2;
            } else if (angle <= -0x6aaa) {
                dir = 5;
            } else if (angle <= -0x2aaa) {
                dir = 3;
            } else if (angle <= -0xe38) {
                dir = 1;
            } else {
                dir = 0;
            }
        }
    }

    Vector3 diff;
    diff.x = targetPos.x - position.x;
    diff.z = targetPos.z - position.z;
    int heading = func_0014C7D0(diff.x, diff.z);
    func_001BAA00();
    func_001BB330(heading);
    {
        Vector3 up;
        up.x = 0.0f;
        up.y = 0.5f;
        up.z = 0.866f;
        func_001BAB20(&dir_c28, &up);
    }
    func_001BAA50();

    if (!func_000A0320() && (state_e50 == 1 || state_e50 == 0)) {
        flag_c34 = 1;
        switch (dir) {
        case 1:
            motion_c38 = 0xb1;
            value_c3c = 6;
            break;
        case 2:
            motion_c38 = 0xb2;
            value_c3c = 6;
            break;
        case 3:
            motion_c38 = 0xb3;
            value_c3c = 6;
            break;
        case 4:
            motion_c38 = 0xb4;
            value_c3c = 6;
            break;
        case 5:
            motion_c38 = 0xb5;
            value_c3c = 6;
            break;
        case 6:
            motion_c38 = 0xb6;
            value_c3c = 6;
            break;
        case 7:
            motion_c38 = 0xb7;
            value_c3c = 6;
            break;
        default:
            motion_c38 = 0xb0;
            value_c3c = 6;
            break;
        }
        motion_11c = motion_c38;
        prevMotion_e6c = 0;
        flag_118 = 1;
    } else {
        flag_c34 = 0;
        int m;
        switch (dir) {
        case 1:
            m = 0x103;
            value_c3c = 6;
            break;
        case 2:
            m = 0x104;
            value_c3c = 6;
            break;
        case 3:
            m = 0x105;
            value_c3c = 6;
            break;
        case 4:
            m = 0x106;
            value_c3c = 6;
            break;
        case 5:
            m = 0x107;
            value_c3c = 6;
            break;
        case 6:
            m = 0x108;
            value_c3c = 6;
            break;
        case 7:
            m = 0x109;
            value_c3c = 6;
            break;
        default:
            m = 0x102;
            value_c3c = 6;
            break;
        }
        overlayMotion_a28 = m;
        overlayLen_a2c = (int)func_000A0280(m);
        overlayTime_a30 = 0;
        overlayFlag_a34 = 0;
    }

    active_c10 = 1;
    timer_c0c = 0x1e;
    return 1;
}
