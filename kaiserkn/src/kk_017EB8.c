/* ROM 0x017EB8: set move id D7=0x5B and fall into 0x017ED4 (init anim 0x60, play SFX 0x59/0xAD, clear velocities, step the animation in 0x0066DE, one frame wait each turn). */
#include "kk_auto.h"

int Kk_017EB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x00017EB8u: break;
    case 0x00017F38u: goto L_017F2E;
    default: return -1;
    }

    r->d[7] = set_word(r->d[7], 0x005Bu);          /* 0x017EB8 move.w #$5b, d7 */
    /* 0x017EBC bra.b $17ed4 */
    wr16(m, a2 + 0x5Au, 0x0060u);                  /* 0x017ED4 move.w #$60, $5a(a2) */
    push_long(m, r, 0x00017EDEu);                  /* 0x017EDA jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0)
        return -1;
    push_long(m, r, r->d[0]);                      /* 0x017EDE movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0059u);          /* 0x017EE2 move.w #$59, d0 */
    push_long(m, r, 0x00017EECu);                  /* 0x017EE6 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                    /* 0x017EEC movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                      /* 0x017EF0 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00ADu);          /* 0x017EF4 move.w #$ad, d0 */
    push_long(m, r, 0x00017EFEu);                  /* 0x017EF8 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                    /* 0x017EFE movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr32(m, a2 + 0x34u, 0u);                       /* 0x017F02 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                       /* 0x017F06 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                       /* 0x017F0A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                       /* 0x017F0E clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0005u);                  /* 0x017F12 move.w #$5, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                       /* 0x017F18 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                       /* 0x017F1C clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                  /* 0x017F20 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                       /* 0x017F26 clr.w $54(a2) */
    push_long(m, r, 0x00017F2Eu);                  /* 0x017F2A jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0)
        return -1;

L_017F2E:
    while (rd16(m, a2 + 0x5Eu) == 0u) {            /* 0x017F2E tst.w $5e(a2) ; bne.b $17f3a */
        push_long(m, r, 0x00017F38u);              /* 0x017F34 jsr $66de.w */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0)
            return -1;
        if (r->pc == 0x000A86u) return 0;          /* yielded: the task resumes at 0x017F38 */
    }

    r->pc = 0x00017F3Au;                           /* 0x017F32 bne.b $17f3a */
    return Kk_017ED4(m, r);                        /* goes on there */
}
