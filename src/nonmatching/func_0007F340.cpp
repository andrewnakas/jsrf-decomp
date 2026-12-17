/* fuzzy: 99.0 */
extern "C" void *memset(void *destination, int value, unsigned int size);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Move_0007F110 {
    char unknown_00[0x10];
    Vector3 direction;
    char unknown_1c[4];
    float length;
    char unknown_24[0x100];
};

struct Object_000A1C50 {
    void func_0007F340(Vector3 *out, const Move_0007F110 *move, int count);
};

void Object_000A1C50::func_0007F340(Vector3 *out, const Move_0007F110 *move, int count)
{
    if ((unsigned int)count > 0) {
        Vector3 sum;
        *(int *)&sum.x = 0;
        *(int *)&sum.y = 0;
        *(int *)&sum.z = 0;
        for (unsigned int i = 0; i < (unsigned int)count; i++) {
            sum.x += (move[i].direction.x * move[i].length);
            sum.y += (move[i].direction.y * move[i].length);
            sum.z += (move[i].direction.z * move[i].length);
        }
        out->x = sum.x;
        out->y = sum.y;
        out->z = sum.z;
    } else {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
}
