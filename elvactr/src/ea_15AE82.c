/* ROM 0x15AE82: fire one shot of the object's 12-byte script at A4+0xDA. Build
 * the muzzle point from +0x46/+0x4A minus the A5+0x1BC4/+0x1BC6 scroll bias and
 * the script entry's +4/+6 offsets, then, while the A5+0x1CF2 counter is
 * non-zero, push up to two 18-byte render records (the +0x48 one for the muzzle
 * itself) onto the A5+0x1D04 pool. Advance the script with 0x15AF30 and finally
 * tail-jump through the object's step slot 0x003AA0 ($14(A4), which chains
 * through $18(A4)): for the captured objects that lands on 0x15B03E, whose
 * +0x56 > 0 path runs the on-screen gate and finishes in the shared object tail
 * 0x003AAC. A slot this file does not have reports -1.
 *
 *   15AE82  d0 = +0x46 - A5+0x1BC4 - 4 ; d1 = +0x4A - A5+0x1BC6 - 0x12
 *   15AE98  a0 = [+0xDA] ; d3 = [a0] ; d5 = [a0+4] ; d4 = [a0+6] ;
 *           d0 += d5 ; d1 += d4 ; a0 = [a0+8]
 *   15AEAE  if A5+0x1CF2 != 0: push the 9-word record, --A5+0x1CF2
 *   15AED0  d0 -= d5 ; d1 -= d4
 *   15AED4  if A5+0x1CF2 != 0: push the second record (word #4 = 0x48)
 *   15AEFC  bsr 0x15AF30 ; jmp 0x003AA0
 *
 * D0/D1/D3/D4/D5 and A0/A3 are the routine's own scratch; nothing is saved. */
#include "ea_auto.h"

