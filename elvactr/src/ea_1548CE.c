/* ROM 0x1548CE: queue one deferred call.  Pushes the record {word 2, ptr
 * 0x1548EC, word 0x51F8} onto the stack and calls the queue helper 0x000C58,
 * which appends a 8-byte slot at 0x416000 + n*8 (n = word at 0x417240), sets
 * the 0x417242 word to 2 and bumps n (D0 = 0, or -1 when the queue is full).
 *
 *   1548CE  move.l #$2,-(a7)
 *   1548D4  move.l #$51f8,-(a7)
 *   1548DA  move.l #$1548ec,-(a7)
 *   1548E0  jsr    $c58.l
 *   1548E6  lea.l  $c(a7),a7
 *   1548EA  rts
 */
#include "ea_auto.h"

/* 0x000C58: append (word d1, long a0, word d0) at 0x416000 + n*8 with n the
 * word at 0x417240, then store 2 at 0x417242 and n+1 back.  Standard 68k C
 * prologue: link a6,#0, movem d1-d2/a0/a2.  D0 = 0, or -1 when n >= 0x30. */
static void s_c58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;
    uint32_t d1 = r->d[1], d2 = r->d[2], a0 = r->a[0], a2 = r->a[2];
    uint32_t d2w, a2p;

    r->a[7] -= 4u;                                 /* 0x000C5C link.w a6,#0 */
    wr32(m, r->a[7], r->a[6]);
    a6 = r->a[6] = r->a[7];
    r->a[7] -= 16u;                                /* 0x000C60 movem.l d1-d2/a0/a2,-(a7) */
    wr32(m, r->a[7] + 0u, d1);
    wr32(m, r->a[7] + 4u, d2);
    wr32(m, r->a[7] + 8u, a0);
    wr32(m, r->a[7] + 12u, a2);

    r->a[0] = rd32(m, a6 + 0x08u);                 /* 0x000C64 movea.l $8(a6),a0 */
    r->d[0] = rd32(m, a6 + 0x0Cu);                 /* 0x000C68 move.l $c(a6),d0 */
    r->d[1] = rd32(m, a6 + 0x10u);                 /* 0x000C6C move.l $10(a6),d1 */
    d2w = rd16(m, 0x417240u);                      /* 0x000C70 move.w $417240.l,d2 */

    if ((int16_t)d2w >= 0x30) {                    /* 0x000C76 cmpi.w #$30,d2 / bge */
        r->d[0] = 0xFFFFFFFFu;                     /* 0x000CAC moveq #$ff,d0 */
    } else {
        a2p = 0x416000u + (uint32_t)(uint16_t)((uint16_t)d2w << 3); /* 0x000C7C..000C84 */
        wr16(m, a2p, (uint16_t)r->d[1]);           /* 0x000C86 move.w d1,(a2) */
        wr32(m, a2p + 2u, r->a[0]);                /* 0x000C88 move.l a0,$2(a2) */
        wr16(m, a2p + 6u, (uint16_t)r->d[0]);      /* 0x000C8C move.w d0,$6(a2) */
        wr16(m, 0x417242u, 2u);                    /* 0x000C90 */
        wr16(m, 0x417240u, (uint16_t)(d2w + 1u));  /* 0x000C98 addq.w #1,$417240.l */
        r->d[0] = 0u;                              /* 0x000C9E moveq #$0,d0 */
    }

    r->d[1] = rd32(m, r->a[7] + 0u);               /* 0x000CA0 movem.l (a7)+,d1-d2/a0/a2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[6] = rd32(m, r->a[7]);                    /* 0x000CA4 unlk a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x000CAA rts */
}

int Ea_1548CE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 2u);                           /* 0x1548CE */
    push_long(m, r, 0x000051F8u);                  /* 0x1548D4 */
    push_long(m, r, 0x001548ECu);                  /* 0x1548DA */
    push_long(m, r, 0x001548E6u);                  /* 0x1548E0 jsr $c58.l */
    s_c58(m, r);
    r->a[7] += 12u;                                /* 0x1548E6 lea.l $c(a7),a7 */
    r->a[7] += 4u;                                 /* 0x1548EA rts */
    return 0;
}
