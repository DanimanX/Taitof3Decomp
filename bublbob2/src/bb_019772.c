/* ROM 0x019772: if at least one player is active (A5-0x3280/-0x327F == 2),
 * all active players are idle (+0x3E == 0, +0x58 == 0) at their spawn points
 * (0x01A9C0[p*8]), and A5+0x1E4 >= 0x1E, start countdown (A5+0x49C = 0x78,
 * A5+0x49E = 0x5A, A5+0x202 = 0) and put active players into state 5 / mode 0
 * via 0x01BE54. */
#include "bb_auto.h"

int Bb_019772(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0;
    uint16_t d0, d1;
    uint32_t d7 = 0u;                           /* 0x019772 moveq #0,d7 */

    if (rd8(m, a5 - 0x3280u) == 2u) {           /* 0x019774 cmpi.b #2,-$3280(a5); 0x01977A bne */
        d7 = 1u;                                /* 0x01977C moveq #1,d7 */
        if (rd16(m, a5 - 0x367Au) != 0u)        /* 0x01977E cmpi.w #0,-$367a(a5); 0x019784 bne */
            goto done;
        if (rd16(m, a5 - 0x3660u) != 0u)        /* 0x019788 tst.w -$3660(a5); 0x01978C bne */
            goto done;
        d1 = rd16(m, a5 - 0x363Eu);             /* 0x019790 move.w -$363e(a5),d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        d0 = rd16(m, 0x0001A9C0u + (uint32_t)(int16_t)d1 * 8u); /* 0x019794 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (rd16(m, a5 - 0x36B2u) != d0)        /* 0x01979A cmp.w -$36b2(a5),d0; 0x01979E bne */
            goto done;
        d0 = rd16(m, 0x0001A9C4u + (uint32_t)(int16_t)d1 * 8u); /* 0x0197A2 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (rd16(m, a5 - 0x36AEu) != d0)        /* 0x0197A8 cmp.w -$36ae(a5),d0; 0x0197AC bne */
            goto done;
    }
    if (rd8(m, a5 - 0x327Fu) == 2u) {           /* 0x0197B0 cmpi.b #2,-$327f(a5); 0x0197B6 bne */
        d7 = 1u;                                /* 0x0197B8 moveq #1,d7 */
        if (rd16(m, a5 - 0x35FAu) != 0u)        /* 0x0197BA cmpi.w #0,-$35fa(a5); 0x0197C0 bne */
            goto done;
        if (rd16(m, a5 - 0x35E0u) != 0u)        /* 0x0197C4 tst.w -$35e0(a5); 0x0197C8 bne */
            goto done;
        d1 = rd16(m, a5 - 0x35BEu);             /* 0x0197CC move.w -$35be(a5),d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        d0 = rd16(m, 0x0001A9C0u + (uint32_t)(int16_t)d1 * 8u); /* 0x0197D0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (rd16(m, a5 - 0x3632u) != d0)        /* 0x0197D6 cmp.w -$3632(a5),d0; 0x0197DA bne */
            goto done;
        d0 = rd16(m, 0x0001A9C4u + (uint32_t)(int16_t)d1 * 8u); /* 0x0197DE */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (rd16(m, a5 - 0x362Eu) != d0)        /* 0x0197E4 cmp.w -$362e(a5),d0; 0x0197E8 bne */
            goto done;
    }
    if ((uint8_t)d7 == 0u)                      /* 0x0197EC tst.b d7; 0x0197EE beq */
        goto done;
    if ((int16_t)(rd16(m, a5 + 0x1E4u) - 0x1Eu) < 0) /* 0x0197F2 cmpi.w #$1e,$1e4(a5); 0x0197F8 bmi */
        goto done;

    wr16(m, a5 + 0x49Cu, 0x78u);               /* 0x0197FA move.w #$78,$49c(a5) */
    wr16(m, a5 + 0x49Eu, 0x5Au);               /* 0x019800 move.w #$5a,$49e(a5) */
    wr8(m, a5 + 0x202u, 0u);                    /* 0x019806 move.b #0,$202(a5) */

    if (rd8(m, a5 - 0x3280u) == 2u) {           /* 0x01980C cmpi.b #2,-$3280(a5); 0x019812 bne */
        a0 = a5 - 0x36B8u;                      /* 0x019814 lea -$36b8(a5),a0 */
        r->a[0] = a0;
        wr16(m, a0 + 0x58u, 5u);                /* 0x019818 move.w #5,$58(a0) */
        r->a[7] -= 6u;                          /* 0x01981E pea (a0); 0x019820 move.w #0,-(a7) */
        wr32(m, r->a[7] + 2u, a0);
        wr16(m, r->a[7], 0u);
        push_long(m, r, 0x0001982Au);           /* 0x019824 jsr $1be54.l */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                          /* 0x01982A adda.w #6,a7 */
    }
    if (rd8(m, a5 - 0x327Fu) == 2u) {           /* 0x01982E cmpi.b #2,-$327f(a5); 0x019834 bne */
        a0 = a5 - 0x3638u;                      /* 0x019836 lea -$3638(a5),a0 */
        r->a[0] = a0;
        wr16(m, a0 + 0x58u, 5u);                /* 0x01983A move.w #5,$58(a0) */
        r->a[7] -= 6u;                          /* 0x019840 pea (a0); 0x019842 move.w #0,-(a7) */
        wr32(m, r->a[7] + 2u, a0);
        wr16(m, r->a[7], 0u);
        push_long(m, r, 0x0001984Cu);           /* 0x019846 jsr $1be54.l */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                          /* 0x01984C adda.w #6,a7 */
    }

done:
    r->d[7] = d7;
    r->a[7] += 4u;                              /* 0x019850 rts */
    return 0;
}
