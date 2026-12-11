/* fuzzy: 14.9 */
struct Keys {
    int unknown_00;
    int count;
    char *data;
    int stride;
    char *prev;
    char *current;
    char *next;
    char *next2;
};

// Positions the four keyframe pointers (prev, current, next, next2) around index, clamping at the ends.
void __fastcall func_0015F630(Keys *keys, int index)
{
    char *p = keys->data + index * keys->stride;
    if (index == 0) {
        keys->prev = p;
        keys->current = p;
        keys->next = p + keys->stride;
        keys->next2 = p + keys->stride + keys->stride;
    } else if (index == keys->count - 1) {
        keys->current = p;
        keys->next = p + keys->stride;
        keys->next2 = p + keys->stride;
        keys->prev = p - keys->stride;
    } else if (index < keys->count - 1) {
        keys->current = p;
        keys->next = p + keys->stride;
        keys->prev = p - keys->stride;
        keys->next2 = p + keys->stride + keys->stride;
    }
}
