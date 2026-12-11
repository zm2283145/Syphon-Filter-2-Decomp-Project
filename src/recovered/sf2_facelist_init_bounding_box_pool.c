#include "sf/recovered.h"

void iFaceListInitBoundingBoxPool(uint8_t *level)
{
    struct {
        uint8_t *volatile vertices[4];
        volatile int32_t group;
        int32_t pad0;
        volatile int32_t vertexOffset;
        int32_t pad1;
        volatile int32_t nodeOffset;
        int32_t pad2;
    } scratch;
    register uint8_t *pool __asm__("$11");
    register uint8_t *storage __asm__("$2");
    register int32_t faceIndex __asm__("$22") = 0x1344;
    register int32_t groupOffset __asm__("$19");
    register int32_t offset __asm__("$23");

#define BIND1(v) __asm__ ("" : "=r"(v) : "0"(v))
    BIND1(faceIndex);
    offset = 4;
    BIND1(offset);
    scratch.group = 0;
    scratch.nodeOffset = offset;
    storage = *(uint8_t **)(level + 0x20);
    BIND1(storage);
    groupOffset = 0;
    BIND1(groupOffset);
    storage = *(uint8_t **)(storage + 0x108);
    BIND1(storage);
    offset = 0xfc4;
    BIND1(offset);
    scratch.vertexOffset = offset;
    __asm__ ("" : "=r"(storage) : "0"(storage) : "memory");
    pool = storage + 0xbe0;
    BIND1(pool);
    do {
        register int32_t axis __asm__("$6") = 0;
        register int32_t axisOffset __asm__("$15");
        register int32_t nextAxisOffset __asm__("$21");
        register uint8_t *points __asm__("$14");

        BIND1(axis);
        offset = scratch.vertexOffset;
        BIND1(offset);
        nextAxisOffset = 0x30;
        axisOffset = 0;
        __asm__ ("" : "=r"(nextAxisOffset), "=r"(axisOffset) : "0"(nextAxisOffset), "1"(axisOffset));
        points = pool + offset;
        BIND1(points);
        do {
            register int32_t side __asm__("$7") = 0;
            register int32_t axisIndex;
            register int32_t groupStart __asm__("$20");
            register int32_t faceOffset __asm__("$9");
            register int32_t faceIndexInPool __asm__("$2");
            register uint8_t *first __asm__("$13");
            register uint8_t *second __asm__("$12");
            register uint8_t *node __asm__("$18");
            register uint8_t *sliceX __asm__("$5");
            register uint8_t *sliceY __asm__("$8");
            register uint8_t *sliceZ __asm__("$10");
            register int32_t farY __asm__("$24");
            register int32_t nearZ __asm__("$25");
            register int32_t farZ __asm__("$16");
            register int32_t upperZ __asm__("$17");

            BIND1(side);
            axisIndex = axis * 2;
            groupStart = groupOffset;
            __asm__ ("" : "=r"(axisIndex), "=r"(groupStart) : "0"(axisIndex), "1"(groupStart));
            faceIndexInPool = axisOffset + groupOffset;
            BIND1(faceIndexInPool);
            first = pool + faceIndexInPool;
            BIND1(first);
            faceIndexInPool = nextAxisOffset + groupOffset;
            BIND1(faceIndexInPool);
            second = pool + faceIndexInPool;
            BIND1(second);
            offset = scratch.nodeOffset;
            BIND1(offset);
            faceOffset = axisOffset;
            upperZ = 0x20;
            farZ = 0x30;
            nearZ = 0x10;
            sliceZ = points;
            farY = 0x20;
            __asm__ ("" : "=r"(faceOffset), "=r"(upperZ), "=r"(farZ), "=r"(nearZ), "=r"(sliceZ)
                        : "0"(faceOffset), "1"(upperZ), "2"(farZ), "3"(nearZ), "4"(sliceZ));
            BIND1(farY);
            sliceX = sliceZ;
            BIND1(sliceX);
            sliceY = sliceX;
            BIND1(sliceY);
            storage = pool + offset;
            BIND1(storage);
            node = storage + axisOffset;
            BIND1(node);
            do {
                register uint8_t *face __asm__("$3");
                register uintptr_t relativeFace __asm__("$3");
                register uint8_t *fourth __asm__("$2");
                register uint8_t *nodeLink __asm__("$4");
                register uint8_t *faceTag __asm__("$2");
                register int32_t one __asm__("$23") = 1;
                BIND1(one);
                if (axis == one)
                    goto vertices_y;
                if (axis < 2) {
                    if (axis == 0)
                        goto vertices_x;
                    goto set_face;
                }
                if (axis == 2)
                    goto vertices_z;
                goto set_face;
vertices_x:
                fourth = sliceX + 8;
                BIND1(fourth);
                scratch.vertices[1] = fourth;
                fourth = sliceX + 24;
                BIND1(fourth);
                scratch.vertices[2] = fourth;
                fourth = sliceX + 16;
                BIND1(fourth);
                *(uint8_t **)&scratch.vertices[0] = sliceX;
                goto save_fourth;
vertices_y:
                fourth = points + farY;
                BIND1(fourth);
                scratch.vertices[1] = fourth;
                fourth += 8;
                BIND1(fourth);
                scratch.vertices[2] = fourth;
                fourth = sliceY + 8;
                BIND1(fourth);
                *(uint8_t **)&scratch.vertices[0] = sliceY;
                goto save_fourth;
vertices_z:
                fourth = points + nearZ;
                BIND1(fourth);
                scratch.vertices[1] = fourth;
                fourth = points + farZ;
                BIND1(fourth);
                scratch.vertices[2] = fourth;
                fourth = points + upperZ;
                BIND1(fourth);
                scratch.vertices[0] = sliceZ;
save_fourth:
                scratch.vertices[3] = fourth;
set_face:
                relativeFace = faceOffset + groupStart;
                BIND1(relativeFace);
                face = pool + relativeFace;
                *(uint32_t *)(face + 0x20) = 4;
                if (side == 0)
                    goto first_face;
                one = 1;
                BIND1(one);
                nodeLink = node + 0x14;
                if (side == one)
                    goto second_face;
                goto advance;
first_face:
                *(uint8_t **)(first + 0x24) = scratch.vertices[0];
                *(uint8_t **)(first + 0x28) = scratch.vertices[1];
                *(uint8_t **)(first + 0x2c) = scratch.vertices[2];
                *(uint8_t **)(first + 0x30) = scratch.vertices[3];
                goto set_link;
second_face:
                *(uint8_t **)(second + 0x24) = scratch.vertices[0];
                *(uint8_t **)(second + 0x28) = scratch.vertices[3];
                *(uint8_t **)(second + 0x2c) = scratch.vertices[2];
                *(uint8_t **)(second + 0x30) = scratch.vertices[1];
set_link:
                nodeLink = node + 0x14;
advance:
                BIND1(nodeLink);
                node += 0x30;
                relativeFace = faceOffset + groupStart;
                BIND1(relativeFace);
                faceOffset += 0x30;
                upperZ += 8;
                farZ += 8;
                nearZ += 8;
                sliceZ += 8;
                farY += 0x10;
                sliceY += 0x10;
                sliceX += 0x20;
                faceTag = pool + faceIndex;
                BIND1(faceTag);
                faceTag += axisIndex;
                BIND1(faceTag);
                faceTag += side;
                BIND1(faceTag);
                ++side;
                face = pool + relativeFace;
                *(uint8_t **)(face + 0x10) = faceTag;
                *(uint8_t **)(face + 0x14) = nodeLink;
            } while (side < 2);
            nextAxisOffset += 0x60;
            axisOffset += 0x60;
            ++axis;
        } while (axis < 3);
        offset = scratch.nodeOffset;
        BIND1(offset);
        scratch.nodeOffset = offset + 0x120;
        offset = scratch.vertexOffset;
        BIND1(offset);
        faceIndex += 6;
        BIND1(faceIndex);
        scratch.vertexOffset = offset + 0x40;
        offset = scratch.group;
        BIND1(offset);
        groupOffset += 0x120;
        BIND1(groupOffset);
        {
            register int32_t more __asm__("$2");
            ++offset;
            more = offset < 14;
            BIND1(more);
            *(int32_t *)&scratch.group = offset;
            if (!more)
                break;
        }
    } while (1);
    __asm__ ("" : : : "$2");
    *(uint32_t *)pool = 0;
#undef BIND1
}
