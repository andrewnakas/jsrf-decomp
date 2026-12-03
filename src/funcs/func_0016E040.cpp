struct Voice {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual long __stdcall slot19(void *);
};
struct Node { Node *next, *previous; Voice *value; };
struct List {
    struct iterator {
        Node *node;
        iterator(Node *p) : node(p) {}
        Voice *operator*() const { return node->value; }
        iterator &operator++() { node = node->next; return *this; }
        bool operator!=(const iterator &other) const { return node != other.node; }
    };
    char allocator;
    Node *head;
    unsigned long size;
    iterator begin() { return iterator(head == 0 ? 0 : head->next); }
    iterator finish() { return iterator(head); }
};
struct Object_001E3B90 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual long __stdcall slot9(unsigned long *);
    virtual long __stdcall slot10(unsigned long);
    virtual long __stdcall slot11(unsigned long);
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual long __stdcall func_0016E040(void *);
    char unknown_04[0xc];
    void *buffer;
    char unknown_14[0x230];
    unsigned long state;
    char unknown_248[0x280];
    List list;
    char unknown_4d4[4];
    Voice **first, **last;
};
// Propagates playback changes and the argument to every active voice.
long __stdcall Object_001E3B90::func_0016E040(void *argument)
{
    if (buffer) {
        unsigned long status;
        slot9(&status);
        if (argument) {
            if (!(state & 1) && (status & 1)) {
                slot11(2);
                state = status;
            }
        } else if (state & 1) {
            if (state & 4) slot10(2);
            else slot10(0);
            state = 0;
        }
        for (List::iterator at = list.begin(); at != list.finish(); ++at) {
            Voice *voice = *at;
            if (voice) voice->slot19(argument);
        }
        for (Voice **at = first; at != last; ++at) {
            Voice *voice = *at;
            if (voice) voice->slot19(argument);
        }
        return 0;
    }
    return 0x800401f0;
}
