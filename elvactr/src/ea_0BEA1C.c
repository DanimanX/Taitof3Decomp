/* ROM 0x0BEA1C: queue the two players' block transfers into the DMA queue.
 *
 * Twice (player 1 at A5-0x83E / A5-0x7F4, player 2 at A5+0x9E / A5+0xE8):
 *   d3 = ((2*col + 0x140) << 6) & 0xFFFF        destination offset
 *   d2 = 2*row + col                            index into the long table at
 *                                               0x0BEA04, scaled by 4
 *   queue(source = long[0x0BEA04 + d2*4], d3, 0x20) via 0x000C58
 * and retry (TRAP #5 = yield) while 0x000C58 reports the queue full.
 *
 *   0BEA1C  move.w -$83e(a5),d3 ; add.w d3,d3 ; addi.w #$140,d3 ; lsl.w #$6,d3
 *   0BEA28  move.w -$7f4(a5),d2 ; add.w d2,d2 ; add.w -$83e(a5),d2
 *   0BEA32  move.l #$20,-(a7) ; move.l d3,-(a7) ; move.l tbl(pc,d2.w*4),-(a7)
 *   0BEA3E  jsr $c58.l ; lea.l $c(a7),a7 ; tst.l d0 ; beq.b 0BEA50
 *   0BEA4C  trap #5 ; bra.b 0BEA32                 (queue full: wait)
 *   0BEA50  .. same for $9e(a5)/$e8(a5), retry at 0BEA66, rts at 0BEA84
 */
#include "ea_auto.h"

/* ROM 0x000C58: append {size, source, dest} to the DMA queue at 0x416000,
 * index 0x417240 (bounded by 0x30), through a link/movem frame; returns
 * D0 = 0 on success and 0xFFFFFFFF when the queue is full. */
static void h_000C58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6, a0, a2;
    uint32_t d0, d1;
    uint16_t idx;

    r->sr |= 0x0700u;                              /* 0x000C58 ori.w #$700,sr */
    sp -= 4u;                                      /* 0x000C5C link a6,#0 */
    wr32(m, sp, r->a[6]);
    a6 = sp;
    r->a[6] = a6;
    sp -= 16u;                                     /* 0x000C60 movem.l d1-d2/a0/a2,-(a7) */
    wr32(m, sp + 0u, r->d[1]);
    wr32(m, sp + 4u, r->d[2]);
    wr32(m, sp + 8u, r->a[0]);
    wr32(m, sp + 12u, r->a[2]);

    a0 = rd32(m, a6 + 8u);                         /* 0x000C64 movea.l $8(a6),a0 */
    d0 = rd32(m, a6 + 12u);                        /* 0x000C68 move.l $c(a6),d0 */
    d1 = rd32(m, a6 + 16u);                        /* 0x000C6C move.l $10(a6),d1 */
    idx = rd16(m, 0x00417240u);                    /* 0x000C70 move.w $417240.l,d2 */
    if (idx >= 0x30u) {                            /* 0x000C76 cmpi.w #$30,d2 ; bge.b $cac */
        r->d[0] = 0xFFFFFFFFu;                     /* 0x000CAC moveq #$ff,d0 */
    } else {
        a2 = 0x00416000u + (uint32_t)(uint16_t)(idx << 3); /* 0x000C7C..0x000C84 */
        wr16(m, a2 + 0u, (uint16_t)d1);            /* 0x000C86 move.w d1,(a2) */
        wr32(m, a2 + 2u, a0);                      /* 0x000C88 move.l a0,$2(a2) */
        wr16(m, a2 + 6u, (uint16_t)d0);            /* 0x000C8C move.w d0,$6(a2) */
        wr16(m, 0x00417242u, 2u);                  /* 0x000C90 move.w #$2,$417242.l */
        wr16(m, 0x00417240u, (uint16_t)(idx + 1u));/* 0x000C98 addq.w #$1,$417240.l */
        r->d[0] = 0u;                              /* 0x000C9E moveq #$0,d0 */
    }
    r->d[1] = rd32(m, sp + 0u);                    /* 0x000CA0 movem.l (a7)+,d1-d2/a0/a2 */
    r->d[2] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[2] = rd32(m, sp + 12u);
    sp += 16u;
    r->a[6] = rd32(m, sp);                         /* 0x000CA4 unlk a6 */
    sp += 4u;
    r->sr &= 0xF0FFu;                              /* 0x000CA6 andi.w #$f0ff,sr */
    r->a[7] = sp + 4u;                             /* 0x000CAA rts */
}

