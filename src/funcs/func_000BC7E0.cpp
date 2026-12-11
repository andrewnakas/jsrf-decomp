/* sym: ?func_00011C80@Object_000BC0C0@@UAEXH@Z = 0x000BC7E0 */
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

struct Model_00101A70 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void draw(void *first, int second);

    char unknown_04[0x54];
    float fade;
    float floor;
};

struct Object_0006A960 {
    int func_0006AC10(int key);
};

extern Object_0006A960 data_0020C6C0;

float func_000B9C70(float time);
unsigned int func_000B9B50(Model_00101A70 *model, float *depth);
void __fastcall func_001BA9C0();
void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);
void __fastcall func_001BA950(Matrix_001BA950 *matrix);
void __fastcall func_001BAAA0(float *vector);
void func_001BB650(float angle);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BB270(float *scale);
void __fastcall func_001BAA50();

// An entry of the table at 0x44 (0x1d0 bytes; only the fields used here): in use, its state (5 and 10 are not
// drawn), the key known to data_0020C6C0, the floor for the model, the seen/posed/shown marks, the record's flags at
// 0x48, the model, its placement (position, turn, angles, scale, spin and a tilt that flag 0x20000000 skips), the
// posed matrix and the view state and depth from func_000B9B50.
struct Entry_000BC0C0 {
    int used;
    char unknown_004[4];
    int state;
    int key;
    float floor;
    int seen;
    int posed;
    int shown;
    char unknown_020[0xc];
    int tilt[3];
    char unknown_038[0x10];
    unsigned int flags;
    char unknown_04c[0x3c];
    Model_00101A70 *model;
    char unknown_08c[0xc];
    Vector3 position;
    float turn;
    int angles[3];
    Vector3 scale;
    char unknown_0c0[0x24];
    int spin[3];
    char unknown_0f0[8];
    Matrix_001BA950 matrix;
    unsigned int view;
    float depth;
    char unknown_140[0x90];
};

// One of 17 direct children of Node that share slots 4, 5, 6, 12 and 15 (table 0x1CDAA0).
struct Object_000BC0C0 : Node {
    virtual void func_00011C80(int argument);

    char unknown_040[4];
    Entry_000BC0C0 *entries;
    unsigned int count;
};

// Slot 3 (the pass) over the entries at 0x44 in use whose key is known to data_0020C6C0, marking each seen. Passes 1
// and 2 (and 7) pose the entry (state 5 is only marked posed, state 10 skipped) and take its view state; pass 1 also
// draws the model unless the view state is 2 or 3, pass 2 keeps the posed matrix and the depth as the node's.
// Passes 3 and 8 draw the posed model of an entry in view (faded by func_000B9C70 in view state 1).
void Object_000BC0C0::func_00011C80(int argument)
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
        entries[i].seen = 1;
        switch (argument) {
        case 1:
            if (entries[i].state != 5) {
                if (entries[i].state == 10) {
                    break;
                }
                func_001BA9C0();
                func_001BAAA0(&entries[i].position.x);
                func_001BB650(entries[i].turn * -1.0f);
                if (!(entries[i].flags & 0x20000000)) {
                    func_001BAC50(entries[i].tilt, 0);
                }
                func_001BAC50(entries[i].angles, 0);
                func_001BAC50(entries[i].spin, 0);
                func_001BB270(&entries[i].scale.x);
                entries[i].view = func_000B9B50(entries[i].model, &entries[i].depth);
                if (entries[i].state != 5 && (entries[i].view == 0 || entries[i].view == 1)) {
                    entries[i].posed = 1;
                }
                if (entries[i].view != 2 && entries[i].view != 3) {
                    entries[i].posed = 1;
                    entries[i].shown = 1;
                    if (entries[i].model) {
                        if (entries[i].view == 1) {
                            entries[i].model->fade = func_000B9C70(entries[i].depth);
                        }
                        entries[i].model->floor = entries[i].floor;
                        entries[i].model->draw(0, 0);
                        if (entries[i].view == 1) {
                            entries[i].model->fade = 1.0f;
                        }
                    }
                }
                func_001BAA50();
            } else {
                entries[i].posed = 1;
            }
            break;
        case 3:
        case 8:
            if (entries[i].state == 5 || entries[i].state == 10) {
                break;
            }
            if (entries[i].view == 2 || entries[i].view == 3) {
                break;
            }
            if (!entries[i].model) {
                break;
            }
            if (entries[i].view == 1) {
                entries[i].model->fade = func_000B9C70(entries[i].depth);
            }
            func_001BA9C0();
            func_001BA8F0(&entries[i].matrix);
            entries[i].model->floor = entries[i].floor;
            entries[i].model->draw(0, 0);
            func_001BAA50();
            if (entries[i].view == 1) {
                entries[i].model->fade = 1.0f;
            }
            break;
        case 2:
        case 7:
            if (entries[i].state != 5) {
                if (entries[i].state == 10) {
                    break;
                }
                func_001BA9C0();
                func_001BAAA0(&entries[i].position.x);
                func_001BB650(entries[i].turn * -1.0f);
                if (!(entries[i].flags & 0x20000000)) {
                    func_001BAC50(entries[i].tilt, 0);
                }
                func_001BAC50(entries[i].angles, 0);
                func_001BAC50(entries[i].spin, 0);
                func_001BB270(&entries[i].scale.x);
                func_001BA950(&entries[i].matrix);
                entries[i].view = func_000B9B50(entries[i].model, &entries[i].depth);
                if (entries[i].state != 5 && (entries[i].view == 0 || entries[i].view == 1)) {
                    entries[i].posed = 1;
                }
                if (entries[i].view != 2 && entries[i].view != 3) {
                    entries[i].shown = 1;
                    entries[i].posed = 1;
                }
                func_001BAA50();
                depth = entries[i].depth;
            } else {
                entries[i].posed = 1;
            }
            break;
        }
    }
}
