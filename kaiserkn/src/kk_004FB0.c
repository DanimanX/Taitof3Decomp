/* ROM 0x004FB0: when A5+0x3161 bit 6 is clear and A5+0x13A4 == 1, load stage BGM/tempo words from 0x0040D8/0x0040F0 tables indexed by A5+0x45AC, store to A5+0x13AC/0x13AE, and dispatch BGM via 0x096D0A. */
#include "kk_auto.h"

/* ROM 0x096D0A: gate sound-command dispatch on A5+0x1398 bit 7 or A5+0x3156 bit 6, tailing into Kk_096D1A. */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 + 0x1398u) < 0 ||                        /* 0x096D0A..0x096D0E tst.b $1398(a5) ; bmi.b $96d1a */
        (rd8(m, a5 + 0x3156u) & 0x40u) != 0u) {                    /* 0x096D10..0x096D16 btst.b #$6,$3156(a5) ; bne.b $96d1a */
        return Kk_096D1A(m, r);
    }
    /* 0x096D18 (no capture reaches it yet, not counted) */
    r->a[7] += 4u;                                                 /* 0x096D18 rts */
    return 0;
}

int Kk_004FB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w;

    if ((rd8(m, a5 + 0x3161u) & 0x40u) != 0u) {                    /* 0x004FB0..0x004FB6 btst.b #$6,$3161(a5) ; bne.b $4fe2 */
        r->a[7] += 4u;                                             /* 0x004FE2 rts */
        return 0;
    }
    if (rd16(m, a5 + 0x13A4u) != 1u) {                             /* 0x004FB8..0x004FBE cmpi.w #$1,$13a4(a5) ; bne.b $4fe2 */
        /* 0x004FBE (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                             /* 0x004FE2 rts */
        return 0;
    }

    d0w = rd16(m, a5 + 0x45ACu);                                   /* 0x004FC0 move.w $45ac(a5),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d1w = rd16(m, 0x000040D8u + (uint32_t)(int32_t)(int16_t)d0w * 2u); /* 0x004FC4 move.w $f112(pc,d0.w*2),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a5 + 0x13ACu, d1w);                                    /* 0x004FCA move.w d1,$13ac(a5) */

    push_word(m, r, d1w);                                          /* 0x004FCE move.w d1,-(a7) */
    push_long(m, r, 0x00004FD6u);                                  /* 0x004FD0 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x004FD6 addq.l #$2,a7 */

    d1w = rd16(m, 0x000040F0u + (uint32_t)(int32_t)(int16_t)d0w * 2u); /* 0x004FD8 move.w $f116(pc,d0.w*2),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a5 + 0x13AEu, d1w);                                    /* 0x004FDE move.w d1,$13ae(a5) */

    r->a[7] += 4u;                                                 /* 0x004FE2 rts */
    return 0;
}
