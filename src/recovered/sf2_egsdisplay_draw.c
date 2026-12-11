#include "sf/recovered.h"

int32_t EGSDisplayDraw(void)
{
    typedef struct {
        int16_t x, y, width, height;
    } DrawRect;
    typedef struct {
        int16_t x, y;
    } DrawPair;
    typedef struct {
        uint32_t shift;
        uint32_t *tags;
        uint8_t pad[12];
    } DrawOrder;
    typedef struct {
        uint8_t pad0[6];
        uint16_t flags;
        uint8_t layer, buffer;
        uint16_t pad1;
        DrawRect *volatile rect;
        uint8_t color[3];
        uint8_t pad2[141];
        int32_t clear;
        uint8_t pad3[316];
    } DrawCamera;
    typedef struct {
        uint32_t tag;
        DrawRect rect;
        uint8_t color[3];
        uint8_t pad;
    } DrawFill;
    typedef struct {
        uint32_t words[3];
    } DrawPacket;
    extern int32_t gGameTick, drawDisplayState;
    extern volatile uint16_t drawCameraCount, drawVideoBuffer;
    extern uint8_t drawDirectSwap;
    extern uint8_t drawBackgroundR, drawBackgroundG, drawBackgroundB;
    extern DrawRect drawOrigin;
    extern DrawCamera drawCameras[];
    extern DrawOrder drawOrders[];
    extern DrawPair drawCenters[];
    extern DrawPacket drawAreaPackets[], drawOffsetPackets[];
    extern void ResetGraph(int32_t);
    extern void GsSwapDispBuff(void);
    extern void EGSDeviceProtectedCall(void (*)(void), int32_t, void (*)(void), int32_t);
    extern void PlayerExitSniperMode(void);
    extern void SetDispMask(int32_t);
    extern int32_t MoviePlayNextFrame(void);
    extern void GsDrawOt(DrawOrder *);
    extern void GetDispEnv(void *);
    extern void SetDrawArea(DrawPacket *, DrawRect *);
    extern void SetDrawOffset(DrawPacket *, DrawPair *);
    extern void clearDrawRect(DrawRect *, int32_t, int32_t, int32_t) __asm__("ClearImage");
    extern void GsSortBoxFill(DrawFill *, DrawOrder *, uint16_t);
    struct {
        uint16_t width, height;
        uint32_t pad_04;
        volatile DrawRect display;
        uint8_t pad_10[16];
        DrawRect clearRect;
        volatile DrawFill fill;
        uint8_t pad_38[16];
        volatile DrawRect *volatile clearPtr;
        uint8_t pad_4c[32];
    } frame;
    register int32_t cameraIndex __asm__("$21");
    register int32_t layer __asm__("$23");
    register DrawCamera *camera __asm__("$18");
    register DrawOrder *order __asm__("$19");
    register DrawPair *center __asm__("$20");
    uint8_t cleared;

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define ORDER_LOADS() __asm__("" : : : "memory")
#define LOAD_COUNT(value) __asm__ volatile ("lhu\t%0,%1" : "=r"(value) : "m"(drawCameraCount))
    ResetGraph(1);
    {
        register uint32_t direct __asm__("$2") = drawDirectSwap;
        register int32_t timeout __asm__("$5");
        register int32_t argument __asm__("$7");
        KEEP(direct);
        timeout = 3;
        if (!direct) {
            KEEP(direct);
            argument = 0;
            EGSDeviceProtectedCall(GsSwapDispBuff, timeout, PlayerExitSniperMode, argument);
        } else {
            GsSwapDispBuff();
            ORDER_LOADS();
        }
    }
    EGSDeviceGraphicsGetResolution(&frame.width, &frame.height);
    SetDispMask(gGameTick >= 8);
    __asm__("" : : "m"(frame));
    if (drawCameras[0].flags & 2) {
        register uintptr_t fastOffset __asm__("$16");
        register DrawOrder *fastOrders __asm__("$17");
        int32_t status = MoviePlayNextFrame();
        if (status)
            return status;
        {
            register int32_t count __asm__("$2");
            LOAD_COUNT(count);
            cameraIndex = 0;
            if (count <= 0)
                goto done;
        }
        {
            register int32_t count __asm__("$2");
            register int32_t again __asm__("$2");
            fastOrders = drawOrders;
            KEEP(fastOrders);
            fastOffset = 0;
            do {
                register int32_t viewIndex __asm__("$3");
                DrawCamera *fastCamera = (DrawCamera *)((uint8_t *)drawCameras + fastOffset);
                if (fastCamera->flags & 4) {
                    register int32_t swapBuffer __asm__("$2");
                    viewIndex = 2 * cameraIndex;
                    KEEP(viewIndex);
                    swapBuffer = drawVideoBuffer;
                    KEEP(swapBuffer);
                    {
                        register uint32_t byteOffset __asm__("$4") = (int16_t)(swapBuffer + viewIndex) * 20;
                        KEEP(byteOffset);
                        GsDrawOt((DrawOrder *)(byteOffset + (uintptr_t)fastOrders));
                    }
                }
                count = drawCameraCount;
                __asm__("addiu\t%0,%0,1" : "=r"(cameraIndex) : "0"(cameraIndex), "r"(count));
                again = cameraIndex < count;
                __asm__("" : "=r"(again), "=r"(fastOffset) : "0"(again), "1"(fastOffset));
                fastOffset += sizeof(*camera);
            } while (again);
        }
        __asm__("" : : : "$2");
        return 0;
    }

    cleared = 0;
    KEEP(cleared);
    GetDispEnv((void *)&frame.display);
    layer = 0;
    __asm__("" : "=r"(layer) : "0"(layer));
    {
        register volatile DrawRect *clearPtr __asm__("$8") = &frame.clearRect;
        KEEP(clearPtr);
        frame.clearPtr = clearPtr;
    }
    do {
        register int32_t offset __asm__("$22");
        register int32_t count __asm__("$2");
        register int32_t again __asm__("$2");
        LOAD_COUNT(count);
        cameraIndex = 0;
        if (count <= 0)
            continue;
        offset = 0;
        do {
            register int32_t buffer __asm__("$6");
            register int32_t swapBuffer __asm__("$2");
            register int32_t viewIndex __asm__("$3");
            register int32_t bufferIndex __asm__("$2");
            register int32_t centerOffset __asm__("$4");
            register DrawRect *rect __asm__("$4");
            register DrawPacket *area __asm__("$16");
            register DrawPacket *drawOffset __asm__("$17");
            register int32_t packetOffset __asm__("$17");
            register uint8_t *base __asm__("$2");

            KEEP(offset);
            base = (uint8_t *)drawCameras;
            KEEP(base);
            __asm__("addu\t%0,%1,%2" : "=r"(camera) : "r"(offset), "r"(base));
            KEEP(camera);
            viewIndex = camera->buffer;
            KEEP(viewIndex);
            swapBuffer = drawVideoBuffer;
            __asm__("" : "=r"(viewIndex), "=r"(swapBuffer) : "0"(viewIndex), "1"(swapBuffer));
            swapBuffer += viewIndex * 2;
            buffer = swapBuffer;
            __asm__("" : "=r"(buffer), "=r"(swapBuffer) : "0"(buffer), "1"(swapBuffer));
            bufferIndex = (int16_t)swapBuffer;
            KEEP(bufferIndex);
            centerOffset = bufferIndex * 4;
            KEEP(centerOffset);
            bufferIndex = (centerOffset + bufferIndex) * 4;
            KEEP(bufferIndex);
            {
                register uint8_t *orders __asm__("$3") = (uint8_t *)drawOrders;
                KEEP(orders);
                __asm__("addu\t%0,%1,%2" : "=r"(order) : "r"(bufferIndex), "r"(orders));
            }
            KEEP(order);
            base = (uint8_t *)drawCenters;
            KEEP(base);
            __asm__("addu\t%0,%1,%2" : "=r"(center) : "r"(centerOffset), "r"(base));
            KEEP(center);
            rect = camera->rect;
            if (!order->shift || camera->layer != layer || !rect->width || !rect->height)
                goto nextCamera;
            {
                register int32_t displayY __asm__("$2");
                __asm__("lh\t%0,%1" : "=r"(displayY) : "m"(frame.display.y));
                if (displayY)
                    goto topHalf;
            }
            {
                register int32_t y __asm__("$2");
                register int32_t copyY __asm__("$3");
                ORDER_LOADS();
                y = rect->y;
                KEEP(y);
                copyY = y;
                __asm__("" : "=r"(y), "=r"(copyY) : "0"(y), "1"(copyY));
                if (y < 240) {
                    y = copyY + 240;
                    rect->y = y;
                }
                goto normalized;
            }
topHalf:
            {
                register int32_t y __asm__("$2");
                register int32_t copyY __asm__("$3");
                ORDER_LOADS();
                y = rect->y;
                KEEP(y);
                copyY = y;
                __asm__("" : "=r"(y), "=r"(copyY) : "0"(y), "1"(copyY));
                if (y >= 240) {
                    y = copyY - 240;
                    rect->y = y;
                }
            }
normalized:
            if (!(camera->flags & 1))
                goto nextCamera;
            ORDER_LOADS();
            area = drawAreaPackets;
            KEEP(area);
            center->x = rect->x + (rect->width >> 1);
            {
                register uint32_t height __asm__("$2") = (uint16_t)rect->height;
                register uint32_t yCenter __asm__("$3") = (uint16_t)rect->y;
                __asm__("" : "=r"(height), "=r"(yCenter) : "0"(height), "1"(yCenter));
                yCenter += (int16_t)height >> 1;
                KEEP(yCenter);
                swapBuffer = (int16_t)buffer;
                KEEP(swapBuffer);
                packetOffset = swapBuffer * 12;
                KEEP(packetOffset);
                __asm__("addu\t%0,%1,%0" : "=r"(area) : "r"(packetOffset), "0"(area));
                KEEP(area);
                center->y = yCenter;
            }
            KEEP(area);
            SetDrawArea(area, camera->rect);
            {
                register int32_t wordSize __asm__("$8");
                register uintptr_t tagOffset __asm__("$4");
                register uint32_t *tags __asm__("$2");
                register DrawPacket *commands __asm__("$5") = area;
                __asm__("li\t%0,4" : "=r"(wordSize) : "r"(commands));
                tagOffset = order->shift;
                tags = order->tags;
                __asm__("" : "=r"(tagOffset), "=r"(tags) : "0"(tagOffset), "1"(tags));
                tagOffset = (wordSize << tagOffset) - sizeof(uint32_t);
                KEEP(tagOffset);
                AddPrim((uint32_t *)((uintptr_t)tags + tagOffset), commands->words);
            }
            drawOffset = (DrawPacket *)(packetOffset + (uint8_t *)drawOffsetPackets);
            KEEP(drawOffset);
            SetDrawOffset(drawOffset, center);
            {
                register int32_t wordSize __asm__("$8");
                register uintptr_t tagOffset __asm__("$4");
                register uint32_t *tags __asm__("$2");
                register DrawPacket *commands __asm__("$5") = drawOffset;
                __asm__("li\t%0,4" : "=r"(wordSize) : "r"(commands));
                tagOffset = order->shift;
                tags = order->tags;
                __asm__("" : "=r"(tagOffset), "=r"(tags) : "0"(tagOffset), "1"(tags));
                tagOffset = (wordSize << tagOffset) - sizeof(uint32_t);
                KEEP(tagOffset);
                AddPrim((uint32_t *)((uintptr_t)tags + tagOffset), commands->words);
            }

            if (!cleared) {
                frame.clearRect = *camera->rect;
                if (frame.clearRect.height != 240) {
                    frame.clearRect.height = 240;
                    frame.clearRect.y = frame.clearRect.y >= 240 ? 240 : 0;
                }
                if (frame.clearRect.width != 384) {
                    frame.clearRect.width = 384;
                    frame.clearRect.x = 0;
                }
                if ((camera->flags & 16) && drawDisplayState == 2)
                {
                    register uint32_t r __asm__("$5") = drawBackgroundR;
                    register uint32_t g __asm__("$6") = drawBackgroundG;
                    register uint32_t b __asm__("$7") = drawBackgroundB;
                    __asm__("" : "=r"(r), "=r"(g), "=r"(b) : "0"(r), "1"(g), "2"(b));
                    clearDrawRect((DrawRect *)frame.clearPtr, r, g, b);
                }
                else
                    clearDrawRect((DrawRect *)&frame.clearRect, camera->color[0], camera->color[1], camera->color[2]);
                cleared = 1;
                __asm__("" : "=r"(cleared) : "0"(cleared));
            } else if (camera->flags & 8) {
                frame.fill.tag = 0;
                frame.fill.rect.x = camera->rect->x - drawOrigin.x;
                rect = camera->rect;
                if (rect->y >= 240)
                    rect->y -= 240;
                frame.fill.rect.y = camera->rect->y - drawOrigin.y;
                frame.fill.rect.width = camera->rect->width;
                frame.fill.rect.height = camera->rect->height;
                frame.fill.color[0] = camera->color[0];
                frame.fill.color[1] = camera->color[1];
                frame.fill.color[2] = camera->color[2];
                GsSortBoxFill((DrawFill *)&frame.fill, order, (uint16_t)((1 << order->shift) - 2));
            } else if (camera->clear) {
                register uint32_t r __asm__("$5") = 0;
                KEEP(r);
                clearDrawRect(camera->rect, r, 0, 0);
            }
            GsDrawOt(order);
nextCamera:
            count = drawCameraCount;
            __asm__("addiu\t%0,%0,1" : "=r"(cameraIndex) : "0"(cameraIndex), "r"(count));
            again = cameraIndex < count;
            __asm__("" : "=r"(again), "=r"(offset) : "0"(again), "1"(offset));
            offset += sizeof(*camera);
        } while (again);
    } while (++layer < 5);
done:
    ORDER_LOADS();
#undef ORDER_LOADS
#undef LOAD_COUNT
#undef KEEP
    return 0;
}
