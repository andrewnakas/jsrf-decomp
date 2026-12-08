struct Item {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    char unknown_04[0x30];
    long key;
};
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
struct Object_001E19E0 {
    virtual void slot0();
    char unknown_04[8];
    void *ready;
    char unknown_10[0x104];
    long count;
    char unknown_118[0x10];
    Object_00174220 items;
    virtual long __stdcall func_001641E0(void *, void *, void *);
};
// Returns the nth item matching a key, or the nth item overall when key is negative.
long __stdcall Object_001E19E0::func_001641E0(void *argument1, void *argument2, void *argument3)
{
    long result;
    if (ready) {
        if ((int)argument1 < count && (unsigned int)argument2 < items.size && argument3) {
            if ((int)argument1 >= 0) {
                unsigned int index = 0;
                result = 0x800710d8;
                Object_00174220::iterator begin = items.func_00164150();
                Object_00174220::iterator end = items.finish();
                for (Object_00174220::iterator at = begin; at != end; ++at) {
                    Item *item = *at;
                    if (item && item->key == (int)argument1) {
                        if (index == (unsigned int)argument2) {
                            item->slot1();
                            *(Item **)argument3 = item;
                            result = 0;
                            break;
                        }
                        ++index;
                    }
                }
            } else {
                Object_00174220::iterator begin = items.func_00164150();
                Object_00174220::iterator at = begin;
                for (int n = (int)argument2 + 1; n > 0; --n)
                    ++at;
                (*at)->slot1();
                *(Item **)argument3 = *at;
                result = 0;
            }
        } else {
            result = 0x80070057;
        }
    } else {
        result = 0x800401f0;
    }
    return result;
}
