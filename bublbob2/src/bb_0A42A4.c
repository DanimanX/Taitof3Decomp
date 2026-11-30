/* ROM 0x0A42A4: intro scroll-in step: the y counter A5-0x7D6C climbs by 2
 * up to 0xD0, with the sounds 0x9B at 0x70 and 0xB6 at 0xB0 (through the
 * usual gate: in the attract demo with sound off only 0x8B plays). */
#include "bb_auto.h"

static void sound(const f3mem_t *m, f3regs_t *r, uint16_t n, uint32_t ret)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x7E62u) == 0u && rd8(m, a5 + 0x21Cu) != 0u && rd8(m, a5 - 0x326Bu) != 2u) {
        wr16(m, r->a[7] - 2u, n);              /* move.w #n,-(a7) ; cmpi.w #$8b,(a7) ; adda.w #2,a7 */
        if (n != 0x008Bu)
            return;
    }
    wr16(m, a5 - 0x32B4u, n);                  /* move.w #n,-$32b4(a5) */
    r->a[7] -= 2u;                             /* move.w #n,-(a7) */
    wr16(m, r->a[7], n);
    push_long(m, r, ret);                      /* jsr 0x0F42E6 */
    Bb_0F42E6(m, r);
    r->a[7] += 2u;                             /* addq.l #2,a7 */
}

int Bb_0A42A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], p = a5 - 0x7D6Cu;
    uint16_t v = rd16(m, p);

    if ((int16_t)v < 0xD0) {                   /* 0x0A42A4 cmpi.w #$d0 ; bge */
        v = (uint16_t)(v + 2u);
        wr16(m, p, v);                         /* 0x0A42AC */
        if (v == 0x70u)                        /* 0x0A42B0 */
            sound(m, r, 0x009Bu, 0x000A42EAu); /* 0x0A42B8-0x0A42EA */
        if (rd16(m, p) == 0xB0u)               /* 0x0A42EC */
            sound(m, r, 0x00B6u, 0x000A4326u); /* 0x0A42F4-0x0A4326 */
    }
    r->a[7] += 4u;                             /* 0x0A4328 rts */
    return 0;
}
