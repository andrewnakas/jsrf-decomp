void __cdecl operator delete(void *memory) throw();

struct Object_001E3DE4;

struct Object_00174220 {
    struct Node {
        Node *next;
        Node *prev;
        Object_001E3DE4 *value;
    };

    struct iterator {
        Node *node;
        Object_001E3DE4 *&operator*() const { return node->value; }
        iterator &operator++() { node = node->next; return *this; }
        bool operator!=(const iterator &other) const { return node != other.node; }
    };

    iterator func_0016E2C0(iterator first, iterator last) throw();

    iterator begin()
    {
        iterator it = { head == 0 ? 0 : head->next };
        return it;
    }
    iterator finish()
    {
        iterator it = { head };
        return it;
    }
    void erase(iterator pos)
    {
        Node *node = pos.node;
        if (node != head) {
            node->prev->next = node->next;
            node->next->prev = node->prev;
            operator delete(node);
            --size;
        }
    }
    void clear()
    {
        func_0016E2C0(begin(), finish());
    }

    char allocator;
    Node *head;
    unsigned int size;
};

// The class whose table is at 0x1E3DE4 (RIFF chunk reader, 0x38 bytes).
struct Object_001E3DE4 {
    virtual void __stdcall slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual long __stdcall func_00174240(void *argument);

    char unknown_04[0x18];
    unsigned long dirty;
    unsigned long unknown_20[3];
    Object_00174220 list;
};

// Slot 12: releases and removes the child `argument` from the list (or releases all children and clears the list
// when `argument` is null), zeroing the word at +0x1c.
long __stdcall Object_001E3DE4::func_00174240(void *argument)
{
    long result;
    if (argument) {
        result = 0x800710D8;
        for (Object_00174220::iterator at = list.begin(); at != list.finish(); ++at) {
            if (*at == argument) {
                ((Object_001E3DE4 *)argument)->slot2();
                list.erase(at);
                dirty = 0;
                break;
            }
        }
    } else {
        for (Object_00174220::iterator at = list.begin(); at != list.finish(); ++at) {
            if (*at) {
                (*at)->slot2();
                *at = 0;
            }
        }
        list.clear();
        dirty = 0;
        result = 0;
    }
    return result;
}
