// A frame of a model's tree (as func_000AD040 names it), with its children at 0x64 and 0x68.
struct Frame_000AD040 {
    char unknown_00[0x64];
    Frame_000AD040 *left;
    Frame_000AD040 *right;
};

Frame_000AD040 *func_000B9C20(Frame_000AD040 *node, int *count);

// The node that comes count steps after this one in a depth-first walk (left before right; func_000B9C20 below
// it); 0 when the walk ends first.
// Retail keeps `node` in ecx across the call to func_000B9C20 and reads it from there: it was compiled seeing that
// the callee leaves ecx alone. With func_000B9C20's body in this file (it rides along below) the compiler knows that
// too; with a plain declaration it keeps `node` in esi.
Frame_000AD040 *func_000BA4C0(Frame_000AD040 *node, int count)
{
    if (count == 0) {
        return node;
    }
    --count;
    if (node->left) {
        Frame_000AD040 *found = func_000B9C20(node->left, &count);
        if (found) {
            return found;
        }
    }
    if (node->right) {
        Frame_000AD040 *found = func_000B9C20(node->right, &count);
        if (found) {
            return found;
        }
    }
    return 0;
}

// Rides along: the body of src/funcs/func_000B9C20.cpp. The node that comes count steps after this one in a depth-
// first walk (left before right), counting down the count; 0 when the walk ends first.
Frame_000AD040 *func_000B9C20(Frame_000AD040 *node, int *count)
{
    if (*count == 0) {
        return node;
    }
    --*count;
    if (node->left) {
        Frame_000AD040 *found = func_000B9C20(node->left, count);
        if (found) {
            return found;
        }
    }
    if (node->right) {
        Frame_000AD040 *found = func_000B9C20(node->right, count);
        if (found) {
            return found;
        }
    }
    return 0;
}
