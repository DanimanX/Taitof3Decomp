/* ROM 0x002E0A: Animate cycling palette entries in palette RAM (0x440808..0x444240) */
#include "gl_auto.h"

/* ROM 0x002F68 / 0x003088 / 0x0030D0 / 0x003118 / 0x00313C: Convert N RGB555 words */
static void pal_convert_n(const f3mem_t *m, f3regs_t *r, unsigned count)
{
    uint16_t m_r = (uint16_t)r->d[3];
    uint16_t m_g = (uint16_t)r->d[4];
    uint16_t m_b = (uint16_t)r->d[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    unsigned i;

    for (i = 0; i < count; i++) {
        uint16_t w = rd16(m, a0);
        uint16_t r_idx, g_idx, b_idx;

        a0 += 2u;
        r_idx = (uint16_t)(w & m_r);
        r_idx = (uint16_t)((r_idx << 6) | (r_idx >> 10));
        g_idx = (uint16_t)((w & m_g) >> 5);
        b_idx = (uint16_t)(w & m_b);

        d0 = rd32(m, 0x0029A8u + (uint32_t)(int32_t)(int16_t)r_idx * 4u)
           + rd32(m, 0x002A28u + (uint32_t)(int32_t)(int16_t)g_idx * 4u)
           + rd32(m, 0x002AA8u + (uint32_t)(int32_t)(int16_t)b_idx * 4u);
        d1 = set_word(d1, g_idx);
        d2 = set_word(d2, b_idx);
        wr32(m, a1, d0);
        a1 += 4u;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                               /* 0x003160 rts */
}

static void call_convert(const f3mem_t *m, f3regs_t *r,
                         uint32_t src, uint32_t dst,
                         uint32_t ret_pc, unsigned count)
{
    r->a[0] = src;
    r->a[1] = dst;
    push_long(m, r, ret_pc);
    pal_convert_n(m, r, count);
}

int Gl_002E0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d7_b;
    uint32_t d0;

    r->d[3] = set_word(r->d[3], 0x7C00u);        /* 0x002E0A move.w #$7c00, d3 */
    r->d[4] = set_word(r->d[4], 0x03E0u);        /* 0x002E0E move.w #$3e0, d4 */
    r->d[5] = 0x1Fu;                             /* 0x002E12 moveq #$1f, d5 */

    wr8(m, a5 - 0x5D9Eu, (uint8_t)(rd8(m, a5 - 0x5D9Eu) + 1u)); /* 0x002E14 addq.b #1, -$5d9e(a5) */
    if (rd8(m, a5 - 0x5D9Eu) >= 3u) {           /* 0x002E18..0x002E1E cmpi.b #3; bcs.b $2e48 */
        uint8_t idx;

        wr8(m, a5 - 0x5D9Eu, 0u);                /* 0x002E20 clr.b -$5d9e(a5) */
        idx = (uint8_t)(rd8(m, a5 - 0x5D9Du) - 1u); /* 0x002E24..0x002E2A */
        if (idx > 9u) {                          /* 0x002E2C..0x002E30 bls.b $2e34 */
            idx = 9u;                            /* 0x002E32 moveq #9, d0 */
        }
        r->d[0] = idx;
        wr8(m, a5 - 0x5D9Du, idx);               /* 0x002E34 move.b d0, -$5d9d(a5) */
        call_convert(m, r,                       /* 0x002E38..0x002E44 jsr $3088(pc) */
                     0x003362u + (uint32_t)idx * 2u,
                     0x00440C4Cu, 0x002E48u, 6u);
    }

    d7_b = (uint8_t)(rd8(m, a5 - 0x5D9Fu) + 1u); /* 0x002E48..0x002E4C */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7_b;
    wr8(m, a5 - 0x5D9Fu, d7_b);                  /* 0x002E4E move.b d7, -$5d9f(a5) */

    d0 = (r->d[0] & 0xFFFF0000u) | (uint32_t)(d7_b & 0x1Fu); /* 0x002E52..0x002E54 */
    r->d[0] = d0;
    call_convert(m, r,                           /* 0x002E58..0x002E64 jsr $3118(pc) */
                 0x0032B2u + (uint32_t)(d0 & 0xFFFFu) * 4u,
                 0x004441F8u, 0x002E68u, 2u);

    {
        uint16_t w = (uint16_t)(((r->d[0] & 0xFF00u) | d7_b) >> 1) & 0x000Fu; /* 0x002E68..0x002E6C */
        r->d[0] = set_word(r->d[0], w);
        call_convert(m, r,                       /* 0x002E70..0x002E7C jsr $313c(pc) */
                     0x003332u + (uint32_t)w * 2u,
                     0x0044423Cu, 0x002E80u, 1u);
    }

    if ((int8_t)rd8(m, a5 - 0x5DA0u) < 0) {      /* 0x002E80..0x002E84 tst.b -$5da0(a5); bmi.b $2efa */
        r->a[7] += 4u;                           /* 0x002EFA (no capture reaches it yet, not counted) */
        return 0;
    }

    if ((d7_b & 1u) != 0u) {                     /* 0x002E86..0x002E8A btst #0, d7; beq.b $2efc */
        call_convert(m, r, 0x003352u, 0x00440C6Cu, 0x002E9Au, 4u); /* 0x002E8C..0x002E96 */
        call_convert(m, r, 0x003352u, 0x00440CACu, 0x002EA8u, 4u); /* 0x002E9A..0x002EA4 */
        call_convert(m, r, 0x003162u, 0x00440808u, 0x002EB6u, 14u); /* 0x002EA8..0x002EB2 */
        call_convert(m, r, 0x00319Au, 0x00440848u, 0x002EC4u, 14u); /* 0x002EB6..0x002EC0 */
        call_convert(m, r, 0x0031D2u, 0x00440888u, 0x002ED2u, 14u); /* 0x002EC4..0x002ECE */
        call_convert(m, r, 0x00320Au, 0x004408C8u, 0x002EE0u, 14u); /* 0x002ED2..0x002EDC */
        call_convert(m, r, 0x003242u, 0x00440908u, 0x002EEEu, 14u); /* 0x002EE0..0x002EEA */
        r->a[0] = 0x00327Au;                     /* 0x002EEE..0x002EF8 bra.b $2f68 */
        r->a[1] = 0x00440948u;
        pal_convert_n(m, r, 14u);
        return 0;
    }

    call_convert(m, r, 0x00335Au, 0x00440C6Cu, 0x002F0Au, 4u); /* 0x002EFC..0x002F06 */
    call_convert(m, r, 0x00335Au, 0x00440CACu, 0x002F18u, 4u); /* 0x002F0A..0x002F14 */
    call_convert(m, r, 0x00317Eu, 0x00440808u, 0x002F26u, 14u); /* 0x002F18..0x002F22 */
    call_convert(m, r, 0x0031B6u, 0x00440848u, 0x002F34u, 14u); /* 0x002F26..0x002F30 */
    call_convert(m, r, 0x0031EEu, 0x00440888u, 0x002F42u, 14u); /* 0x002F34..0x002F3E */
    call_convert(m, r, 0x003226u, 0x004408C8u, 0x002F50u, 14u); /* 0x002F42..0x002F4C */
    call_convert(m, r, 0x00325Eu, 0x00440908u, 0x002F5Eu, 14u); /* 0x002F50..0x002F5A */
    r->a[0] = 0x003296u;                         /* 0x002F5E..0x002F68 fallthrough */
    r->a[1] = 0x00440948u;
    pal_convert_n(m, r, 14u);
    return 0;
}
