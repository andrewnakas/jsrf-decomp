/* sym: ?func_00011C90@Object_00024CF0@@UAEXXZ = 0x00025040 */
int func_000256A0(unsigned int index, int argument);
int func_000256C0(unsigned int index, int argument);
void *func_00025700(unsigned int index, int first, int second, int third);
void func_00025740(unsigned int index, int argument);

struct Node {
    void func_00011BE0(Node *node);
    void func_00011C20(Node *node);
    Node(Node *owner, int id, unsigned int flags);
    virtual ~Node();
    virtual void func_00011C90();
    virtual void func_00011C90_1();
    virtual void func_00011C80(int argument);
    virtual void func_00011C90_2();
    virtual void func_00011C90_3();
    virtual void func_00011C80_1(int argument);
    virtual void func_00011C90_4();
    virtual void func_00011C90_5();
    virtual void func_00011C80_2(int argument);
    virtual void func_00011C90_6();
    virtual void func_00011C90_7();
    virtual void func_00011C80_3(int argument);
    virtual void func_00011C90_8();
    virtual void func_00011C90_9();
    virtual void func_00011C80_4(int argument);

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

// What func_00025700 hands back for a page: how many files and their list.
struct Files_00025040 {
    unsigned int count;
    int *list;
};

// Node child (constructor 0x24C90, destructor 0x24CF0): the cache pages and their files.
struct Object_00024CF0 : Node {
    int mode;
    unsigned int page;
    unsigned int next;
    unsigned int index;
    int state;
    unsigned int done[9][8];
    int *list;
    unsigned int count;

    void func_00024D60(unsigned int index, int value);
    int func_00024DB0();
    int func_00024E10(int index);
    int func_00024E70();
    int func_00024EF0(int page);
    virtual void func_00011C90();
};

// Slot 1: one step of the cache filler, by state (+0x54). 0: in mode 1, finds the next page (+0x4c, of 9) that
// func_00024EF0 says is missing (state 6: load its list) or takes the current one on (state 1). 1: finds the first
// file not marked done (the test reads the bit of +0x50, not of the counter) (state 2), all done: state 5. 2-4: copies
// file +0x50 (request 0x1e) and marks it (state 5). 5: writes the page's marker; page 9 removes the node, others
// move +0x4c on. 6-7: loads the page's list (request 0x1f) into +0x17c / +0x178 (state 1).
void Object_00024CF0::func_00011C90()
{
    switch (state) {
    case 0:
        if (mode != 1) {
            return;
        }
        if (page == next) {
            state = 1;
            index++;
        } else {
            unsigned int i;
            for (i = 0; i < 9; i++) {
                if (!func_00024EF0(next)) {
                    page = next;
                    index = 0;
                    if (list) {
                        func_00025740(0x1f, 0);
                    }
                    list = 0;
                    state = 6;
                    return;
                }
                next++;
                if (next >= 9) {
                    next = 0;
                }
            }
            if (i == 9) {
                page = 9;
                state = 5;
                return;
            }
        }
    case 1:
        if (mode == 1) {
            unsigned int i;
            for (i = index; i < count; i++) {
                unsigned int word = index / 32;
                if (!(done[page][word] & (1 << (index - word * 32)))) {
                    index = i;
                    state = 2;
                    break;
                }
            }
            if (i == count) {
                state = 5;
            }
            return;
        }
        state = 0;
        return;
    case 2:
        if (!func_00024E10(index)) {
            if (!func_000256A0(0x1e, list[index])) {
                return;
            }
            state = 3;
        } else {
            state = 4;
            return;
        }
    case 3:
        if (!func_000256C0(0x1e, 0)) {
            return;
        }
        if (!func_00025700(0x1e, 0, 0, 0)) {
            state = 0;
            return;
        }
        state = 4;
        func_00025740(0x1e, 0);
    case 4:
        func_00024D60(index, 1);
        if (!func_00024DB0()) {
            state = 0;
            return;
        }
        state = 5;
    case 5:
        if (!func_00024E70()) {
            return;
        }
        if (page != 9) {
            state = 0;
            next = page + 1;
            if (next >= 9) {
                next = 0;
            }
            return;
        }
        func_00011BE0(this);
        func_00011C20(child);
        return;
    case 6:
        if (!func_000256A0(0x1f, page)) {
            return;
        }
        state = 7;
    case 7: {
        if (!func_000256C0(0x1f, 0)) {
            return;
        }
        Files_00025040 *files = (Files_00025040 *)func_00025700(0x1f, 0, 0, 0);
        if (files) {
            count = files->count;
            list = files->list;
            state = 1;
            return;
        }
        next++;
        if (next >= 9) {
            next = 0;
        }
        state = 0;
        return;
    }
    }
}
