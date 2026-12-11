/* sym: ?func_00011C80@Object_000B5CC0@@UAEXH@Z = 0x000B5EB0 */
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

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Matrix_001BA950 {
    float m[4][4];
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
    virtual void __stdcall slot33();
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36();
    virtual void __stdcall slot37();
    virtual void __stdcall slot38();
    virtual void __stdcall slot39();
    virtual void __stdcall slot40();
    virtual void __stdcall slot41();
    virtual void __stdcall slot42();
    virtual void __stdcall slot43();
    virtual void __stdcall slot44();
    virtual void __stdcall slot45();
    virtual void __stdcall slot46();
    virtual void __stdcall slot47();
    virtual void __stdcall slot48();
    virtual void __stdcall slot49();
    virtual void __stdcall slot50();
    virtual void __stdcall slot51();
    virtual void __stdcall slot52();
    virtual void __stdcall slot53();
    virtual void __stdcall slot54();
    virtual void __stdcall slot55();
    virtual void __stdcall slot56();
    virtual void __stdcall slot57();
    virtual void __stdcall slot58();
    virtual void __stdcall slot59();
    virtual void __stdcall slot60();
    virtual void __stdcall slot61();
    virtual void __stdcall slot62();
    virtual void __stdcall slot63();
    virtual void __stdcall slot64();
    virtual void __stdcall slot65();
    virtual void __stdcall slot66(int value);
};

extern Device_00251D6C *data_00251D6C;

struct Part_000B5EB0 {
    char unknown_00[0x14];
    float position[3];
    char unknown_20[0x4c];
};

struct Object_00047470 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void draw(void *first, int second);
    virtual void slot6(Object_00047470 *model);

    void func_00047970(void *data, int argument);
};

struct Model_00101A70 : Object_00047470 {
    int unknown_04;
    Part_000B5EB0 *parts;
    char unknown_0c[0x10];
    unsigned int partCount;
    Matrix_001BA950 *matrices;
    char unknown_24[0x34];
    float fade;
    float floor;
};

struct Object_0006A960 {
    int func_0006AC10(int key);
};

extern Object_0006A960 data_0020C6C0;

unsigned int func_000B9B50(Model_00101A70 *model, float *depth);
float func_000B9C70(float value);
void __fastcall func_001BA9C0();
void func_001BAA00();
void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);
void __fastcall func_001BA950(Matrix_001BA950 *matrix);
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BAAE0(float *vector);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BB270(float *scale);
void func_001BB3D0();

struct Entry_000B5CC0 {
    int used;
    char unknown_004[0xc];
    int mode;
    char unknown_014[0x18];
    Vector3 scale;
    char unknown_038[0x10];
    unsigned int flags;
    char unknown_04c[0x68];
    int key;
    float floor;
    int visible;
    Vector3 position;
    int angles[3];
    char unknown_0d8[0x18];
    Model_00101A70 *model;
    Model_00101A70 *model2;
    char unknown_0f8[0x4c];
    void *pose0;
    int poseArg0;
    int unknown_14c;
    void *pose1;
    char unknown_154[0xc];
    int poseArg1;
    char unknown_164[0xc];
    Matrix_001BA950 matrix;
    unsigned int view;
    float distance;
    char unknown_1b8[0x90];
};

struct Object_000B5CC0 : Node {
    virtual void func_00011C80(int argument);

    char unknown_040[4];
    Entry_000B5CC0 *entries;
    unsigned int count;
};

