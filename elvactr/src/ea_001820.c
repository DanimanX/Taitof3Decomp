/* ROM 0x001820: kernel scheduler step — advance the 32-slot round-robin cursor
 * at A5-0x7D0E and switch to the next runnable task's saved context:
 *
 *   001820  A4 = A5-0x7D0E
 *   001824  D0 = word (A4) + 1 ; if D0 == 0x20 -> 0x188A (frame boundary)
 *   001830  word (A4) = D0 ; D1 = D0*4 ; A3 = A4+0x0E+D1
 *   00183A  A5-0x7D04 = A3 (current task status cell)
 *   00183E  D2 = long (A3) ; D3 = long A5-0x7D0C (runnable mask)
 *   001844  btst.l D0,D3 ; clear -> 0x1820 (next slot)
 *   001848  btst.b #30,D2 ; set -> 0x1820 (blocked: skip)
 *   00184E  btst.b #31,D2 ; clear -> 0x1866
 *   001854  --word D2 ; long (A3) = D2 ; if word D2 != 0 -> 0x1820 (sleeping)
 *   00185C  swap D2 ; D2 &= 0x3FFF ; word (A3) = D2 ; swap D2
 *   001866  A4 = A5-0x7D50+D1 ; A5-0x7D08 = A4 ; A7 = long (A4)
 *   001874  bclr.b #29,D2 ; was set -> long (A3) = D2 and
 *           long (A5-0x7CC0+D1) -> (A7) (deliver the wakeup value)
 *   001884  movem.l (A7)+,D0-D7/A0-A6 ; rte
 *   00188A  frame boundary: if A5-0x7D0F == 0: set 0xFF, A7 = 0x41B444,
 *           A4 = A5-0x7D0E, D0 = 0 -> 0x1830 (restart the scan from slot 0)
 *           else: A5-0x7D10 = 0xFF, A6 = A5-0x7D54, A5-0x7D08 = A6,
 *           A7 = long (A6), movem.l (A7)+ ; rte
 *
 * The two rte sites are the capture exits: the file leaves A7 there (60 bytes
 * past the popped context) and does not execute the rte itself. */
#include "ea_auto.h"

