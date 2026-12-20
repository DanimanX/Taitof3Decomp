/* ROM 0x050556: spawn screen-wipe task at 0x050510, compute wipe bounds D4/D5 from A2/A3 pointers, fill A5+0x5D9A..0x5DC9 with 0x01, yield 4 frames via 0x000A86, then invoke Kk_0505AE. */
#include "kk_auto.h"

int Kk_050556(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d4w, d5w;
    uint32_t ptr;

    switch (r->pc) {
    case 0x00050556u: goto L_050556;
    case 0x000505A4u: goto L_0505A4;
    default: return -1;
    }

L_050556:
    push_long(m, r, 0x00050510u);                                  /* 0x050556 move.l #$50510, -(a7) */
    push_word(m, r, 0x0003u);                                      /* 0x05055C move.w #$3, -(a7) */
    push_long(m, r, 0x00050564u);                                  /* 0x050560 jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x050564 addq.l #$6, a7 */
    d0w = rd16(m, a5 + 0x6188u);                                   /* 0x050566 move.w $6188(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[2] = rd32(m, a5 + 0x6178u);                               /* 0x05056A movea.l $6178(a5), a2 */
    r->a[3] = rd32(m, a5 + 0x6178u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x05056E movea.l $6178(a5, d0.w * 4), a3 */
    ptr = rd32(m, r->a[2] - 8u);                                   /* 0x050574 move.w ([$fff8, a2]), d4 */
    d4w = rd16(m, ptr);
    r->d[4] = set_word(r->d[4], d4w);
    ptr = rd32(m, r->a[3] - 8u);                                   /* 0x05057A move.w ([$fff8, a3], $2), d5 */
    d5w = rd16(m, ptr + 2u);
    r->d[5] = set_word(r->d[5], d5w);
    d4w = (uint16_t)(d4w - 0x0040u);                               /* 0x050582 subi.w #$40, d4 */
    r->d[4] = set_word(r->d[4], d4w);
    d5w = (uint16_t)(d5w + 0x0180u);                               /* 0x050586 addi.w #$180, d5 */
    r->d[5] = set_word(r->d[5], d5w);
    r->a[0] = a5 + 0x5D9Au;                                        /* 0x05058A lea.l $5d9a(a5), a0 */
    r->d[0] = 0x0000000Bu;                                         /* 0x05058E moveq #$b, d0 */
    r->d[1] = 0x01010101u;                                         /* 0x050590 move.l #$1010101, d1 */
    do {
        wr32(m, r->a[0], r->d[1]);                                 /* 0x050596 move.l d1, (a0)+ */
        r->a[0] += 4u;
        d0w = (uint16_t)(r->d[0] - 1u);                            /* 0x050598 dbra d0, $50596 */
        r->d[0] = set_word(r->d[0], d0w);
    } while (d0w != 0xFFFFu);
    push_word(m, r, 0x0004u);                                      /* 0x05059C move.w #$4, -(a7) */
    push_long(m, r, 0x000505A4u);                                  /* 0x0505A0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_0505A4:
    r->a[7] += 2u;                                                 /* 0x0505A4 addq.l #$2, a7 */
    push_long(m, r, 0x000505AAu);                                  /* 0x0505A6 jsr $505ae(pc) */
    r->pc = 0x000505AEu;
    if (Kk_0505AE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x00000A86u) {
        return 0;
    }
    /* 0x0505AA (no capture reaches it yet, not counted) */
    return -1;
}
