/* ROM 0x00D064: tail of 0x00CFE6 after its Line-A 0xA01F palette DMA (mid-body
 * entry, no caller of its own): fill the four 10-byte slots at A5+0x106 with
 * the record pointers at A0 (a null pointer zeroes the rest of the array and
 * ends the walk), hand the following text block list to 0x01B4A0 and pop the
 * saved d0-d7/a0-a4/a6 frame of 0x00CFE6.
 * Fixed (r6 stack check): the record pointer and the slot cursor stay in A1/A2
 * as in the ROM (0x00D070 movea.l (a0)+,a1 / 0x00D068 lea $106(a5),a2) instead
 * of C locals, so 0x01B4A0/0x01B434's movem frames save the ROM's values. */
#include "bb_auto.h"

int Bb_00D064(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0], a1, a2;
    uint16_t d7, d0;
    int i;

    r->a[7] += 0x10u;                                  /* 0x00D064 adda.w #$10,a7 */
    a2 = a5 + 0x106u;                                  /* 0x00D068 lea $106(a5),a2 */
    r->a[2] = a2;
    d7 = 3u;                                           /* 0x00D06C move.w #$3,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    for (;;) {
        a1 = rd32(m, a0);                              /* 0x00D070 movea.l (a0)+,a1 */
        a0 += 4u;
        r->a[1] = a1;
        if (a1 == 0u) {                                /* 0x00D072 cmpa.l #0,a1 ; 0x00D078 beq */
            for (;;) {
                wr32(m, a2, 0u);                       /* 0x00D09C move.l #$0,(a2) */
                a2 += 0x0Au;                           /* 0x00D0A2 adda.w #$a,a2 */
                r->a[2] = a2;
                d7 = (uint16_t)(d7 - 1u);              /* 0x00D0A6 dbra d7,$d09c */
                r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
                if (d7 == 0xFFFFu)
                    break;
            }
            break;
        }
        wr32(m, a2, a1);                               /* 0x00D07A move.l a1,(a2) */
        d0 = rd16(m, a1);                              /* 0x00D07C move.w (a1),$6(a2) */
        wr16(m, a2 + 0x06u, d0);
        wr16(m, a2 + 0x04u, rd16(m, a2 + 0x06u));      /* 0x00D080 */
        wr16(m, a2 + 0x04u, 0u);                       /* 0x00D086 */
        wr16(m, a2 + 0x08u, 0xFFFFu);                  /* 0x00D08C */
        a2 += 0x0Au;                                   /* 0x00D092 adda.w #$a,a2 */
        r->a[2] = a2;
        d7 = (uint16_t)(d7 - 1u);                      /* 0x00D096 dbra d7,$d070 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        if (d7 == 0xFFFFu)
            break;                                     /* 0x00D09A bra.b $d0aa */
    }

    r->a[0] = a0;                                      /* a0 walks the record list */
    push_long(m, r, a0);                               /* 0x00D0AA pea.l (a0) */
    push_long(m, r, 0x0000D0B2u);                      /* 0x00D0AC jsr $1b4a0 */
    if (Bb_01B4A0(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x00D0B2 adda.w #$4,a7 */

    /* 0x00D0B6 movem.l (a7)+,d0-d7/a0-a4/a6: the caller's 0x00CFE6 save area */
    for (i = 0; i < 8; i++)
        r->d[i] = rd32(m, r->a[7] + 4u * (uint32_t)i);
    for (i = 0; i < 5; i++)
        r->a[i] = rd32(m, r->a[7] + 0x20u + 4u * (uint32_t)i);
    r->a[6] = rd32(m, r->a[7] + 0x34u);
    r->a[7] += 0x38u;
    r->a[7] += 4u;                                     /* 0x00D0BA rts (entry SP + $48) */
    return 0;
}
