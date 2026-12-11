/* ROM 0x0078FA: display GAME OVER, INSERT COIN(S), or PUSH 1P TO START/CONTINUE banner. */
#include "gl_auto.h"

/* ROM 0x001D58: print inline NUL-terminated string from return PC to tile RAM A0 (stride 0x80). */
static void sGl_001D58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                          /* 0x001D58 movea.l (a7), a1 */

    for (;;) {
        uint8_t ch = rd8(m, a1++);                           /* 0x001D5A move.b (a1)+, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
        if (ch == 0u)                                        /* 0x001D5C beq.b $1d66 */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);                 /* 0x001D5E move.w d1, (a0) */
        r->a[0] += 0x80u;                                    /* 0x001D60..0x001D64 */
    }
    r->d[0] = (a1 + 1u) & ~1u;                               /* 0x001D66..0x001D6A */
    r->a[1] = a1;
    wr32(m, r->a[7], r->d[0]);                               /* 0x001D6E move.l d0, (a7) */
    r->a[7] += 4u;                                           /* 0x001D70 rts */
}

/* ROM 0x001D72: print NUL-terminated string at A1 to tile RAM A0 (stride 0x80). */
static void sGl_001D72(const f3mem_t *m, f3regs_t *r)
{
    for (;;) {
        uint8_t ch = rd8(m, r->a[1]++);                      /* 0x001D72 move.b (a1)+, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
        if (ch == 0u)                                        /* 0x001D74 beq.b $1d7e */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);                 /* 0x001D76 move.w d1, (a0) */
        r->a[0] += 0x80u;                                    /* 0x001D78..0x001D7C */
    }
    r->a[7] += 4u;                                           /* 0x001D7E rts */
}

int Gl_0078FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 ||                 /* 0x0078FA..0x0078FE */
        (int8_t)rd8(m, a5 - 0x5CF8u) < 0) {                  /* 0x007900..0x007904 */
        r->a[7] += 4u;                                       /* 0x007942 rts */
        return 0;
    }

    if (rd8(m, a5 - 0x5D19u) != 0u &&                        /* 0x007906..0x00790A */
        rd8(m, a5 - 0x5D4Cu) == 0u) {                        /* 0x00790C..0x007910 */
        r->d[1] = set_word(r->d[1], 0x4200u);                /* 0x007912 */
        r->a[0] = 0x0061C048u;                               /* 0x007916 */
        push_long(m, r, 0x00007922u);                        /* 0x00791C jsr $1d58.l */
        sGl_001D58(m, r);

        r->a[0] = 0x0061C046u;                               /* 0x007930 */
        r->a[1] = 0x00007B4Cu;                               /* 0x007936 */
        push_long(m, r, 0x00007942u);                        /* 0x00793C jsr $1d72.l */
        sGl_001D72(m, r);
        r->a[7] += 4u;                                       /* 0x007942 rts */
        return 0;
    }

    /* 0x007944..0x007B1A (no capture reaches it yet, not counted) */
    return -1;
}
