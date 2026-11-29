/* ROM 0x0106F8: slot-15 task body. The entry at 0x106F8 does a bsr to a bare
 * rts (0x1074A), then loops on the kernel TRAP #5 yield (0x106FC) while bit 4
 * of the byte at A5-0x7854 stays set. When it is clear the iteration flushes
 * the 32-entry 6-byte task queue at 0x416180 through 0x000CB0 and copies the
 * ten-long pending block A5-0x7F12 -> A5-0x7EEA before yielding again:
 *
 *   010706  jsr 0x000CB0        ; flush 0x416180 tasks through 0x0C58
 *   01070C  move.l -$7F12(A5),-$7EEA(A5)   (10 longs, +4 each)
 *   010748  bra 0x106FC
 *
 * The capture is one loop body from 0x10706 to 0x10748 (the TRAP #5 yield is
 * kernel-owned and outside it), so the translation starts at the flush. */
#include "ea_auto.h"

/* 0x000CFA: for D6+1 slots, integrate the 0x18-byte records at A2 into the
 * 4-long outputs at (A3)+ and reach the next record. A2/A3 are preserved. */
static void s_000CFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d4 = r->d[4], d5 = r->d[5];
    uint16_t d6 = (uint16_t)(r->d[6] - 1u);            /* 0x000CFE subq.w #1,d6 */

    d4 = a2;                                           /* 0x000CFA */
    d5 = a3;                                           /* 0x000CFC */
    do {
        d2 = rd32(m, a2 + 0x0Cu);                      /* 0x000D00 */
        wr32(m, a2, rd32(m, a2) + d2);                 /* 0x000D04 add.l d2,(a2) */
        d0 = rd32(m, a2);                              /* 0x000D06 */
        d2 = rd32(m, a2 + 0x10u);                      /* 0x000D08 */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d2);       /* 0x000D0C */
        d1 = rd32(m, a2 + 4u);                         /* 0x000D10 */
        d1 >>= 8;                                      /* 0x000D14 lsr.l #8 */
        d0 = (d0 & 0xFFFF0000u) | (d1 & 0xFFFFu);      /* 0x000D16 move.w d1,d0 */
        d2 = rd32(m, a2 + 0x14u);                      /* 0x000D18 */
        wr32(m, a2 + 8u, rd32(m, a2 + 8u) + d2);       /* 0x000D1C */
        d1 = rd32(m, a2 + 8u);                         /* 0x000D20 */
        d1 = (d1 << 16) | (d1 >> 16);                  /* 0x000D24 swap */
        d0 = (d0 & 0xFFFFFF00u) | (d1 & 0xFFu);        /* 0x000D26 move.b d1,d0 */
        wr32(m, a3, d0);                               /* 0x000D28 move.l d0,(a3)+ */
        a3 += 4u;
        a2 += 0x18u;                                   /* 0x000D2A */
        d6 = (uint16_t)(d6 - 1u);                      /* 0x000D2E dbra */
    } while (d6 != 0xFFFFu);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    r->a[2] = d4;                                      /* 0x000D32 movea.l d4,a2 */
    r->a[3] = d5;                                      /* 0x000D34 */
}

/* 0x000C58: append one 8-byte record to the queue at 0x416000 indexed by the
 * word at 0x417240. Stack args: 4(SP) = payload pointer, 8(SP) = value word,
 * 0xC(SP) = id word. Returns D0 = 0, or 0xFF when the queue is full. */
static void s_000C58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 4u);
    uint32_t d0 = rd32(m, sp + 8u);
    uint32_t d1 = rd32(m, sp + 12u);
    uint16_t d2 = rd16(m, 0x417240u);

    if (d2 >= 0x0030u) {
        r->d[0] = 0xFFFFFFFFu;                         /* 0x000CAC moveq #$ff */
    } else {
        uint32_t a2 = 0x416000u + (uint32_t)(uint16_t)(d2 << 3);
        wr16(m, a2, (uint16_t)d1);                     /* 0x000C86 */
        wr32(m, a2 + 2u, a0);                          /* 0x000C88 */
        wr16(m, a2 + 6u, (uint16_t)d0);                /* 0x000C8C */
        wr16(m, 0x417242u, 2u);                        /* 0x000C90 */
        wr16(m, 0x417240u, (uint16_t)(d2 + 1u));       /* 0x000C98 */
        r->d[0] = 0u;                                  /* 0x000C9E moveq #0 */
    }
    r->a[7] = sp + 4u;                                 /* 0x000CAA rts */
}

/* 0x000CB0: walk the 32 6-byte slots at 0x416180; for a used slot integrate
 * its 0x18-byte payload at 0x410000+slot*0x300 through 0x0CFA, queue one
 * record at 0x416240+slot*0x80 through 0x0C58, and tick its count down. */
static void s_000CB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0x416180u, a2 = 0x410000u, a3 = 0x416240u;
    uint16_t d7 = 0x001Fu, d6 = 0;
    uint32_t d0 = r->d[0], d1 = r->d[1];

    do {
        d6 = rd16(m, a1);                              /* 0x000CC4 move.w (a1),d6 */
        if (d6 != 0u) {
            r->a[2] = a2;                              /* d6 is the 0x0CFA count */
            r->a[3] = a3;
            r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
            s_000CFA(m, r);

            d0 = (uint32_t)rd16(m, a1 + 4u);           /* 0x000CCC */
            d1 = (uint32_t)rd16(m, a1);                /* 0x000CD0 */
            push_long(m, r, d1);                       /* 0x000CD2 */
            push_long(m, r, d0);                       /* 0x000CD4 */
            push_long(m, r, a3);                       /* 0x000CD6 */
            push_long(m, r, 0x00000CE0u);              /* 0x000CD8 jsr */
            s_000C58(m, r);
            r->a[7] += 12u;                            /* 0x000CDC lea $c(a7),a7 */

            {                                          /* 0x000CE0..0x000CE6 */
                uint16_t c = (uint16_t)(rd16(m, a1 + 2u) - 1u);
                wr16(m, a1 + 2u, c);
                if (c == 0u)
                    wr16(m, a1, 0u);
            }
        }
        a1 += 6u;                                      /* 0x000CE8 */
        a2 += 0x300u;                                  /* 0x000CEC */
        a3 += 0x80u;                                   /* 0x000CF0 */
        d7 = (uint16_t)(d7 - 1u);                      /* 0x000CF4 dbra */
    } while (d7 != 0xFFFFu);

    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    r->d[7] = d7;                                  /* moveq #$1f,d7 ; dbra */
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;                                 /* 0x000CF8 rts pops the jsr */
}

int Ea_0106F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    unsigned i;

    /* 0x010706 jsr $000CB0 */
    push_long(m, r, 0x0001070Cu);
    s_000CB0(m, r);

    /* 0x01070C..0x010742: ten longs A5-0x7F12 -> A5-0x7EEA */
    for (i = 0; i < 10u; i++)
        wr32(m, a5 - 0x7EEAu + 4u * i, rd32(m, a5 - 0x7F12u + 4u * i));

    /* 0x010748 bra 0x106FC: the next TRAP #5 yield, outside the capture */
    return 0;
}
