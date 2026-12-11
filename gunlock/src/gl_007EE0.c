/* ROM 0x007EE0: service-mode AREA select loop; yields via 0x0014F2, prints "AREA " + byte A5-0x5CEB, and handles A5-0x7F64 input. */
#include "gl_auto.h"

/* ROM 0x001D58: print inline NUL-terminated string after jsr into tile RAM at A0 (stride 0x80) and advance return PC. */
static void sGl_001D58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                  /* 0x001D58 movea.l (a7), a1 */

    for (;;) {
        uint8_t ch = rd8(m, a1++);                  /* 0x001D5A move.b (a1)+, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
        if (ch == 0u)                               /* 0x001D5C beq.b $1d66 */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);        /* 0x001D5E move.w d1, (a0) */
        r->a[0] += 0x80u;                           /* 0x001D60..0x001D64 */
    }
    r->d[0] = (a1 + 1u) & ~1u;                      /* 0x001D66..0x001D6A */
    r->a[1] = a1;
    wr32(m, r->a[7], r->d[0]);                      /* 0x001D6E move.l d0, (a7) */
    r->a[7] += 4u;                                  /* 0x001D70 rts */
}

/* ROM 0x001E5A: print 1-hex-digit nibble D0.b into tile RAM at A0 (stride 0x80). */
static void sGl_001E5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t svd2 = (uint16_t)r->d[2];
    uint32_t d0 = r->d[0];

    push_word(m, r, svd2);                          /* 0x001E5A move.w d2, -(a7) */
    push_word(m, r, 0u);                            /* 0x001E5C move.w #$0, -(a7) */
    d0 = (d0 >> 4) | (d0 << 28);                    /* 0x001E60 ror.l #$4, d0 */
    d0 = (d0 << 4) | (d0 >> 28);                    /* 0x001E74 rol.l #$4, d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)(d0 & 0xFu)); /* 0x001E76..0x001E78 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, 0x00001E90u + (r->d[2] & 0xFFFFu)); /* 0x001E7C */
    wr16(m, r->a[0], (uint16_t)r->d[1]);            /* 0x001E80 move.w d1, (a0) */
    r->a[0] += 0x80u;                               /* 0x001E82 lea.l $80(a0), a0 */
    wr16(m, r->a[7], 0xFFFFu);                      /* 0x001E86 subq.w #$1, (a7) */
    r->d[0] = d0;
    r->d[2] = set_word(r->d[2], svd2);              /* 0x001E8C move.w (a7)+, d2 */
    r->a[7] = sp + 4u;                              /* 0x001E8A..0x001E8E */
}

/* ROM 0x00273A (+0x002914): clear 0x2000 bytes of tile RAM at 0x61C000. */
static void sGl_00273A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0061C000u;                      /* 0x00273A lea.l $61c000.l, a0 */

    for (unsigned i = 0; i < 0x1000u; ++i) {        /* 0x002914..0x00291C */
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    r->d[0] = set_word(r->d[0], 0u);                /* 0x002914 clr.w d0 */
    r->d[1] = 0x0000FFFFu;                          /* 0x002916..0x00291C */
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x002920 rts */
}

int Gl_007EE0(const f3mem_t *m, f3regs_t *r)
{
    for (;;) {
        uint32_t a5;
        uint8_t d0b, d1b;

        push_word(m, r, 1u);                        /* 0x007EE0 move.w #$1, -(a7) */
        push_long(m, r, 0x00007EEAu);               /* 0x007EE4 jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0)
            return -1;
        if (r->pc != 0x00007EEAu)
            return 0;

        a5 = r->a[5];
        r->a[7] += 2u;                              /* 0x007EEA addq.l #$2, a7 */
        r->d[1] = set_word(r->d[1], 0x0200u);       /* 0x007EEC move.w #$200, d1 */
        r->a[0] = 0x0061C5A8u;                      /* 0x007EF0 lea.l $61c5a8.l, a0 */
        push_long(m, r, 0x00007EFCu);               /* 0x007EF6 jsr $1d58.l */
        sGl_001D58(m, r);

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 - 0x5CEBu); /* 0x007F02 move.b -$5ceb(a5), d0 */
        push_long(m, r, 0x00007F0Cu);               /* 0x007F06 jsr $1e5a.l */
        sGl_001E5A(m, r);

        d0b = rd8(m, a5 - 0x7F64u);                 /* 0x007F0C move.b -$7f64(a5), d0 */
        d1b = (uint8_t)((~d0b) & 0x90u);            /* 0x007F10..0x007F14 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        if (d1b != 0u) {                            /* 0x007F18 bne.b $7f46 */
            push_long(m, r, 0x00007F4Cu);           /* 0x007F46 jsr $273a.l */
            sGl_00273A(m, r);
            wr8(m, a5 - 0x5CE0u, 0u);               /* 0x007F4C sf.b -$5ce0(a5) */
            wr16(m, a5 - 0x5D9Cu, 9u);              /* 0x007F50 move.w #$9, -$5d9c(a5) */
            r->a[7] += 4u;                          /* 0x007F56 rts */
            return 0;
        }
        /* 0x007F1A..0x007F44 (no capture reaches it yet, not counted) */
        if ((d0b & 0x04u) == 0u) {
            uint16_t w = (uint16_t)(rd16(m, a5 - 0x5CECu) - 1u);
            if (w == 0u) w = 7u;
            wr16(m, a5 - 0x5CECu, w);
        }
        if ((d0b & 0x08u) == 0u) {
            uint16_t w = (uint16_t)(rd16(m, a5 - 0x5CECu) + 1u);
            if (w > 7u) w = 1u;
            wr16(m, a5 - 0x5CECu, w);
        }
    }
}
