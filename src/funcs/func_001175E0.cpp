struct Vector3 {
    float x;
    float y;
    float z;
};

struct Mark_00117560 {
    Vector3 position;
    float x;
    float y;
    int value;
};

struct Object_00117510 {
    char unknown_000[0x48];
    Mark_00117560 marks[30];
    float distances[30];
    unsigned int order[30];
    unsigned int count;

    void func_001175E0(int descending, int first, int last);
};

// Quicksorts marks first..last by distance (with their indices in order[]), ascending or, when `descending` is
// set, descending; the pivot is the mean of the two end distances.
void Object_00117510::func_001175E0(int descending, int first, int last)
{
    int i = first;
    int j = last;
    float pivot = (distances[first] + distances[last]) * 0.5f;
    while (i < j) {
        if (!descending) {
            while (distances[i] < pivot) {
                i++;
            }
            while (distances[j] > pivot) {
                j--;
            }
        } else {
            while (distances[i] > pivot) {
                i++;
            }
            while (distances[j] < pivot) {
                j--;
            }
        }
        if (i >= j) {
            break;
        }
        float distance = distances[i];
        unsigned int index = order[i];
        distances[i] = distances[j];
        order[i] = order[j];
        distances[j] = distance;
        order[j] = index;
        i++;
        j--;
        if (i == j) {
            j++;
        }
    }
    if (first < i - 1) {
        func_001175E0(descending, first, i - 1);
    }
    if (last > j + 1) {
        func_001175E0(descending, j + 1, last);
    }
}
