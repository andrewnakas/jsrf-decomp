/* sym: ?func_00011C80@Object_0010E2C0@@UAEXH@Z = 0x0010E750 */
struct Node {
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);

    unsigned int flags;
    int id;
    unsigned int mask;
    float depth;
    int sortKey;
    char unknown_18[0xc];
    Node *parent;
    Node *child;
    Node *previous;
    Node *next;
    Node *drawNext;
    Node **drawLink;
    Node ***drawTail;
};

struct Device_00251D6C {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual void __stdcall slot22();
    virtual void __stdcall slot23();
    virtual void __stdcall slot24();
    virtual void __stdcall slot25();
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28();
    virtual void __stdcall slot29();
    virtual void __stdcall slot30();
    virtual void __stdcall slot31();
    virtual void __stdcall slot32();
    virtual void __stdcall slot33(float value);
};

extern Device_00251D6C *data_00251D6C;

struct ModelData_0010E750 {
    char unknown_00[0x14];
    float pivot[3];
};

struct Model_00133370 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void draw(int first, int second);

    int unknown_04;
    ModelData_0010E750 *data;

    void func_00047F40(int color);
};

void func_001BAA00();
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAAE0(float *vector);
void func_001BB230(float x, float y, float z);
unsigned int func_0014C690(float value);

struct Object_0010E2C0 : Node {
    virtual ~Object_0010E2C0();
    virtual void func_00011C90();
    virtual void func_00011C80(int argument);

    char unknown_040[0xc];
    float position[3];
    int unknown_058;
    Model_00133370 *models[4];
    char unknown_06c[0x20];
    float alphas[4];
    float scales[4];
    int current;
    unsigned int state;
    unsigned int timer;
    Model_00133370 *getModel(int i) const { return models[i]; }
};

// Slot 3: on pass 7 sets depth to 0.9; on passes 0, 3, 5, 8 (while state != 5) draws up to four scaled/faded banner
// models around each model's pivot with a -24.9 depth bias.
void Object_0010E2C0::func_00011C80(int argument)
{
    switch (argument) {
    case 0:
    case 3:
    case 5:
    case 8:
        if (state != 5) {
            data_00251D6C->slot33(-24.9f);
            func_001BAA00();
            func_001BAAA0(position);
            for (int i = 0; i < 4; i++) {
                func_001BA9C0();
                if (models[i]) {
                    if (0.0f < alphas[i] && alphas[i] < 1.0f) {
                        models[i]->func_00047F40((func_0014C690(alphas[i] * 255.0f) << 24) | 0xffffff);
                    }
                    if (alphas[i] > 0.0f) {
                        func_001BAAA0(models[i]->data->pivot);
                        float s = scales[i] * 3.0f + 1.5f;
                        func_001BB230(s, s, s);
                        func_001BAAE0(models[i]->data->pivot);
                        getModel(i)->draw(0, 0);
                    }
                    if (0.0f < alphas[i] && alphas[i] < 1.0f) {
                        models[i]->func_00047F40(-1);
                    }
                }
                func_001BAA50();
            }
            func_001BAA50();
            data_00251D6C->slot33(0.0f);
        }
        break;
    case 7:
        depth = 0.9f;
        break;
    }
}
