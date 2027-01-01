/* ROM 0x04CF9C: format status lines for players 0..A5-0x68A via 005AB0/04D008/04D032 and draw via 12BFE4. */
#include "pb_auto.h"

int Pb_04CF9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d7w = (uint16_t)r->d[7];
    uint32_t a0;
    int rc;

    switch (r->pc) {                                /* mid-routine entries for 0x04CFCE (unreachable via Pb_005AB0 stack overlap) and 0x04CFF4 (after 0x12BFE4) */
    case 0x04CFCEu:
        goto L_04CFCE;
    case 0x04CFF4u:
        goto L_04CFF4;
    default:
        break;
    }

    d2w = rd16(m, a5 + 0x2F28u);                    /* 0x04CF9C move.w $2f28(a5), d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d7w = 0u;                                       /* 0x04CFA0 moveq #$0, d7 */
    r->d[7] = 0u;

    for (;;) {
        d3w = 0u;                                   /* 0x04CFA2 moveq #$0, d3 */
        r->d[3] = 0u;
        a0 = 0x001223B2u;                           /* 0x04CFA4 lea.l $1223b2.l, a0 */
        r->a[0] = a0;
        push_word(m, r, 0x0000u);                   /* 0x04CFAA clr.w -(a7) */
        push_long(m, r, 0x0040AF2Au);               /* 0x04CFAC move.l #$40af2a, -(a7) */
        push_long(m, r, rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d7w * 4))); /* 0x04CFB2 move.l (a0, d7.w * 4), -(a7) */
        push_long(m, r, 0x0004CFBCu);               /* 0x04CFB6 jsr $5ab0.l */
        if ((rc = Pb_005AB0(m, r)) < 0) return rc;
        r->a[7] += 10u;                             /* 0x04CFBC lea.l $a(a7), a7 */
        d3w = (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0]); /* 0x04CFC0 add.w d0, d3 */
        r->d[3] = set_word(r->d[3], d3w);

        if ((rd8(m, 0x0041F84Eu) & (uint8_t)(1u << (d7w & 7u))) != 0u) { /* 0x04CFC2..0x04CFC8 btst.b d7, $41f84e.l ; beq.b $4cfd0 */
            push_long(m, r, 0x0004CFCEu);           /* 0x04CFCA (no capture reaches it yet, not counted) bsr.w $4d032 */
            if ((rc = Pb_04D032(m, r)) < 0) return rc;
L_04CFCE:
            goto L_04CFD4;                          /* 0x04CFCE bra.b $4cfd4 */
        } else {
            push_long(m, r, 0x0004CFD4u);           /* 0x04CFD0 bsr.w $4d008 */
            (void)Pb_04D008(m, r);
            return 0;                               /* Pb_04D008 jumps to mid-instruction 0x00280E and never returns */
        }

L_04CFD4:
        d3w = (uint16_t)(0u - (uint16_t)r->d[3]);   /* 0x04CFD4 neg.w d3 */
        d3w = (uint16_t)(d3w + 0x0028u);            /* 0x04CFD6 addi.w #$28, d3 */
        d3w = (uint16_t)(d3w << 3);                 /* 0x04CFDA lsl.w #$3, d3 */
        d3w = (uint16_t)(d3w >> 1);                 /* 0x04CFDC lsr.w #$1, d3 */
        r->d[3] = set_word(r->d[3], d3w);

        {
            uint32_t sp = r->a[7] - 16u;            /* 0x04CFDE movem.l d0-d2/a0, -(a7) */
            r->a[7] = sp;
            wr32(m, sp + 0u, r->d[0]);
            wr32(m, sp + 4u, r->d[1]);
            wr32(m, sp + 8u, r->d[2]);
            wr32(m, sp + 12u, r->a[0]);
        }
        r->a[0] = a5 + 0x2F2Au;                     /* 0x04CFE2 lea.l $2f2a(a5), a0 */
        r->d[0] = set_word(r->d[0], d3w);           /* 0x04CFE6 move.w d3, d0 */
        r->d[1] = set_word(r->d[1], d2w);           /* 0x04CFE8 move.w d2, d1 */
        r->d[2] = set_word(r->d[2], 0x0126u);       /* 0x04CFEA move.w #$126, d2 */
        push_long(m, r, 0x0004CFF4u);               /* 0x04CFEE jsr $12bfe4.l */
        r->pc = 0x0012BFE4u;                        /* 0x12BFE4 holds data table (0420 0003 0006 0088...) */
        return 0;

L_04CFF4:
        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x04CFF4 movem.l (a7)+, d0-d2/a0 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->a[0] = rd32(m, r->a[7] + 12u);
        r->a[7] += 16u;

        d2w = (uint16_t)((uint16_t)r->d[2] + 0x0010u); /* 0x04CFF8 addi.w #$10, d2 */
        r->d[2] = set_word(r->d[2], d2w);
        r->a[1] += 1u;                              /* 0x04CFFC addq.w #$1, a1 */
        d7w = (uint16_t)(d7w + 1u);                 /* 0x04CFFE addq.w #$1, d7 */
        r->d[7] = set_word(r->d[7], d7w);
        if ((int16_t)d7w >= (int16_t)rd16(m, a5 - 0x068Au)) { /* 0x04D000..0x04D004 cmp.w -$68a(a5), d7 ; blt.b $4cfa2 */
            break;
        }
    }

    r->pc = rd32(m, r->a[7]);                       /* 0x04D006 rts */
    r->a[7] += 4u;
    return 0;
}
