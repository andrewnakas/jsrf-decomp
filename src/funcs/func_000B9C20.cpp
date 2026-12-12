// A frame of a model's tree (as func_000AD040 names it), with its children at 0x64 and 0x68.
struct Frame_000AD040 {
    char unknown_00[0x64];
    Frame_000AD040 *left;
    Frame_000AD040 *right;
};

// The node that comes count steps after this one in a depth-first walk (left before right), counting down the
// count; 0 when the walk ends first.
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
