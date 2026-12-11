extern "C" void *memset(void *destination, int value, unsigned int size);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Touch_000B94B0 {
    int busy;
    char unknown_04[4];
    Vector3 motion;
    char unknown_14[0x18];
    Vector3 direction;
    Touch_000B94B0 *next;
};

struct Info_000B99E0 {
    char unknown_00[0xc];
    int heading;
    Vector3 motion;
    float speed;
    Vector3 direction;
    float cross;
};

float __fastcall func_0014C6B0(const Vector3 *vector);
int func_0014C7D0(float x, float z);
void func_001BA8A0();
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAB20(Vector3 *out, const Vector3 *in);
void __fastcall func_001BB330(int angle);

// Zeroes info and searches *head for the first touch with busy 0 or 1; if its motion speed exceeds 0.5 and its
// direction lies inside the forward semicircle around its heading, fills info (heading, motion, speed, direction,
// horizontal cross product) and returns 1, else returns 0.
int func_000B99E0(Touch_000B94B0 **head, Info_000B99E0 *info)
{
    int result = 0;
    memset(info, 0, sizeof(Info_000B99E0));
    Touch_000B94B0 *touch = *head;
    Vector3 unitZ;
    unitZ.x = 0.0f;
    unitZ.y = 0.0f;
    unitZ.z = -1.0f;
    if (touch) {
        do {
            if (touch->busy == 0 || touch->busy == 1) {
                float speed = func_0014C6B0(&touch->motion);
                if (speed > 0.5f) {
                    int heading = func_0014C7D0(-touch->motion.x, -touch->motion.z);
                    Vector3 dirs[2];
                    func_001BA9C0();
                    func_001BA8A0();
                    func_001BB330(heading - 0x4000);
                    func_001BAB20(&dirs[0], &unitZ);
                    func_001BB330(0x8000);
                    func_001BAB20(&dirs[1], &unitZ);
                    func_001BAA50();
                    float cross[2];
                    cross[0] = -(dirs[0].z * touch->direction.x) - -(dirs[0].x * touch->direction.z);
                    cross[1] = -(dirs[1].x * touch->direction.z) - -(dirs[1].z * touch->direction.x);
                    if (cross[0] > 0.0f && cross[1] > 0.0f) {
                        info->direction.x = touch->direction.x;
                        info->direction.y = touch->direction.y;
                        info->direction.z = touch->direction.z;
                        info->motion.x = touch->motion.x;
                        info->motion.y = touch->motion.y;
                        info->motion.z = touch->motion.z;
                        info->heading = heading;
                        info->speed = speed;
                        float a = info->direction.x * info->motion.z;
                        float b = info->motion.x * info->direction.z;
                        info->cross = a - b;
                        result = 1;
                    }
                }
                break;
            }
            touch = touch->next;
        } while (touch);
    }
    return result;
}