int Ea_15AE82(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t a0, a3;
    uint16_t d0, d1, d3, d4, d5;

    /* 0x15AE82 move.w $46(a4),d0 ; 0x15AE86 sub.w $1bc4(a5),d0 ; 0x15AE8A subq.w #$4,d0 */
    d0 = (uint16_t)(rd16(m, a4 + 0x0046u) - rd16(m, a5 + 0x1BC4u) - 4u);
    /* 0x15AE8C move.w $4a(a4),d1 ; 0x15AE90 sub.w $1bc6(a5),d1 ; 0x15AE94 subi.w #$12,d1 */
    d1 = (uint16_t)(rd16(m, a4 + 0x004Au) - rd16(m, a5 + 0x1BC6u) - 0x12u);
    /* 0x15AE98 movea.l $da(a4),a0 */
    a0 = rd32(m, a4 + 0x00DAu);
    /* 0x15AE9C move.w (a0),d3 ; 0x15AE9E move.w $4(a0),d5 ; 0x15AEA2 move.w $6(a0),d4 */
    d3 = rd16(m, a0);
    d5 = rd16(m, a0 + 4u);
    d4 = rd16(m, a0 + 6u);
    /* 0x15AEA6 add.w d5,d0 ; 0x15AEA8 add.w d4,d1 */
    d0 = (uint16_t)(d0 + d5);
    d1 = (uint16_t)(d1 + d4);
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[3] = set_word(r->d[3], d3);
    r->d[4] = set_word(r->d[4], d4);
    r->d[5] = set_word(r->d[5], d5);
    /* 0x15AEAA movea.l $8(a0),a0 */
    a0 = rd32(m, a0 + 8u);
    r->a[0] = a0;

    /* 0x15AEAE tst.w $1cf2(a5) ; 0x15AEB2 beq.w $15aed0 */
    if (rd16(m, a5 + 0x1CF2u) != 0u) {
        /* 0x15AEB4 movea.l $1d04(a5),a3 ; nine predecrement words/long */
        a3 = rd32(m, a5 + 0x1D04u);
        a3 -= 2u; wr16(m, a3, 0u);                  /* 0x15AEB8 clr.w -(a3) */
        a3 -= 2u; wr16(m, a3, 0u);                  /* 0x15AEBA clr.w -(a3) */
        a3 -= 2u; wr16(m, a3, (uint16_t)r->d[2]);   /* 0x15AEBC move.w d2,-(a3) */
        a3 -= 2u; wr16(m, a3, d1);                  /* 0x15AEBE move.w d1,-(a3) */
        a3 -= 2u; wr16(m, a3, d0);                  /* 0x15AEC0 move.w d0,-(a3) */
        a3 -= 2u; wr16(m, a3, 0u);                  /* 0x15AEC2 clr.w -(a3) */
        a3 -= 2u; wr16(m, a3, d3);                  /* 0x15AEC4 move.w d3,-(a3) */
        a3 -= 4u; wr32(m, a3, a0);                  /* 0x15AEC6 move.l a0,-(a3) */
        wr16(m, a5 + 0x1CF2u,                      /* 0x15AEC8 subq.w #$1 */
             (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
        wr32(m, a5 + 0x1D04u, a3);                  /* 0x15AECC move.l a3,$1d04(a5) */
        r->a[3] = a3;
    }

    /* 0x15AED0 sub.w d5,d0 ; 0x15AED2 sub.w d4,d1 */
    d0 = (uint16_t)(d0 - d5);
    d1 = (uint16_t)(d1 - d4);
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    /* 0x15AED4 tst.w $1cf2(a5) ; 0x15AED8 beq.w $15aefc */
    if (rd16(m, a5 + 0x1CF2u) != 0u) {
        /* 0x15AEDA movea.l $1d04(a5),a3 */
        a3 = rd32(m, a5 + 0x1D04u);
        a3 -= 2u; wr16(m, a3, 0u);                  /* 0x15AEDE clr.w -(a3) */
        a3 -= 2u; wr16(m, a3, 0u);                  /* 0x15AEE0 clr.w -(a3) */
        a3 -= 2u; wr16(m, a3, 0x0048u);             /* 0x15AEE2 move.w #$48,-(a3) */
        a3 -= 2u; wr16(m, a3, d1);                  /* 0x15AEE6 move.w d1,-(a3) */
        a3 -= 2u; wr16(m, a3, d0);                  /* 0x15AEE8 move.w d0,-(a3) */
        a3 -= 2u; wr16(m, a3, 0u);                  /* 0x15AEEA move.w #$0,-(a3) */
        a3 -= 2u; wr16(m, a3, 0u);                  /* 0x15AEEE move.w #$0,-(a3) */
        a3 -= 4u; wr32(m, a3, a0);                  /* 0x15AEF2 move.l a0,-(a3) */
        wr16(m, a5 + 0x1CF2u,                      /* 0x15AEF4 subq.w #$1 */
             (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
        wr32(m, a5 + 0x1D04u, a3);                  /* 0x15AEF8 move.l a3,$1d04(a5) */
        r->a[3] = a3;
    }

    /* 0x15AEFC bsr.w $15af30 (it pops its own return address) */
    push_long(m, r, 0x15AF00u);
    Ea_15AF30(m, r);

    /* 0x15AF00 jmp $3aa0.l: a0 = $14(a4) ; jmp (a0), then follow the 0x3A9x
     * thunk hops and the task bodies they name until one returns. */
    r->a[0] = rd32(m, a4 + 0x0014u);
    for (;;) {
        switch (r->a[0]) {
        case 0x003A94u:                             /* a0 = $c(a4) ; jmp (a0) */
            r->a[0] = rd32(m, a4 + 0x000Cu);
            break;
        case 0x003A9Au:                             /* a0 = $10(a4) ; jmp (a0) */
            r->a[0] = rd32(m, a4 + 0x0010u);
            break;
        case 0x003AA0u:                             /* a0 = $14(a4) ; jmp (a0) */
            r->a[0] = rd32(m, a4 + 0x0014u);
            break;
        case 0x003AA6u:                             /* a0 = $18(a4) ; jmp (a0) */
            r->a[0] = rd32(m, a4 + 0x0018u);
            break;
        case 0x0014F97Cu:                           /* 0x14F97C: step the children */
            push_long(m, r, 0x14F982u);             /* 0x14F97C jsr $14fa0c.l */
            if (Ea_14FA0C(m, r) < 0)
                return -1;
            /* 0x14F982 jmp $3aa6.l */
            r->a[0] = rd32(m, a4 + 0x0018u);
            break;
        case 0x0015B03Eu:                           /* 0x15B03E task body */
            push_long(m, r, 0x15AF00u);
            if (Ea_15B03E(m, r) < 0)
                return -1;
            goto done;
        case 0x0003AACu:                            /* 0x003AAC task tail */
            push_long(m, r, 0x15AF00u);
            if (Ea_003AAC(m, r) < 0)
                return -1;
            goto done;
        case 0x0003B96u:                            /* 0x003B96: retire */
            push_long(m, r, 0x15AF00u);
            if (Ea_003B96(m, r) < 0)
                return -1;
            goto done;
        default:
            return -1;
        }
    }

done:
    r->a[7] = sp + 4u;                              /* the caller's rts */
    return 0;
}
