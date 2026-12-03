/* Multi-texture descriptors. Retail .data 0x80114678-0x8011469C.
 * Names from the prototype SYPHON.MAP; pointer targets use prototype MAP names of
 * the routines/objects placed in retail, otherwise func_/D_ placeholders; struct layouts
 * are authored from the bytes. */

typedef struct MultiTexture {
    int field0;
    int field1;
    void *field2;
} MultiTexture;

extern char D_8012E18C[];
extern char D_8012E29C[];
extern char D_8012E34C[];

MultiTexture gMultiTextures[3] = {
    { 6, 0, D_8012E18C },
    { 4, 0, D_8012E34C },
    { 4, 0, D_8012E29C },
};
