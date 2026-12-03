/* sym: ?func_00011C90@Object_00120420@@UAEXXZ = 0x00127810 */
/* sym: ??0Object_00124700@@QAE@PAUNode@@HI@Z = 0x001244E0 */
/* sym: ??0Object_00127E60@@QAE@PAUNode@@HI@Z = 0x00128FD0 */
/* sym: ??0Object_001217D0@@QAE@PAUNode@@HI@Z = 0x001216F0 */

int func_00024650();
void func_00024620(unsigned int colour, float time);

struct Game {
    int func_000127E0(int index);
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;
extern unsigned int data_00251EE4;
extern unsigned int data_00251EE8;
extern float data_00227718;
extern float data_0022771C;
extern float data_00258F98;

struct Object_00118CB0 {
    int func_001192E0(int group, int index, void *position);
};

// Object 0.
struct Object_00127810 {
    char unknown_00[0x48];
    int value_48;
};

struct Node {
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();
    virtual void func_00011C90();

    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);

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
    char unknown_34[0x10];
};

// Object 0x1de3 (table 0x1DA2C0; 0xfc bytes).
struct Object_00124700 {
    Object_00124700(Node *owner, int id, unsigned int flags);

    char unknown_00[0xfc];
};

// Object 0x1de4 (0x130 bytes).
struct Object_00127E60 {
    Object_00127E60(Node *owner, int id, unsigned int flags);

    char unknown_000[0x130];
};

// Object 0x1de5 (0xec bytes).
struct Object_001217D0 {
    Object_001217D0(Node *owner, int id, unsigned int flags);

    char unknown_00[0xec];
};

// The graffiti screen node (constructor 0x127590, destructor 0x126AC0).
struct Object_00120420 : Node {
    virtual ~Object_00120420();
    virtual void func_00011C90();

    void func_00126CA0();
    void func_00126E20();
    void func_001274D0();

    int screen;
    unsigned int frames;
    char unknown_04c[0x174];
    int step;
    unsigned short selection;
    char unknown_1c6[2];
    int value_1c8;
    char unknown_1cc[0x14];
    int value_1e0;
    char unknown_1e4[0x44];
    int across;
    char unknown_22c[0x6e0];
    unsigned short value_90c;
    char unknown_90e[0x242];
    int value_b50;
    char unknown_b54[0x20];
    int value_b74;
    char unknown_b78[0x38];
    unsigned int left_frames;
    unsigned int right_frames;
    int value_bb8;
    char unknown_bbc[0x2626];
    char flags[12];
    char marks[0x89];
};

