/* ROM 0x0B06AE: Check playfield overflow/danger threshold and update warning shake flags (includes unreachable dead test at 0x0B071C). */
#include "pb_auto.h"

int Pb_0B06AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_pc = r->pc;
    uint32_t a0 = r->a[0];

    if (entry_pc == 0x000B071Cu) {
        goto L_0B071C;
    }

    push_long(m, r, r->d[0]);                       /* 0x0B06AE movem.l d0, -(a7) */

    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0B06B2..0x0B06BA cmpi.w #$2, $41f76e.l ; bne.w $b0722 */
        uint16_t d0, lim;
        if ((rd8(m, 0x0041F841u) & 0x20u) != 0u) {  /* 0x0B06BE..0x0B06C6 btst.b #$5, $41f841.l ; bne.w $b0710 */
            wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x20u)); /* 0x0B0710 bset.b #$5, $41f83b.l */
            goto exit_pop;                          /* 0x0B0718 bra.w $b073e */
        }
        d0 = (uint16_t)((uint16_t)rd8(m, 0x0041F829u) - 7u); /* 0x0B06CA..0x0B06D2 moveq #$0,d0 ; move.b $41f829.l,d0 ; subi.w #$7,d0 */
        r->d[0] = d0;
        lim = rd16(m, 0x0041F7E0u);                 /* 0x0B06D6 cmp.w $41f7e0.l, d0 */
        if (d0 > lim) {                             /* 0x0B06DC..0x0B06DE beq.b $b0722 ; bcs.b $b0722 */
            uint16_t d2;
            push_long(m, r, 0x000B06E4u);           /* 0x0B06E0 bsr.w $b08c4 */
            if (Pb_0B08C4(m, r) < 0) {
                return -1;
            }
            d2 = (uint16_t)(r->d[2] & 0xFFFFu);
            wr16(m, 0x0041F7DCu, d2);               /* 0x0B06E4 move.w d2, $41f7dc.l */
            if (d2 == 0u) {                         /* 0x0B06EA..0x0B06EC tst.w d2 ; bne.b $b0722 */
                wr8(m, 0x0041F85Du, 0u);            /* 0x0B06EE clr.b $41f85d.l */
                wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) | 0x20u)); /* 0x0B06F4 bset.b #$5, $41f841.l */
                wr16(m, 0x0041F774u, 0u);           /* 0x0B06FC clr.w $41f774.l */
                wr16(m, 0x0041F7DAu, 0u);           /* 0x0B0702 clr.w $41f7da.l */
                wr16(m, 0x0041F76Cu, 8u);           /* 0x0B0708 move.w #$8, $41f76c.l */
                wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x20u)); /* 0x0B0710 bset.b #$5, $41f83b.l */
                goto exit_pop;                      /* 0x0B0718 bra.w $b073e */
            }
        }
    }
    goto L_0B0722;

L_0B071C:
    /* Unreachable from normal entry (follows 0x0B0718 bra.w $b073e); covered via mid-routine injection. */
    if ((uint16_t)r->d[1] == 0u) {                  /* 0x0B071C..0x0B071E tst.w d1 ; beq.w $b073e */
        goto exit_pop;
    }

L_0B0722:
    wr16(m, a0 + 0x1Au, 0u);                        /* 0x0B0722 clr.w $1a(a0) */
    if ((rd8(m, 0x0041F841u) & 0x40u) != 0u) {      /* 0x0B0726..0x0B072E btst.b #$6, $41f841.l ; bne.w $b0764 */
        uint8_t b;
        wr16(m, a0 + 0x1Au, 1u);                    /* 0x0B0764 move.w #$1, $1a(a0) */
        b = rd8(m, 0x0041F84Cu) & 1u;               /* 0x0B076A..0x0B0770 move.b $41f84c.l, d0 ; andi.b #$1, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b == 1u) {                              /* 0x0B0774..0x0B0778 cmpi.b #$1, d0 ; bne.b $b073e */
            wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) ^ 0x04u)); /* 0x0B077A bchg.b #$2, $41f838.l */
        }
    } else if ((rd8(m, 0x0041F841u) & 0x80u) != 0u) { /* 0x0B0732..0x0B073A btst.b #$7, $41f841.l ; bne.w $b0744 */
        uint8_t b;
        wr16(m, a0 + 0x1Au, 1u);                    /* 0x0B0744 move.w #$1, $1a(a0) */
        b = rd8(m, 0x0041F84Cu) & 3u;               /* 0x0B074A..0x0B0750 move.b $41f84c.l, d0 ; andi.b #$3, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b == 3u) {                              /* 0x0B0754..0x0B0758 cmpi.b #$3, d0 ; bne.b $b073e */
            wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) ^ 0x04u)); /* 0x0B075A bchg.b #$2, $41f838.l */
        }                                           /* 0x0B0762 bra.b $b073e */
    }

exit_pop:
    r->d[0] = rd32(m, r->a[7]);                     /* 0x0B073E movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if (entry_pc == 0x000B071Cu) {
        r->pc = rd32(m, r->a[7]);
    }
    r->a[7] += 4u;                                  /* 0x0B0742 rts */
    return 0;
}
