struct Vector3 {
    float x;
    float y;
    float z;
};

int func_00119540(int group, int index, void *position);

struct Object_000A1C50 {
    char unknown_000[0xc70];
    int group_c70;
    int group_c74;
    char unknown_c78[0x2c];
    Vector3 position;

    int func_000A21C0();
};

// Calls func_00119540 for entry 6 of the object's group at 0xc70, at the object's position, and returns its result
// (the handle 0x80340 keeps at +0xc80).
int Object_000A1C50::func_000A21C0()
{
    return func_00119540(group_c70, 6, &position);
}
