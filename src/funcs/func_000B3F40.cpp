struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;

// A follower of the path (only the fields this method uses): its id at 0x8, its distance along the path at 0x1bc
// and its length at 0x1c4.
struct Object_000ACFB0 {
    char unknown_000[8];
    int id;
    char unknown_00c[0x1b0];
    float distance;
    char unknown_1c0[4];
    float length;
};

// The path the object follows: the ids of up to ten followers at 0x8c.
struct Object_000B45A0 {
    char unknown_00[0x8c];
    int followers[10];

    int func_000B3F40(Object_000ACFB0 *object);
};

// 1 when another follower is ahead of the object by more than 0 and at most 3.5 times its length, or level with it
// and listed after it (the object's own place is left unset when it is not listed, as retail does); else 0.
int Object_000B45A0::func_000B3F40(Object_000ACFB0 *object)
{
    unsigned int own;
    unsigned int i;
    for (i = 0; i < 10; i++) {
        if (followers[i]) {
            Object_000ACFB0 *other = (Object_000ACFB0 *)data_0022FCE0->func_000128C0(followers[i]);
            if (other && other->id == object->id) {
                own = i;
                break;
            }
        }
    }
    for (i = 0; i < 10; i++) {
        if (followers[i]) {
            Object_000ACFB0 *other = (Object_000ACFB0 *)data_0022FCE0->func_000128C0(followers[i]);
            if (other && other->id != object->id) {
                float gap = other->distance - object->distance;
                if (gap > 0.0f && gap <= object->length * 3.5) {
                    return 1;
                }
                if (gap == 0.0f && own > i) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
