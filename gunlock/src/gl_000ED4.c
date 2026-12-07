/* ROM 0x000ED4: when A5-0x7F5E is nonzero, upload tilemap/scroll registers to 0x62443E/0x6245C0 and tail-jump to 0x009BA0 to flush plane enable flags and scroll RAM. */
#include "gl_auto.h"

/* ROM 0x009D88: fill a 256-entry row-scroll/clip column table at A0 (forward or backward per A5-0x5D51). */
static int sGl_009D88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint8_t d0b = (uint8_t)r->d[0], d6b = (uint8_t)r->d[6], d1b;
    uint16_t d0w, d1w = (uint16_t)r->d[1];
    int i;

    if (rd8(m, a5 - 0x5CCEu) == 0u) {          /* 0x009D88 */
        d1b = (uint8_t)(d6b & 0xF0u);          /* 0x009D8E..0x009D90 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        d0b |= d1b;                            /* 0x009D94 */
    }
    d0w = (uint16_t)((r->d[0] & 0xFF00u) | d0b);

    if (rd8(m, a5 - 0x5D51u) == 0u) {          /* 0x009D96..0x009DC6 (no capture reaches it yet, not counted) */
        d0w = (uint16_t)((d0w & 0xFF00u) | (d0b | 0x0Fu));
        for (i = 0; i < 32; i++) {
            wr16(m, a0, d0w);
            a0 += 2u;
        }
        d1b = (uint8_t)((uint8_t)(~d6b) & 0x0Fu);
        d0w = (uint16_t)((d0w & 0xFFF0u) | d1b);
        for (i = 0; i < 223; i++) {
            wr16(m, a0, d0w);
            a0 += 2u;
        }
        d0w |= 0x000Fu;
        wr16(m, a0, d0w);
    } else {
        a0 += 0x200u;                          /* 0x009DCA */
        d0w = (uint16_t)((d0w & 0xFF00u) | (d0b | 0x0Fu)); /* 0x009DCE */
        for (i = 0; i < 32; i++) {             /* 0x009DD2..0x009DD8 */
            a0 -= 2u;
            wr16(m, a0, d0w);
        }
        d1b = (uint8_t)((uint8_t)(~d6b) & 0x0Fu); /* 0x009DDC..0x009DE0 */
        d0w = (uint16_t)((d0w & 0xFFF0u) | d1b); /* 0x009DE4..0x009DE8 */
        for (i = 0; i < 223; i++) {            /* 0x009DEA..0x009DF0 */
            a0 -= 2u;
            wr16(m, a0, d0w);
        }
        d0w |= 0x000Fu;                        /* 0x009DF4 */
        a0 -= 2u;
        wr16(m, a0, d0w);                      /* 0x009DF8 */
    }
    d1w = 0xFFFFu;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x009DC8 / 0x009DFA rts */
    return 0;
}

