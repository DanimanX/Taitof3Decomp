/* partial 0x080C06: advance directional sequence step (recording direction in A5-0x444
 * and advancing expected next direction in A5-0x446: 8->2->4->1->8). */
#include "pb_auto.h"

int Pb_080C06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, a5 - 0x0460u);        /* 0x080C06 movea.l -$460(a5),a0 */
    uint32_t a1 = rd32(m, a5 - 0x045Cu);        /* 0x080C0A movea.l -$45c(a5),a1 */
    uint8_t b;
    uint16_t d0w, d1w, next_dir;

    r->a[0] = a0;
    r->a[1] = a1;
    b = rd8(m, a1);                             /* 0x080C0E move.b (a1),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                              /* 0x080C10 bne.w $80b24 */
        /* 0x080B24 (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x0448u, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }
    d0w = (uint16_t)(rd8(m, a0) & 0x0Fu);       /* 0x080C14..0x080C16 move.b (a0),d0 ; andi.w #$f,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (d0w == 0u) {                            /* 0x080C1A beq.w $80b24 */
        /* 0x080B24 (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x0448u, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }
    d1w = (uint16_t)(rd16(m, a5 - 0x0444u) & d0w); /* 0x080C1E..0x080C22 move.w -$444(a5),d1 ; and.w d0,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    if (d1w != 0u) {                            /* 0x080C24 bne.b $80c78 */
        r->a[7] = sp + 4u;                      /* 0x080C78 rts */
        return 0;
    }
    /* 0x080C26..0x080C74 (no capture reaches it yet, not counted) */
    if (d0w != rd16(m, a5 - 0x0446u)) {
        wr16(m, a5 - 0x0448u, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }
    wr16(m, a5 - 0x0444u, rd16(m, a5 - 0x0446u));
    if (d0w == 8u) {
        next_dir = 2u;
    } else if (d0w == 4u) {
        next_dir = 1u;
    } else if (d0w == 1u) {
        next_dir = 8u;
    } else if (d0w == 2u) {
        next_dir = 4u;
    } else {
        wr16(m, a5 - 0x0448u, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }
    wr16(m, a5 - 0x0446u, next_dir);
    wr16(m, a5 - 0x0448u, (uint16_t)(rd16(m, a5 - 0x0448u) + 1u));
    r->a[7] = sp + 4u;
    return 0;
}