// Slot 3 (the pass) over the entries at 0x44 in use whose key is known to data_0020C6C0: pass 0 draws the model
// directly; pass 1 poses, culls (func_000B9B50) and draws (with billboard parts and slot 6 when flag 0x40000000 is
// set, or draw + optional secondary model otherwise, faded via func_000B9C70 in view state 1); passes 2 and 7 pose,
// cull and update the node's depth (1.5f with flag 0x40000000); passes 3 and 8 draw the posed model.
void Object_000B5CC0::func_00011C80(int argument)
{
    for (unsigned int i = 0; i < count; i++) {
        if (!entries[i].used) {
            continue;
        }
        if (entries[i].key == -1) {
            continue;
        }
        if (!data_0020C6C0.func_0006AC10(entries[i].key)) {
            continue;
        }
        switch (argument) {
        case 0:
            if (!entries[i].model) {
                break;
            }
            func_001BA9C0();
            func_001BAAA0(&entries[i].position.x);
            func_001BAC50(entries[i].angles, 0);
            func_001BB270(&entries[i].scale.x);
            entries[i].model->draw(entries[i].pose0, entries[i].poseArg0);
            func_001BAA50();
            break;
        case 1:
            if (!entries[i].model) {
                break;
            }
            if (!entries[i].mode) {
                func_001BA9C0();
                func_001BAAA0(&entries[i].position.x);
                func_001BAC50(entries[i].angles, 0);
                func_001BB270(&entries[i].scale.x);
                func_001BA950(&entries[i].matrix);
                entries[i].model->func_00047970(entries[i].pose0, entries[i].poseArg0);
                func_001BAA50();
                func_001BA9C0();
                func_001BA8F0(entries[i].model->matrices);
                entries[i].view = func_000B9B50(entries[i].model, &entries[i].distance);
                if (entries[i].view != 2 && entries[i].view != 3) {
                    entries[i].visible = 1;
                }
                func_001BAA50();
            } else {
                func_001BA9C0();
                func_001BAAA0(&entries[i].position.x);
                func_001BAC50(entries[i].angles, 0);
                func_001BB270(&entries[i].scale.x);
                entries[i].model->func_00047970(entries[i].pose1, entries[i].poseArg1);
                func_001BAA50();
                func_001BA9C0();
                func_001BA8F0(entries[i].model->matrices);
                func_001BA950(&entries[i].matrix);
                entries[i].view = func_000B9B50(entries[i].model, &entries[i].distance);
                if (entries[i].view != 2 && entries[i].view != 3) {
                    entries[i].visible = 1;
                }
                func_001BAA50();
            }
            if (!(entries[i].flags & 0x1000000) && entries[i].visible != 1) {
                break;
            }
            if (!entries[i].model) {
                break;
            }
            if (!(entries[i].flags & 0x1000000) && entries[i].view == 1) {
                entries[i].model->fade = func_000B9C70(entries[i].distance);
            }
            if (entries[i].model->fade != 0.0f) {
                func_001BA9C0();
                func_001BA8F0(&entries[i].matrix);
                entries[i].model->floor = entries[i].floor;
                if (entries[i].flags & 0x40000000) {
                    for (unsigned int j = 0; j < entries[i].model->partCount; j++) {
                        func_001BA9C0();
                        func_001BAAA0(entries[i].model->parts[j].position);
                        func_001BB3D0();
                        func_001BAAE0(entries[i].model->parts[j].position);
                        func_001BA950(&entries[i].model->matrices[j]);
                        func_001BAA50();
                    }
                    if (entries[i].flags & 0x10000000) {
                        data_00251D6C->slot66(0);
                    }
                    entries[i].model->slot6(entries[i].model);
                    if (entries[i].flags & 0x10000000) {
                        data_00251D6C->slot66(1);
                    }
                } else {
                    entries[i].model->draw(entries[i].pose0, entries[i].poseArg0);
                    if (entries[i].model2) {
                        entries[i].model->func_00047970(entries[i].pose0, entries[i].poseArg0);
                        func_001BAA00();
                        func_001BA8F0(entries[i].model->matrices);
                        entries[i].model2->floor = entries[i].floor;
                        entries[i].model2->draw(0, 0);
                        func_001BAA50();
                    }
                }
                func_001BAA50();
            }
            if (!(entries[i].flags & 0x1000000) && entries[i].view == 1) {
                entries[i].model->fade = -1.0f;
            }
            break;
        case 3:
        case 8:
            if (!(entries[i].flags & 0x1000000) && (entries[i].view == 2 || entries[i].view == 3)) {
                break;
            }
            if (!entries[i].model) {
                break;
            }
            if (!(entries[i].flags & 0x1000000) && entries[i].view == 1) {
                entries[i].model->fade = func_000B9C70(entries[i].distance);
            }
            if (entries[i].model->fade != 0.0f) {
                func_001BA9C0();
                func_001BA8F0(&entries[i].matrix);
                entries[i].model->floor = entries[i].floor;
                if (entries[i].flags & 0x40000000) {
                    for (unsigned int j = 0; j < entries[i].model->partCount; j++) {
                        func_001BA9C0();
                        func_001BAAA0(entries[i].model->parts[j].position);
                        func_001BB3D0();
                        func_001BAAE0(entries[i].model->parts[j].position);
                        func_001BA950(&entries[i].model->matrices[j]);
                        func_001BAA50();
                    }
                    if (entries[i].flags & 0x10000000) {
                        data_00251D6C->slot66(0);
                    }
                    entries[i].model->slot6(entries[i].model);
                    if (entries[i].flags & 0x10000000) {
                        data_00251D6C->slot66(1);
                    }
                } else {
                    entries[i].model->draw(entries[i].pose0, entries[i].poseArg0);
                    if (entries[i].model2) {
                        entries[i].model->func_00047970(entries[i].pose0, entries[i].poseArg0);
                        func_001BAA00();
                        func_001BA8F0(entries[i].model->matrices);
                        entries[i].model2->floor = entries[i].floor;
                        entries[i].model2->draw(0, 0);
                        func_001BAA50();
                    }
                }
                func_001BAA50();
            }
            if (!(entries[i].flags & 0x1000000) && entries[i].view == 1) {
                entries[i].model->fade = -1.0f;
            }
            break;
        case 2:
        case 7:
            if (!entries[i].model) {
                break;
            }
            if (!entries[i].mode) {
                func_001BA9C0();
                func_001BAAA0(&entries[i].position.x);
                func_001BAC50(entries[i].angles, 0);
                func_001BB270(&entries[i].scale.x);
                func_001BA950(&entries[i].matrix);
                entries[i].model->func_00047970(entries[i].pose0, entries[i].poseArg0);
                func_001BAA50();
                func_001BA9C0();
                func_001BA8F0(entries[i].model->matrices);
                entries[i].view = func_000B9B50(entries[i].model, &entries[i].distance);
                if (entries[i].view != 2 && entries[i].view != 3) {
                    entries[i].visible = 1;
                }
                func_001BAA50();
            } else {
                func_001BA9C0();
                func_001BAAA0(&entries[i].position.x);
                func_001BAC50(entries[i].angles, 0);
                func_001BB270(&entries[i].scale.x);
                entries[i].model->func_00047970(entries[i].pose1, entries[i].poseArg1);
                func_001BAA50();
                func_001BA9C0();
                func_001BA8F0(entries[i].model->matrices);
                func_001BA950(&entries[i].matrix);
                entries[i].view = func_000B9B50(entries[i].model, &entries[i].distance);
                if (entries[i].view != 2 && entries[i].view != 3) {
                    entries[i].visible = 1;
                }
                func_001BAA50();
            }
            depth = entries[i].distance;
            if (entries[i].flags & 0x40000000) {
                depth = 1.5f;
            }
            break;
        }
    }
}
