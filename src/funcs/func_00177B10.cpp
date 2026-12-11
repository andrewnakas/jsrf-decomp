/* sym: ??1Object_00175AD0@@QAE@XZ = 0x00177B10 */
void __cdecl operator delete(void *memory) throw();

// A list whose nodes are 0x20 bytes: the next and previous links and a 0x18-byte value. Its erase (0x16E2C0) and
// destructor (0x177B10) are the same functions as those of the list with 0xc-byte nodes (head node 0x174220).
struct Object_00175AD0 {
    struct Node {
        Node *next;
        Node *previous;
        int value[6];
    };

    // The list's iterator: a class around the node pointer.
    struct iterator {
        Node *node;

        iterator(Node *node) : node(node)
        {
        }
    };

    ~Object_00175AD0();

    // Erases every node.
    void clear()
    {
        func_0016E2C0(iterator(head == 0 ? 0 : head->next), iterator(head));
    }

    iterator func_0016E2C0(iterator first, iterator last) throw();

    char allocator;
    Node *head;
    unsigned int size;
};

// Destructor: erases every node, then frees the head node.
Object_00175AD0::~Object_00175AD0()
{
    clear();
    operator delete(head);
    head = 0;
    size = 0;
}
