/* ROM 0x041F82: emit up to 15 sub-slot sprite records from A4+0x90 (stride 0x10)
 * downward from A0 until A0 <= A5+0x6204, clearing sub-slot +0x02 when outside
 * the [-0x98..0x98] x [-0xB0..0xB0] screen box. */
#include "gl_auto.h"

int Gl_041F82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, a5 + 0x6204u);                /* 0x041F82 movea.l $6204(a5), a1 */
    uint32_t a3;
    uint16_t d0w, d1w, d2w, d3w;

    r->a[1] = a1;
    if ((int32_t)a0 <= (int32_t)a1) {                   /* 0x041F86 cmpa.l a1, a0 ; 0x041F88 ble.w $4200c */
        r->a[7] += 4u;                                  /* 0x04200C rts */
        return 0;
    }

    a3 = a4 + 0x90u;                                    /* 0x041F8C lea.l $90(a4), a3 */
    d0w = 0u;                                           /* 0x041F90 moveq #$0, d0 */
    r->d[0] = 0u;
    d1w = 0x0010u;                                      /* 0x041F92 move.w #$10, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d2w = 0x000Fu;                                      /* 0x041F96 move.w #$f, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = 0x000Eu;                                      /* 0x041F9A move.w #$e, d3 */
    r->d[3] = set_word(r->d[3], d3w);

    for (;;) {
        if (rd16(m, a3) != 0u) {                        /* 0x041F9E tst.w (a3) ; 0x041FA0 beq.b $42004 */
            uint32_t d4, d5;
            uint16_t d6w, d7w;

            a0 -= 8u;                                   /* 0x041FA2 subq.w #$8, a0 */
            wr16(m, a0, rd16(m, a4 + 0x70u));           /* 0x041FA4 move.w $70(a4), (a0) */
            if (d0w == 0x000Eu) {                       /* 0x041FA8 cmpi.w #$e, d0 ; 0x041FAC bne.b $41fb2 */
                wr16(m, a0, rd16(m, a4 + 0x72u));       /* 0x041FAE move.w $72(a4), (a0) */
            }
            d4 = rd32(m, a3 + 0x08u);                   /* 0x041FB2 movem.l $8(a3), d4-d5 */
            d5 = rd32(m, a3 + 0x0Cu);
            d4 -= rd32(m, a5 - 0x2968u);                /* 0x041FB8 sub.l -$2968(a5), d4 */
            d4 = (uint32_t)((int32_t)d4 >> 8);          /* 0x041FBC asr.l #$8, d4 */
            d5 = (uint32_t)((int32_t)d5 >> 8);          /* 0x041FBE asr.l #$8, d5 */
            d4 -= 8u;                                   /* 0x041FC0 subq.l #$8, d4 */
            d5 -= 8u;                                   /* 0x041FC2 subq.l #$8, d5 */
            d6w = (uint16_t)d4;                         /* 0x041FC4 move.w d4, d6 */
            d7w = (uint16_t)d5;                         /* 0x041FC6 move.w d5, d7 */
            r->d[7] = set_word(r->d[7], d7w);
            d4 = set_word(d4, d6w & 0x0FFFu);           /* 0x041FC8 andi.w #$fff, d4 */
            d5 = set_word(d5, d7w & 0x0FFFu);           /* 0x041FCC andi.w #$fff, d5 */
            r->d[4] = d4;
            r->d[5] = d5;

            d6w = (uint16_t)(d6w + 0x0098u);            /* 0x041FD0 addi.w #$98, d6 */
            r->d[6] = set_word(r->d[6], d6w);
            if (d6w > 0x0130u) {                        /* 0x041FD4 cmpi.w #$130, d6 ; 0x041FD8 bhi.b $41fe4 */
                wr16(m, a3 + 0x02u, 0u);                /* 0x041FE4 clr.w $2(a3) */
            } else {
                d7w = (uint16_t)(d7w + 0x00B0u);        /* 0x041FDA addi.w #$b0, d7 */
                r->d[7] = set_word(r->d[7], d7w);
                if (d7w > 0x0160u) {                    /* 0x041FDE cmpi.w #$160, d7 ; 0x041FE2 bls.b $41fe8 */
                    wr16(m, a3 + 0x02u, 0u);            /* 0x041FE4 clr.w $2(a3) */
                }
            }

            a0 -= 2u; wr16(m, a0, (uint16_t)d4);        /* 0x041FE8 move.w d4, -(a0) */
            a0 -= 2u; wr16(m, a0, (uint16_t)d5);        /* 0x041FEA move.w d5, -(a0) */
            a0 -= 4u; wr32(m, a0, 0u);                  /* 0x041FEC clr.l -(a0) */
            if (d0w == 0u || d0w == d3w) {              /* 0x041FEE..0x041FF4 */
                wr16(m, a0, rd16(m, a4 + 0x6Eu));       /* 0x041FFC move.w $6e(a4), (a0) */
            } else {
                wr16(m, a0, rd16(m, a4 + 0x6Cu));       /* 0x041FF6 move.w $6c(a4), (a0) */
            }
            if ((int32_t)a0 <= (int32_t)a1) {           /* 0x042000 cmpa.l a1, a0 ; 0x042002 ble.b $4200c */
                break;
            }
        }
        a3 += (int32_t)(int16_t)d1w;                    /* 0x042004 adda.w d1, a3 */
        d0w = (uint16_t)(d0w + 1u);                     /* 0x042006 addq.w #$1, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w >= (int16_t)d2w) {             /* 0x042008 cmp.w d2, d0 ; 0x04200A blt.b $41f9e */
            break;
        }
    }

    r->a[0] = a0;
    r->a[3] = a3;
    r->a[7] += 4u;                                      /* 0x04200C rts */
    return 0;
}
