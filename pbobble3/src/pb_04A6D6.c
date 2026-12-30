/* ROM 0x04A6D6: iterate over 14-byte descriptor list at 8(A6) terminated by zero long, offsetting (X,Y) by (C(A6), E(A6)) and calling legacy sprite helper 0x002AE0. */
#include "pb_auto.h"

/* partial 0x002ACA (entry 0x002AE0): mid-instruction entry into Pb_002ACA; OR 0x48 into D3.b, combine (A1)+/D0 into *(A0), advance A0 by 8, increment A5-0x2362. */
static int sub_002AE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d0 = r->d[0];
    uint16_t d1w;

    r->d[3] = (r->d[3] & 0xFFFFFF00u) | ((r->d[3] & 0xFFu) | 0x48u); /* 0x002AE0 ori.b #$48, d3 */
    d1w = rd16(m, a1);                              /* 0x002AE4 move.w (a1)+, d1 */
    a1 += 2u;
    d1w &= 0x0300u;                                 /* 0x002AE6 andi.w #$300, d1 */
    d1w ^= (uint16_t)d0;                            /* 0x002AEA eor.w d0, d1 */
    d0 = (d0 >> 16) | (d0 << 16);                   /* 0x002AEC swap d0 */
    d1w = (uint16_t)((d1w & 0xFF00u) | (uint8_t)d0); /* 0x002AEE move.b d0, d1 */
    wr16(m, a0, d1w);                               /* 0x002AF0 move.w d1, (a0) */
    a0 += 8u;                                       /* 0x002AF2 addq.w #$8, a0 */
    wr16(m, a5 - 0x2362u, (uint16_t)(rd16(m, a5 - 0x2362u) + 1u)); /* 0x002AF4 addq.w #$1, -$2362(a5) */

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                  /* 0x002AF8 rts */
    return 0;
}

int Pb_04A6D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6;
    uint32_t save_sp;
    uint32_t a0;
    uint16_t d3w;
    uint16_t d4w;

    push_long(m, r, r->a[6]);                       /* 0x04A6D6 link.w a6, #$0 */
    a6 = r->a[7];
    save_sp = a6 - 24u;
    r->a[7] = save_sp;                              /* 0x04A6DA movem.l d0-d4/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);

    a0 = rd32(m, a6 + 8u);                          /* 0x04A6DE movea.l $8(a6), a0 */
    d3w = rd16(m, a6 + 0xCu);                       /* 0x04A6E2 move.w $c(a6), d3 */
    d4w = rd16(m, a6 + 0xEu);                       /* 0x04A6E6 move.w $e(a6), d4 */

    for (;;) {
        uint32_t d0 = rd32(m, a0);                  /* 0x04A6EA move.l (a0), d0 */
        uint16_t d1w;
        uint16_t d2w;
        int rc;

        if (d0 == 0u) {                             /* 0x04A6EC beq.w $4a71e */
            break;
        }
        d1w = (uint16_t)(rd16(m, a0 + 4u) + d3w);   /* 0x04A6F0..0x04A6F8 move.w $4(a0), d1 ; add.w d3, d1 */
        d2w = (uint16_t)(rd16(m, a0 + 6u) + d4w);   /* 0x04A6F4..0x04A6FA move.w $6(a0), d2 ; add.w d4, d2 */

        r->d[0] = d0;
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->d[4] = set_word(r->d[4], d4w);
        r->a[0] = a0;

        push_word(m, r, rd16(m, a0 + 0xAu));        /* 0x04A6FC move.w $a(a0), -(a7) */
        push_word(m, r, rd16(m, a0 + 0xCu));        /* 0x04A700 move.w $c(a0), -(a7) */
        push_word(m, r, d2w);                       /* 0x04A704 move.w d2, -(a7) */
        push_word(m, r, d1w);                       /* 0x04A706 move.w d1, -(a7) */
        push_word(m, r, rd16(m, a0 + 8u));         /* 0x04A708 move.w $8(a0), -(a7) */
        push_long(m, r, d0);                        /* 0x04A70C move.l d0, -(a7) */
        push_long(m, r, 0x0004A714u);               /* 0x04A70E jsr $2ae0.l */
        rc = sub_002AE0(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 14u;                             /* 0x04A714 lea.l $e(a7), a7 */
        a0 = r->a[0] + 0x0Eu;                       /* 0x04A718 lea.l $e(a0), a0 */
        d3w = (uint16_t)r->d[3];
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04A71E movem.l (a7)+, d0-d4/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[6] = rd32(m, a6);                          /* 0x04A722 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04A724 rts */
    return 0;
}