/* ROM 0x009BA0: update playfield enable flags, plane clip tables (via 0x009D88), and optional scroll RAM block copies. */
static int sGl_009BA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = (rd8(m, a5 - 0x5D51u) == 0u) ? 0x0062443Eu : 0x006245C0u; /* 0x009BA0..0x009BAE */
    uint16_t w;
    uint8_t d6, d7;

    r->a[4] = a4;

    d7 = rd8(m, a5 - 0x5CCBu);                 /* 0x009BB4 */
    d6 = rd8(m, a5 - 0x5CCCu);                 /* 0x009BB8 */
    wr8(m, a5 - 0x5CCBu, d6);                  /* 0x009BBC */
    if (d6 & 0x04u) {                          /* 0x009BC0 */
        w = rd16(m, a5 - 0x5C9Cu);
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4, w); wr16(m, a4 + 0x800u, w);
    }
    if (d6 & 0x08u) {                          /* 0x009BD0 */
        w = rd16(m, a5 - 0x5C9Au);
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0x200u, w); wr16(m, a4 + 0xA00u, w);
    }
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | d6;
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7;
    if (d6 > 0x0Fu || d6 != d7) {              /* 0x009BE2..0x009BEA */
        r->d[0] = set_word(r->d[0], 0x1000u);  /* 0x009BEC */
        r->a[0] = 0x00620000u;                 /* 0x009BF0 */
        push_long(m, r, 0x00009BFAu);          /* 0x009BF6 */
        sGl_009D88(m, r);
    }

    d7 = rd8(m, a5 - 0x5CC9u);                 /* 0x009BFA */
    d6 = rd8(m, a5 - 0x5CCAu);                 /* 0x009BFE */
    wr8(m, a5 - 0x5CC9u, d6);                  /* 0x009C02 */
    if (d6 & 0x01u) {                          /* 0x009C06 */
        w = rd16(m, a5 - 0x5C98u);
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0x5C00u, w); wr16(m, a4 + 0x6400u, w);
    }
    if (d6 & 0x02u) {                          /* 0x009C18 */
        w = rd16(m, a5 - 0x5C96u);
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0x5E00u, w); wr16(m, a4 + 0x6600u, w);
    }
    if (d6 & 0x04u) {                          /* 0x009C2A */
        w = rd16(m, a5 - 0x5C94u);
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0x6000u, w); wr16(m, a4 + 0x6800u, w);
    }
    if (d6 & 0x08u) {                          /* 0x009C3C */
        w = rd16(m, a5 - 0x5C92u);
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0x6200u, w); wr16(m, a4 + 0x6A00u, w);
    }
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | d6;
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7;
    if (d6 > 0x0Fu || d6 != d7) {              /* 0x009C4E..0x009C56 */
        r->d[0] = set_word(r->d[0], 0x2800u);  /* 0x009C58 */
        r->a[0] = 0x00620C00u;                 /* 0x009C5C */
        push_long(m, r, 0x00009C66u);          /* 0x009C62 */
        sGl_009D88(m, r);
    }

    d7 = rd8(m, a5 - 0x5CC7u);                 /* 0x009C66 */
    d6 = rd8(m, a5 - 0x5CC8u);                 /* 0x009C6A */
    wr8(m, a5 - 0x5CC7u, d6);                  /* 0x009C6E */
    if (d6 & 0x01u) {                          /* 0x009C72 */
        w = rd16(m, a5 - 0x7F34u);
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0x3C00u, w); wr16(m, a4 + 0x4400u, w);
    }
    if (d6 & 0x02u) {                          /* 0x009C84 */
        w = rd16(m, a5 - 0x7F32u);
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0x3E00u, w); wr16(m, a4 + 0x4600u, w);
    }
    if (d6 & 0x04u) {                          /* 0x009C96 */
        w = rd16(m, a5 - 0x7F30u);
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0x4000u, w); wr16(m, a4 + 0x4800u, w);
    }
    if (d6 & 0x08u) {                          /* 0x009CA8 */
        w = rd16(m, a5 - 0x7F2Eu);
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0x4200u, w); wr16(m, a4 + 0x4A00u, w);
    }
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | d6;
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7;
    if (d6 > 0x0Fu || d6 != d7) {              /* 0x009CBA..0x009CC2 */
        r->d[0] = set_word(r->d[0], 0x2000u);  /* 0x009CC4 */
        r->a[0] = 0x00620800u;                 /* 0x009CC8 */
        push_long(m, r, 0x00009CD2u);          /* 0x009CCE */
        sGl_009D88(m, r);
    }

    if (rd8(m, a5 - 0x5CD0u) != 0u) {          /* 0x009CD2 (no capture reaches it yet, not counted) */
        int i;
        if (rd8(m, a5 - 0x5D51u) == 0u) {
            uint32_t a0 = 0x0062443Eu, a1 = 0x0062843Eu, a2 = 0x0062A43Eu;
            uint32_t a3 = a5 - 0x5C8Cu, a4p = a5 - 0x5904u, a6 = a5 - 0x5AC8u;
            for (i = 0; i < 0x70; i++) {
                wr32(m, a0, rd32(m, a3)); a0 += 4u; a3 += 4u;
                wr32(m, a1, rd32(m, a4p)); a1 += 4u; a4p += 4u;
                wr32(m, a2, rd32(m, a6)); a2 += 4u; a6 += 4u;
            }
            r->a[0] = a0; r->a[1] = a1; r->a[2] = a2;
            r->a[3] = a3; r->a[4] = a4p; r->a[6] = a6;
        } else {
            uint32_t a0 = 0x006245C2u, a1 = 0x006285C2u, a2 = 0x0062A5C2u;
            uint32_t a3 = a5 - 0x5ACCu, a4p = a5 - 0x5744u, a6 = a5 - 0x5908u;
            for (i = 0; i < 0x70; i++) {
                a0 -= 4u; a3 -= 4u; wr32(m, a0, rd32(m, a3));
                a1 -= 4u; a4p -= 4u; wr32(m, a1, rd32(m, a4p));
                a2 -= 4u; a6 -= 4u; wr32(m, a2, rd32(m, a6));
            }
            r->a[0] = a0; r->a[1] = a1; r->a[2] = a2;
            r->a[3] = a3; r->a[4] = a4p; r->a[6] = a6;
        }
        r->d[0] = set_word(r->d[0], 0xFFFFu);
    }

    if (rd8(m, a5 - 0x5CCFu) != 0u) {          /* 0x009D38 (no capture reaches it yet, not counted) */
        int i;
        if (rd8(m, a5 - 0x5D51u) == 0u) {
            uint32_t a0 = 0x0062443Eu, a1 = 0x0062503Eu;
            uint32_t a3 = a5 - 0x5C8Cu, a4p = a5 - 0x5904u;
            for (i = 0; i < 0x70; i++) {
                wr32(m, a0, rd32(m, a3)); a0 += 4u; a3 += 4u;
                wr32(m, a1, rd32(m, a4p)); a1 += 4u; a4p += 4u;
            }
            r->a[0] = a0; r->a[1] = a1; r->a[3] = a3; r->a[4] = a4p;
        } else {
            uint32_t a0 = 0x006245C2u, a1 = 0x006251C2u;
            uint32_t a3 = a5 - 0x5ACCu, a4p = a5 - 0x5744u;
            for (i = 0; i < 0x70; i++) {
                a0 -= 4u; a3 -= 4u; wr32(m, a0, rd32(m, a3));
                a1 -= 4u; a4p -= 4u; wr32(m, a1, rd32(m, a4p));
            }
            r->a[0] = a0; r->a[1] = a1; r->a[3] = a3; r->a[4] = a4p;
        }
        r->d[0] = set_word(r->d[0], 0xFFFFu);
    }

    r->a[7] += 4u;                             /* 0x009D86 rts */
    return 0;
}

