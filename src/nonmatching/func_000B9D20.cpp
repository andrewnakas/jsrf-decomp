/* fuzzy: 87.2 */
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Contact_000B9D20 {
    Vector3 corners[3];
    unsigned int flags;
    char unknown_28[4];
    Vector3 point;
    float distance;
    Vector3 push;
    char unknown_48[0x10];
};

struct Other_000B9D20 {
    Vector3 corners[3];
    char unknown_24[0x2c];
    Vector3 point;
    float distance;
    Vector3 push;
    char unknown_6c[0x18];
};

struct Hits_000B9D20 {
    Contact_000B9D20 *contacts;
    unsigned int count;
    Other_000B9D20 *others;
    unsigned int otherCount;
};

// Picks the nearest contact (preferring those with flag bits 0 or 1 set) or, if closer, the nearest entry of
// hits->others; writes it to *nearest and returns 1 when an entry of hits->others won, 0 otherwise.
int func_000B9D20(Hits_000B9D20 *hits, Contact_000B9D20 **nearest)
{
    int result = 0;
    float best = -1.0f;
    float priorityDist = -1.0f;
    int hasPriority = 0;
    *nearest = 0;

    if (hits->count > 0) {
        if ((hits->contacts[0].flags & 1) || (hits->contacts[0].flags & 2)) {
            priorityDist = hits->contacts[0].distance;
            hasPriority = 1;
        }
        best = hits->contacts[0].distance;
        *nearest = &hits->contacts[0];
        unsigned int i = 0;
        while (i < hits->count) {
            if (hits->contacts[i].distance < best) {
                if (hasPriority == 1) {
                    if (!(hits->contacts[i].flags & 3)) {
                        i++;
                        continue;
                    }
                    priorityDist = hits->contacts[i].distance;
                }
                best = hits->contacts[i].distance;
                *nearest = &hits->contacts[i];
                if (hits->contacts[i].flags & 3) {
                    priorityDist = hits->contacts[i].distance;
                    hasPriority = 1;
                }
                i++;
                continue;
            } else if (hits->contacts[i].flags & 3) {
                if (hits->contacts[i].distance < priorityDist) {
                    priorityDist = hits->contacts[i].distance;
                    *nearest = &hits->contacts[i];
                    hasPriority = 1;
                } else if (priorityDist == -1.0f) {
                    priorityDist = hits->contacts[i].distance;
                    *nearest = &hits->contacts[i];
                    hasPriority = 1;
                }
            }
            i++;
        }
    }

    if (hits->otherCount > 0) {
        if (best < 0.0f) {
            result = 1;
            best = hits->others[0].distance;
            *nearest = (Contact_000B9D20 *)&hits->others[0];
        }
        for (unsigned int i = 0; i < hits->otherCount; i++) {
            if (hits->others[i].distance < best) {
                result = 1;
                best = hits->others[i].distance;
                *nearest = (Contact_000B9D20 *)&hits->others[i];
            }
        }
    }

    return result;
}
