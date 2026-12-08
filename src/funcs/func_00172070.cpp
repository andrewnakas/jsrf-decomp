extern "C" void * __cdecl memset(void *, int, unsigned int);
struct SoundBuffer;
struct Stream;
long __stdcall func_0019F1A0(SoundBuffer *);
unsigned long __stdcall func_0019E50D(Stream *);
struct Releasable {
    virtual void slot0(); virtual void slot1(); virtual unsigned long __stdcall release();
};
struct Item { char unknown_00[0x23c]; Releasable *object; char unknown_240[0x14]; };
struct ItemList { char allocator; Item *first, *last, *end; };
struct Object_00174220 {
    struct Node { Node *next, *previous; void *value; };
    struct iterator { Node *node; };
    char allocator; Node *head; unsigned int size;
    iterator func_0016E2C0(iterator, iterator) throw();
    void clear() { iterator first = {head == 0 ? 0 : head->next}, last = {head}; func_0016E2C0(first, last); }
};
struct Object_001E3C08 {
    virtual long __stdcall func_00172070();
    char unknown_04[0xc]; Stream *buffer, *second;
    unsigned long record_18[6], record_30[18];
    char unknown_78[0x80];
    unsigned long value_f8, value_fc, value_100, value_104;
    long minimum; unsigned long value_10c, maximum, value_114;
    unsigned long value_118, value_11c, value_120, value_124, value_128;
    Releasable *reader;
    unsigned long value_130;
    char unknown_134[0x23c]; unsigned long value_370, value_374;
    char unknown_378[0x44]; ItemList items;
    unsigned long selected; Object_00174220 queue;
    char unknown_3dc[0x45c]; Releasable *owner;
    long __stdcall func_00170A50();
};
// Releases sound resources and queued references, then resets playback state.
long __stdcall Object_001E3C08::func_00172070()
{
    if (buffer) {
        func_00170A50();
        if (buffer) func_0019F1A0((SoundBuffer *)buffer);
        if (reader) { reader->release(); reader = 0; }
        if (owner) { owner->release(); owner = 0; }
        if (buffer) { func_0019E50D(buffer); buffer = 0; }
        if (second) { func_0019E50D(second); second = 0; }
        memset(record_18, 0, sizeof(record_18));
        memset(record_30, 0, sizeof(record_30));
        value_f8 = 0; value_fc = 0; value_100 = 0;
        value_118 = 0; value_11c = 0; value_120 = 0; value_124 = 0;
        value_128 = 0; value_130 = 0; value_104 = 0;
        minimum = -2000; value_10c = 0; maximum = 1000; value_114 = 0;
        value_370 = 0; value_374 = 0;
        for (Item *at = items.first; at != items.last; ++at) {
            if (at->object) { at->object->release(); at->object = 0; }
        }
        queue.clear();
        selected = 0;
        return 0;
    }
    return 0x800401f0;
}
