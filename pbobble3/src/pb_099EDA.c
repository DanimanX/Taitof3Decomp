/* ROM 0x099EDA: initialize object slot A4 (side D7, anim D0, timer D1<<5) and set next state (A6)=0x099EF4. */
#include "pb_auto.h"

/* ROM 0x099D92: populate object A4 position/flip fields from 0x099DDA[28(A4)] and init anim cursor from 0x099DEA[2A(A4)]. */
static int sub_099D92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = 0x00099DDAu;                      /* 0x099D92 lea.l $99dda(pc), a0 */
    uint16_t d0_w = (uint16_t)(rd16(m, a4 + 0x28u) << 3); /* 0x099D96..0x099D9A */
    int32_t idx = (int32_t)(int16_t)d0_w;
    uint32_t script;

    wr16(m, a4 + 0x08u, rd16(m, a0 + (uint32_t)idx + 0u)); /* 0x099D9C */
    wr16(m, a4 + 0x0Cu, rd16(m, a0 + (uint32_t)idx + 2u)); /* 0x099DA2 */
    wr16(m, a4 + 0x20u, rd16(m, a0 + (uint32_t)idx + 4u)); /* 0x099DA8 */
    wr16(m, a4 + 0x22u, rd16(m, a0 + (uint32_t)idx + 6u)); /* 0x099DAE */
    wr16(m, a4 + 0x0Au, 0u);                        /* 0x099DB4 clr.w $a(a4) */
    wr16(m, a4 + 0x0Eu, 0u);                        /* 0x099DB8 clr.w $e(a4) */
    wr32(m, a4 + 0x10u, 0u);                        /* 0x099DBC clr.l $10(a4) */

    a0 = 0x00099DEAu;                               /* 0x099DC0 lea.l $99dea(pc), a0 */
    d0_w = rd16(m, a4 + 0x2Au);                     /* 0x099DC4 move.w $2a(a4), d0 */
    script = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0_w * 4)); /* 0x099DC8 move.l (a0, d0.w*4), d0 */
    r->a[0] = a0;
    r->d[0] = script;

    push_long(m, r, a4);                            /* 0x099DCC move.l a4, -(a7) */
    push_long(m, r, script);                        /* 0x099DCE move.l d0, -(a7) */
    push_long(m, r, 0x00099DD6u);                   /* 0x099DD0 jsr $8a414.l */
    if (Pb_08A414(m, r) < 0) {
        return -1;
    }
    r->a[7] += 8u;                                  /* 0x099DD6 addq.w #$8, a7 */
    r->a[7] += 4u;                                  /* 0x099DD8 rts */
    return 0;
}

int Pb_099EDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d1_w = (uint16_t)((uint16_t)r->d[1] << 5); /* 0x099EE2 lsl.w #$5, d1 */

    wr16(m, a4 + 0x2Au, (uint16_t)r->d[0]);         /* 0x099EDA move.w d0, $2a(a4) */
    wr16(m, a4 + 0x28u, (uint16_t)r->d[7]);         /* 0x099EDE move.w d7, $28(a4) */
    r->d[1] = set_word(r->d[1], d1_w);
    wr16(m, a4 + 0x2Cu, d1_w);                      /* 0x099EE4 move.w d1, $2c(a4) */

    push_long(m, r, 0x00099EECu);                   /* 0x099EE8 bsr.w $99d92 */
    if (sub_099D92(m, r) < 0) {
        return -1;
    }

    wr32(m, r->a[6], 0x00099EF4u);                  /* 0x099EEC move.l #$99ef4, (a6) */
    r->a[7] += 4u;                                  /* 0x099EF2 rts */
    return 0;
}
