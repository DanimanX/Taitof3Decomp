/* ROM 0x0A77FE: attract/ending starfield cutscene task; respawns tasks via 0x0016A0, resets display layers via 0x00276A (0x0028AE), and yields via 0x0014F2. */
#include "gl_auto.h"

/* ROM 0x0016A0: kill tasks with ID stack arg1 and allocate a new TCB slot. */
static int sGl_0016A0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t id = rd16(m, r->a[7] + 4u);                        /* 0x0016A0 move.w $4(a7), -(a7) */
    uint32_t slot;

    push_word(m, r, id);
    push_long(m, r, 0x000016A8u);                               /* 0x0016A4 jsr $152c(pc) */
    if (Gl_00152C(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                              /* 0x0016A8 addq.l #$2, a7 */
    r->sr |= 0x0700u;                                           /* 0x0016AA ori.w #$700, sr */
    push_long(m, r, r->a[6]);                                   /* 0x0016AE move.l a6, -(a7) */

    for (slot = 0x00412E00u; slot >= 0x00410000u; slot -= 0x200u) { /* 0x0016B0..0x0016C4 */
        if (rd16(m, slot) == 0u) {                              /* 0x0016B6..0x0016B8 */
            uint32_t a6 = slot;
            uint32_t a0;
            uint16_t d0w;

            push_word(m, r, (uint16_t)r->d[0]);                 /* 0x00165E move.w d0, -(a7) */
            d0w = rd16(m, r->a[7] + 0x0Au);                     /* 0x001660 move.w $a(a7), d0 */
            push_long(m, r, r->a[0]);                           /* 0x001664 move.l a0, -(a7) */
            wr16(m, a6, 0xFF01u);                               /* 0x001666 move.w #$ff01, (a6)+ */
            a6 += 2u;
            a0 = a6 + 0x1BAu;                                   /* 0x00166A lea.l $1ba(a6), a0 */
            wr32(m, a6, a0);                                    /* 0x00166E move.l a0, (a6)+ */
            a6 += 4u;
            wr16(m, a6, d0w);                                   /* 0x001670 move.w d0, (a6) */
            wr32(m, a6 + 0x0Cu, 0xABCDABCDu);                   /* 0x001672 move.l #$abcdabcd, $c(a6) */
            a0 += 0x3Cu;                                        /* 0x00167A lea.l $3c(a0), a0 */
            wr32(m, a0 - 8u, 0x00408000u);                      /* 0x00167E move.l #$408000, -$8(a0) */
            d0w = (uint16_t)(d0w << 2);                         /* 0x001686 lsl.w #$2, d0 */
            wr32(m, a0, rd32(m, 0x00001746u + (int32_t)(int16_t)d0w)); /* 0x001688..0x00168C */
            a0 += 4u;
            wr32(m, a0, rd32(m, r->a[7] + 0x10u));              /* 0x001690 move.l $10(a7), (a0) */

            r->a[0] = rd32(m, r->a[7]);                         /* 0x001694 movea.l (a7)+, a0 */
            r->a[7] += 4u;
            r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));      /* 0x001696 move.w (a7)+, d0 */
            r->a[7] += 2u;
            r->a[6] = rd32(m, r->a[7]);                         /* 0x001698 movea.l (a7)+, a6 */
            r->a[7] += 4u;
            r->sr &= 0xF0FFu;                                   /* 0x00169A andi.w #$f0ff, sr */
            r->a[7] += 4u;                                      /* 0x00169E rts */
            return 0;
        }
    }

    /* 0x0016C6..0x0016CE (no capture reaches it yet, not counted) */
    return -1;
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

int Gl_0A77FE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000A7804u);                               /* 0x0A77FE jsr $16a0.l */
    if (sGl_0016A0(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                              /* 0x0A7804 addq.l #$2, a7 */

    push_word(m, r, 7u);                                        /* 0x0A7806 move.w #$7, -(a7) */
    push_long(m, r, 0x000A7810u);                               /* 0x0A780A jsr $16a0.l */
    if (sGl_0016A0(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                              /* 0x0A7810 addq.l #$2, a7 */

    push_long(m, r, 0x000A7816u);                               /* 0x0A7812 jsr $276a.w */
    if (sGl_00276A(m, r) < 0)
        return -1;
    if (r->pc != 0x000A7816u)
        return 0;

    /* 0x0A7816..0x0A7BBC (no capture resumes past the first yield yet, not counted) */
    return -1;
}