/* one 0x0BEA1C call site: push source/dest/size, call 0x000C58, drop the args */
static uint32_t queue_block(const f3mem_t *m, f3regs_t *r, uint32_t src, uint32_t dest,
                            uint32_t ret)
{
    push_long(m, r, 0x20u);                        /* 0x0BEA32 / 0x0BEA66 move.l #$20,-(a7) */
    push_long(m, r, dest);                         /* 0x0BEA38 / 0x0BEA6C move.l d3,-(a7) */
    push_long(m, r, src);                          /* 0x0BEA3A / 0x0BEA6E move.l tbl,-(a7) */
    push_long(m, r, ret);                          /* 0x0BEA3E / 0x0BEA72 jsr $c58.l */
    h_000C58(m, r);
    r->a[7] += 12u;                                /* 0x0BEA44 / 0x0BEA78 lea.l $c(a7),a7 */
    return r->d[0];
}

int Ea_0BEA1C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t d2 = r->d[2], d3 = r->d[3];
    uint16_t col, row;

    /* ---- player 1: A5-0x83E / A5-0x7F4 ------------------------------- */
    col = rd16(m, a5 - 0x83Eu);                    /* 0x0BEA1C move.w -$83e(a5),d3 */
    col = (uint16_t)(col + col);                   /* 0x0BEA20 add.w d3,d3 */
    col = (uint16_t)(col + 0x140u);                /* 0x0BEA22 addi.w #$140,d3 */
    col = (uint16_t)(col << 6);                    /* 0x0BEA26 lsl.w #$6,d3 */
    d3 = (d3 & 0xFFFF0000u) | (uint32_t)col;
    row = (uint16_t)(rd16(m, a5 - 0x7F4u) + rd16(m, a5 - 0x7F4u)); /* 0x0BEA28..0x0BEA2C */
    row = (uint16_t)(row + rd16(m, a5 - 0x83Eu));  /* 0x0BEA2E add.w -$83e(a5),d2 */
    d2 = (d2 & 0xFFFF0000u) | (uint32_t)row;

    for (;;) {
        /* 0x0BEA3A move.l $bea04(pc,d2.w*4),-(a7) : scale 4, d16 = base */
        uint32_t src = rd32(m, 0x000BEA04u + (uint32_t)(int32_t)(int16_t)row * 4u);
        if (queue_block(m, r, src, d3, 0x0BEA44u) == 0u) break; /* 0x0BEA48 tst.l d0 ; beq.b */
        /* 0x0BEA4C trap #5 (queue full: yield and retry) is not modelled */
        return -1;
    }

    /* ---- player 2: A5+0x9E / A5+0xE8 --------------------------------- */
    col = rd16(m, a5 + 0x9Eu);                     /* 0x0BEA50 move.w $9e(a5),d3 */
    col = (uint16_t)(col + col);                   /* 0x0BEA54 */
    col = (uint16_t)(col + 0x140u);                /* 0x0BEA56 */
    col = (uint16_t)(col << 6);                    /* 0x0BEA5A */
    d3 = (d3 & 0xFFFF0000u) | (uint32_t)col;
    row = (uint16_t)(rd16(m, a5 + 0xE8u) + rd16(m, a5 + 0xE8u)); /* 0x0BEA5C..0x0BEA60 */
    row = (uint16_t)(row + rd16(m, a5 + 0x9Eu));   /* 0x0BEA62 */
    d2 = (d2 & 0xFFFF0000u) | (uint32_t)row;

    for (;;) {
        uint32_t src = rd32(m, 0x000BEA04u + (uint32_t)(int32_t)(int16_t)row * 4u);
        if (queue_block(m, r, src, d3, 0x0BEA78u) == 0u) break; /* 0x0BEA7C tst.l d0 ; beq.b */
        return -1;                                 /* 0x0BEA80 trap #5 (not modelled) */
    }

    r->d[2] = d2;
    r->d[3] = d3;
    r->a[7] = sp + 4u;                             /* 0x0BEA84 rts */
    return 0;
}
