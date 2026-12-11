// An entry of the hash table at +0x890 (chains by the key's low byte, linked at +0x94).
struct Entry_000179B0 {
    // A rail position: the rider's id, the segment index and fraction, the speed and the direction flag.
    struct Record {
        int id;
        int index;
        float fraction;
        float speed;
        int reverse;
    };

    char unknown_00[0x38];
    int key;
    Record records[4];
    unsigned int count;
    int unknown_90;
    Entry_000179B0 *next;
};

struct Object_00016200 {
    char unknown_000[0x890];
    Entry_000179B0 *buckets[0x100];

    void func_000179E0(int key, int id, int index, float fraction, float speed, int reverse);
};

// Adds a rail position (func_0008FE10, its only caller) to the entry registered under a key, up to four.
void Object_00016200::func_000179E0(int key, int id, int index, float fraction, float speed, int reverse)
{
    for (Entry_000179B0 *entry = buckets[key & 0xff]; entry; entry = entry->next) {
        if (entry->key == key) {
            if (entry->count < 4) {
                Entry_000179B0::Record *record = &entry->records[entry->count];
                record->id = id;
                record->index = index;
                record->fraction = fraction;
                record->speed = speed;
                record->reverse = reverse;
                entry->count++;
            }
            return;
        }
    }
}
