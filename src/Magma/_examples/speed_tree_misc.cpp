// Examples, mode speed (default profile): std::map/tree helpers of Magma. 803B8058/803B8904 (deleting dtors) and 803B852C
// (map ctor) are 100%; 803B837C (tree lower_bound) is 76%: the original loop tests `key < node->key` first and keeps the
// result pointer in r6 (try `while (n) { if (!(n->key < *key)) { res = n; n = n->l; } else n = n->r; }`).
struct Node { Node* l; Node* r; long pad; unsigned long key; };
struct Tree { Node* hdr0; Node* root; Node* hdr8; Node* cnt; };
extern "C" void fn_803B8990(Tree*, Node*);
extern "C" void fn_802A5A10(void*);
extern "C" void fn_803B9374(Tree*, Node*);
extern "C" Tree* fn_803B8058(Tree* t, short d) {
    if (t) {
        if (t->root) fn_803B8990(t, t->root);
        if (d > 0) fn_802A5A10(t);
    }
    return t;
}
extern "C" Tree* fn_803B8904(Tree* t, short d) {
    if (t) { if (d > 0) fn_802A5A10(t); }
    return t;
}
extern "C" void fn_803B852C(Tree* t) {
    t->hdr0 = 0; t->root = 0; t->hdr8 = (Node*)&t->root;
}
extern "C" Node* fn_803B837C(Tree* t, unsigned long* key, Node* n, Node* res) {
    while (n) {
        if (n->key < *key) n = n->r;
        else { res = n; n = n->l; }
    }
    return res;
}
