struct Child;
struct Node { Node *next, *previous; Child *value; };
struct Child {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual long __stdcall slot5(void *id, unsigned long flags, Child **output);
    char unknown_04[0x14];
    void *id;
};
struct List {
    struct iterator {
        Node *node;
        iterator(Node *p) : node(p) {}
        iterator(const iterator &other) : node(other.node) {}
        Child *operator*() const { return node->value; }
        iterator &operator++() { node = node->next; return *this; }
        bool operator!=(const iterator &other) const { return node != other.node; }
    };
    char allocator;
    Node *head;
    unsigned long size;
    iterator begin() { return iterator(head == 0 ? 0 : head->next); }
    iterator finish() { return iterator(head); }
};
struct Object_001E3DE4 {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual void slot2();
    virtual void slot3();
    char unknown_04[8];
    void *ready;
    char unknown_10[8];
    void *id;
    unsigned long dirty;
    char unknown_20[0xc];
    List list;
    virtual void slot4();
    virtual long __stdcall func_00174120(void *, void *, void *);
};

// Slot 5, find: hands out (with a reference) this node or the first child whose id is the given one; with flag 1
// each child searches its own children too. 0x800710D8 when none has it, 0x800401F0 when not ready, E_INVALIDARG
// without an id or an output.
long __stdcall Object_001E3DE4::func_00174120(void *argument1, void *argument2, void *argument3)
{
    long result;
    if (ready) {
        if (argument1 && argument3) {
            Child **output = (Child **)argument3;
            if (argument1 == id) {
                slot1();
                *output = (Child *)this;
                result = 0;
            } else {
                result = 0x800710D8;
                for (List::iterator at = list.begin(); at != list.finish(); ++at) {
                    Child *child = *at;
                    if ((unsigned long)argument2 & 1)
                        result = child->slot5(argument1, (unsigned long)argument2, output);
                    else if (argument1 == child->id) {
                        child->slot1();
                        *output = child;
                        result = 0;
                    }
                    if (result == 0)
                        break;
                }
            }
        } else
            result = 0x80070057;
    } else
        result = 0x800401F0;
    return result;
}
