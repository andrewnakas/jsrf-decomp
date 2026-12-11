/* fuzzy: 97.7 */
struct Guid;

// The list's size check (the same class layout as Object_0016E310, named PairList where it is defined).
struct PairList {
    char allocator;
    void *head;
    unsigned int size;

    void func_0016EAC0(unsigned int count);
};

// A list whose nodes are 0x10 bytes: the next and previous links and an 8-byte value (head node 0x16E310).
struct Object_0016E310 {
    // The 8-byte value of a node.
    struct Value {
        int first;
        int second;
    };

    struct Node {
        Node *next;
        Node *previous;
        Value value;
    };

    // The list's iterator: a class around the node pointer.
    struct iterator {
        Node *node;

        iterator(Node *node) : node(node)
        {
        }
    };

    // Erases every node.
    void clear()
    {
        func_0016E2C0(iterator(head == 0 ? 0 : head->next), iterator(head));
    }
    // Appends a node holding a copy of the value.
    void push_back(const Value &value)
    {
        insert(end(), value);
    }
    iterator end()
    {
        return iterator(head);
    }
    // Inserts a node holding a copy of the value before `where`.
    void insert(iterator where, const Value &value)
    {
        Node *next = where.node;
        Node *node = func_0016E360(next, next->previous, value);
        ((PairList *)this)->func_0016EAC0(1);
        next->previous = node;
        node->previous->next = node;
    }
    iterator func_0016E2C0(iterator first, iterator last) throw();
    Node *func_0016E360(Node *next, Node *previous, const Value &value);

    char allocator;
    Node *head;
    unsigned int size;
};

// The entries of the std::vector at +0x3bc (0x254 bytes each).
struct Item {
    char unknown[0x254];
};

// A std::vector of them.
struct ItemList {
    unsigned int size() const
    {
        return first == 0 ? 0 : last - first;
    }

    char allocator;
    Item *first;
    Item *last;
    Item *end;
};

// The streaming sound class whose table is at 0x1E3C08.
struct Object_001E3C08 {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3(); virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11(); virtual void slot12();
    virtual void slot13(); virtual void slot14(); virtual void slot15(); virtual void slot16(); virtual void slot17();
    virtual void slot18(); virtual void slot19(); virtual void slot20(); virtual void slot21(); virtual void slot22();
    virtual long __stdcall func_00172540(void *argument1, void *argument2);

    char unknown_04[0x3b8];
    ItemList items;
    unsigned int selected;
    Object_0016E310 list;
};

// Queues an item: the index is the first argument counted from the first item (origin 0 in the low four bits of
// the flags), from the selected item (1) or from the end (otherwise); flag 0x200 empties the queue and the
// selection first. An index inside the item list is queued with the flags.
long __stdcall Object_001E3C08::func_00172540(void *argument1, void *argument2)
{
    unsigned long flags = (unsigned long)argument2;
    unsigned long origin = flags & 0xf;
    if (flags & 0x200) {
        list.clear();
        selected = 0;
    }
    int index;
    if (origin == 0)
        index = (int)argument1;
    else if (origin == 1)
        index = selected + (int)argument1;
    else
        index = items.size() + (int)argument1;
    if (index >= 0 && index < (int)items.size()) {
        Object_0016E310 *queue = &list;
        Object_0016E310::Value value;
        value.first = index;
        value.second = flags;
        queue->insert(queue->end(), value);
    }
    return 0;
}
