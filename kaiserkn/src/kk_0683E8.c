/* ROM 0x0683E8: task segment spawner: reset A5+0x6A48, spawn task 0x2B (0x06848A) five times one frame apart, then exit via 0x000CFE. */
#include "kk_auto.h"

static int spawn_and_yield(const f3mem_t *m, f3regs_t *r, uint32_t ret_c56, uint32_t ret_a86)
{
    push_long(m, r, 0x0006848Au);                                  /* move.l #$6848a, -(a7) */
    push_word(m, r, 0x002Bu);                                      /* move.w #$2b, -(a7) */
    push_long(m, r, ret_c56);                                      /* jsr $c56.w */
    if (Kk_000C56(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                 /* addq.l #$6, a7 */
    push_word(m, r, 1u);                                           /* move.w #$1, -(a7) */
    push_long(m, r, ret_a86);                                      /* jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_0683E8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0683E8u:
        wr32(m, r->a[5] + 0x6A48u, 0u);                            /* 0x0683E8 move.l #$0, $6a48(a5) */
        return spawn_and_yield(m, r, 0x000683FEu, 0x00068408u);    /* 0x0683F0..0x068404 */
    case 0x068408u:
        r->a[7] += 2u;                                             /* 0x068408 addq.l #$2, a7 */
        return spawn_and_yield(m, r, 0x00068418u, 0x00068422u);    /* 0x06840A..0x06841E */
    case 0x068422u:
        r->a[7] += 2u;                                             /* 0x068422 addq.l #$2, a7 */
        return spawn_and_yield(m, r, 0x00068432u, 0x0006843Cu);    /* 0x068424..0x068438 */
    case 0x06843Cu:
        r->a[7] += 2u;                                             /* 0x06843C addq.l #$2, a7 */
        return spawn_and_yield(m, r, 0x0006844Cu, 0x00068456u);    /* 0x06843E..0x068452 */
    case 0x068456u:
        r->a[7] += 2u;                                             /* 0x068456 addq.l #$2, a7 */
        return spawn_and_yield(m, r, 0x00068466u, 0x00068470u);    /* 0x068458..0x06846C */
    case 0x068470u:
        r->a[7] += 2u;                                             /* 0x068470 addq.l #$2, a7 */
        push_long(m, r, 0x00068476u);                              /* 0x068472 jsr $cfe.w */
        r->a[6] = rd32(m, 0x0040E162u);                            /* 0x000CFE movea.l $40e162.l, a6 */
        wr16(m, r->a[6] - 2u, 0u);                                 /* 0x000D04 clr.w -$2(a6) */
        r->pc = 0x000A92u;                                         /* 0x000D08 bra.w $a92 */
        return 0;
    default:
        return -1;
    }
}
