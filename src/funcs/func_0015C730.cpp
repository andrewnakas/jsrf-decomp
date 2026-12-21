extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);
extern "C" void *__cdecl memcpy(void *destination, const void *source, unsigned int size);

void *__stdcall func_00145A2F(void *address, unsigned long size, unsigned long type, unsigned long protect);
long __stdcall func_00145A99(void *first, unsigned long second, unsigned long third, unsigned long *result);

static inline void *AllocZero(unsigned int size)
{
    void *memory = func_00145A2F(0, size, 0x3000, 4);
    if (memory)
        memset(memory, 0, size);
    return memory;
}

static inline unsigned long ProtectMemory(void *first, unsigned long second, unsigned long third)
{
    unsigned long result = 0;
    func_00145A99(first, second, third, &result);
    return result;
}

struct Buffer {
    virtual long __stdcall slot0();
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual unsigned long __stdcall func_0C(unsigned long kind);
    virtual long __stdcall slot4(void **data, unsigned long flags);
    virtual void __stdcall slot5();
    virtual long __stdcall slot6(void **data, unsigned long flags);
    virtual void __stdcall slot7();
};

struct Interface_00265110 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual void __stdcall slot22();
    virtual void __stdcall slot23();
    virtual void __stdcall slot24();
    virtual void __stdcall slot25();
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28();
    virtual void __stdcall slot29();
    virtual void __stdcall slot30();
    virtual void __stdcall slot31();
    virtual void __stdcall slot32();
    virtual void __stdcall slot33();
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36();
    virtual void __stdcall slot37();
    virtual void __stdcall slot38();
    virtual void __stdcall slot39();
    virtual void __stdcall slot40();
    virtual void __stdcall slot41();
    virtual void __stdcall slot42();
    virtual void __stdcall slot43();
    virtual void __stdcall slot44();
    virtual void __stdcall slot45();
    virtual void __stdcall slot46();
    virtual void __stdcall slot47();
    virtual void __stdcall slot48();
    virtual void __stdcall slot49();
    virtual void __stdcall slot50();
    virtual void __stdcall slot51();
    virtual void __stdcall slot52();
    virtual void __stdcall slot53();
    virtual long __stdcall slot54(unsigned long format, unsigned long vertices, unsigned long indices,
                                  unsigned long usage, Buffer **out);
};

extern Interface_00265110 *data_00265110;

struct Slot {
    Buffer *buffer;
    void *memory;
    unsigned long format;
    unsigned long size;
    unsigned long value_10;
    unsigned long usage;
    unsigned long unknown_18[2];
};

// A class whose table is at 0x1E1640 (26 slots; created by 0x159D70).
struct Object_001E1640 {
    virtual long __stdcall func_0015C730(unsigned long argument1, unsigned long argument2, unsigned long argument3);

    Slot *slots;
    unsigned int count;

    // FAKEMATCH: `held` is a volatile copy of the free slot, stored in the found path only. Retail spills the slot
    // between the null test and its branch (`cmp eax, ebp; mov [esp + 0x44], eax; je` at 0x15C76D..0x15C773) and
    // reloads it for the tail stores (`mov eax, [esp + 0x44]` at 0x15CB97); the not-found path keeps its own
    // `return 0` epilogue (0x15C75C).
    Slot *FreeSlot(Slot *volatile *held)
    {
        for (unsigned int i = 0; i < count; i++) {
            if (!slots[i].buffer) {
                *held = &slots[i];
                return &slots[i];
            }
        }
        return 0;
    }
};

