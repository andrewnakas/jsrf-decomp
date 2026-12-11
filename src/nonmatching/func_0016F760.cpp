/* fuzzy: 97.7 */
struct PairList {
    char allocator;
    void *head;
    unsigned int size;
    void func_0016EAC0(unsigned int count);
};
struct Object_0016E310 {
    struct Value { int first, second; };
    struct Node { Node *next, *previous; Value value; };
    struct iterator {
        Node *node;
        iterator(Node *p) : node(p) {}
    };
    char allocator;
    Node *head;
    unsigned int size;
    iterator func_0016E2C0(iterator first, iterator last) throw();
    Node *func_0016E360(Node *next, Node *previous, const Value &value);
    void clear() { func_0016E2C0(iterator(head == 0 ? 0 : head->next), iterator(head)); }
    iterator finish() { return iterator(head); }
    __forceinline void enqueue(int index, int flags) {
        Value value;
        value.first = index;
        value.second = flags;
        insert(head, value);
    }
    void insert(Node *where, const Value &value) {
        Node *node = func_0016E360(where, where->previous, value);
        ((PairList *)this)->func_0016EAC0(1);
        where->previous = node;
        node->previous->next = node;
    }
};
struct Item { char unknown[0x254]; };
struct ItemList {
    char allocator;
    Item *first, *last, *end;
    unsigned int size() const { return first == 0 ? 0 : last - first; }
};
struct Object_001E3B90 {
    virtual void slot0();
    char unknown_04[0x4e0];
    ItemList items;
    int position;
    Object_0016E310 queue;
    virtual long __stdcall func_0016F760(void *, void *);
};
// Queues a selected item, optionally clearing pending selections first.
long __stdcall Object_001E3B90::func_0016F760(void *argument1, void *argument2)
{
    unsigned long flags = (unsigned long)argument2;
    int mode = flags & 15;
    if (flags & 512) { queue.clear(); position = 0; }
    int index;
    if (mode == 0) index = (int)argument1;
    else if (mode == 1) index = position + (int)argument1;
    else index = items.size() + (int)argument1;
    if (index >= 0 && index < (int)items.size()) {
        queue.enqueue(index, flags);
    }
    return 0;
}
