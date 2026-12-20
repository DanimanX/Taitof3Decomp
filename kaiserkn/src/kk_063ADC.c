/* ROM 0x063ADC: step sprite animation slot 10 via 0x05FB8A (D0=0x800A0045). */
#include "kk_auto.h"

/* ROM 0x05FB8A: advance and draw animated UI/HUD sprite slot indexed by D0[23:16]. */
static int sKk_05FB8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, a0, a1, a2;
    uint16_t d1w, d2w;
    int16_t w;
    int i;

    if (rd8(m, a5 + 0x67C2u) == 0x44u) {                           /* 0x05FB8A..0x05FB90 */
        /* 0x05FC46 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7] - 52u;                                            /* 0x05FB94 movem.l d0-d7/a0-a4,-(a7) */
    r->a[7] = sp;
    for (i = 0; i < 8; i++)
        wr32(m, sp + 4u * (uint32_t)i, r->d[i]);
    for (i = 0; i < 5; i++)
        wr32(m, sp + 32u + 4u * (uint32_t)i, r->a[i]);

    d2w = (uint16_t)(((r->d[0] >> 16) & 0xFFu) * 4u);              /* 0x05FB98..0x05FBA2 */
    a0 = rd32(m, 0x0005F884u + (uint32_t)(int32_t)(int16_t)d2w);   /* 0x05FBA4..0x05FBAA */
    r->a[0] = a0;
    wr8(m, a0 + 0x0Eu, (uint8_t)r->d[1]);                          /* 0x05FBAC */
    d1w = rd16(m, a0 + 4u);                                        /* 0x05FBB0 */
    a1 = rd32(m, a0);                                              /* 0x05FBB4 */
    r->a[1] = a1;

    if ((int16_t)d1w >= (int16_t)rd16(m, a1)) {                    /* 0x05FBB6..0x05FBBC */
        if ((int8_t)rd8(m, a0 + 0x0Eu) < 0 ||                      /* 0x05FBC0..0x05FBD2 */
            rd8(m, a0 + 0x0Fu) != rd8(m, a0 + 0x0Eu)) {
            uint32_t cur = rd32(m, a0 + 6u) + 2u;                  /* 0x05FBD6 */
            uint8_t step = (uint8_t)(rd8(m, a0 + 0x0Fu) + 1u);     /* 0x05FBDA */
            wr32(m, a0 + 6u, cur);
            wr8(m, a0 + 0x0Fu, step);
            a2 = cur;                                              /* 0x05FBDE */
            if ((int16_t)rd16(m, a2) < 0) {                        /* 0x05FBE2..0x05FBE4 */
                if ((int32_t)r->d[0] < 0) {                        /* 0x05FBE8..0x05FBEA */
                    wr32(m, a0 + 6u, cur - 2u);                    /* 0x05FBEE */
                    wr8(m, a0 + 0x0Fu, (uint8_t)(step - 1u));      /* 0x05FBF2 */
                } else {
                    /* 0x05FBFA (no capture reaches it yet, not counted) */
                    wr32(m, a0 + 6u, rd32(m, a0 + 0x0Au));
                    wr8(m, a0 + 0x0Fu, 0u);
                }
            }
            wr16(m, a0 + 4u, 0u);                                  /* 0x05FC0A */
        }
    }

    a2 = rd32(m, a0 + 6u);                                         /* 0x05FC10 */
    w = (int16_t)rd16(m, a2);
    if (w != 0) {                                                  /* 0x05FC14..0x05FC16 */
        r->d[0] = set_word(r->d[0], (uint16_t)w);                  /* 0x05FC1A */
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a1 + 2u) + rd16(m, a5 + 0x677Eu))); /* 0x05FC1C..0x05FC24 */
        r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a1 + 4u) + rd16(m, a5 + 0x6782u))); /* 0x05FC20..0x05FC28 */
        r->d[5] = set_word(r->d[5], rd16(m, a1 + 6u));             /* 0x05FC2C */
        push_long(m, r, r->a[0]);                                  /* 0x05FC30 */
        push_long(m, r, 0x0005FC3Au);                              /* 0x05FC34 jsr $3e3c.l */
        if (Kk_003E3C(m, r) < 0)
            return -1;
        a0 = rd32(m, r->a[7]);                                     /* 0x05FC3A */
        r->a[7] += 4u;
    }

    wr16(m, a0 + 4u, (uint16_t)(rd16(m, a0 + 4u) + 1u));           /* 0x05FC3E */

    sp = r->a[7];                                                  /* 0x05FC42 movem.l (a7)+ */
    for (i = 0; i < 8; i++)
        r->d[i] = rd32(m, sp + 4u * (uint32_t)i);
    for (i = 0; i < 5; i++)
        r->a[i] = rd32(m, sp + 32u + 4u * (uint32_t)i);
    r->a[7] = sp + 56u;                                            /* 0x05FC46 rts */
    return 0;
}

int Kk_063ADC(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x800A0045u;                                         /* 0x063ADC move.l #imm,d0 */
    push_long(m, r, 0x00063AE8u);                                  /* 0x063AE2 jsr $5fb8a.l */
    if (sKk_05FB8A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                 /* 0x063AE8 rts */
    return 0;
}