// Slot 1: runs func_001274D0, counts the frames, reads the stick (func_00126E20) and clears the marks at 0x31ee; in
// steps 4 and 8 moves the two fades at data_00258F98 (by data_00227718 / 30, turning at 0 and 1) and data_0022771C.
// Then by step: 0/1 waits for object 0 to reach screen 0x2e and fades out; 2 waits for the fade and object 0x1c8 and
// fades in; 3 resets and goes to 4; 4 (the three-entry choice at +0x1c4, moved by the stick or the d-pad with a
// 25-frame repeat every 20) leaves on button 0xa or picks on 5 (fade out, step 8); 8 creates the chosen screen object
// 0x1de3-0x1de5 after 15 frames and the fade and flags it; 5 waits for that object to go, then back to 3 (or 6 when
// +0x90c is set) through func_00126CA0 and fades in; 6 creates object 0x1de4 (step 7); 7 waits for it to go.
void Object_00120420::func_00011C90()
{
    Object_00127810 *root = (Object_00127810 *)data_0022FCE0->func_000128C0(0);
    func_001274D0();
    frames++;
    func_00126E20();
    for (int i = 0; i < 0x89; i++) {
        marks[i] = 0;
    }
    int state = step;
    if (state == 4 || state == 8) {
        data_00258F98 += data_00227718 * (1.0f / 30.0f);
        if (data_00227718 > 0.0f) {
            if (data_00258F98 >= 1.0f) {
                data_00258F98 = 1.0f;
                data_00227718 *= -1.0f;
            }
        } else if (data_00258F98 <= 0.0f) {
            data_00258F98 = 0.0f;
            data_00227718 *= -1.0f;
        }
        data_0022771C -= 1.0f / 60.0f;
        if (data_0022771C < 0.0f) {
            data_0022771C = 0.5f;
        }
    }
    switch (state) {
    case 0:
        step = 1;
    case 1:
        if (root->value_48 == 0x2e) {
            step = 2;
            func_00024620(0xff000000, 0.05f);
        }
        break;
    case 2:
        if (func_00024650() && data_0022FCE0->func_000127E0(0x1c8)) {
            func_00024620(0, 1.0f / 60.0f);
            step = 3;
        }
        break;
    case 3:
        value_1c8 = 0;
        value_b50 = 0;
        value_b74 = 0;
        step = 4;
        value_bb8 = 1;
        break;
    case 4: {
        for (int i = 0; i < 12; i++) {
            flags[i] = 0;
        }
        flags[7] = 1;
        flags[8] = 1;
        flags[9] = 1;
        flags[10] = 1;
        flags[11] = 1;
        if (value_1e0 != 0) {
            break;
        }
        int index;
        if (across != 0) {
            index = selection;
            if (across < 0) {
                index--;
                Object_00118CB0 *sound = (Object_00118CB0 *)data_0022FCE0->func_000128C0(4);
                if (sound) {
                    sound->func_001192E0(8, 3, 0);
                }
            }
            if (across > 0) {
                index++;
                Object_00118CB0 *sound = (Object_00118CB0 *)data_0022FCE0->func_000128C0(4);
                if (sound) {
                    sound->func_001192E0(8, 3, 0);
                }
            }
            if (index < 0) {
                index = 2;
            } else if (index > 2) {
                index = 0;
            }
        } else {
            if (data_00251EE4 & 0x4000) {
                left_frames++;
            } else {
                left_frames = 0;
            }
            if (data_00251EE4 & 0x8000) {
                right_frames++;
            } else {
                right_frames = 0;
            }
            index = selection;
            if ((data_00251EE8 & 0x4000) || left_frames > 25) {
                index--;
                Object_00118CB0 *sound = (Object_00118CB0 *)data_0022FCE0->func_000128C0(4);
                if (sound) {
                    sound->func_001192E0(8, 3, 0);
                }
                if (left_frames > 25) {
                    left_frames = 20;
                }
            }
            if ((data_00251EE8 & 0x8000) || right_frames > 25) {
                index++;
                Object_00118CB0 *sound = (Object_00118CB0 *)data_0022FCE0->func_000128C0(4);
                if (sound) {
                    sound->func_001192E0(8, 3, 0);
                }
                if (right_frames > 25) {
                    right_frames = 20;
                }
            }
            if (index < 0) {
                index = 2;
            } else if (index > 2) {
                index = 0;
            }
        }
        selection = index;
        if (!(data_00251EE8 & 0xa)) {
            if (data_00251EE8 & 5) {
                Object_00118CB0 *sound = (Object_00118CB0 *)data_0022FCE0->func_000128C0(4);
                if (sound) {
                    sound->func_001192E0(8, 0, 0);
                }
                step = 8;
                frames = 0;
                func_00024620(0xff000000, 0.05f);
            }
        } else {
            Object_00118CB0 *sound = (Object_00118CB0 *)data_0022FCE0->func_000128C0(4);
            if (sound) {
                sound->func_001192E0(8, 2, 0);
            }
            func_00011BE0(this);
            func_00011C20(child);
            return;
        }
        break;
    }
    case 8:
        if (frames >= 15 && func_00024650()) {
            step = 5;
            switch (selection) {
            case 0:
                new Object_00124700(this, 0x1de3, 0x300);
                screen = 0x1de3;
                flags[9] = 1;
                break;
            case 1:
                new Object_00127E60(this, 0x1de4, 0x300);
                screen = 0x1de4;
                flags[10] = 1;
                break;
            case 2:
                new Object_001217D0(this, 0x1de5, 0x300);
                screen = 0x1de5;
                flags[11] = 1;
                break;
            }
        } else {
            switch (selection) {
            case 0:
                flags[9] = 1;
                break;
            case 1:
                flags[10] = 1;
                break;
            case 2:
                flags[11] = 1;
                break;
            }
        }
        break;
    case 5:
        if (!data_0022FCE0->func_000128C0(screen) && func_00024650()) {
            step = 3;
            if (value_90c != 0) {
                step = 6;
            }
            func_00126CA0();
            func_00024620(0, 1.0f / 60.0f);
        }
        break;
    case 6:
        new Object_00127E60(this, 0x1de4, 0x300);
        screen = 0x1de4;
        step = 7;
        break;
    case 7:
        if (!data_0022FCE0->func_000128C0(screen) && func_00024650()) {
            step = 3;
            value_90c = 0;
            func_00024620(0, 1.0f / 60.0f);
        }
        break;
    }
}
