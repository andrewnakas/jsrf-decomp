struct Child;
struct Node { Node *next, *previous; Child *value; };
typedef int (__stdcall *Visitor)(void *, void *);
struct Child {
    virtual void slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual long __stdcall slot4(void *id, unsigned long flags, Visitor visitor, void *context);
    virtual long __stdcall slot5(void *id, unsigned long flags, void *output);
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
    char unknown_04[8];
    void *ready;
    char unknown_10[8];
    void *id;
    unsigned long dirty;
    char unknown_20[0xc];
    List list;
    virtual long __stdcall func_00174060(void *, void *, void *, void *);
    virtual long __stdcall func_00174120(void *, void *, void *);
};
// Visits this RIFF node and optionally descends through its children.
long __stdcall Object_001E3DE4::func_00174060(void *argument1, void *argument2, void *argument3, void *argument4)
{
    long result;
    if (ready) {
        if (argument3) {

            if (!argument1 || argument1 == id) result = !((Visitor)argument3)(this, argument4);
            else result = 0;
            if (!result) {
                for (List::iterator at = list.begin(); at != list.finish(); ++at) {
                    Child *child = *at;
                    if ((unsigned long)argument2 & 1)
                        result = child->slot4(argument1, (unsigned long)argument2, (Visitor)argument3, argument4);
                    else if (!argument1 || argument1 == child->id)
                        result = !((Visitor)argument3)(child, argument4);
                    if (result) break;
                }
            }
        } else result = 0x80070057;
    } else result = 0x800401f0;
    return result;
}
