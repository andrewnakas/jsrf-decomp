/* fuzzy: 15.4 */
struct Keys {
    int unknown_00;
    int count;
    char *data;
    int stride;
    char *current;
    char *next;
};

// Points `current` at key `index` and `next` at the key after it, when `index` is below the count; otherwise leaves
// both. __fastcall: the keys arrive in ecx and the index in edx (func_0015F4A0, func_0015F4E0).
void __fastcall func_0015F3D0(Keys *keys, int index)
{
    if (index < keys->count) {
        keys->current = keys->data + index * keys->stride;
        keys->next = keys->current + keys->stride;
    }
}
