/* ROM 0x02036C: task that spawns and animates three projectile/effect slots at A4+0, +0x10, +0x20. */
#include "kk_auto.h"

/* ROM 0x02045A: build draw arguments for slot A3 and tail-jump to 0x003E34. */
static int draw_slot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3];
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x0Eu));               /* 0x02045A */
    r->d[2] = set_word(r->d[2], rd16(m, a3 + 2u) + rd16(m, a2 + 4u)
                                + rd16(m, a3 + 6u));                /* 0x02045E..0x020466 */
    r->d[3] = set_word(r->d[3], rd16(m, a3 + 4u));                  /* 0x02046A */
    r->d[4] = set_word(r->d[4], rd16(m, a3 + 8u));                  /* 0x02046E */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                    /* 0x020472 swap */
    r->d[4] = set_word(r->d[4], 0x000Fu);                           /* 0x020474 */
    r->d[5] = set_word(r->d[5], 0x000Eu | rd16(m, a2 + 0x0Cu));     /* 0x020478, 0x02047C */
    return Kk_003E34(m, r);                                         /* 0x020480 jmp $3e34.w */
}

int Kk_02036C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2, a3, a4;

    switch (r->pc) {
    case 0x02036Cu: goto L_02036C;
    case 0x0203D0u: goto L_0203D0;
    default: return -1;
    }

L_02036C:
    a2 = r->a[2]; a3 = r->a[3]; a4 = r->a[4];
    wr16(m, a3 + 6u, 0x0018u);                                      /* 0x02036C */
    wr8(m, a3, 0x0Au);                                              /* 0x020372 */
    a3 = a4 + 0x20u;                                                /* 0x020376 */
    r->a[3] = a3;
    wr32(m, a3 + 0x0Au, r->a[0]);                                   /* 0x02037A */
    wr16(m, a3 + 4u, 0x0060u);                                      /* 0x02037E */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 8u));                  /* 0x020384 */
    wr16(m, a3 + 4u, (uint16_t)(rd16(m, a3 + 4u) + r->d[0]));       /* 0x020388 */
    wr16(m, a3 + 8u, 0xFFFFu);                                      /* 0x02038C */
    wr16(m, a3 + 6u, 0xFFE8u);                                      /* 0x020392 */
    wr8(m, a3, 0x14u);                                              /* 0x020398 */
L_02039C:
    r->a[3] = r->a[4];                                              /* 0x02039C */
    push_long(m, r, 0x0203A2u);                                     /* 0x02039E */
    if (Kk_0203EC(m, r) < 0) return -1;
    r->a[3] = r->a[4] + 0x10u;                                      /* 0x0203A2 */
    push_long(m, r, 0x0203AAu);                                     /* 0x0203A6 */
    if (Kk_0203EC(m, r) < 0) return -1;
    r->a[3] = r->a[4] + 0x20u;                                      /* 0x0203AA */
    push_long(m, r, 0x0203B2u);                                     /* 0x0203AE */
    if (Kk_0203EC(m, r) < 0) return -1;
L_0203B2:
    r->a[3] = r->a[4];                                              /* 0x0203B2 */
    push_long(m, r, 0x0203B8u);                                     /* 0x0203B4 */
    if (draw_slot(m, r) < 0) return -1;
    r->a[3] = r->a[4] + 0x10u;                                      /* 0x0203B8 */
    push_long(m, r, 0x0203C0u);                                     /* 0x0203BC */
    if (draw_slot(m, r) < 0) return -1;
    r->a[3] = r->a[4] + 0x20u;                                      /* 0x0203C0 */
    push_long(m, r, 0x0203C8u);                                     /* 0x0203C4 */
    if (draw_slot(m, r) < 0) return -1;
    push_word(m, r, 1u);                                            /* 0x0203C8 */
    push_long(m, r, 0x0203D0u);                                     /* 0x0203CC */
    r->pc = 0x000A86u;
    return 0;

L_0203D0:
    r->a[7] += 2u;                                                  /* 0x0203D0 */
    if (rd8(m, r->a[5] + 0x13A9u) & 1u)                             /* 0x0203D2, 0x0203D8 */
        goto L_0203B2;
    if ((rd8(m, r->a[2] + 2u) & 0x10u) &&                           /* 0x0203DA, 0x0203E0 */
        (int16_t)rd16(m, r->a[2] + 0x88u) > 0)                      /* 0x0203E2, 0x0203E6 */
        goto L_02039C;
    push_long(m, r, 0x000203ECu);                    /* 0x0203E8 jsr $cfe.w (task ends) */
    r->pc = 0x00000CFEu;
    return 0;
}
