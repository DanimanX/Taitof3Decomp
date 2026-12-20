/* ROM 0x037F58: AI reaction branch: roll 0x02AE04, inspect projectile distance/flags, and either return to 0x037B98 or invoke a yielding action (0x02A902/0x02A96A/0x02A8A2/0x02A9E0). */
#include "kk_auto.h"

static int call(const f3mem_t *m, f3regs_t *r, uint32_t next,
                int (*routine)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, next);
    return routine(m, r);
}

static int yield_02A8A2(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    push_long(m, r, ret_pc);
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_037F58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc != 0x00037F58u) {
        return -1;
    }

    if (call(m, r, 0x00037F5Eu, Kk_02AE04) < 0) {                  /* 0x037F58 jsr $2ae04.l */
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x037F5E beq.w $37b98 */
        r->pc = 0x00037B98u;
        return 0;
    }

    /* 0x037F62..0x038024 (no capture reaches it yet, not counted) */
    r->a[7] = rd32(m, a2 + 0x120u);                                /* 0x037F62 movea.l $120(a2), a7 */
    if ((int32_t)r->d[7] < 0) {                                    /* 0x037F66 tst.l d7 ; bmi.w $37fd6 */
        if (call(m, r, 0x00037FDCu, Kk_001FFA) < 0) {              /* 0x037FD6 jsr $1ffa.w */
            return -1;
        }
        if ((int16_t)r->d[0] < 0) {                                /* 0x037FDA bmi.b $38000 */
            if ((int32_t)r->d[7] >= 0) {                           /* 0x038000 tst.l d7 ; bpl.w $37b98 */
                r->pc = 0x00037B98u;
                return 0;
            }
            if ((uint16_t)r->d[2] > 0x0050u ||                     /* 0x038006..0x03800A cmpi.w #$50, d2 ; bls.b $38014 */
                (uint16_t)r->d[3] > 0x0030u) {                     /* 0x038014..0x038018 cmpi.w #$30, d3 ; bhi.b $3800c */
                return yield_02A8A2(m, r, 0x00038012u);            /* 0x03800C jsr $2a8a2.l */
            }
            r->d[0] = set_word(r->d[0], 0x0023u);                  /* 0x03801A move.w #$23, d0 */
            push_long(m, r, 0x00038024u);                          /* 0x03801E jsr $2a9e0.l */
            return -1;                                             /* 0x02A9E0 not in kk_auto.h */
        }
        if ((int16_t)rd16(m, a2 + 0x08u) < 0x52) {                 /* 0x037FDC..0x037FE2 cmpi.w #$52, $8(a2) ; bge.b $37ff2 */
            if ((int32_t)r->d[7] >= 0) {                           /* 0x037FE4 tst.l d7 ; bpl.w $37b98 */
                r->pc = 0x00037B98u;
                return 0;
            }
            return yield_02A8A2(m, r, 0x00037FF0u);                /* 0x037FEA jsr $2a8a2.l */
        }
        r->d[0] = set_word(r->d[0], 0x002Cu);                      /* 0x037FF2 move.w #$2c, d0 */
        push_long(m, r, 0x00037FFCu);                              /* 0x037FF6 jsr $2a9e0.l */
        return -1;                                                 /* 0x02A9E0 not in kk_auto.h */
    }

    if ((int16_t)r->d[2] < 0 || (uint16_t)r->d[2] > 0x0070u) {     /* 0x037F6C..0x037F76 */
        r->pc = 0x00037B98u;
        return 0;
    }
    if (call(m, r, 0x00037F80u, Kk_02ACB4) < 0) {                  /* 0x037F7A jsr $2acb4.l */
        return -1;
    }
    if ((int16_t)r->d[0] <= 0x00A0 && (int16_t)r->d[0] >= 0) {     /* 0x037F80..0x037F88 */
        r->pc = 0x00037B98u;
        return 0;
    }
    if ((int32_t)r->d[6] < 0) {                                    /* 0x037F8C tst.l d6 ; bmi.b $37fc0 */
        if (call(m, r, 0x00037FC4u, Kk_001FFA) < 0) {              /* 0x037FC0 jsr $1ffa.w */
            return -1;
        }
        if ((int16_t)r->d[0] >= 0) {                               /* 0x037FC4 bpl.w $37b98 */
            r->pc = 0x00037B98u;
            return 0;
        }
        r->d[0] = set_word(r->d[0], 0x0038u);                      /* 0x037FC8 move.w #$38, d0 */
        push_long(m, r, 0x00037FD2u);                              /* 0x037FCC jsr $2a96a.l */
        r->pc = 0x02A96Au;
        return Kk_02A96A(m, r);
    }

    if ((r->d[6] & (1u << 26)) != 0u ||                            /* 0x037F90..0x037F94 btst #$1a, d6 ; bne.w $37b98 */
        (uint16_t)r->d[2] > 0x0040u) {                             /* 0x037F98..0x037F9C cmpi.w #$40, d2 ; bhi.w $37b98 */
        r->pc = 0x00037B98u;
        return 0;
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              ((rd8(m, a2 + 0x0Cu) & 1u) ? 0xF7u : 0xFBu);         /* 0x037FA0..0x037FAC */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x037FB0 swap d0 */
    r->d[0] = set_word(r->d[0], 0x0018u);                          /* 0x037FB2 move.w #$18, d0 */
    push_long(m, r, 0x00037FBCu);                                  /* 0x037FB6 jsr $2a902.l */
    r->pc = 0x02A902u;
    return Kk_02A902(m, r);
}
