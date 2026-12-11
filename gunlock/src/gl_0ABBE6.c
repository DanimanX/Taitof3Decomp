/* ROM 0x0ABBE6: fade/zoom sequence task loop yielding 63 frames via Gl_0014F2. */
#include "gl_auto.h"

/* 0x002922 (no capture reaches it yet, not counted) */
static void sub_002922(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d1w;
    push_word(m, r, (uint16_t)r->d[7]);             /* 0x002922 move.w d7, -(a7) */
    r->d[7] &= 0xFFFF0000u;                          /* 0x002924 clr.w d7 */
    d1w = (uint16_t)(r->d[1] - 1u);                  /* 0x002926 subq.w #1, d1 */
    d0w = (uint16_t)(r->d[0] - 1u);                  /* 0x002928 subq.w #1, d0 */
    r->a[0] += 2u;                                   /* 0x00292A addq.l #2, a0 */
    do {
        uint32_t save_a0 = r->a[0];                  /* 0x00292C */
        uint16_t save_d1 = d1w;                      /* 0x00292E */
        do {
            r->a[0] -= 2u;                           /* 0x002930 */
            wr16(m, r->a[0], 0u);
            d1w = (uint16_t)(d1w - 1u);              /* 0x002932 */
        } while (d1w != 0xFFFFu);
        d1w = save_d1;                               /* 0x002936 */
        r->a[0] = save_a0 + 0x80u;                   /* 0x002938..0x00293A */
        d0w = (uint16_t)(d0w - 1u);                  /* 0x00293E */
    } while (d0w != 0xFFFFu);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));   /* 0x002942 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                   /* 0x002944 rts */
}

/* 0x0ABD4C (no capture reaches it yet, not counted) */
static void sub_0ABD4C(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0061C00Au;                           /* 0x0ABD4C */
    r->d[0] = 0x1Cu;                                 /* 0x0ABD52 */
    r->d[1] = 0x04u;                                 /* 0x0ABD54 */
    push_long(m, r, 0x000ABD5Cu);                    /* 0x0ABD56 jsr $2922.l */
    sub_002922(m, r);
    r->a[7] += 4u;                                   /* 0x0ABD5C rts */
}

/* 0x0AC00C (no capture reaches it yet, not counted) */
static int sub_0AC00C(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t d0;
        uint32_t d1;
        uint32_t ret;
    } entries[] = {
        { 0x2304u, 0x1Eu, 0x000AC01Eu },
        { 0x2384u, 0x1Eu, 0x000AC030u },
        { 0x2404u, 0x1Eu, 0x000AC042u },
        { 0x2484u, 0x1Eu, 0x000AC054u },
        { 0x0404u, 0x0Eu, 0x000AC066u },
    };
    for (unsigned i = 0; i < 5u; ++i) {
        r->d[0] = set_word(r->d[0], entries[i].d0);
        r->d[1] = entries[i].d1;
        r->a[0] = 0x000AC068u;
        push_long(m, r, entries[i].ret);
        if (Gl_002C50(m, r) < 0)
            return -1;
    }
    r->a[7] += 4u;
    return 0;
}

int Gl_0ABBE6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w = 0x3Eu;
    r->d[7] = 0x3Eu;                                 /* 0x0ABBE6 moveq #$3e, d7 */
    for (;;) {
        push_word(m, r, 1u);                         /* 0x0ABBE8 move.w #$1, -(a7) */
        push_long(m, r, 0x000ABBF2u);                /* 0x0ABBEC jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0)
            return -1;
        if (r->pc != 0x000ABBF2u)
            return 0;
        r->a[7] += 2u;                               /* 0x0ABBF2 */
        push_long(m, r, 0x000ABBFAu);                /* 0x0ABBF4 jsr $abfba.l */
        if (Gl_0ABFBA(m, r) < 0)
            return -1;
        wr8(m, 0x004000D0u, (uint8_t)(rd8(m, 0x004000D0u) + 4u)); /* 0x0ABBFA */
        wr8(m, 0x004000D2u, (uint8_t)(rd8(m, 0x004000D2u) + 4u)); /* 0x0ABC00 */
        push_long(m, r, 0x000ABC0Cu);                /* 0x0ABC06 jsr $abc4e.l */
        if (Gl_0ABC4E(m, r) < 0)
            return -1;
        r->d[0] += 0xFF580000u;                      /* 0x0ABC0C */
        r->d[1] += 0xFF500000u;                      /* 0x0ABC12 */
        wr32(m, 0x004000BCu, r->d[0]);               /* 0x0ABC18 */
        wr32(m, 0x004000C4u, r->d[1]);               /* 0x0ABC1E */
        if (d7w == 0x14u) {                          /* 0x0ABC24..0x0ABC28 */
            push_long(m, r, 0x000ABC32u);            /* 0x0ABC2C */
            sub_0ABD4C(m, r);
        }
        d7w = (uint16_t)(d7w - 1u);                  /* 0x0ABC32 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu)
            break;
    }
    wr8(m, 0x004000D0u, 0xFFu);                      /* 0x0ABC36 */
    wr8(m, 0x004000D2u, 0xFFu);                      /* 0x0ABC3E */
    push_long(m, r, 0x000ABC4Cu);                    /* 0x0ABC46 */
    if (sub_0AC00C(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                   /* 0x0ABC4C rts */
    return 0;
}
