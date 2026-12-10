/* ROM 0x0950AE: tick a 5-count state byte at A4+$3A, emitting a $3247C-tagged sample record through 0x29E7E */
#include "gl_auto.h"

/* 0x029E7E helper: signed word divide, 32-bit dividend / 16-bit divisor.
 * Quotient -> low word, remainder -> high word; on 16-bit overflow Dn unchanged. */
static void divs_w(uint32_t *dn, uint32_t divisor_reg)
{
    int64_t dividend = (int32_t)*dn;
    int64_t divisor  = (int16_t)(divisor_reg & 0xFFFFu);
    if (divisor == 0) return;                 /* trap case, never hit in game */
    int64_t quotient  = dividend / divisor;
    int64_t remainder = dividend % divisor;
    if (quotient >= -32768 && quotient <= 32767)
        *dn = ((uint32_t)(uint16_t)remainder << 16) | (uint16_t)quotient;
}

/* Callee 0x029E7E: push one sample record into the ring buffers at A5-0x2918 / A5-0x2914. */
static void callee_029E7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[6] = (uint32_t)(int16_t)rd16(m, a5 - 0x291Au);            /* 029E7E move.w */

    if ((int16_t)(r->d[6] & 0xFFFFu) >= 0x7F)                      /* 029E82 cmpi.w / 029E86 bge */
        goto early_exit;

    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 8);                   /* 029E8A asr.l #8 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) |                            /* 029E8C addi.w #0x100 */
              (((r->d[2] & 0xFFFFu) + 0x100u) & 0xFFFFu);

    if ((int16_t)(r->d[2] & 0xFFFFu) <= 0)                         /* 029E90 bmi / 029E92 beq */
        goto early_exit;

    r->d[0] -= rd32(m, a5 - 0x2968u);                              /* 029E94 sub.l */
    divs_w(&r->d[0], r->d[2]);                                     /* 029E98 divs.w */
    divs_w(&r->d[1], r->d[2]);                                     /* 029E9A divs.w */

    r->d[6] = (r->d[6] & 0xFFFF0000u) |                            /* 029E9C addq.w #1 */
              (((r->d[6] & 0xFFFFu) + 1u) & 0xFFFFu);
    wr16(m, a5 - 0x291Au, (uint16_t)r->d[6]);                      /* 029E9E move.w */

    r->a[1] = rd32(m, a5 - 0x2918u);                               /* 029EA2 movea.l */
    wr16(m, r->a[1], (uint16_t)r->d[6]); r->a[1] += 2;             /* 029EA6 move.w (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[2]); r->a[1] += 2;             /* 029EA8 move.w (a1)+ */
    wr32(m, a5 - 0x2918u, r->a[1]);                                /* 029EAA move.l */

    r->a[1] = rd32(m, a5 - 0x2914u);                               /* 029EAE movea.l */
    wr16(m, r->a[1], 0u);                  r->a[1] += 2;           /* 029EB2 clr.w (a1)+ */
    r->d[4] = 0;                                                   /* 029EB4 moveq #0 */
    wr16(m, r->a[1], (uint16_t)r->d[4]);   r->a[1] += 2;           /* 029EB6 move.w (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[3]);   r->a[1] += 2;           /* 029EB8 move.w (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[0]);   r->a[1] += 2;           /* 029EBA move.w (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[1]);   r->a[1] += 2;           /* 029EBC move.w (a1)+ */
    wr16(m, r->a[1], (uint16_t)r->d[5]);   r->a[1] += 2;           /* 029EBE move.w (a1)+ */
    wr32(m, r->a[1], r->a[0]);             r->a[1] += 4;           /* 029EC0 move.l (a1)+ */
    wr32(m, r->a[1], 0x3247Cu);            r->a[1] += 4;           /* 029EC2 move.l (a1)+ */
    wr32(m, a5 - 0x2914u, r->a[1]);                                /* 029EC8 move.l */

    r->a[7] += 4;                                                  /* 029ECC rts */
    return;

early_exit:
    r->d[0] = 0x7FF;                                               /* 029ECE move.w #0x7ff */
    r->d[1] = 0x7FF;                                               /* 029ED2 move.w #0x7ff */
    r->d[2] = 0xFFFFFFFFu;                                         /* 029ED6 move.w #-1 */
    r->a[7] += 4;                                                  /* 029EDA rts */
    return;
}

int Gl_0950AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((int8_t)rd8(m, a4 + 0x3Au) >= 5)                           /* 0950AE cmpi.b / 0950B4 bge */
        goto end;

    r->a[0] = 0xC467Eu;                                            /* 0950B6 lea.l */
    r->d[0] = rd32(m, a4 + 8u);                                    /* 0950BC movem.l d0-d2 */
    r->d[1] = rd32(m, a4 + 12u);
    r->d[2] = rd32(m, a4 + 16u);
    r->d[2] -= 0x200u;                                             /* 0950C2 subi.l */
    r->d[3] = 0x24u;                                               /* 0950C8 move.w */

    r->d[5] = (r->d[5] & 0xFFFFFF00u) |                            /* 0950CC tst.b / 0950D0 sne.b */
              (rd8(m, a4 + 0x41u) ? 1u : 0u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) |                            /* 0950D2 andi.w #5 */
              ((r->d[5] & 0xFFFFu) & 5u);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |                            /* 0950D6 add.b */
              (((r->d[5] & 0xFFu) + rd8(m, a4 + 0x3Au)) & 0xFFu);

    push_long(m, r, 0x0950E0u);                                    /* 0950DA jsr */
    callee_029E7E(m, r);

    if (rd8(m, a4 + 0x3Bu) != 0)                                   /* 0950E0 tst.b / 0950E4 bne */
        goto end;

    r->d[5] = rd8(m, a4 + 0x3Au);                                  /* 0950E6 moveq / 0950E8 move.b */
    wr8(m, a4 + 0x3Bu,                                             /* 0950EC move.b table(pc,d5) */
        rd8(m, 0x950FCu + (r->d[5] & 0xFFFFu)));
    wr8(m, a4 + 0x3Au,                                             /* 0950F2 addq.b #1 */
        (uint8_t)(rd8(m, a4 + 0x3Au) + 1u));

end:
    wr8(m, a4 + 0x3Bu,                                             /* 0950F6 subq.b #1 */
        (uint8_t)(rd8(m, a4 + 0x3Bu) - 1u));
    r->a[7] += 4;                                                  /* 0950FA rts */
    return 0;
}
