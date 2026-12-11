struct Model_00113D00 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(int first, int second);
};

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Body_00113D00 {
    char unknown_00[0x90];
    float x;
    float y;
    float z;
};

struct Item_00113D00 {
    Body_00113D00 *body;
    char unknown_004[0x94];
    unsigned int count;
    char unknown_09c[4];
    int active;
    unsigned int mask;
    char unknown_0a8[0x1c];
    int hidden;
    char unknown_0c8[0x44];
    Item_00113D00 *next;
};

struct Object_0003E750 {
    int func_0003E750();
};

struct Object_00113C40 {
    char unknown_000[0xa4];
    float scale;
    Model_00113D00 *marker;

    void func_00113D00();
};

extern Object_0003E750 data_002314B0;
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void func_001BB230(float x, float y, float z);

// Member of the class whose table is at 0x1D2B28 (called by 0x114A80): for each item of the list func_0003E750
// of data_002314B0 starts, active (+0xa0) and not hidden (+0xc4), with some 3-bit group of its mask at +0xa4
// all set among its first +0x98 groups, draws the marker at +0xa8 (slot 5) at its body's position scaled by
// 0.01, scaled by the float at +0xa4.
void Object_00113C40::func_00113D00()
{
    Vector3 position;
    for (Item_00113D00 *item = (Item_00113D00 *)data_002314B0.func_0003E750(); item; item = item->next) {
        if (item->active && !item->hidden) {
            unsigned int i;
            for (i = 0; i < item->count; i++) {
                if ((item->mask & 7 << i * 3) == 7 << i * 3) {
                    break;
                }
            }
            if (i < item->count) {
                func_001BA9C0();
                position.x = item->body->x * 0.01f;
                position.y = item->body->y * 0.01f;
                position.z = item->body->z * 0.01f;
                func_001BAAA0(&position.x);
                func_001BB230(scale, scale, scale);
                if (marker) {
                    marker->slot5(0, 0);
                }
                func_001BAA50();
            }
        }
    }
}
