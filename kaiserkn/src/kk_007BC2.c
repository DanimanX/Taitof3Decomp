/* ROM 0x007BC2: play random fighter voice/SFX from 0x007BFE table (indexed by *(*(A2+0x6C)+0x56)*2 + RNG&1) if bit 3 of A2+3 is set. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at A5-0x1E40 and return new value in D0.w. */
static void sKk_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5), d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630, d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553, d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #$2, d0 */
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0, -$1e40(a5) */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

/* ROM 0x096D0A: gate sound-command dispatch on A5+0x1398 / A5+0x3156 bit 6, tail-calling Kk_096D1A. */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 + 0x1398u) < 0 ||                        /* 0x096D0A..0x096D0E tst.b $1398(a5) ; bmi.b $96d1a */
        (rd8(m, a5 + 0x3156u) & 0x40u) != 0u) {                    /* 0x096D10..0x096D16 btst.b #$6, $3156(a5) ; bne.b $96d1a */
        return Kk_096D1A(m, r);                                    /* 0x096D1A */
    }
    /* 0x096D18 (not run in this copy, not counted here: validated in another file) */
    r->a[7] += 4u;                                                 /* 0x096D18 rts */
    return 0;
}

int Kk_007BC2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t ptr;
    uint16_t d1w, d0w;
    int rc;

    if ((rd8(m, a2 + 3u) & 0x08u) == 0u) {                         /* 0x007BC2..0x007BC8 btst.b #$3, $3(a2) ; beq.b $7bfc */
        r->a[7] += 4u;                                             /* 0x007BFC rts */
        return 0;
    }

    ptr = rd32(m, a2 + 0x6Cu);                                     /* 0x007BCA move.w ([$6c, a2], $56), d1 */
    d1w = rd16(m, ptr + 0x56u);
    d1w = (uint16_t)(d1w + d1w);                                   /* 0x007BD2 add.w d1, d1 */
    r->d[1] = set_word(r->d[1], d1w);

    push_long(m, r, 0x00007BD8u);                                  /* 0x007BD4 jsr $1ffa.w */
    sKk_001FFA(m, r);

    d0w = (uint16_t)(r->d[0] & 0x0001u);                           /* 0x007BD8 andi.w #$1, d0 */
    d1w = (uint16_t)(d1w + d0w);                                   /* 0x007BDC add.w d0, d1 */
    d0w = (uint16_t)rd8(m, 0x00007BFEu + (int32_t)(int16_t)d1w);   /* 0x007BDE..0x007BE2 move.b $7bfe(pc, d1.w), d0 ; andi.w #$ff, d0 */
    if (rd16(m, a2 + 0x14u) == 0x0006u) {                          /* 0x007BE6..0x007BEC cmpi.w #$6, $14(a2) ; bne.b $7bf2 */
        d0w = (uint16_t)(d0w + 0x00F0u);                           /* 0x007BEE addi.w #$f0, d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    push_word(m, r, d0w);                                          /* 0x007BF2 move.w d0, -(a7) */
    push_long(m, r, 0x00007BFAu);                                  /* 0x007BF4 jsr $96d0a.l */
    rc = sKk_096D0A(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 2u;                                                 /* 0x007BFA addq.l #$2, a7 */
    r->a[7] += 4u;                                                 /* 0x007BFC rts */
    return 0;
}
