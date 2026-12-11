/* ROM 0x04181A: steer object A4 toward player via 0x03A9AE, smooth velocity with sin/cos, update effects and sprites. */
#include "gl_auto.h"

/* 0x009E4E: word table at 0x9EF6 indexed by the byte in D0, sign-extended */
static int h_9E4E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x9EF6u + (uint32_t)((r->d[0] & 0xFFu) * 2u));
    r->a[7] += 4u;                                      /* 0x009E5C rts */
    return 0;
}

/* 0x009E5E: word table at 0x9F76 indexed by the byte in D0, sign-extended */
static int h_9E5E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x9F76u + (uint32_t)((r->d[0] & 0xFFu) * 2u));
    r->a[7] += 4u;                                      /* 0x009E6C rts */
    return 0;
}

int Gl_04181A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t d4b;
    int32_t target, vel;

    r->d[1] = set_word(r->d[1], 0x0080u);               /* 0x04181A move.w #$80, d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x68u); /* 0x04181E move.b $68(a4), d2 */
    push_long(m, r, 0x00041828u);                       /* 0x041822 jsr $3a9ae.l */
    if (Gl_03A9AE(m, r) < 0)
        return -1;

    d4b = rd8(m, a4 + 0x38u);                           /* 0x041828 move.b $38(a4), d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d4b;            /* 0x04182C move.b d4, d0 */
    push_long(m, r, 0x00041834u);                       /* 0x04182E jsr $9e5e.l */
    h_9E5E(m, r);
    target = ((int32_t)r->d[0] >> 6);                   /* 0x041834 asr.l #$6, d0 */
    target = ((int32_t)(int16_t)target * (int32_t)(int16_t)rd16(m, a4 + 0x80u)) >> 4; /* 0x041836..0x04183A */
    vel = (int32_t)rd32(m, a4 + 0x18u);                 /* 0x04183C sub.l $18(a4), d0 */
    r->d[0] = (uint32_t)((target - vel) >> 4);          /* 0x041840 asr.l #$4, d0 */
    wr32(m, a4 + 0x18u, (uint32_t)(vel + (int32_t)r->d[0])); /* 0x041842 add.l d0, $18(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d4b;            /* 0x041846 move.b d4, d0 */
    push_long(m, r, 0x0004184Eu);                       /* 0x041848 jsr $9e4e.l */
    h_9E4E(m, r);
    target = ((int32_t)r->d[0] >> 6);                   /* 0x04184E asr.l #$6, d0 */
    target = ((int32_t)(int16_t)target * (int32_t)(int16_t)rd16(m, a4 + 0x80u)) >> 4; /* 0x041850..0x041854 */
    vel = (int32_t)rd32(m, a4 + 0x1Cu);                 /* 0x041856 sub.l $1c(a4), d0 */
    r->d[0] = (uint32_t)((target - vel) >> 4);          /* 0x04185A asr.l #$4, d0 */
    wr32(m, a4 + 0x1Cu, (uint32_t)(vel + (int32_t)r->d[0])); /* 0x04185C add.l d0, $1c(a4) */

    r->d[0] = rd32(m, a4 + 0x18u);                      /* 0x041860 move.l $18(a4), d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x041864 add.l d0, $8(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);                      /* 0x041868 move.l $1c(a4), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]); /* 0x04186C add.l d0, $c(a4) */

    push_long(m, r, 0x00041874u);                       /* 0x041870 jsr $41878(pc) */
    if (Gl_041878(m, r) < 0)
        return -1;
    return Gl_04192C(m, r);                             /* 0x041874 bra.w $4192c */
}
