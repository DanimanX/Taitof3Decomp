/* ROM 0x15A4C8: effect-list state step. Ticks the $E6(A4) delay; while it is
 * still positive it only runs the $10(A4) handler. When it expires it advances
 * the list pointer $E2(A4) by 4, queues record (count 6, ptr, id 0x5B50) at
 * 0x416000 through 0x000C58, and when the next list long at +0x18 is -1 it
 * re-arms the step with 0x3A9A. Finally it stores 3 in $E6(A4) and tail-jumps
 * through $10(A4) (0x003A9A).
 *
 *   15A4C8  subq.w #1,$E6(A4) ; bgt 0x15A512
 *   15A4D0  A2 = $E2(A4) ; $E2(A4) += 4
 *   15A4DC  push 6, push 0x5B50, push A2 ; jsr 0xC58 ; pop 12
 *   15A4F4  A2 += 0x18 ; cmpi.l #-1,(A2) ; bne 0x15A50C
 *   15A504  $C(A4) = 0x3A9A
 *   15A50C  $E6(A4) = 3
 *   15A512  jmp 0x3A9A (A0 = $10(A4) ; jmp (A0))
 *
 * D0 is left with the 0x0C58 result; D1/D2/A0/A2 are as 0x0C58 restores them,
 * then the 0x3A9A dispatch reloads A0. */
#include "ea_auto.h"

/* 0x000C58: append one 8-byte record to the queue at 0x416000 indexed by the
 * word at 0x417240. Args (pushed by the caller): A0 = payload pointer,
 * D0 = id word, D1 = count word. Returns D0 = 0, or 0xFF when the queue is
 * full (>= 0x30 records). Saves D1/D2/A0/A2, so only D0 is clobbered. */
static void s_000C58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                          /* return address here */
    uint32_t a0 = rd32(m, sp + 4u);                 /* 0x08(A6) */
    uint32_t d0 = rd32(m, sp + 8u);                 /* 0x0C(A6) */
    uint32_t d1 = rd32(m, sp + 12u);                /* 0x10(A6) */
    uint16_t d2 = rd16(m, 0x417240u);

    if (d2 >= 0x0030u) {
        r->d[0] = 0xFFFFFFFFu;                         /* 0x0CAC moveq #$ff (sign-extended) */
    } else {
        uint32_t a2 = 0x416000u + (uint32_t)(uint16_t)(d2 << 3); /* 0x0C7C..0x0C84 */
        wr16(m, a2, (uint16_t)d1);                  /* 0x0C86 */
        wr32(m, a2 + 2u, a0);                       /* 0x0C88 */
        wr16(m, a2 + 6u, (uint16_t)d0);             /* 0x0C8C */
        wr16(m, 0x417242u, 2u);                     /* 0x0C90 */
        wr16(m, 0x417240u, (uint16_t)(d2 + 1u));    /* 0x0C98 */
        r->d[0] = 0u;                               /* 0x0C9E moveq #0 */
    }
    r->a[7] = sp + 4u;                              /* 0x0CAA rts */
}

/* 0x003A9A: movea.l $10(A4),A0 ; jmp (A0).  Models the generic kill entry
 * 0x3B96 (clr.l (A4) ; rts); other live handlers are separate states (-1). */
static int s_003A9A(const f3mem_t *m, f3regs_t *r, uint32_t sp)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x10u);

    r->a[0] = a0;
    if (a0 == 0x3B96u) {
        wr32(m, a4, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }
    return -1;
}

int Ea_15A4C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a2;
    uint16_t w;

    /* 0x15A4C8 subq.w #1,$e6(a4) ; 0x15A4CC bgt */
    w = (uint16_t)(rd16(m, a4 + 0xE6u) - 1u);
    wr16(m, a4 + 0xE6u, w);
    if ((int16_t)w <= 0) {
        /* 0x15A4D0/0x15A4D4 */
        a2 = rd32(m, a4 + 0xE2u);
        r->a[2] = a2;
        wr32(m, a4 + 0xE2u, a2 + 4u);

        /* 0x15A4DC..0x15A4F0: push 6, 0x5B50, A2, the return PC, call. */
        push_long(m, r, 6u);
        push_long(m, r, 0x00005B50u);
        push_long(m, r, a2);
        push_long(m, r, 0x0015A4F0u);
        s_000C58(m, r);
        r->a[7] += 12u;                             /* 0x15A4F0 lea $c(a7),a7 */

        /* 0x15A4F4..0x15A504 */
        a2 += 0x18u;
        r->a[2] = a2;
        if (rd32(m, a2) == 0xFFFFFFFFu)            /* 0x15A4FA cmpi.l */
            wr32(m, a4 + 0x0Cu, 0x00003A9Au);       /* 0x15A504 */
        wr16(m, a4 + 0xE6u, 3u);                    /* 0x15A50C move.w #3 */
    }

    /* 0x15A512 jmp $3A9A.l */
    return s_003A9A(m, r, sp);
}
