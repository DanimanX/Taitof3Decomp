/* ROM 0x0077C2: HUD score/status refresh cooperative task; draws P1/P2/HI scores and yields via Gl_0014F2. */
#include "gl_auto.h"

/* ROM 0x007898: draw P1 score at 0x61C04C via Gl_001ED0. */
static int sGl_007898(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    r->d[1] = set_word(r->d[1], 0x4A00u);                    /* 0x007898 move.w #$4a00, d1 */
    r->d[2] = set_word(r->d[2], 0x4A00u);                    /* 0x00789C move.w d1, d2 */
    r->d[1] = set_word(r->d[1], 0x4600u);                    /* 0x00789E move.w #$4600, d1 */
    r->a[0] = 0x0061C04Cu;                                   /* 0x0078A2 lea $61c04c.l, a0 */
    r->d[0] = rd32(m, a5 - 0x5D16u);                         /* 0x0078A8 move.l -$5d16(a5), d0 */
    push_long(m, r, 0x000078B0u);                            /* 0x0078AC jsr $1ed0.w */
    if (Gl_001ED0(m, r) < 0)
        return -1;

    d0 = rd32(m, a5 - 0x5D16u);                              /* 0x0078B0 move.l -$5d16(a5), d0 */
    r->d[0] = d0;
    if (d0 > rd32(m, a5 - 0x5D06u)) {                        /* 0x0078B4..0x0078B8 (no capture reaches it yet, not counted) */
        wr32(m, a5 - 0x5D06u, d0);
        r->d[1] = set_word(r->d[1], 0x4800u);
        r->d[2] = set_word(r->d[2], 0x4800u);
        r->d[1] = set_word(r->d[1], 0x4400u);
        r->a[0] = 0x0061C54Cu;
        r->d[0] = rd32(m, a5 - 0x5D06u);
        return Gl_001ED0(m, r);
    }

    r->a[7] += 4u;                                           /* 0x0078BA rts */
    return 0;
}

/* ROM 0x0078BC: draw P2 score at 0x61CA4C via Gl_001ED0. */
static int sGl_0078BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    r->d[1] = set_word(r->d[1], 0x4A00u);                    /* 0x0078BC move.w #$4a00, d1 */
    r->d[2] = set_word(r->d[2], 0x4A00u);                    /* 0x0078C0 move.w d1, d2 */
    r->d[1] = set_word(r->d[1], 0x4600u);                    /* 0x0078C2 move.w #$4600, d1 */
    r->a[0] = 0x0061CA4Cu;                                   /* 0x0078C6 lea $61ca4c.l, a0 */
    r->d[0] = rd32(m, a5 - 0x5D12u);                         /* 0x0078CC move.l -$5d12(a5), d0 */
    push_long(m, r, 0x000078D4u);                            /* 0x0078D0 jsr $1ed0.w */
    if (Gl_001ED0(m, r) < 0)
        return -1;

    d0 = rd32(m, a5 - 0x5D12u);                              /* 0x0078D4 move.l -$5d12(a5), d0 */
    r->d[0] = d0;
    if (d0 > rd32(m, a5 - 0x5D06u)) {                        /* 0x0078D8..0x0078DC (no capture reaches it yet, not counted) */
        wr32(m, a5 - 0x5D06u, d0);
        r->d[1] = set_word(r->d[1], 0x4800u);
        r->d[2] = set_word(r->d[2], 0x4800u);
        r->d[1] = set_word(r->d[1], 0x4400u);
        r->a[0] = 0x0061C54Cu;
        r->d[0] = rd32(m, a5 - 0x5D06u);
        return Gl_001ED0(m, r);
    }

    r->a[7] += 4u;                                           /* 0x0078BA rts */
    return 0;
}

int Gl_0077C2(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000077C6u);                            /* 0x0077C2 jsr $7898(pc) */
    if (sGl_007898(m, r) < 0)
        return -1;

    push_long(m, r, 0x000077CAu);                            /* 0x0077C6 jsr $78bc(pc) */
    if (sGl_0078BC(m, r) < 0)
        return -1;

    push_long(m, r, 0x000077CEu);                            /* 0x0077CA jsr $78e2(pc) */
    if (Gl_0078E2(m, r) < 0)
        return -1;

    push_word(m, r, 1u);                                     /* 0x0077CE move.w #$1, -(a7) */
    push_long(m, r, 0x000077D8u);                            /* 0x0077D2 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000077D8u)
        return 0;

    /* 0x0077D8.. (no capture reaches past yield, not counted) */
    return -1;
}
