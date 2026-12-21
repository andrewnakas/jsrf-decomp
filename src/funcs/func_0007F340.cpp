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

// Sums direction * length over `count` moves (0x124 bytes each) into out, or zeroes out when count is 0.
void Object_000A1C50::func_0007F340(Vector3 *out, const Move_0007F110 *move, int count)
{
    if ((unsigned int)count > 0) {
        Vector3 sum;
        *(int *)&sum.x = 0;
        *(int *)&sum.y = 0;
        *(int *)&sum.z = 0;
        // FAKEMATCH: the loop is unrolled by hand, four moves per pass, as the compiler's own unroll lays it out.
        // Retail tests the trip count unsigned (`cmp ecx, 4; jb` at 0x7F351/0x7F369, back edge `jb` at 0x7F458);
        // the pinned compiler unrolls the plain `for (i < count)` loop itself but guards it with `jl` (dist 1).
        unsigned int i = 0;
        if ((unsigned int)count >= 4) {
            unsigned int j = 3;
            do {
                sum.x += (move[i].direction.x * move[i].length);
                sum.y += (move[i].direction.y * move[i].length);
                sum.z += (move[i].direction.z * move[i].length);
                sum.x += (move[i + 1].direction.x * move[i + 1].length);
                sum.y += (move[i + 1].direction.y * move[i + 1].length);
                sum.z += (move[i + 1].direction.z * move[i + 1].length);
                sum.x += (move[i + 2].direction.x * move[i + 2].length);
                sum.y += (move[i + 2].direction.y * move[i + 2].length);
                sum.z += (move[i + 2].direction.z * move[i + 2].length);
                sum.x += (move[i + 3].direction.x * move[i + 3].length);
                sum.y += (move[i + 3].direction.y * move[i + 3].length);
                sum.z += (move[i + 3].direction.z * move[i + 3].length);
                i += 4;
                j += 4;
            } while (j < (unsigned int)count);
        }
        for (; i < (unsigned int)count; i++) {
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
