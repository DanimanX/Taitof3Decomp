/* ROM 0x0083EA: attract/ending sequence task; optionally runs 0x008942 (no-op for region != 1/2), clears sequence counters at A5-0x5CD2..-0x5CD6, resets display layers via 0x00276A (0x0028AE), and yields via 0x0014F2. */
#include "gl_auto.h"

/* ROM 0x008942: region-specific intro animation (returns immediately when ROM[0xFFFFE] is not 1 or 2). */
static int sGl_008942(const f3mem_t *m, f3regs_t *r)
{
    uint16_t reg = rd16(m, 0x000FFFFEu);                        /* 0x008942 cmpi.w #$1, $ffffe.l */

    if (reg == 1u || reg == 2u)                                 /* 0x00894A..0x008954 (no capture reaches it yet, not counted) */
        return -1;
    r->a[7] += 4u;                                              /* 0x008958 rts */
    return 0;
}

/* ROM 0x00276A: clear display layer bits via Gl_0028AE and yield via Gl_0014F2. */
static int sGl_00276A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000276Eu);                               /* 0x00276A jsr $28ae(pc) */
    if (Gl_0028AE(m, r) < 0)
        return -1;

    push_word(m, r, 1u);                                        /* 0x00276E move.w #$1, -(a7) */
    push_long(m, r, 0x00002778u);                               /* 0x002772 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x00002778u)
        return 0;

    /* 0x002778..0x0027DC (no capture resumes past the first yield yet, not counted) */
    return -1;
}

int Gl_0083EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x5CD8u) == 0u) {                           /* 0x0083EA tst.b -$5cd8(a5) ; 0x0083EE bne.b $83f8 */
        wr8(m, a5 - 0x5CD8u, 0xFFu);                            /* 0x0083F0 st.b -$5cd8(a5) */
        push_long(m, r, 0x000083F8u);                           /* 0x0083F4 jsr $8942(pc) */
        if (sGl_008942(m, r) < 0)
            return -1;
    }

    wr16(m, a5 - 0x5CD2u, 0u);                                  /* 0x0083F8 clr.w -$5cd2(a5) */
    wr8(m, a5 - 0x5CD6u, 0xFFu);                                /* 0x0083FC move.b #$ff, -$5cd6(a5) */
    wr8(m, a5 - 0x5CD5u, 0u);                                   /* 0x008402 clr.b -$5cd5(a5) */
    wr8(m, a5 - 0x5CD4u, 0u);                                   /* 0x008406 clr.b -$5cd4(a5) */

    {
        uint8_t b = (uint8_t)((rd8(m, a5 - 0x5CD6u) + 1u) & 3u); /* 0x00840A..0x00840E */
        wr8(m, a5 - 0x5CD6u, b);
        if (b != 0u)                                            /* 0x008414 bne.w $8498 (no capture reaches it yet, not counted) */
            return -1;
    }

    push_long(m, r, 0x0000841Cu);                               /* 0x008418 jsr $276a.w */
    if (sGl_00276A(m, r) < 0)
        return -1;
    if (r->pc != 0x0000841Cu)
        return 0;

    /* 0x00841C..0x00873E (no capture resumes past the first yield yet, not counted) */
    return -1;
}
