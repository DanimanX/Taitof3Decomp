/* ROM 0x050556: break the whole floor: task 0x050510, limits from the barrier list, then 0x0505AE; a task body */
#include "kk_auto.h"

int Kk_050556(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00050556u: goto L_050556;
    case 0x000505A4u: goto L_0505A4;
    case 0x000505AAu: goto L_0505AA;
    default: goto L_050556;
    }

L_050556:
    push_long(m, r, 0x00050510u);                                      /* 0x050556 move.l #$50510, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x05055C move.w #$3, -(a7) */
    push_long(m, r, 0x00050564u);                                      /* 0x050560 jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x050564 addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x6188u));                /* 0x050566 move.w $6188(a5), d0 */
    r->a[2] = rd32(m, a5 + 0x6178u);                                   /* 0x05056A movea.l $6178(a5), a2 */
    r->a[3] = rd32(m, a5 + 0x6178u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x05056E movea.l $6178(a5, d0.w * 4), a3 */
    r->d[4] = set_word(r->d[4], rd16(m, rd32(m, r->a[2] - 0x8u) + 0x0u)); /* 0x050574 move.w ([$fff8, a2]), d4 */
    r->d[5] = set_word(r->d[5], rd16(m, rd32(m, r->a[3] - 0x8u) + 0x2u)); /* 0x05057A move.w ([$fff8, a3], $2), d5 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] - 0x0040u)); /* 0x050582 subi.w #$40, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0180u)); /* 0x050586 addi.w #$180, d5 */
    r->a[0] = a5 + 0x5D9Au;                                            /* 0x05058A lea.l $5d9a(a5), a0 */
    r->d[0] = 0xBu;                                                    /* 0x05058E moveq #$b, d0 */
    r->d[1] = 0x01010101u;                                             /* 0x050590 move.l #$1010101, d1 */
L_050596:
    wr32(m, r->a[0], r->d[1]);                                         /* 0x050596 move.l d1, (a0)+ */
    r->a[0] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x050598 dbra d0, $50596 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_050596;
    push_word(m, r, 0x0004u);                                          /* 0x05059C move.w #$4, -(a7) */
    push_long(m, r, 0x000505A4u);                                      /* 0x0505A0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0505A4:
    r->a[7] += 2u;                                                     /* 0x0505A4 addq.l #$2, a7 */
    push_long(m, r, 0x000505AAu);                                      /* 0x0505A6 jsr $505ae(pc) */
    r->pc = 0x000505AEu;
    if (Kk_0505AE(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_0505AA:
    push_long(m, r, 0x000505AEu);                                      /* 0x0505AA jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
