struct Model_00111900 {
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

struct Body_00111900 {
    char unknown_00[0x90];
    float x;
    float y;
    float z;
};

struct Item_00111900 {
    Body_00111900 *body;
    char unknown_004[0x94];
    unsigned int count;
    char unknown_09c[4];
    int active;
    unsigned int mask;
    char unknown_0a8[0x1c];
    int hidden;
    char unknown_0c8[0x44];
    Item_00111900 *next;
};

struct Object_0003E750 {
    int func_0003E750();
};

struct Object_001118F0 {
    char unknown_000[0x9c];
    Model_00111900 *marker;
    char unknown_0a0[0x88];
    float scale;
    char unknown_12c[0x58];
    int *mode;

    void func_00111900();
};

extern Object_0003E750 data_002314B0;
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void func_001BB230(float x, float y, float z);

// Unless the mode at *(+0x184) is 6: for each active (+0xa0) item of the list func_0003E750 of data_002314B0 starts,
// with some 3-bit group of its mask at +0xa4 all set among its first +0x98 groups, draws the marker at +0x9c (slot
// 5) at its body's position scaled by 0.01, scaled by the float at +0x128.
void Object_001118F0::func_00111900()
{
    Vector3 position;
    if (*mode == 6) {
        return;
    }
    for (Item_00111900 *item = (Item_00111900 *)data_002314B0.func_0003E750(); item; item = item->next) {
        if (item->active) {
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
