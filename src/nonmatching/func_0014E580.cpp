/* fuzzy: 49.5 */
// Slots 2 to 7 of the table at data_00264F78 (0x10 bytes each): an object, two unused words here and its
// reference count.
struct Slot_0014E580 {
    void *object;
    unsigned long unknown_04;
    unsigned long unknown_08;
    unsigned long references;
};

long __stdcall func_0018CE80(unsigned long index, unsigned long *out);
long __stdcall func_0018E160(unsigned long index, void *object);
void __stdcall func_00199B60(void *memory);
void operator delete(void *memory);

// Drops one reference to `object` in the slot table at `table` (searching slots 2 to 7; retail decrements
// the word past slot 7 when it is not there). On the last reference it reads the 6-dword record of that
// slot index (func_0018CE80), clears the index (func_0018E160 with null), frees the record's second word
// (func_00199B60) and `object` (operator delete, 0x4A900), and empties the slot.
// Retail passes `table` in eax (custom convention from link-time code generation) and `object` on the
// stack, removed by the caller; here both are ordinary stack parameters.
void func_0014E580(unsigned long *table, void *object)
{
    Slot_0014E580 *slot;
    unsigned long index;

    if (!object) {
        return;
    }
    slot = (Slot_0014E580 *)table + 2;
    for (index = 2; index < 8; index++) {
        if (slot->object == object) {
            break;
        }
        slot++;
    }
    if (--slot->references == 0) {
        unsigned long record[6] = {0, 0, 0, 0, 0, 0};
        func_0018CE80(index, record);
        func_0018E160(index, 0);
        func_00199B60((void *)record[1]);
        operator delete(object);
        slot->object = 0;
        slot->unknown_04 = 0;
        slot->unknown_08 = 0;
        slot->references = 0;
    }
}