int Gl_000ED4(const f3mem_t *m, f3regs_t *r)
{
    static const int32_t a5_off[10] = {
        -0x7F2C, -0x7F28, -0x7F26, -0x7F24, -0x7F22,
        -0x7F20, -0x7F1E, -0x7F1C, -0x7F1A, -0x7F18
    };
    static const uint16_t gfx_off[10] = {
        0x1C00u, 0x2000u, 0x2200u, 0x2E00u, 0x3000u,
        0x3200u, 0x6C00u, 0x6E00u, 0x7000u, 0x7200u
    };
    uint32_t a5 = r->a[5], a0;
    int i;

    if (rd8(m, a5 - 0x7F5Eu) == 0u) {          /* 0x000ED4 */
        r->a[7] += 4u;                         /* 0x000EDA rts */
        return 0;
    }

    a0 = (rd8(m, a5 - 0x5D51u) == 0u) ? 0x0062443Eu : 0x006245C0u; /* 0x000EDC..0x000EEA */
    r->a[0] = a0;
    for (i = 0; i < 10; i++) {                 /* 0x000EF0..0x000F26 */
        wr16(m, a0 + gfx_off[i], rd16(m, (uint32_t)((int32_t)a5 + a5_off[i])));
    }

    if ((rd8(m, a5 - 0x7F13u) & 0x80u) == 0u) { /* 0x000F2C tst.b ; bmi */
        uint16_t v = ((rd8(m, a5 - 0x7F14u) & 0x80u) != 0u) /* 0x000F36 */
                     ? rd16(m, a5 - 0x7F16u)               /* 0x000F3C */
                     : rd16(m, a5 - 0x7F2Au);              /* 0x000F48 */
        wr16(m, a0 + 0x1E00u, v);
    }

    return sGl_009BA0(m, r);                   /* 0x000F30 / 0x000F42 / 0x000F4E jmp $9ba0 */
}
