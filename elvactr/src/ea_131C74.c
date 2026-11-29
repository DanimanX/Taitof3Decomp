/* ROM 0x131C74: scan the 160 pending-spawn records at A5-0x4F70 (=0x403090,
 * stride 0x20) and, for every active record whose 8-way channel counter at
 * A5+0x1CF0+idx*2 is non-zero, decrement that counter and push a 20-byte
 * command block onto that channel's downward-growing stack (slot pointer at
 * A5+0x1D00+idx*4), whose command id comes from the long table at 0x131CD6
 * indexed by the record's word0/word2 pair.
 *
 *   131C74  A0 = A5-$4F70 ; A1 = 0x131CD6 ; D0 = $20 (stride) ; D1 = $9F
 *   131C82  word0 = (A0) ; if zero -> next record
 *           D6 = word0*4 + word2            (brief ext 0x6400: D6.w*4)
 *           D7 = word6 & 7                  (channel index)
 *           if counter (A5+$1CF0+idx*2) == 0 -> next record
 *           decrement counter ; A2 = *(A5+$1D00+idx*4) ; D7 = that slot
 *           push 5 longs below A2 and store the new top back into (D7)
 *   131CCE  A0 += D0 ; dbra D1
 *
 * Only D0,D1,D6,D7,A0,A1,A2 change; no stack traffic beyond the return. */
#include "ea_auto.h"

int Ea_131C74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1 = r->d[1], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0, a1, a2 = r->a[2], idx;
    uint16_t w, t;

    a0 = a5 - 0x4F70u;                             /* 0x131C74 lea -$4f70(a5),a0 */
    a1 = 0x131CD6u;                                /* 0x131C78 lea $131cd6(pc),a1 */
    d0 = 0x20u;                                    /* 0x131C7C moveq #$20,d0 */
    d1 = (d1 & 0xFFFF0000u) | 0x009Fu;             /* 0x131C7E move.w #$9f,d1 */

    for (;;) {
        d6 = (d6 & 0xFFFF0000u) | (uint32_t)rd16(m, a0);   /* 0x131C82 move.w (a0),d6 */
        if ((d6 & 0xFFFFu) != 0u) {                        /* 0x131C84 beq.w 0x131CCE */
            t = (uint16_t)(d6 + d6);                       /* 0x131C88 add.w d6,d6 */
            t = (uint16_t)(t + t);                         /* 0x131C8A add.w d6,d6 */
            t = (uint16_t)(t + rd16(m, a0 + 2u));          /* 0x131C8C add.w $2(a0),d6 */
            d6 = (d6 & 0xFFFF0000u) | (uint32_t)t;

            d7 = (d7 & 0xFFFF0000u)
               | (uint32_t)(rd16(m, a0 + 6u) & 7u);        /* 0x131C90/94 &7 */

            a2 = a5 + 0x1CF0u + (d7 & 7u) * 2u;            /* 0x131C98/9C (a2,d7.w*2) */
            w = rd16(m, a2);                               /* 0x131CA0 tst.w (a2) */
            if (w != 0u) {                                 /* 0x131CA2 beq.b 0x131CCE */
                wr16(m, a2, (uint16_t)(w - 1u));           /* 0x131CA4 subq.w #1,(a2) */

                a2 = a5 + 0x1D00u + (d7 & 7u) * 4u;        /* 0x131CA6/AA (a2,d7.w*4) */
                d7 = a2;                                   /* 0x131CAE move.l a2,d7 */
                a2 = rd32(m, a2);                          /* 0x131CB0 movea.l (a2),a2 */

                a2 -= 2u; wr16(m, a2, 0u);                 /* 0x131CB2 clr.w -(a2) */
                a2 -= 2u; wr16(m, a2, 0u);                 /* 0x131CB4 clr.w -(a2) */
                a2 -= 2u; wr16(m, a2, 0x0106u);            /* 0x131CB6 move.w #$106,-(a2) */
                a2 -= 2u; wr16(m, a2, rd16(m, a0 + 0x0Cu));/* 0x131CBA move.w $c(a0),-(a2) */
                a2 -= 2u; wr16(m, a2, rd16(m, a0 + 0x08u));/* 0x131CBE move.w $8(a0),-(a2) */
                a2 -= 2u; wr16(m, a2, 0u);                 /* 0x131CC2 clr.w -(a2) */
                a2 -= 2u; wr16(m, a2, 0u);                 /* 0x131CC4 clr.w -(a2) */

                idx = (uint32_t)(int32_t)(int16_t)(d6 & 0xFFFFu); /* D6.w signed */
                a2 -= 4u;                                  /* 0x131CC6 move.l (a1,d6.w*4),-(a2) */
                wr32(m, a2, rd32(m, a1 + idx * 4u));

                wr32(m, d7, a2);                           /* 0x131CCA move.l a2,(d7) */
            }
        }

        a0 += d0;                                      /* 0x131CCE adda.l d0,a0 */
        d1 = (d1 & 0xFFFF0000u)
           | (uint32_t)(uint16_t)((d1 & 0xFFFFu) - 1u);/* 0x131CD0 dbra d1,0x131C82 */
        if ((d1 & 0xFFFFu) == 0xFFFFu)
            break;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] = sp + 4u;                                 /* 0x131CD4 rts pops the PC */
    return 0;
}
