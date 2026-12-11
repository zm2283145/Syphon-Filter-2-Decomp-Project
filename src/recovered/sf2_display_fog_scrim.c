#include "sf/recovered.h"

void EGSDisplaySortFogScrim(int32_t x, int32_t z, int32_t overlayMode,
                          int32_t depth, uint8_t *ot, uint8_t useCameraHeight)
{
    typedef struct {
        int16_t m[3][3];
        int16_t pad;
        int32_t x, y, z;
    } Matrix;
    typedef struct {
        Matrix *view;
        uint16_t projection;
        uint8_t flags;
        uint8_t padding07[17];
        int32_t viewMode;
        Matrix viewMatrix;
        uint8_t padding3c[44];
        uint8_t sdkView[32];
    } Camera;
    typedef struct {
        int32_t x, z, pad08[2], depth, abr;
        uint8_t color[4];
        uint8_t pad1c[36];
        int32_t yOffset, yScale;
    } Scrim;
    typedef struct {
        uint8_t bytes[4];
    } ScrimColor;
    extern const Matrix gEGSIdentityMatrix;
    extern Camera cameras[] __asm__("gCameraArray");
    extern const uint8_t scrimCameraFlags[];
    extern const uint16_t scrimProjection[];
    extern uint8_t scrimViewSlot[];
    extern int32_t scrimViewMode[];
    extern Matrix scrimViewMatrix[];
    extern uint8_t packetSlot[] __asm__("GsOUT_PACKET_P");
    extern uint8_t scrimPacketOut[];
    extern void GsSetProjection(uint16_t);
    extern int32_t GsSetView2(void *);
    extern void EGSDisplaySetupGTE(Matrix *);
    extern void iegsDisplay_800213C8(Scrim *, uint32_t *);
    extern void SetDrawTPage(void *, int32_t, int32_t, int32_t);
    extern void addPacket(uint32_t *, void *) __asm__("sf_scrim_add_packet");
    extern void EGSDisplaySortScreenOverlay(unsigned char *, int32_t, uint8_t *);
    struct {
        Matrix matrix;
        int32_t x, y, z, pad3c;
        uint32_t drawPage[2];
        ScrimColor overlay;
        uint8_t pad4c[4];
        ScrimColor color;
    } tmp;
    register uint8_t *packet __asm__("$16");
    uint32_t *head;
    register int32_t infrared __asm__("$22");
    register int32_t scrimX __asm__("$17") = x;
    register int32_t scrimZ __asm__("$19") = z;
    register int32_t mode __asm__("$21") = overlayMode;
    register int32_t layer __asm__("$18") = depth;
    register uint8_t *orderingTable __asm__("$20") = ot;
    register int32_t unscaledHeight __asm__("$16") = (int32_t)useCameraHeight;
    register int32_t green __asm__("$4");
    register int32_t blue __asm__("$5");
    register int32_t brightest __asm__("$3");
    register int32_t cameraFlags __asm__("$2");
    register int32_t rawY __asm__("$2");
    register int32_t height __asm__("$4");
    register int32_t cameraZ __asm__("$3");
    register Matrix *basis __asm__("$4");
    Matrix *view;
    register Camera *camera __asm__("$4");
    register Matrix *cameraMatrix __asm__("$7");
    register Matrix *cameraView __asm__("$2");

    __asm__ ("" : "=r"(orderingTable), "=r"(unscaledHeight) : "0"(orderingTable), "1"(unscaledHeight) : "memory");
    __asm__ ("" : "=r"(scrimX), "=r"(scrimZ), "=r"(mode)
                : "0"(scrimX), "1"(scrimZ), "2"(mode));
    __asm__ ("" : "=r"(layer) : "0"(layer));
    tmp.matrix = gEGSIdentityMatrix;
    cameraFlags = scrimCameraFlags[2];
    __asm__ ("" : "=r"(cameraFlags) : "0"(cameraFlags));
    infrared = cameraFlags & 0x10;
    __asm__ ("" : "=r"(infrared) : "0"(infrared));
    GsSetProjection(scrimProjection[0]);
    camera = cameras;
    __asm__ ("" : "=r"(camera) : "0"(camera));
    cameraView = camera->view;
    __asm__ ("" : "=r"(cameraView) : "0"(cameraView));
    scrimViewMode[0] = 0;
    __asm__ ("" : : : "memory");
    cameraMatrix = scrimViewMatrix;
    __asm__ ("" : "=r"(cameraMatrix) : "0"(cameraMatrix));
    {
        uint32_t *from = (uint32_t *)cameraView;
        uint32_t *to = (uint32_t *)cameraMatrix;
        register uint32_t a __asm__("$3") = from[0];
        register uint32_t b __asm__("$5") = from[1];
        register uint32_t c __asm__("$6") = from[2];
        __asm__ ("" : "=r"(a), "=r"(b), "=r"(c) : "0"(a), "1"(b), "2"(c));
        to[0] = a;
        to[1] = b;
        to[2] = c;
        __asm__ ("" : : : "memory");
        a = from[3];
        b = from[4];
        c = from[5];
        __asm__ ("" : "=r"(a), "=r"(b), "=r"(c) : "0"(a), "1"(b), "2"(c));
        to[3] = a;
        to[4] = b;
        to[5] = c;
        __asm__ ("" : : : "memory");
        a = from[6];
        b = from[7];
        __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b));
        to[6] = a;
        to[7] = b;
    }
    __asm__ ("" : "=r"(camera) : "0"(camera) : "memory");
    GsSetView2(camera->sdkView);
    view = *(Matrix **)scrimViewSlot;
    tmp.x = view->x;
    rawY = view->y;
    __asm__ ("" : "=r"(rawY) : "0"(rawY));
    *(volatile int32_t *)&tmp.y = rawY;
    __asm__ ("" : : : "memory");
    cameraZ = view->z;
    __asm__ ("" : "=r"(cameraZ) : "0"(cameraZ));
    height = -rawY;
    __asm__ ("" : "=r"(cameraZ), "=r"(height) : "0"(cameraZ), "1"(height));
    tmp.y = height;
    tmp.z = cameraZ;
    if (!unscaledHeight) {
        register Scrim *heightParams __asm__("$3") = (Scrim *)sf_fog_scrim_info_word;
        __asm__ ("" : "=r"(heightParams) : "0"(heightParams));
        rawY = (height * heightParams->yScale) / 4096;
        __asm__ ("" : "=r"(rawY) : "0"(rawY));
        *(volatile int32_t *)&tmp.y = rawY;
        __asm__ ("" : : : "memory");
        tmp.y = rawY + heightParams->yOffset;
    }
    {
        register int32_t y __asm__("$4") = *(volatile int32_t *)&tmp.y;
        register int32_t xPos __asm__("$3") = *(volatile int32_t *)&tmp.x;
        register int32_t zPos __asm__("$5") = *(volatile int32_t *)&tmp.z;
        register Scrim *current __asm__("$2") = (Scrim *)sf_fog_scrim_info_word;
        __asm__ ("" : "=r"(y), "=r"(xPos), "=r"(zPos), "=r"(current)
                    : "0"(y), "1"(xPos), "2"(zPos), "3"(current));
        tmp.matrix.y = y;
        basis = &tmp.matrix;
        __asm__ ("" : "=r"(basis) : "0"(basis));
        tmp.matrix.x = xPos;
        tmp.matrix.z = zPos;
        current->x = scrimX;
        current->z = scrimZ;
        current->depth = layer;
    }
    {
        volatile uint16_t *rotation = (volatile uint16_t *)tmp.matrix.m;
        register int32_t a __asm__("$2") = rotation[1];
        register int32_t b __asm__("$3") = rotation[5];
        __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b));
        rotation[1] = -a;
        a = rotation[3];
        rotation[5] = -b;
        b = *(volatile int32_t *)&tmp.matrix.y;
        rotation[3] = -a;
        a = rotation[7];
        tmp.matrix.y = -b;
        tmp.matrix.m[2][1] = -a;
    }
    EGSDisplaySetupGTE(basis);
    layer *= sizeof(uint32_t);
    __asm__ ("" : "=r"(layer) : "0"(layer));
    {
        register uint32_t *targetHead __asm__("$5") = *(uint32_t **)(orderingTable + 4);
        __asm__ ("" : "=r"(targetHead) : "0"(targetHead));
        head = targetHead;
    }
    iegsDisplay_800213C8((Scrim *)sf_fog_scrim_info_word, (uint32_t *)((uint8_t *)head + layer));
    packet = *(uint8_t **)packetSlot;
    SetDrawTPage(tmp.drawPage, 0, 1, GetTPage(2, 1, 0, 0) & 0xffff);
    EGSMiscMemcpy(packet, tmp.drawPage, 2);
    {
        register uint8_t *currentPacket __asm__("$5") = packet;
        register uint32_t *targetHead __asm__("$4") = *(uint32_t **)(orderingTable + 4);
        __asm__ ("" : "=r"(currentPacket), "=r"(targetHead) : "0"(currentPacket), "1"(targetHead));
        packet += 8;
        addPacket((uint32_t *)((uint8_t *)targetHead + layer), currentPacket);
    }
    *(uint8_t **)scrimPacketOut = packet;
    if (mode != 4) {
        register Scrim *params __asm__("$2");
        register int32_t red __asm__("$2");
        memset(&tmp.color, 0, 4);
        *(volatile uint8_t *)&tmp.color.bytes[0] = 0;
        params = (Scrim *)sf_fog_scrim_info_word;
        __asm__ ("" : "=r"(params) : "0"(params));
        green = params->color[1];
        blue = params->color[2];
        red = params->color[0];
        __asm__ ("" : "=r"(green), "=r"(blue), "=r"(red)
                    : "0"(green), "1"(blue), "2"(red));
        if (green < blue)
            green = blue;
        brightest = red;
        if (brightest < green)
            brightest = green;
        tmp.color.bytes[1] = brightest;
        *(volatile uint8_t *)&tmp.color.bytes[2] = 0;
        tmp.overlay = tmp.color;
        {
            uint8_t *rgb = (uint8_t *)&tmp.overlay;
            if (!infrared)
                rgb = ((Scrim *)*(volatile uint32_t *)&sf_fog_scrim_info_word)->color;
            params = (Scrim *)*(volatile uint32_t *)&sf_fog_scrim_info_word;
            __asm__ ("" : "=r"(params) : "0"(params));
            EGSDisplaySortScreenOverlay(rgb, params->abr, orderingTable);
        }
    }
}
