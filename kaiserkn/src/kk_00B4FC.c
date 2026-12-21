/* ROM 0x00B4FC: task body; pops its parameter block pointer (A4), builds N
 * 6-byte slots on the task stack ({handler.l, delay.w}, handler 0x00B556,
 * delay = slot index) and then, every frame, runs each slot's handler
 * (jsr ([a6])) with D2 = x stepping by -0x10 and A3 walking the word list at
 * A4+8; handlers count down, then fade a strip in via 0x003E3C using the
 * long table at 0x00B4EA, then keep drawing it. Yields with jsr $A86 (1).
 * ROM 0x00B53A: Ghidra's separate entry for the per-frame slot loop 0x00B53A-0x00B553 (move.w $6(a4),d7 .. bra $b528) inside this routine (covered by this translation).
 */
#include "kk_auto.h"

/* Slot handlers called with jsr ([a6]); each ends with rts. */
static int sKk_00B4FC_slot(const f3mem_t *m, f3regs_t *r, uint32_t fn)
{
    uint32_t a6 = r->a[6];
    uint16_t w;

    push_long(m, r, 0x0000B544u);                                  /* 0x00B540 jsr ([a6]) */
    switch (fn) {
    case 0x0000B554u:
        break;                                                     /* 0x00B554 rts */
    case 0x0000B556u:
        w = (uint16_t)(rd16(m, a6 + 4u) - 1u);                     /* 0x00B556 subq.w #$1,$4(a6) */
        wr16(m, a6 + 4u, w);
        if ((w & 0x8000u) == 0u) {                                 /* 0x00B55A bpl.b $b554 */
            break;
        }
        wr32(m, a6, 0x0000B568u);                                  /* 0x00B55C move.l #$b568,(a6) */
        wr16(m, a6 + 4u, 8u);                                      /* 0x00B562 move.w #$8,$4(a6) */
        /* fall through */
    case 0x0000B568u:
        w = rd16(m, a6 + 4u);                                      /* 0x00B568 move.w $4(a6),d6 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
        r->d[4] = rd32(m, 0x0000B4EAu + (uint32_t)((int32_t)(int16_t)w * 2)); /* 0x00B56C move.l (-$84,pc,d6.w*2),d4 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x0800u;               /* 0x00B572 move.w #$800,d4 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, r->a[4] + 4u); /* 0x00B576 move.w $4(a4),d5 */
        w = rd16(m, r->a[3]);                                      /* 0x00B57A move.w (a3),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        if (w != 0u) {                                             /* 0x00B57C beq.b $b582 */
            push_long(m, r, 0x0000B582u);                          /* 0x00B57E jsr $3e3c.w */
            if (Kk_003E3C(m, r) < 0) {
                return -1;
            }
        }
        a6 = r->a[6];
        w = (uint16_t)(rd16(m, a6 + 4u) - 1u);                     /* 0x00B582 subq.w #$1,$4(a6) */
        wr16(m, a6 + 4u, w);
        if ((w & 0x8000u) == 0u) {                                 /* 0x00B586 bpl.b $b554 */
            break;
        }
        wr32(m, a6, 0x0000B590u);                                  /* 0x00B588 move.l #$b590,(a6) */
        break;                                                     /* 0x00B58E rts */
    case 0x0000B590u:
        r->d[4] = 0x0800u;                                         /* 0x00B590 moveq #$0,d4 ; move.w #$800,d4 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, r->a[4] + 4u); /* 0x00B596 move.w $4(a4),d5 */
        w = rd16(m, r->a[3]);                                      /* 0x00B59A move.w (a3),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        if (w == 0u) {                                             /* 0x00B59C beq.b $b554 */
            break;
        }
        push_long(m, r, 0x0000B5A2u);                              /* 0x00B59E jsr $3e3c.w */
        if (Kk_003E3C(m, r) < 0) {
            return -1;
        }
        break;                                                     /* 0x00B5A2 rts */
    default:
        return -1;
    }
    r->a[7] += 4u;                                                 /* rts */
    return 0;
}

int Kk_00B4FC(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d7w;
    uint32_t n;

    switch (r->pc) {
    case 0x00B4FCu:
        goto L_00B4FC;
    case 0x00B530u:
        goto L_00B530;
    default:
        return -1;
    }

L_00B4FC:
    r->a[4] = rd32(m, r->a[7]);                                    /* 0x00B4FC movea.l (a7)+,a4 */
    r->a[7] += 4u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[4] + 2u);     /* 0x00B4FE move.w $2(a4),d3 */
    d7w = rd16(m, r->a[4] + 6u);                                   /* 0x00B502 move.w $6(a4),d7 */
    n = (uint32_t)d7w * 6u;                                        /* 0x00B506..0x00B508 move.w d7,d0 ; mulu.w #$6,d0 */
    r->a[7] -= (uint32_t)(int32_t)(int16_t)(uint16_t)n;            /* 0x00B50C suba.w d0,a7 */
    d7w = (uint16_t)(d7w - 1u);                                    /* 0x00B50E subq.w #$1,d7 */
    d0w = 0u;                                                      /* 0x00B510 moveq #$0,d0 */
    r->a[6] = r->a[7];                                             /* 0x00B512 movea.l a7,a6 */
    for (;;) {
        wr32(m, r->a[6], 0x0000B556u);                             /* 0x00B514 move.l #$b556,(a6) */
        wr16(m, r->a[6] + 4u, d0w);                                /* 0x00B51A move.w d0,$4(a6) */
        d0w = (uint16_t)(d0w + 1u);                                /* 0x00B51E addq.w #$1,d0 */
        r->a[6] += 6u;                                             /* 0x00B520 lea.l $6(a6),a6 */
        if (d7w == 0u) {                                           /* 0x00B524 dbra d7,$b514 */
            d7w = 0xFFFFu;
            break;
        }
        d7w = (uint16_t)(d7w - 1u);
    }
    r->d[0] = d0w;                                                 /* moveq #0 cleared the high word */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;

L_00B528:
    push_word(m, r, 1u);                                           /* 0x00B528 move.w #$1,-(a7) */
    push_long(m, r, 0x0000B530u);                                  /* 0x00B52C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00B530:
    r->a[7] += 2u;                                                 /* 0x00B530 addq.l #$2,a7 */
    r->a[6] = r->a[7];                                             /* 0x00B532 movea.l a7,a6 */
    r->a[3] = r->a[4] + 8u;                                        /* 0x00B534 lea.l $8(a4),a3 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[4]);          /* 0x00B538 move.w (a4),d2 */
    d7w = (uint16_t)(rd16(m, r->a[4] + 6u) - 1u);                  /* 0x00B53A..0x00B53E move.w $6(a4),d7 ; subq.w #1,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    for (;;) {
        if (sKk_00B4FC_slot(m, r, rd32(m, r->a[6])) < 0) {         /* 0x00B540 jsr ([a6]) */
            return -1;
        }
        r->a[6] += 6u;                                             /* 0x00B544 lea.l $6(a6),a6 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] - 0x10u); /* 0x00B548 subi.w #$10,d2 */
        r->a[3] += 2u;                                             /* 0x00B54C addq.w #$2,a3 */
        d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                  /* 0x00B54E dbra d7,$b540 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        if (d7w == 0xFFFFu) {
            break;
        }
    }
    goto L_00B528;                                                 /* 0x00B552 bra.b $b528 */
}
