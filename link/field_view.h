/* Expose a field of the compiled declaration without allocating another copy. */
#define FIELD_VIEW(name, owner, offset, bytes) \
    _Static_assert(offset + bytes <= sizeof(owner), #name); \
    __asm__(".globl " #name "\n.set " #name ", " #owner " + " #offset "\n.size " #name ", " #bytes)
