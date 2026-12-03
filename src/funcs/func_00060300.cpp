struct Key_00060300 {
    int axis;
    float value;
};

struct Object_00062390 {
    char unknown_000[0x128];
    int count;
    Key_00060300 keys[42];
    float offsets[3];
    char unknown_288[0x4f0];
    int relative;

    int func_00060300(int axis, float minVal, float maxVal, float *outVal, float padMin, float padMax);
};

// Scans keys[0..count-1] for an entry on `axis` whose value falls in [minVal - padMin, maxVal - padMax] (returns -1)
// or [maxVal + padMax, minVal + padMin] (returns 1), offsetting by offsets[axis] when relative == 1; returns 0 if none.
int Object_00062390::func_00060300(int axis, float minVal, float maxVal, float *outVal, float padMin, float padMax)
{
    if (relative == 1) {
        minVal += offsets[axis];
        maxVal += offsets[axis];
        for (int i = 0; i < count; i++) {
            if (axis == keys[i].axis) {
                *outVal = keys[i].value;
                if (minVal - padMin <= *outVal && maxVal - padMax >= *outVal) {
                    *outVal -= offsets[axis];
                    return -1;
                }
                if (maxVal + padMax <= *outVal && minVal + padMin >= *outVal) {
                    *outVal -= offsets[axis];
                    return 1;
                }
            }
        }
    } else {
        for (int i = 0; i < count; i++) {
            if (axis == keys[i].axis) {
                *outVal = keys[i].value;
                if (minVal - padMin <= *outVal && maxVal - padMax >= *outVal) {
                    return -1;
                }
                if (maxVal + padMax <= *outVal && minVal + padMin >= *outVal) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
