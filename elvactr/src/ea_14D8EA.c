/* ROM 0x14D8EA: queue every {pointer, word, word} record of the table at
 * 0x14D91A (terminated by a zero long) through 0x000C58, which stores the
 * {word, pointer, word} triple in the 0x30-slot queue at 0x416000; a full
 * queue would trap #5. All registers are saved and restored. */
#include "ea_auto.h"

/* ROM 0x000C58: append one 8-byte record {arg2.w, arg0.l, arg1.w} to the queue
 * at 0x416000 indexed by the word counter 0x417240; marks 0x417242 = 2 and
 * returns 0, or returns -1 once the counter is >= 0x30. D1/D2/A0/A2 are
 * saved and restored, so only D0 changes. Arguments come from the caller's
 * stack (A6+8/A6+0xC/A6+0x10 after the link). */
static uint32_t s_000C58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[7] - 4u;                     /* 0x000C5C link.w a6,#0 */
    uint32_t a0 = rd32(m, a6 + 0x08u);              /* 0x000C64 movea.l $8(a6),a0 */
    uint32_t d0 = rd32(m, a6 + 0x0Cu);              /* 0x000C68 move.l $c(a6),d0 */
    uint32_t d1 = rd32(m, a6 + 0x10u);              /* 0x000C6C move.l $10(a6),d1 */
    uint32_t d2 = set_word(r->d[2], rd16(m, 0x00417240u)); /* 0x000C70 */
    uint32_t a2;

    if ((int16_t)(uint16_t)d2 >= 0x30) {            /* 0x000C76 cmpi.w #$30 ; bge */
        r->d[0] = 0xFFFFFFFFu;                      /* 0x000CAC moveq #$ff,d0 */
        r->a[7] += 4u;                              /* 0x000CAA rts */
        return 0xFFFFFFFFu;
    }

    d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 3)); /* 0x000C7C lsl.w #3,d2 */
    a2 = 0x00416000u + (uint32_t)(int32_t)(int16_t)(uint16_t)d2; /* 0x000C7E..0x000C84 */
    wr16(m, a2, (uint16_t)d1);                      /* 0x000C86 move.w d1,(a2) */
    wr32(m, a2 + 0x02u, a0);                        /* 0x000C88 move.l a0,$2(a2) */
    wr16(m, a2 + 0x06u, (uint16_t)d0);              /* 0x000C8C move.w d0,$6(a2) */
    wr16(m, 0x00417242u, 2u);                       /* 0x000C90 */
    wr16(m, 0x00417240u,                            /* 0x000C98 addq.w #1 */
         (uint16_t)(rd16(m, 0x00417240u) + 1u));
    r->d[0] = 0u;                                   /* 0x000C9E moveq #0,d0 */
    r->a[7] += 4u;                                  /* 0x000CAA rts */
    return 0u;
}

int Ea_14D8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0, d1, d2, d3;

    push_movem(m, r, 0x010Fu);                      /* 0x14D8EA movem.l d0-d3/a0 */

    a0 = 0x0014D91Au;                               /* 0x14D8EE lea $14d91a(pc),a0 */
    for (;;) {
        d1 = rd32(m, a0);                           /* 0x14D8F2 move.l (a0)+,d1 */
        a0 += 4u;
        if (d1 == 0u)                               /* 0x14D8F4 beq.w $14d914 */
            break;
        d2 = set_word(r->d[2], rd16(m, a0));        /* 0x14D8F8 move.w (a0)+,d2 */
        a0 += 2u;
        d3 = set_word(r->d[3], rd16(m, a0));        /* 0x14D8FA move.w (a0)+,d3 */
        a0 += 2u;

        push_long(m, r, d3);                        /* 0x14D8FC move.l d3,-(a7) */
        push_long(m, r, d2);                        /* 0x14D8FE move.l d2,-(a7) */
        push_long(m, r, d1);                        /* 0x14D900 move.l d1,-(a7) */
        push_long(m, r, 0x14D908u);                 /* 0x14D902 jsr $c58.l */
        s_000C58(m, r);
        r->a[7] += 12u;                             /* 0x14D908 lea $c(a7),a7 */

        if ((int32_t)r->d[0] < 0) {                 /* 0x14D90C tst.l ; bpl */
            /* 0x14D910 trap #5: the ROM stops at the breakpoint and re-arms
             * the same entry (0x14D8FC); no captured call gets here. */
            break;
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0x00u);             /* 0x14D914 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 0x04u);
    r->d[2] = rd32(m, r->a[7] + 0x08u);
    r->d[3] = rd32(m, r->a[7] + 0x0Cu);
    r->a[0] = rd32(m, r->a[7] + 0x10u);
    r->a[7] = sp + 4u;                              /* 0x14D918 rts */
    return 0;
}
