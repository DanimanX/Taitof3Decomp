/* ROM 0x0A408C: initialize the six sprite records at A5-0x6BB8. */
#include "bb_auto.h"

int Bb_0A408C(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t tile, x, y, speed;
        uint8_t angle;
    } sprites[] = {
        { 0x0FE3, 0x0000, 0x00C0, 0x50, 0x10 }, /* 0x0A4090-0x0A40B2 */
        { 0x0FE3, 0x0120, 0x0030, 0x50, 0xA0 }, /* 0x0A40BC-0x0A40DE */
        { 0x0F03, 0x0120, 0x00C0, 0x40, 0x70 }, /* 0x0A40E8-0x0A410A */
        { 0x0FE2, 0x0000, 0x0030, 0x40, 0xE0 }, /* 0x0A4114-0x0A4136 */
        { 0x0001, 0xFFB0, 0x006F, 0, 0 },       /* 0x0A4140-0x0A4150 */
        { 0x0001, 0x0050, 0x006F, 0, 0 },       /* 0x0A415A-0x0A416A */
    };
    uint32_t sprite = r->a[5] - 0x6BB8u; /* 0x0A408C lea */
    unsigned int i;

    for (i = 0; i < 6u; ++i) {
        wr8(m, sprite, 0x84u);
        wr16(m, sprite + 4u, sprites[i].tile);
        wr16(m, sprite + 6u, sprites[i].x);
        wr16(m, sprite + 0xAu, sprites[i].y);
        if (i < 4u) {
            wr8(m, sprite + 0xEu, 0x40u);
            wr16(m, sprite + 0x1Eu, sprites[i].speed);
            wr8(m, sprite + 0x1Cu, sprites[i].angle);
        }
        /* 0x0A40B8, 0x0A40E4, 0x0A4110, 0x0A413C, 0x0A4156 */
        if (i < 5u)
            sprite += 0x20u;
    }
    r->a[2] = sprite;
    r->a[7] += 4u; /* 0x0A4170 rts */
    return 0;
}
