/* sym: ??0Object_001E3DE4@@QAE@PAUUnknown@@@Z = 0x00174310 */
struct Guid;
struct Unknown;
struct Source;

struct Stream {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual long __stdcall slot4(void *, unsigned long, unsigned long *, unsigned long);
    virtual void slot5();
    virtual long __stdcall slot6(unsigned __int64 *);
};

// A list whose nodes are 0xc bytes: the next and previous links and a 4-byte value.
struct Object_00174220 {
    struct Node {
        Node *next;
        Node *previous;
        void *value;
    };

    Node *func_0016E330(Node *next, Node *previous, void *const &value);
    void func_00174460(unsigned int count);

    void push_back(void *const &value)
    {
        Node *where = head;
        Node *node = func_0016E330(where, where->previous, value);
        func_00174460(1);
        where->previous = node;
        node->previous->next = node;
    }

    char allocator;
    Node *head;
    unsigned int size;
};

// The class whose table is at 0x1E3DE4 (0x38 bytes).
struct Object_001E3DE4 {
    Object_001E3DE4(Unknown *outer);
    virtual long __stdcall func_00173F30(const Guid &id, void **object);
    virtual unsigned long __stdcall func_00177FE0();
    virtual unsigned long __stdcall func_00173B80();
    virtual long __stdcall func_001746E0(void *argument1, void *argument2);
    virtual long __stdcall func_00174060(void *argument1, void *argument2, void *argument3, void *argument4);
    virtual long __stdcall func_00174120(void *argument1, void *argument2, void *argument3);
    virtual long __stdcall func_00173FC0(void *argument);
    virtual long __stdcall func_00173ED0(Source **source);
    virtual long __stdcall func_00173CF0(void *argument1, void *argument2);
    virtual long __stdcall func_00173D70(long *position);
    virtual long __stdcall func_00173DB0(void *argument1, void *argument2, void *argument3, void *argument4);
    virtual long __stdcall func_00174760(void *argument1, void *argument2);
    virtual long __stdcall func_00174240(void *argument);

    Unknown *outer;
    long references;
    void *ready;
    Source *source;
    long position;
    unsigned long unknown_18[5];
    Object_00174220 list;

    long __stdcall func_00174550(Stream *stream, unsigned long size);
};

// Reads the child chunks of a list chunk of `size` bytes: one child object (0x174310) per chunk, opened at the
// stream's position (slot 3, 0x1746E0) and kept in the list; on a failure the children read so far are dropped
// again (slot 12).
long __stdcall Object_001E3DE4::func_00174550(Stream *stream, unsigned long size)
{
    unsigned __int64 start, position;
    long result = stream->slot6(&start);
    if (result != 0)
        return result;
    position = start;
    do {
        result = stream->slot6(&position);
        if (result == 0 && position < start + size) {
            Object_001E3DE4 *child = new Object_001E3DE4(0);
            if (void *value = child) {
                result = child->func_001746E0(stream, this);
                if (result >= 0) {
                    child->func_00177FE0();
                    list.push_back(value);
                }
                child->func_00173B80();
            } else
                result = 0x8007000e;
        }
    } while (result == 0 && position < start + size);
    if (result < 0)
        func_00174240(0);
    return result;
}