// Merges argument2 compatible mesh buffer slots from the array argument1 into a single new slot, concatenating their
// vertex buffers, index buffers (inserting degenerate strip links when primitive type is 1), and optional software copies.
long __stdcall Object_001E1640::func_0015C730(unsigned long argument1, unsigned long argument2,
                                              unsigned long argument3)
{
    // FAKEMATCH: volatile slot copy (see FreeSlot): retail's spill at 0x15C76F, reload at 0x15CB97.
    Slot *volatile held;
    Slot *slot = FreeSlot(&held);
    if (!slot)
        goto none;

    Slot **items = (Slot **)argument1;
    unsigned long firstKind = items[0]->buffer->func_0C(1);
    unsigned long vertexStride = items[0]->buffer->func_0C(2);
    void *hasMemory = items[0]->memory;
    unsigned long format = items[0]->format;
    unsigned long stride = items[0]->size;
    unsigned long value_10 = items[0]->value_10;
    unsigned long usage = items[0]->usage;

    for (unsigned int i = 1; i < argument2; i++) {
        if (firstKind != items[i]->buffer->func_0C(1))
            goto none;
        if (hasMemory) {
            if (!items[i]->memory)
                goto none;
        } else {
            if (items[i]->memory)
                goto none;
        }
        if (format != items[i]->format)
            goto none;
        if (value_10 != items[i]->value_10)
            goto none;
        if (usage != items[i]->usage)
            goto none;
    }

    unsigned long totalVerts = 0;
    unsigned long totalIndices = 0;
    for (unsigned int i = 0; i < argument2; i++) {
        Buffer *buf = items[i]->buffer;
        totalVerts += buf->func_0C(3);
        totalIndices += buf->func_0C(4);
        if (value_10 == 1 && i < argument2 - 1)
            totalIndices += (buf->func_0C(4) & 1) ? 3 : 2;
    }
    if (items[0]->buffer->func_0C(4) == 0)
        totalIndices = 0;

    Buffer *created = 0;
    if (data_00265110->slot54(firstKind, totalVerts, totalIndices, usage, &created) < 0)
        goto none;

    void *locked = 0;
    long result = created->slot4(&locked, 0);
    if (result >= 0) {
        unsigned char *dst = (unsigned char *)locked;
        for (unsigned int i = 0; i < argument2; i++) {
            Buffer *srcBuf = items[i]->buffer;
            unsigned long byteSize = srcBuf->func_0C(3) * vertexStride;
            void *srcVerts = 0;
            result = srcBuf->slot4(&srcVerts, 0);
            if (result >= 0) {
                memcpy(dst, srcVerts, byteSize);
                srcBuf->slot5();
            }
            dst += byteSize;
        }
        created->slot5();
    }

    if (result >= 0 && totalIndices) {
        result = created->slot6(&locked, 0);
        if (result >= 0) {
            unsigned short *dstIdx = (unsigned short *)locked;
            unsigned long baseVertex = 0;
            unsigned long lastIndex = 0;
            unsigned long prevCount = 0;
            for (unsigned int i = 0; i < argument2; i++) {
                Buffer *srcBuf = items[i]->buffer;
                unsigned long idxCount = srcBuf->func_0C(4);
                unsigned short *srcIdx = 0;
                result = srcBuf->slot6((void **)&srcIdx, 0);
                if (result >= 0) {
                    if (value_10 == 1 && i != 0) {
                        if (prevCount & 1) {
                            dstIdx[0] = (unsigned short)lastIndex;
                            dstIdx[1] = (unsigned short)lastIndex;
                            dstIdx[2] = (unsigned short)(srcIdx[0] + baseVertex);
                            dstIdx += 3;
                        } else {
                            dstIdx[0] = (unsigned short)lastIndex;
                            dstIdx[1] = (unsigned short)(srcIdx[0] + baseVertex);
                            dstIdx += 2;
                        }
                    }
                    for (unsigned int j = 0; j < idxCount; j++)
                        dstIdx[j] = (unsigned short)(srcIdx[j] + baseVertex);
                    lastIndex = srcIdx[idxCount - 1] + baseVertex;
                    prevCount = idxCount;
                    srcBuf->slot7();
                }
                baseVertex += srcBuf->func_0C(3);
                dstIdx += idxCount;
            }
            created->slot7();
        }
    }

    void *memory = 0;
    if (result >= 0) {
        if (hasMemory) {
            memory = AllocZero(totalVerts * stride);
            if (!memory)
                goto failed;
            unsigned char *dst = (unsigned char *)memory;
            for (unsigned int i = 0; i < argument2; i++) {
                unsigned long chunk = items[i]->buffer->func_0C(3) * stride;
                memcpy(dst, items[i]->memory, chunk);
                dst += chunk;
            }
            ProtectMemory(memory, totalVerts * stride, 2);
        }
        // FAKEMATCH: read `created` through a volatile alias after the slot copy, so the tail loads the slot first
        // and the buffer second, as retail (`mov eax, [esp + 0x44]; mov edx, [esp + 0x4c]` at 0x15CB97).
        Buffer *volatile *made = &created;
        Slot *out = held;
        out->buffer = *made;
        out->memory = memory;
        out->format = format;
        out->size = stride;
        out->value_10 = value_10;
        out->usage = usage;
        return (long)out;
    }

failed:
    while (created->slot2())
        ;
none:
    return 0;
}
