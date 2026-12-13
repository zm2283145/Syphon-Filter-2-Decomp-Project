#include "sf/recovered.h"

int iEGSDisplaySort(uint8_t *cam, uint8_t alternate)
{
    typedef struct Node {
        uint8_t *item;
        int32_t pad;
        struct Node *next;
    } Node;
    typedef struct {
        int32_t x, y, z, pad;
    } Vec;
    typedef struct {
        char bytes[8];
    } Message;
    typedef struct {
        uint32_t length;
        uint32_t *org;
        uint32_t offset, point, tag;
    } OT;
    extern OT tables[] __asm__("gOtbl");
    extern uint8_t *gOutPacket[], *GsOUT_PACKET_P[], *packetLimit;
    extern int16_t bufferIndex, tableIndex;
    extern int32_t gPacketAreaSize, packetOverflow, counter1, counter2, page;
    extern uint8_t reserveMore;
    extern Vec upVector, lightVector[];
    extern uint8_t lightDefault[];
    extern Message lastMessage, badPacket;
    extern void OuterProduct12(Vec *, Vec *, Vec *);
    extern void GsSetFlatLight(int, void *);
    extern void sortSprite(uint8_t *, OT *, uint16_t);
    extern void sortFast(uint8_t *, OT *, uint16_t);
    extern void sortAlternate(uint8_t *, Node *, int);
    extern void InitPointSources(uint8_t *);
    extern void initLighting(uint8_t *);
    extern void sortScene(uint8_t *, Node *, int);
    extern void sortScratch(uint8_t *, Node *, int);
    extern void setPage(uint8_t *, int, int, int);
#define GET(t, p, n) (*(t *)((p) + (n)))
#define TABLE tables[tableIndex]
    int depth;
    int idx = bufferIndex;
    Node *sprites = GET(Node *, cam, 144);
    Node *chars = GET(Node *, cam, 148);
    register int shift __asm__("$6") = cam[10];
    Node *scene;
    uint8_t *limit;
    int area;
    uint8_t *end;
    uint8_t *packet;
    Node *polys;
    uint8_t *frame;
    register int one __asm__("$4");
    int more;
    __asm__ volatile("" : : "r"(shift));
    limit = gOutPacket[idx];
    scene = GET(Node *, cam, 140);
    area = gPacketAreaSize;
    limit += area;
    one = 1;
    counter1 = 0;
    counter2 = 0;
    __asm__("" : "=r"(limit) : "0"(limit), "r"(one) : "memory");
    more = reserveMore;
    depth = one << shift;
    if (more)
        limit -= 4096;
    else
        limit -= 1024;
    frame = GET(uint8_t *, cam, 156);
    end = packetLimit = limit;
    if (frame) {
        Vec axis, up = upVector;
        uint8_t *matrix = GET(uint8_t *, GET(uint8_t *, cam, 156), 12);
        axis.x = GET(int16_t, matrix, 4);
        axis.y = GET(int16_t, matrix, 10);
        axis.z = GET(int16_t, matrix, 16);
        axis.y = 0;
        OuterProduct12(&axis, &up, lightVector);
        GsSetFlatLight(0, lightDefault);
        GsSetFlatLight(1, lightVector);
        GsSetFlatLight(2, lightDefault);
    }
    for (; sprites; sprites = sprites->next) {
        uint8_t *sprite = sprites->item;
        uint8_t *packet = GsOUT_PACKET_P[0];
        if (packet + 64 > end) {
            packetOverflow = 1;
            break;
        }
        if (GET(uint32_t, sprite, 36) >= depth)
            GET(uint32_t, sprite, 36) = depth - 1;
        if (GET(uint16_t, sprite, 12) < 32) {
            if (cam[9] == 1)
                sortSprite(sprite, &TABLE, GET(uint16_t, sprite, 36));
            else {
                int slot;
                packet[3] = 1;
                slot = tableIndex;
                GET(uint32_t, packet, 4) = 0xe1000200;
                a_prim(tables[slot].org + GET(uint32_t, sprite, 36), (uint32_t *)packet);
                {
                    uint16_t layer;
                    int index;
                    layer = GET(uint16_t, sprite, 36);
                    index = tableIndex;
                    GsOUT_PACKET_P[0] = packet + 8;
                    sortFast(sprite, &tables[index], layer);
                }
            }
        }
    }
    if (!(GET(uint16_t, cam, 6) & 2) && scene) {
        if (alternate)
            sortAlternate(cam, scene, tableIndex);
        else if (!cam[9] || (GET(uint16_t, cam, 6) & 512)) {
            InitPointSources(cam);
            initLighting(cam);
        }
        sortScene(cam, scene, tableIndex);
#ifdef SF_PS1_MATCHING
        __asm__ volatile(".set noat\n\tlui $1,0x1f80\n\tsw $29,1020($1)\n\t.set at\n\t"
                         "lui $29,0x1f80\n\tori $29,$29,0x3dc\n\t"
                         "move $4,%0\n\tmove $5,%1\n\tmove $6,%2\n\tjal sortScratch\n\t"
                         "lui $29,0x1f80\n\tlw $29,1020($29)"
                         :
                         : "r"(cam), "r"(scene), "r"((uint16_t)tableIndex)
                         : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13",
                           "$14", "$15", "$24", "$25", "$31", "memory");
#else
        sortScratch(cam, scene, (uint16_t)tableIndex);
#endif
    }
    __asm__ volatile("" : : "r"(scene));
    packet = GsOUT_PACKET_P[0];
    if (chars) {
        uint32_t *head = TABLE.org;
        for (; chars; chars = chars->next) {
            uint8_t *ch = chars->item;
            if (packet > end) {
                packetOverflow = 1;
                break;
            }
            EGSMiscMemcpy(packet, ch, 4);
            {
                register unsigned value __asm__("$2");
                register uint32_t *bucket __asm__("$4");
                uint8_t *submit;
                uint8_t *out;
                out = packet;
                bucket = head;
                submit = packet;
                out[3] = 4;
                out[7] = 102;
                value = ch[14];
                GET(int16_t, out, 16) = value;
                GET(int16_t, out, 18) = ch[15];
                value = 30960;
                GET(int16_t, out, 14) = value;
                a_prim(bucket, (uint32_t *)submit);
                packet += 20;
            }
        }
        packet[3] = 1;
        GET(uint32_t, packet, 4) = (page & 0x9ff) | 0xe1000200;
        a_prim(head, (uint32_t *)packet);
        packet += 8;
    }
    for (polys = GET(Node *, cam, 152); polys; polys = polys->next) {
        uint8_t *poly = polys->item;
        int words = ({
            register int w __asm__("$3") = poly[11];
            __asm__("" : "=r"(w) : "0"(w));
            w;
        });
        int32_t color = GET(int32_t, poly, 12);
        int op = (color >> 24) & 0xfd;
        int size = words + 1;
        if (packet + 40 > end) {
            packetOverflow = 1;
            break;
        }
        if ((words == 2 && op != 104) || (words == 3 && op != 64) || (words == 6 && op != 48) ||
            (words == 4 && op != 32 && op != 80) || !op || words <= 0 || (op & 128)) {
            lastMessage = badPacket;
            continue;
        }
        EGSMiscMemcpy(packet, poly + 8, size);
        __asm__ volatile("" : : "r"(scene));
        if (GET(uint16_t, poly, 4) >= depth)
            GET(uint16_t, poly, 4) = depth - 1;
        a_prim(TABLE.org + GET(uint16_t, poly, 4), (uint32_t *)packet);
        packet += size * 4;
        if (color & 0x02000000) {
            int blend = GET(int16_t, poly, 6);
            if (blend == 4)
                continue;
            setPage(packet, 0, 1, ((blend & 3) << 5) | 256);
            a_prim(TABLE.org + GET(uint16_t, poly, 4), (uint32_t *)packet);
            packet += 8;
        }
    }
    GsOUT_PACKET_P[0] = packet;
    return 0;
#undef GET
#undef TABLE
}
