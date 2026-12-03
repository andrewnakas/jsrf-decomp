struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

struct Item_0006DEE0 {
    Vector3 origin;
    Vector3 lookDir;
    Vector3 playerPos;
    Vector3 playerDir;
    int fov;
    int unknown_34;
    float range0;
    float range1;
    float unknown_40;
    float near0;
    float near1;
    int value_4c;
    int cameraId;
    int nodeId;
    int unknown_58;
    unsigned int flags;
    int flag2;
    int value_64;
};

struct Object_0006DB80 {
    void func_0006DEE0(Item_0006DEE0 *item);
};

extern Object_0006DB80 data_00251F78;

void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB330(int angle);

struct Node {
    Node *func_00011BD0();

    char unknown_00[8];
    int id;
    char unknown_0c[0x38];
};

struct Parent_0008AEB0 {
    char unknown_000[0x8b0];
    int unknown_8b0;
};

struct Camera_0008AEB0 {
    char unknown_000[0x20c];
    Vector3 pos;
    Vector3 target;
    char unknown_224[8];
    int fov;
};

struct Table_0008AEB0 {
    char unknown_00[0x4c];
    int value_4c;
};

struct Object_0007FC90 {
    int func_0007FC90(int value);
};

struct Object_000A1C50 : Node {
    char unknown_044[0x2e4];
    Item_0006DEE0 item;
    char unknown_390[0x900];
    Table_0008AEB0 *table_c90;
    char unknown_c94[4];
    int cameraId;
    char unknown_c9c[4];
    int value_ca0;
    Vector3 position;
    char unknown_cb0[0x10];
    int yaw_cc0;
    char unknown_cc4[0x2f0];
    int state_fb4;
    char unknown_fb8[0x1c];
    int value_fd4;

    void func_0008AEB0();
};

// Populates the player's visibility/culling probe at +0x328 from the active camera (+0xc98) or falls back to the
// player's own position (+12 Y) and yaw (+0xcc0), sets flags from state +0xfb4, and registers it with data_00251F78.
void Object_000A1C50::func_0008AEB0()
{
    if (((Parent_0008AEB0 *)func_00011BD0())->unknown_8b0) {
        return;
    }

    Camera_0008AEB0 *camera = (Camera_0008AEB0 *)data_0022FCE0->func_000128C0(cameraId);
    if (camera) {
        item.origin = camera->pos;
        Vector3 vec;
        vec.x = camera->target.x - camera->pos.x;
        vec.y = camera->target.y - camera->pos.y;
        vec.z = camera->target.z - camera->pos.z;
        func_0014C410(&vec, &vec);
        item.lookDir = vec;
        item.fov = camera->fov;
        item.range0 = 350.0f;
        item.range1 = 350.0f;
        item.near0 = 80.0f;
        item.near1 = 80.0f;
        item.value_4c = value_fd4;
        item.unknown_34 = 0;
        item.playerPos = position;

        vec.x = 0.0f;
        vec.y = 0.0f;
        vec.z = 1.0f;
        func_001BAA00();
        func_001BB330(yaw_cc0);
        func_001BAC00(&item.playerDir, &vec);
        func_001BAA50();

        item.cameraId = cameraId;
        item.nodeId = id;
        item.value_64 = value_ca0;
        item.flags = 6;
        switch (state_fb4) {
        case 4:
        case 5:
        case 6:
            item.flags = 7;
            item.flag2 = 0;
            break;
        case 10:
            item.flag2 = 1;
            item.flags = 7;
            break;
        default:
            if (((Object_0007FC90 *)this)->func_0007FC90(table_c90->value_4c)) {
                item.flags |= 1;
                item.flag2 = 0;
            }
            break;
        }
        data_00251F78.func_0006DEE0(&item);
    } else {
        item.origin = position;
        item.origin.y += 12.0f;
        item.playerPos = position;

        Vector3 axis;
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        func_001BAA00();
        func_001BB330(yaw_cc0);
        func_001BAC00(&item.lookDir, &axis);
        func_001BAC00(&item.playerDir, &axis);
        func_001BAA50();

        item.range0 = 350.0f;
        item.range1 = 350.0f;
        item.near0 = 80.0f;
        item.near1 = 80.0f;
        item.fov = 0x3555;
        item.unknown_34 = 0;
        item.value_4c = value_fd4;
        item.cameraId = cameraId;
        item.nodeId = id;
        item.value_64 = value_ca0;
        if (state_fb4 == 10) {
            item.flags |= 1;
            item.flag2 = 1;
        } else {
            item.flag2 = 0;
            item.flags |= 1;
        }
        data_00251F78.func_0006DEE0(&item);
    }
}
