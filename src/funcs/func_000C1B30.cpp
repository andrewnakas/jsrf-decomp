struct Vector3 {
    float x;
    float y;
    float z;
};

struct Contact_000C1B30 {
    char unknown_00[0x24];
    unsigned int flags;
    char unknown_28[0x10];
    float distance;
    Vector3 push;
    char unknown_48[0x10];
};

struct Other_000C1B30 {
    char unknown_00[0x48];
    unsigned int flags;
    char unknown_4c[0x10];
    float distance;
    Vector3 push;
    char unknown_6c[0x18];
};

struct Hits_000CD720 {
    Contact_000C1B30 *contacts;
    unsigned int count;
    Other_000C1B30 *others;
    unsigned int otherCount;
};

extern "C" void *__cdecl memset(void *, int, unsigned int);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C730(Vector3 *out, Vector3 *in, float scale);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);

struct Object_00157F10 {
    int func_000C1B30(Vector3 *outPush, Hits_000CD720 *hits, void **nearestOut, unsigned int mask);
};

// Finds the closest contact/other matching mask across both lists of hits, stores it in *nearestOut, initializes
// *outPush to its push vector, and accumulates all other matching entries' push vectors scaled by (1 - dot) when
// dot > 0 (or 1 otherwise) against the normalized primary push. Returns 1 if the primary hit came from hits->others.
int Object_00157F10::func_000C1B30(Vector3 *outPush, Hits_000CD720 *hits, void **nearestOut, unsigned int mask)
{
    void *bestHit = 0;
    int foundKind = 0;
    int isOther = 0;
    float best = 1000.0f;

    for (unsigned int i = 0; i < hits->count; i++) {
        if ((hits->contacts[i].flags & mask) && hits->contacts[i].distance < best) {
            best = hits->contacts[i].distance;
            bestHit = &hits->contacts[i];
            foundKind = 1;
        }
    }
    for (unsigned int i = 0; i < hits->otherCount; i++) {
        if ((hits->others[i].flags & mask) && hits->others[i].distance < best) {
            best = hits->others[i].distance;
            bestHit = &hits->others[i];
            foundKind = 2;
            isOther = 1;
        }
    }

    if (!foundKind) {
        memset(outPush, 0, sizeof(Vector3));
        *nearestOut = 0;
        return isOther;
    }

    *nearestOut = bestHit;
    Vector3 push;
    if (foundKind == 1) {
        push = ((Contact_000C1B30 *)bestHit)->push;
    } else {
        push = ((Other_000C1B30 *)bestHit)->push;
    }
    Vector3 primaryDir;
    Vector3 dir;
    *outPush = primaryDir = push;
    func_0014C410(&primaryDir, &primaryDir);

    for (unsigned int i = 0; i < hits->count; i++) {
        if ((hits->contacts[i].flags & mask) && bestHit != &hits->contacts[i]) {
            func_0014C410(&dir, &hits->contacts[i].push);
            float dot = func_0014C800(&dir, &primaryDir);
            float scale = (dot > 0.0f) ? (1.0f - dot) : 1.0f;
            func_0014C730(outPush, &hits->contacts[i].push, scale);
        }
    }

    for (unsigned int i = 0; i < hits->otherCount; i++) {
        if ((hits->others[i].flags & mask) && bestHit != &hits->others[i]) {
            func_0014C410(&dir, &hits->others[i].push);
            float dot = func_0014C800(&dir, &primaryDir);
            float scale = (dot > 0.0f) ? (1.0f - dot) : 1.0f;
            func_0014C730(outPush, &hits->others[i].push, scale);
        }
    }

    return isOther;
}
