/* ROM 0x008926: countdown loop flashing palette 0x13C via 0x005950, printing counter via 0x00559C, and yielding via 0x0014F2. */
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

/* ROM 0x001E50: print 2-hex-digit byte D0.b into tile RAM at A0 (stride 0x80). */
static void sGl_001E50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t svd2 = (uint16_t)r->d[2];
    uint32_t d0 = r->d[0];
    int16_t cnt = 1;

    push_word(m, r, svd2);                          /* 0x001E50 move.w d2, -(a7) */
    push_word(m, r, (uint16_t)cnt);                 /* 0x001E52 move.w #$1, -(a7) */
    d0 = (d0 >> 8) | (d0 << 24);                    /* 0x001E56 ror.l #$8, d0 */
    do {
        d0 = (d0 << 4) | (d0 >> 28);                /* 0x001E74 rol.l #$4, d0 */
        r->d[2] = set_word(r->d[2], (uint16_t)(d0 & 0xFu)); /* 0x001E76..0x001E78 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, 0x00001E90u + (r->d[2] & 0xFFFFu)); /* 0x001E7C */
        wr16(m, r->a[0], (uint16_t)r->d[1]);        /* 0x001E80 move.w d1, (a0) */
        r->a[0] += 0x80u;                           /* 0x001E82 lea.l $80(a0), a0 */
        cnt--;                                      /* 0x001E86 subq.w #$1, (a7) */
        wr16(m, r->a[7], (uint16_t)cnt);
    } while (cnt >= 0);                             /* 0x001E88 bpl.b $1e74 */

    r->d[0] = d0;
    r->d[2] = set_word(r->d[2], svd2);              /* 0x001E8C move.w (a7)+, d2 */
    r->a[7] = sp + 4u;                              /* 0x001E8A..0x001E8E */
}

/* ROM 0x00559C: display diagnostic label + byte -(A5+0x5D9B) and yield D0 frames via 0x0014F2. */
static int sGl_00559C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    for (;;) {
        uint32_t sp = r->a[7];
        uint16_t w;

        r->a[7] = sp - 16u;                         /* 0x00559C movem.l d0-d1/a0-a1, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->a[0]);
        wr32(m, r->a[7] + 12u, r->a[1]);

        r->d[1] = set_word(r->d[1], 0x4400u);       /* 0x0055A0 move.w #$4400, d1 */
        r->a[0] = 0x0061C602u;                      /* 0x0055A4 lea.l $61c602.l, a0 */
        push_long(m, r, 0x000055B0u);               /* 0x0055AA jsr $1d58.l */
        sGl_001D58(m, r);

        r->d[1] = set_word(r->d[1], 0x4600u);       /* 0x0055B6 move.w #$4600, d1 */
        r->a[0] = 0x0061C680u;                      /* 0x0055BA lea.l $61c680.l, a0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 - 0x5D9Bu); /* 0x0055C0 */
        push_long(m, r, 0x000055CAu);               /* 0x0055C4 jsr $1e50.l */
        sGl_001E50(m, r);

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0055CA movem.l (a7)+, d0-d1/a0-a1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[0] = rd32(m, r->a[7] + 8u);
        r->a[1] = rd32(m, r->a[7] + 12u);
        r->a[7] = sp;

        w = (uint16_t)(r->d[0] - 1u);               /* 0x0055CE subq.w #$1, d0 */
        r->d[0] = set_word(r->d[0], w);
        if ((int16_t)w < 0) {                       /* 0x0055D0 bmi.b $55e0 */
            /* 0x0055E0 rts (no capture reaches it yet, not counted) */
            r->a[7] += 4u;
            return 0;
        }
        push_word(m, r, 1u);                        /* 0x0055D2 move.w #$1, -(a7) */
        push_long(m, r, 0x000055DCu);               /* 0x0055D6 jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0)
            return -1;
        if (r->pc != 0x000055DCu)
            return 0;
        /* 0x0055DC..0x0055DE (no capture reaches it yet, not counted) */
        return -1;
    }
}

int Gl_008926(const f3mem_t *m, f3regs_t *r)
{
    for (;;) {
        uint32_t sp = r->a[7];
        uint16_t w;

        r->a[7] = sp - 8u;                          /* 0x008926 movem.l d0/d7, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[7]);

        push_long(m, r, 0x00008930u);               /* 0x00892A jsr $5950.l */
        if (Gl_005950(m, r) < 0)
            return -1;
        r->d[0] = 1u;                               /* 0x008930 moveq #$1, d0 */
        push_long(m, r, 0x00008938u);               /* 0x008932 jsr $559c.l */
        if (sGl_00559C(m, r) < 0)
            return -1;
        if (r->pc != 0u && r->pc != 0x00008938u)
            return 0;
        /* 0x008938..0x008940 (no capture reaches it yet, not counted) */
        r->d[0] = rd32(m, r->a[7] + 0u);
        r->d[7] = rd32(m, r->a[7] + 4u);
        r->a[7] = sp;
        w = (uint16_t)(r->d[0] - 1u);
        r->d[0] = set_word(r->d[0], w);
        if (w == 0u) {
            r->a[7] += 4u;
            return 0;
        }
    }
}
