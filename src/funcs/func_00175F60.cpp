/* sym: ??0MemStream@@QAE@PAUUnknown@@@Z = 0x00175BC0 */
void *__cdecl operator new(unsigned int size);
void __cdecl operator delete(void *memory) throw();
extern "C" void *__cdecl memcpy(void *destination, const void *source, unsigned int size);

struct Guid;
struct Unknown;

void *__stdcall func_0014A838();
void *__stdcall func_001497DC(void *heap, unsigned long flags, unsigned long size);

// A list whose nodes are 0x20 bytes: the next and previous links and a 0x18-byte value (head node 0x175AD0).
struct Object_00175AD0 {
    // The 0x18-byte value of a node.
    struct Value {
        int word[6];
    };

    struct Node {
        Node *next;
        Node *previous;
        Value value;
    };

    Node *func_00177B50(Node *next, Node *previous, const Value &value);
    void func_00175CB0(unsigned int count);

    // Appends a copy of the value: a node (0x177B50) linked before the head node, counted by 0x175CB0.
    void push_back(const Value &value)
    {
        Node *where = head;
        Node *node = func_00177B50(where, where->previous, value);
        func_00175CB0(1);
        where->previous = node;
        node->previous->next = node;
    }

    // The list's iterator: a class around the node pointer.
    struct iterator {
        Node *node;

        iterator(Node *node) : node(node)
        {
        }
        Value &operator*() const
        {
            return node->value;
        }
        iterator &operator++()
        {
            node = node->next;
            return *this;
        }
        bool operator!=(const iterator &other) const
        {
            return node != other.node;
        }
    };

    iterator begin()
    {
        return iterator(head == 0 ? 0 : head->next);
    }
    iterator end()
    {
        return iterator(head);
    }

    char allocator;
    Node *head;
    unsigned int size;
};

// MemStream's first interface: the table at 0x1E3EA8.
struct FirstInterface {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};

// MemStream's second interface, at +4: the table at 0x1E3E98.
struct SecondInterface {
    virtual long __stdcall slot0(const Guid &id, void **object);
};

// MemStream, a stream over a block of memory (0x78 bytes, two interfaces, like MGameSound8).
struct MemStream : FirstInterface, SecondInterface {
    MemStream(Unknown *outer);
    virtual long __stdcall func_00175F60(void *argument);

    Unknown *outer;
    long references;
    void *data;
    unsigned long unknown_14;
    __int64 length;
    unsigned __int64 capacity;
    __int64 position;
    int growable;
    int mode;
    void *file;
    unsigned long unknown_3c;
    unsigned long unknown_40;
    unsigned long unknown_44;
    unsigned long unknown_48;
    unsigned long unknown_4c;
    unsigned long unknown_50;
    unsigned long unknown_54;
    unsigned long unknown_58;
    unsigned long unknown_5c;
    bool unknown_60;
    unsigned long unknown_64;
    Object_00175AD0 list;
    unsigned long unknown_74;
};

// Slot 16 (Clone): a new MemStream (0x175BC0) with a heap copy of the block, the same length, capacity, position and
// state, mode 3 (owns its block) and a copy of every record in the list; handed out with a reference. 0x8007000E
// when out of memory, 0x80070057 without an out pointer, 0x800401F0 (not initialised) before slot 3.
long __stdcall MemStream::func_00175F60(void *argument)
{
    FirstInterface **clone = (FirstInterface **)argument;
    if (mode) {
        if (clone) {
            MemStream *copy = new MemStream(0);
            if (!copy)
                return 0x8007000E;
            long result;
            copy->data = func_001497DC(func_0014A838(), 0, (unsigned long)length);
            if (copy->data)
                result = 0;
            else
                result = 0x8007000E;
            if (result >= 0) {
                memcpy(copy->data, data, (unsigned long)length);
                copy->length = length;
                copy->capacity = capacity;
                copy->position = position;
                copy->growable = growable;
                copy->mode = 3;
                copy->file = file;
                copy->unknown_3c = unknown_3c;
                copy->unknown_40 = unknown_40;
                copy->unknown_44 = unknown_44;
                copy->unknown_48 = unknown_48;
                copy->unknown_4c = unknown_4c;
                copy->unknown_60 = unknown_60;
                copy->unknown_64 = unknown_64;
                for (Object_00175AD0::iterator it = list.begin(); it != list.end(); ++it)
                    copy->list.push_back(*it);
                copy->slot1();
                *clone = copy;
            }
            copy->slot2();
            return result;
        }
        return 0x80070057;
    }
    return 0x800401F0;
}
