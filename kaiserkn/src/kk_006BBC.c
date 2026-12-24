/* ROM 0x006BBC: AI special/normal move selection for character 0 (jump-table entry 0). */
#include "kk_auto.h"

/* ROM 0x007408: read input edge bits 6..4 of A2+0x66/0x67 into D0.w. */
static void sKk_007408(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0 = (uint16_t)((rd8(m, a2 + 0x66u) >> 4) & 7u); /* 0x007408..0x007414 */
    uint16_t d1 = (uint16_t)((rd8(m, a2 + 0x67u) >> 4) & 7u); /* 0x00740C..0x007418 */

    d0 ^= d1;                                      /* 0x00741C eor.w d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                                 /* 0x00741E rts */
}

/* ROM 0x007434: remap D7.w via ROM table at 0x007440. */
static void sKk_007434(const f3mem_t *m, f3regs_t *r)
{
    int16_t idx = (int16_t)((uint16_t)r->d[7] * 2u); /* 0x007434 add.w d7, d7 */
    uint16_t v = rd16(m, 0x007440u + (uint32_t)(int32_t)idx) & 0x00FFu; /* 0x007436..0x00743A */

    r->d[7] = (r->d[7] & 0xFFFF0000u) | v;
    r->a[7] += 4u;                                 /* 0x00743E rts */
}

int Kk_006BBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int16_t)rd16(m, a2 + 0x60u) <= 0x22) {    /* 0x006BBC..0x006BC2 */
        push_long(m, r, 0x00006BC8u);              /* 0x006BC4 jsr $747e(pc) */
        Kk_00747E(m, r);
        if ((uint16_t)r->d[0] != 0u) {             /* 0x006BC8 beq.b $6be8 */
            r->a[0] = 0x00006AE5u;                 /* 0x006BCA lea.l $6ae5(pc), a0 */
            r->a[1] = 0x00006AECu;                 /* 0x006BCE lea.l $6aec(pc), a1 */
            push_long(m, r, 0x00006BD6u);          /* 0x006BD2 jsr $77f0(pc) */
            Kk_0077F0(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) { /* 0x006BD6..0x006BD8 */
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u); /* 0x006BDA bset.b #$5, $1(a2) */
                wr16(m, a2 + 0x58u, 0x0043u);      /* 0x006BE0 move.w #$43, $58(a2) */
                r->a[7] += 4u;                     /* 0x006BE6 rts */
                return 0;
            }
        }
    }

    push_long(m, r, 0x00006BECu);                  /* 0x006BE8 jsr $7408(pc) */
    sKk_007408(m, r);
    if ((uint16_t)r->d[0] != 0u) {                 /* 0x006BEC beq.w $6c70 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[0]; /* 0x006BF0 move.w d0, d7 */
        if ((int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 1u) >= 0) { /* 0x006BF2..0x006BFA */
            r->a[0] = 0x00006ACFu;                 /* 0x006BFC lea.l $6acf(pc), a0 */
            r->a[1] = 0x00006AD3u;                 /* 0x006C00 lea.l $6ad3(pc), a1 */
            push_long(m, r, 0x00006C08u);          /* 0x006C04 jsr $77f0(pc) */
            Kk_0077F0(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) { /* 0x006C08..0x006C0A */
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u); /* 0x006C0C */
                wr16(m, a2 + 0x58u, 0x002Eu);      /* 0x006C12 */
                push_long(m, r, 0x00006C1Cu);      /* 0x006C18 jsr $7434(pc) */
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x006C1C */
                r->a[7] += 4u;                     /* 0x006C20 rts */
                return 0;
            }
        }
        r->a[0] = 0x00006A70u;                     /* 0x006C22 lea.l $6a70(pc), a0 */
        r->a[1] = 0x00006A75u;                     /* 0x006C26 lea.l $6a75(pc), a1 */
        push_long(m, r, 0x00006C2Eu);              /* 0x006C2A jsr $77f0(pc) */
        Kk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {     /* 0x006C2E..0x006C30 */
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u); /* 0x006C32 */
            wr16(m, a2 + 0x58u, 0x0038u);          /* 0x006C38 */
            push_long(m, r, 0x00006C42u);          /* 0x006C3E jsr $7434(pc) */
            sKk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x006C42 */
            r->a[7] += 4u;                         /* 0x006C46 rts */
            return 0;
        }
        r->a[0] = 0x00006A7Au;                     /* 0x006C48 lea.l $6a7a(pc), a0 */
        r->a[1] = 0x00006A80u;                     /* 0x006C4C lea.l $6a80(pc), a1 */
        push_long(m, r, 0x00006C54u);              /* 0x006C50 jsr $77f0(pc) */
        Kk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {     /* 0x006C54..0x006C56 */
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u); /* 0x006C5A */
            wr16(m, a2 + 0x58u, 0x003Du);          /* 0x006C60 */
            push_long(m, r, 0x00006C6Au);          /* 0x006C66 jsr $7434(pc) */
            sKk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x006C6A */
        }
        r->a[7] += 4u;                             /* 0x006C6E / 0x006A6E rts */
        return 0;
    }

    push_long(m, r, 0x00006C74u);                  /* 0x006C70 jsr $7420(pc) */
    Kk_007420(m, r);
    if ((uint16_t)r->d[0] != 0u) {                 /* 0x006C74 beq.w $6a6e */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[0]; /* 0x006C78 move.w d0, d7 */
        r->a[0] = 0x00006A86u;                     /* 0x006C7A lea.l $6a86(pc), a0 */
        r->a[1] = 0x00006A8Au;                     /* 0x006C7E lea.l $6a8a(pc), a1 */
        push_long(m, r, 0x00006C86u);              /* 0x006C82 jsr $77f0(pc) */
        Kk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {     /* 0x006C86..0x006C88 */
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u); /* 0x006C8C */
            wr16(m, a2 + 0x58u, 0x0033u);          /* 0x006C92 */
            push_long(m, r, 0x00006C9Cu);          /* 0x006C98 jsr $7434(pc) */
            sKk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x006C9C */
        }
    }
    r->a[7] += 4u;                                 /* 0x006CA0 / 0x006A6E rts */
    return 0;
}