int Ea_001820(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = a5 - 0x7D0Eu;                    /* 0x001820 lea -0x7d0e(a5),a4 */
    uint32_t a3, d0, d1, d2, d3;

    r->a[4] = a4;
    for (;;) {
        d0 = (uint16_t)(rd16(m, a4) + 1u);         /* 0x001824/0x001826 */
        if (d0 == 0x0020u) {                       /* 0x001828 beq 0x188a */
            /* 0x00188A frame boundary */
            if (rd8(m, a5 - 0x7D0Fu) != 0u) {      /* 0x00188E bne 0x18a4 */
                wr8(m, a5 - 0x7D10u, 0xFFu);       /* 0x0018A4 */
                r->a[6] = a5 - 0x7D54u;            /* 0x0018AA lea -0x7d54(a5),a6 */
                wr32(m, a5 - 0x7D08u, r->a[6]);    /* 0x0018AE */
                r->a[7] = rd32(m, r->a[6]);        /* 0x0018B2 movea.l (a6),a7 */
                r->d[0] = rd32(m, r->a[7] + 0u);   /* 0x0018B4 movem.l (a7)+ */
                r->d[1] = rd32(m, r->a[7] + 4u);
                r->d[2] = rd32(m, r->a[7] + 8u);
                r->d[3] = rd32(m, r->a[7] + 12u);
                r->d[4] = rd32(m, r->a[7] + 16u);
                r->d[5] = rd32(m, r->a[7] + 20u);
                r->d[6] = rd32(m, r->a[7] + 24u);
                r->d[7] = rd32(m, r->a[7] + 28u);
                r->a[0] = rd32(m, r->a[7] + 32u);
                r->a[1] = rd32(m, r->a[7] + 36u);
                r->a[2] = rd32(m, r->a[7] + 40u);
                r->a[3] = rd32(m, r->a[7] + 44u);
                r->a[4] = rd32(m, r->a[7] + 48u);
                r->a[5] = rd32(m, r->a[7] + 52u);
                r->a[6] = rd32(m, r->a[7] + 56u);
                r->a[7] += 60u;                    /* 0x0018B8 is the rte */
                return 0;
            }
            wr8(m, a5 - 0x7D0Fu, 0xFFu);           /* 0x001890 move.b #$ff */
            r->a[7] = 0x0041B444u;                 /* 0x001896 lea $41b444.l,a7 */
            a4 = a5 - 0x7D0Eu;                     /* 0x00189C lea -0x7d0e(a5),a4 */
            r->a[4] = a4;
            d0 = 0u;                               /* 0x0018A0 clr.w d0 */
        }
        wr16(m, a4, (uint16_t)d0);                 /* 0x001830 move.w d0,(a4) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
        d1 = (uint16_t)(d0 << 2);                  /* 0x001832 asl.w #2 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        a3 = a4 + 0x0Eu + (uint32_t)(int32_t)(int16_t)(uint16_t)d1; /* 0x001836 lea */
        wr32(m, a5 - 0x7D04u, a3);                 /* 0x00183A */
        d2 = rd32(m, a3);                          /* 0x00183E */
        r->d[2] = d2;
        d3 = rd32(m, a5 - 0x7D0Cu);                /* 0x001840 */
        r->d[3] = d3;
        if ((d3 & (1u << ((uint16_t)d0 & 31u))) == 0u) /* 0x001844 btst.l d0,d3 */
            continue;                              /* 0x001846 beq 0x1820 */
        if ((d2 & (1u << 30)) != 0u)               /* 0x001848 btst.b #30,d2 */
            continue;                              /* 0x00184C bne 0x1820 */
        if ((d2 & (1u << 31)) != 0u) {             /* 0x00184E btst.b #31,d2 */
            uint16_t w = (uint16_t)(rd16(m, a3) - 1u); /* 0x001854 subq.w #1,d2 */

            d2 = (d2 & 0xFFFF0000u) | w;
            wr32(m, a3, d2);                       /* 0x001856 move.l d2,(a3) */
            r->d[2] = d2;
            if (w != 0u)                           /* 0x001858 tst.w d2 ; bne */
                continue;                          /* 0x00185A */
            uint32_t sw = (d2 >> 16) | (d2 << 16); /* 0x00185C swap d2 */
            sw = (sw & 0xFFFF0000u) | (uint16_t)(sw & 0x3FFFu); /* 0x00185E andi.w */
            wr16(m, a3, (uint16_t)sw);             /* 0x001862 move.w d2,(a3) */
            d2 = (sw >> 16) | (sw << 16);          /* 0x001864 swap d2 */
            r->d[2] = d2;
        }
        a4 = a5 - 0x7D50u;                         /* 0x001866 lea -0x7d50(a5),a4 */
        a4 += (uint32_t)(int32_t)(int16_t)(uint16_t)d1; /* 0x00186A lea (a4,d1.w),a4 */
        r->a[4] = a4;
        wr32(m, a5 - 0x7D08u, a4);                 /* 0x00186E */
        r->a[7] = rd32(m, a4);                     /* 0x001872 movea.l (a4),a7 */
        {
            uint32_t was29 = d2 & (1u << 29);      /* 0x001874 bclr.b #29,d2 */

            d2 &= ~(1u << 29);
            r->d[2] = d2;
            if (was29 != 0u) {
                wr32(m, a3, d2);                   /* 0x00187A move.l d2,(a3) */
                a4 = a5 - 0x7CC0u;                 /* 0x00187C lea -0x7cc0(a5),a4 */
                wr32(m, r->a[7],
                     rd32(m, a4 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1)); /* 0x001880 */
            }
        }
        r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x001884 movem.l (a7)+ */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->d[3] = rd32(m, r->a[7] + 12u);
        r->d[4] = rd32(m, r->a[7] + 16u);
        r->d[5] = rd32(m, r->a[7] + 20u);
        r->d[6] = rd32(m, r->a[7] + 24u);
        r->d[7] = rd32(m, r->a[7] + 28u);
        r->a[0] = rd32(m, r->a[7] + 32u);
        r->a[1] = rd32(m, r->a[7] + 36u);
        r->a[2] = rd32(m, r->a[7] + 40u);
        r->a[3] = rd32(m, r->a[7] + 44u);
        r->a[4] = rd32(m, r->a[7] + 48u);
        r->a[5] = rd32(m, r->a[7] + 52u);
        r->a[6] = rd32(m, r->a[7] + 56u);
        r->a[7] += 60u;                            /* 0x001888 is the rte */
        return 0;
    }
}
