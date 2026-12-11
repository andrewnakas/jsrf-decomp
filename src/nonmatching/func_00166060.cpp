/* fuzzy: 87.1 */
extern "C" int __cdecl abs(int value);

struct Guid;

// The description slot 3 takes (0x5c bytes, its size first).
struct Description {
    unsigned long size;
    unsigned long unknown_04;
    long values[4];
    void *entries[8];
    char block[0x20];
    unsigned long last;
};

// What slot 8 reads its entries from: slot 22 gives an entry's value and range.
struct Source {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual long __stdcall slot22(void *entry, long *value, long *range);
};

// The class whose table is at 0x1E202C (0x8c bytes).
struct Object_001E202C {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual long __stdcall func_00166060(Source *source);
    void *outer;
    long references;
    long first;
    long second;
    long fourth;
    long value;
    long third;
    long unknown_20;
    long unknown_24;
    unsigned long unknown_28;
    unsigned int count;
    Description description;
};

// Slot 8: with a source, gathers the value and range of every entry (the first one's kept, a bit set for each);
// without one, turns the gathered pair into a scaled position (dead zone values[2], saturation values[3]), counts
// how long it has been held and sets the repeat trigger. 0x800401F0 before slot 3.
long __stdcall Object_001E202C::func_00166060(Source *source)
{
    if (description.size == 0x5c)
    {
        if (source)
        {
            for (unsigned int index = 0; index < count; ++index)
            {
                long value, range;
                if (source->slot22(description.entries[index], &value, &range) >= 0 && value)
                {
                    if (index == 0)
                    {
                        unknown_20 = value;
                        unknown_24 = range;
                    }
                    unknown_28 |= 1 << index;
                }
            }
            return 0;
        }
        long ratio;
        if (~(0xffffffff << count) == unknown_28 && unknown_20)
        {
            if (unknown_20 >= unknown_24) ratio = 10000;
            else if (unknown_20 <= -unknown_24) ratio = -10000;
            else ratio = unknown_20 * 10000 / unknown_24;
        }
        else
            ratio = 0;
        if (ratio >= 0)
        {
            if (ratio <= description.values[2]) first = 0;
            else if (ratio >= description.values[3]) first = 10000;
            else first = (ratio - description.values[2]) * 10000 / (description.values[3] - description.values[2]);
        }
        else
        {
            long magnitude = abs(ratio);
            if (magnitude <= description.values[2]) first = 0;
            else if (magnitude >= description.values[3]) first = -10000;
            else first = (description.values[2] - magnitude) * 10000 / (description.values[3] - description.values[2]);
        }
        if (first)
        {
            if (second >= 0) ++second;
            else second = 1;
        }
        else
        {
            if (second > 0) second = -second;
            else second = 0;
        }
        if (second == 1)
        {
            if (fourth) fourth = -fourth;
            else fourth = 1;
        }
        else if (fourth <= 0 || ++fourth > value)
            fourth = 0;
        if (second == 0)
        {
            third = 0;
            unknown_28 = 0;
            return 0;
        }
        if (second < 0)
        {
            third = -1;
            unknown_28 = 0;
            return 0;
        }
        if (second == 1)
        {
            third = 1;
            unknown_28 = 0;
            return 0;
        }
        if (second < description.values[0])
        {
            third = 0;
            unknown_28 = 0;
            return 0;
        }
        if (second == description.values[0])
        {
            unknown_28 = 0;
            third = 1;
            return 0;
        }
        if (description.values[1] && (second - description.values[0]) % description.values[1] == 0)
        {
            third = 1;
            unknown_28 = 0;
            return 0;
        }
        third = 0;
        unknown_28 = 0;
        return 0;
    }
    return 0x800401f0;
}
