extern "C" void *__cdecl memset(void *, int, unsigned int);
struct Guid;
struct Item {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    char unknown_04[8];
    long value, value_10, value_14, unknown_18, value_1c;
    char unknown_20[0x14];
    long key;
    char unknown_38[0x30];
    unsigned long block[8];
    unsigned long value_88;
};
struct State { long value, value_04, value_08, value_0c; void *block; unsigned long value_14; };
struct Object_00174220 {
    struct Node { Node *next, *previous; Item *value; };
    struct iterator {
        Node *node;
        iterator(Node *p) : node(p) {}
        Item *operator*() const { return node->value; }
        void operator++() { node = node->next; }
        bool operator!=(const iterator &other) const { return node != other.node; }
    };
    iterator func_00164150();
    iterator finish() { return iterator(head); }
    char allocator;
    Node *head;
    unsigned int size;
};
struct Summary { unsigned long size, flags, value, value_0c, value_10, value_14; State *states; };
struct Object_001E19E0 {
    virtual void slot0();
    char unknown_04[8];
    void *ready;
    char unknown_10[0x104];
    long count;
    char unknown_118[0x10];
    Object_00174220 items;
    char unknown_134[4];
    State *states;
    virtual long __stdcall func_001641E0(void *, void *, void *);
    long __stdcall func_00164350(void *, void *, void *);
    virtual long __stdcall func_001645B0(void *);
};
extern "C" int __cdecl abs(int);
// Reads the strongest state for a key or the first nonzero state, according to the flag.
long __stdcall Object_001E19E0::func_00164350(void *argument1, void *argument2, void *argument3)
{
    if (ready) {
        if ((int)argument1 >= 0 && (int)argument1 < count && argument2) {
            State *state = (State *)argument2;
            memset(state, 0, sizeof(State));
            if ((unsigned long)argument3 & 0x80000000) {
                // The helper fills a stack iterator, then the walk keeps its own node pointer
                // (0x1643a9/0x1643ae and 0x16442c/0x164431).
                Object_00174220::iterator begin = items.func_00164150();
                for (Object_00174220::iterator at = begin; at != items.finish(); ++at) {
                    Item *item = *at;
                    if (item && item->key == (int)argument1 && abs(item->value) > abs(state->value)) {
                        state->value = item->value;
                        state->value_04 = item->value_10;
                        state->value_08 = item->value_1c;
                        state->value_0c = item->value_14;
                        state->block = item->block;
                        state->value_14 = item->value_88;
                    }
                }
            } else {
                // The helper fills a stack iterator, then the walk keeps its own node pointer
                // (0x1643a9/0x1643ae and 0x16442c/0x164431).
                Object_00174220::iterator begin = items.func_00164150();
                for (Object_00174220::iterator at = begin; at != items.finish(); ++at) {
                    Item *item = *at;
                    if (item && item->key == (int)argument1) {
                        state->value = item->value;
                        state->value_04 = item->value_10;
                        state->value_08 = item->value_1c;
                        state->value_0c = item->value_14;
                        state->block = item->block;
                        state->value_14 = item->value_88;
                        if (state->value || state->value_04 || state->value_08 || state->value_0c) break;
                    }
                }
            }
            return 0;
        }
        return 0x80070057;
    }
    return 0x800401f0;
}
