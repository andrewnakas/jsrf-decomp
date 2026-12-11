/* sym: ?func_00011C80@Object_000AB670@@UAEXH@Z = 0x000AC950 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Matrix_001BA950 {
    float m[16];
};

struct Object_0006A960 {
    int func_0006AC10(int key);
};

extern Object_0006A960 data_0020C6C0;

struct Model_00101A70 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void *motion, int time);

    char unknown_04[0x54];
    float fade;
    int value_5c;
};

void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);
void __fastcall func_001BA950(Matrix_001BA950 *matrix);
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BB270(float *scale);
unsigned int func_000B9B50(Model_00101A70 *model, float *time);
float func_000B9C70(float value);

struct Item_000AC950 {
    char unknown_00[8];
    int kind;
    int drawn;
    int flag_10;
    int flag_14;
    char unknown_18[0xc];
    int anglesA[3];
    char unknown_30[0x2c];
    unsigned int flags_5c;
    char unknown_60[0x10];
    int key;
    int value_74;
    Model_00101A70 *model;
    Vector3 position;
    int anglesB[3];
    Vector3 scale;
    char unknown_a0[0x54];
    Matrix_001BA950 matrix;
    unsigned int state;
    float distance;
    char unknown_13c[0x94];
};

struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    char unknown_14[0x2c];
};

// A direct child of Node (destructor func_000AB670).
struct Object_000AB670 : Node {
    virtual ~Object_000AB670();
    virtual void func_00011C80(int argument);

    int unknown_040;
    Item_000AC950 *items;
    unsigned int count;
};

// Slot 3: iterates over active items (key != -1 and active in data_0020C6C0); on pass 1 transforms (applying
// anglesA unless flag 0x20000000 is set), culls via func_000B9B50 and draws directly if flag_10 or flag_14 is set;
// on pass 2 caches transform/culling state and sets depth; on pass 3 draws visible items using their cached matrix.
void Object_000AB670::func_00011C80(int argument)
{
    for (unsigned int i = 0; i < count; i++) {
        if (items[i].key == -1) {
            continue;
        }
        if (!data_0020C6C0.func_0006AC10(items[i].key)) {
            continue;
        }
        items[i].drawn = 1;
        switch (argument) {
        case 1:
            if (items[i].kind != 5) {
                if (items[i].kind == 10) {
                    break;
                }
                func_001BA9C0();
                func_001BAAA0(&items[i].position.x);
                if (!(items[i].flags_5c & 0x20000000)) {
                    func_001BAC50(items[i].anglesA, 0);
                }
                func_001BAC50(items[i].anglesB, 0);
                func_001BB270(&items[i].scale.x);
                items[i].state = func_000B9B50(items[i].model, &items[i].distance);
                if (items[i].flags_5c & 0x10000000) {
                    if (items[i].kind == 3) {
                        if (items[i].state == 0 || items[i].state == 1) {
                            items[i].flag_10 = 1;
                        }
                    } else {
                        items[i].flag_10 = 1;
                    }
                } else if (items[i].state != 2 && items[i].state != 3) {
                    items[i].flag_14 = 1;
                }
                if ((items[i].flag_10 || items[i].flag_14) && items[i].model) {
                    items[i].model->value_5c = items[i].value_74;
                    if (items[i].state == 1) {
                        items[i].model->fade = func_000B9C70(items[i].distance);
                    }
                    if (items[i].model->fade != 0.0f) {
                        items[i].model->slot5(0, 0);
                    }
                    if (items[i].state == 1) {
                        items[i].model->fade = -1.0f;
                    }
                }
                func_001BAA50();
            } else {
                items[i].flag_10 = 1;
            }
            break;
        case 2:
            if (items[i].kind != 5) {
                if (items[i].kind == 10) {
                    break;
                }
                func_001BA9C0();
                func_001BAAA0(&items[i].position.x);
                if (!(items[i].flags_5c & 0x20000000)) {
                    func_001BAC50(items[i].anglesA, 0);
                }
                func_001BAC50(items[i].anglesB, 0);
                func_001BB270(&items[i].scale.x);
                func_001BA950(&items[i].matrix);
                items[i].state = func_000B9B50(items[i].model, &items[i].distance);
                if (items[i].flags_5c & 0x10000000) {
                    if (items[i].kind == 3) {
                        if (items[i].state == 0 || items[i].state == 1) {
                            items[i].flag_10 = 1;
                        }
                    } else {
                        items[i].flag_10 = 1;
                    }
                } else if (items[i].state != 2 && items[i].state != 3) {
                    items[i].flag_14 = 1;
                }
                func_001BAA50();
                depth = items[i].distance;
            } else {
                items[i].flag_10 = 1;
            }
            break;
        case 3:
            if (items[i].kind == 5 || items[i].kind == 10) {
                break;
            }
            if (items[i].state == 2 || items[i].state == 3) {
                break;
            }
            if (!items[i].model) {
                break;
            }
            items[i].model->value_5c = items[i].value_74;
            if (items[i].state == 1) {
                items[i].model->fade = func_000B9C70(items[i].distance);
            }
            if (items[i].model->fade != 0.0f) {
                func_001BA9C0();
                func_001BA8F0(&items[i].matrix);
                items[i].model->slot5(0, 0);
                func_001BAA50();
            }
            if (items[i].state == 1) {
                items[i].model->fade = -1.0f;
            }
            break;
        }
    }
}
