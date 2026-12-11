/* fuzzy: 91.3 */
struct Guid;

// The objects the input and the slots below hand out.
struct Part {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
};

// The input object the description is opened on (MGameInput8): slot 6 creates a part.
struct Input {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual long __stdcall slot6(unsigned long id, unsigned long type, Part **part);
};

// One 0x14-byte entry of a description: what slot 6 of the input creates, and `count` 0x5c-byte items.
struct Entry {
    unsigned long unknown_00;
    unsigned long id;
    unsigned long type;
    unsigned int count;
    char *items;
};

// The description (0x114 bytes) given to slot 3.
struct Description {
    unsigned long size;
    unsigned long records;
    unsigned int count;
    Entry *entries;
    char name[0x104];
};

// The 0x18-byte records of a list of the class whose table is at 0x1E19E0.
struct Record {
    char unknown[0x18];
};

// A std::vector of them.
struct RecordList {
    void func_00165100(unsigned int count);

    char allocator;
    Record *first;
    Record *last;
    Record *end;
};

char *__stdcall func_00148126(char *destination, const char *source);

// The class whose table is at 0x1E19E0 (0x144 bytes).
struct Object_001E19E0 {
    virtual long __stdcall func_00163DB0(const Guid &id, void **object);
    virtual unsigned long __stdcall func_00177FE0();
    virtual unsigned long __stdcall func_00163B90();
    virtual long __stdcall func_00165130(void *first, void *second);
    virtual long __stdcall func_001652E0(Part *part);
    virtual long __stdcall func_00164080(void *argument1, void *argument2, void *argument3);
    virtual long __stdcall func_00164900(void *argument);
    virtual long __stdcall func_00163BC0(void *item, Part **part);
    virtual long __stdcall func_00165090(Part *part);
    virtual long __stdcall func_001641E0(void *argument1, void *argument2, void *argument3);
    virtual long __stdcall func_001647B0(void *argument);

    void *outer;
    long references;
    Input *input;
    char name[0x104];
    unsigned long records_;
    char unknown_118[0x1c];
    RecordList records;
};

// Slot 3, open: keeps the input and the description's name and record count, then for each entry asks the input
// for a part (slot 6), adds it (slot 4) and adds the entry's items (slots 7 and 8). S_FALSE when an entry's part
// is missing; on a failure everything is taken back (slots 10 and 6) and the input dropped.
long __stdcall Object_001E19E0::func_00165130(void *first, void *second)
{
    Input *source = (Input *)first;
    Description *description = (Description *)second;
    if (input)
        return 0x800401f1;
    if (source && description && description->size == 0x114) {
        input = source;
        records_ = description->records;
        func_00148126(name, description->name);
        records.func_00165100(description->records);
        long result;
        if (!description->count)
            return 1;
        for (unsigned int i = 0; i < description->count; ++i) {
            Entry *entry = &description->entries[i];
            Part *part;
            if (source->slot6(entry->id, entry->type, &part) >= 0) {
                result = func_001652E0(part);
                if (part) {
                    part->slot2();
                    part = 0;
                }
                if (result == 0) {
                    for (unsigned int j = 0; j < entry->count; ++j) {
                        Part *item;
                        result = func_00163BC0(entry->items + j * 0x5c, &item);
                        if (result < 0)
                            break;
                        result = func_00165090(item);
                        if (item) {
                            item->slot2();
                            item = 0;
                        }
                        if (result < 0)
                            break;
                    }
                }
                if (result < 0)
                    break;
            } else
                result = 1;
        }
        if (result < 0) {
            func_001647B0(0);
            func_00164900(0);
            input = 0;
        }
        return result;
    }
    return 0x80070057;
}
