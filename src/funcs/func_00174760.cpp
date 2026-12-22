extern "C" void *memset(void *destination, int value, unsigned int size);
void __cdecl operator delete(void *memory) throw();

struct Guid;

// A COM object held in the list.
struct Unknown {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};

// A list whose nodes are 0xc bytes: the next and previous links and a 4-byte value.
struct Object_00174220 {
    struct Node {
        Node *next;
        Node *previous;
        void *value;
    };

    // The list's iterator: a class around the node pointer.
    struct iterator {
        Node *node;

        iterator() : node(0)
        {
        }
        iterator(Node *node) : node(node)
        {
        }
        void *&operator*() const
        {
            return node->value;
        }
        iterator &operator++()
        {
            node = node->next;
            return *this;
        }
        iterator operator++(int)
        {
            iterator old = *this;
            node = node->next;
            return old;
        }
        bool operator==(const iterator &other) const
        {
            return node == other.node;
        }
        bool operator!=(const iterator &other) const
        {
            return node != other.node;
        }
    };

    iterator begin()
    {
        if (head == 0)
            return iterator(0);
        return iterator(head->next);
    }
    iterator end()
    {
        return iterator(head);
    }

    // Unlinks and frees the node (not the head node).
    void remove(iterator where)
    {
        Node *node = where.node;
        if (node != head) {
            node->previous->next = node->next;
            node->next->previous = node->previous;
            operator delete(node);
            --size;
        }
    }

    // Unlinks and frees the node (not the head node).
    iterator erase(iterator where)
    {
        Node *node = (where++).node;
        if (node != head) {
            node->previous->next = node->next;
            node->next->previous = node->previous;
            operator delete(node);
            --size;
        }
        return where;
    }

    // Puts the value before the position: a node (0x16E330) counted by 0x174460.
    iterator insert(iterator where, void *const &value)
    {
        Node *node = func_0016E330(where.node, where.node->previous, value);
        func_00174460(1);
        where.node->previous = node;
        node->previous->next = node;
        return iterator(where.node->previous);
    }

    void push_front(void *const &value)
    {
        insert(begin(), value);
    }
    void push_back(void *const &value)
    {
        insert(end(), value);
    }

    iterator func_00164150();
    Node *func_0016E330(Node *next, Node *previous, void *const &value);
    void func_00174460(unsigned int count);
    iterator func_001741E0(iterator where);
    iterator func_00174510(iterator where, void *const &value);

    char allocator;
    Node *head;
    unsigned int size;
};

// The class whose table is at 0x1E3DE4 (0x38 bytes): a RIFF or LIST chunk with a list of the chunks in it.
struct Object_001E3DE4 {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall func_00174760(void *after, void *chunk);

    Unknown *outer;
    long references;
    void *ready;
    void *source;
    long position;
    unsigned long tag;
    unsigned long dirty;
    unsigned long unknown_20[3];
    Object_00174220 list;
};

// Slot 11: moves the chunk (taking it out of the list first) to the front when the first argument is the object
// itself, to the back when it is null, or after the chunk given first (both must be in the list, 0x800710D8
// otherwise; that path holds a reference to the chunk); clears +0x1c. 0x80070057 without a chunk, 0x80004005 unless
// the tag is 'RIFF' or 'LIST'.
long __stdcall Object_001E3DE4::func_00174760(void *after, void *chunk)
{
    typedef Object_00174220::iterator Iterator;

    if (tag != 0x46464952 && tag != 0x5453494C) {
        return 0x80004005;
    }
    long hr;
    if (chunk) {
        if (after == this) {
            for (Iterator it = list.begin(); it != list.end(); ++it) {
                if (*it == chunk) {
                    list.remove(it);
                    break;
                }
            }
            list.push_front(chunk);
            hr = 0;
            dirty = hr;
        } else if (!after) {
            for (Iterator it = list.begin(); it != list.end(); ++it) {
                if (*it == chunk) {
                    list.remove(it);
                    break;
                }
            }
            list.push_back(chunk);
            hr = 0;
            dirty = hr;
        } else if (after != chunk) {
            Iterator position;
            Iterator found;
            // FAKEMATCH: the second clear of `position` (its constructor has cleared it) makes its address escape,
            // which keeps it on the stack: retail writes it from ebx at 0x1748B7 and tests it from memory at
            // 0x1748E5.
            memset(&position, 0, sizeof(position));
            Iterator it;
            // FAKEMATCH: copying from a local of its own block makes the loop start from the returned iterator's
            // stack slot, as retail does at 0x1748C0, instead of through the returned pointer.
            {
                Iterator first = list.func_00164150();
                it = first;
            }
            for (; it != list.end(); ++it) {
                // FAKEMATCH: the volatile read keeps `chunk` in its argument slot: retail compares with memory at
                // 0x1748DD and loads it again at 0x174904, where a plain read is hoisted into edx before the loop.
                if (*it == after) {
                    position = it;
                } else if (*it == *(void *volatile *)&chunk) {
                    found = it;
                }
                if (position.node && found.node) {
                    unsigned long clean;
                    // FAKEMATCH: both arms are the same clear and leave no test. The clear through memset keeps the
                    // zero apart from the other zeros (retail's `xor edi, edi` at 0x17490B), and the compare gives
                    // `found` the weight that puts its zero in ebx from the entry, as retail has it (0x174784).
                    if (found == it) {
                        memset(&clean, 0, sizeof(clean));
                    } else {
                        memset(&clean, 0, sizeof(clean));
                    }
                    ((Unknown *)chunk)->slot1();
                    list.func_001741E0(found);
                    list.func_00174510(++position, chunk);
                    dirty = clean;
                    hr = clean;
                    goto done;
                }
            }
            hr = 0x800710D8;
        } else {
            hr = 0;
        }
    } else {
        hr = 0x80070057;
    }
done:
    return hr;
}
