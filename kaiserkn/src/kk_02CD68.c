/* ROM 0x02CD68: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02CD68(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002CD98u: goto L_02CD98;
    case 0x0002CDD0u: goto L_02CDD0;
    case 0x0002CDE2u: goto L_02CDE2;
    case 0x0002CE16u: goto L_02CE16;
    case 0x0002CE28u: goto L_02CE28;
    default: goto L_02CD68;
    }

L_02CD68:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002C068u);             /* 0x02CD68 tst.l d6; 0x02CD6A bpl.w $2c068 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x0002CE8Cu);    /* 0x02CD6E cmpi.w #$6, $5c(a3); 0x02CD74 beq.w $2ce8c */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x0002D346u);  /* 0x02CD78 cmpi.w #$b, $5c(a3); 0x02CD7E beq.w $2d346 */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_02CD9A;          /* 0x02CD82 tst.l $3c(a3); 0x02CD86 bmi.b $2cd9a */
    push_long(m, r, 0x0002CD8Eu);                                        /* 0x02CD88 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02CD8E clr.w $58(a2) */
    push_long(m, r, 0x0002CD98u);                                        /* 0x02CD92 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02CD98:
    goto L_02CD68;                                                     /* 0x02CD98 bra.b $2cd68 */
L_02CD9A:
    if ((uint16_t)r->d[2] < 0x68u) goto L_02CDE6;                      /* 0x02CD9A cmpi.w #$68, d2; 0x02CD9E bcs.b $2cde6 */
L_02CDA0:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002C068u);             /* 0x02CDA0 tst.l d6; 0x02CDA2 bpl.w $2c068 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x0002CE8Cu);    /* 0x02CDA6 cmpi.w #$6, $5c(a3); 0x02CDAC beq.w $2ce8c */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x0002D346u);  /* 0x02CDB0 cmpi.w #$b, $5c(a3); 0x02CDB6 beq.w $2d346 */
    if ((uint16_t)r->d[2] <= 0x70u) goto L_02CDD2;                     /* 0x02CDBA cmpi.w #$70, d2; 0x02CDBE bls.b $2cdd2 */
L_02CDC0:
    push_long(m, r, 0x0002CDC6u);                                        /* 0x02CDC0 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02CDC6 clr.w $58(a2) */
    push_long(m, r, 0x0002CDD0u);                                        /* 0x02CDCA jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02CDD0:
    goto L_02CDA0;                                                     /* 0x02CDD0 bra.b $2cda0 */
L_02CDD2:
    if ((int16_t)r->d[3] > 0x54) goto L_02CDC0;                        /* 0x02CDD2 cmpi.w #$54, d3; 0x02CDD6 bgt.b $2cdc0 */
    r->d[0] = set_word(r->d[0], 0x1Au);                                /* 0x02CDD8 move.w #$1a, d0 */
    push_long(m, r, 0x0002CDE2u);                                        /* 0x02CDDC jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02CDE2:
    return leave(r, 0x0002C068u);                                        /* 0x02CDE2 bra.w $2c068 */
L_02CDE6:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002C068u);             /* 0x02CDE6 tst.l d6; 0x02CDE8 bpl.w $2c068 */
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) return leave(r, 0x0002CE8Cu);    /* 0x02CDEC cmpi.w #$6, $5c(a3); 0x02CDF2 beq.w $2ce8c */
    if (rd16(m, r->a[3] + 0x5Cu) == 0xBu) return leave(r, 0x0002D346u);  /* 0x02CDF6 cmpi.w #$b, $5c(a3); 0x02CDFC beq.w $2d346 */
    if ((uint16_t)r->d[2] <= 0x48u) goto L_02CE18;                     /* 0x02CE00 cmpi.w #$48, d2; 0x02CE04 bls.b $2ce18 */
L_02CE06:
    push_long(m, r, 0x0002CE0Cu);                                        /* 0x02CE06 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02CE0C clr.w $58(a2) */
    push_long(m, r, 0x0002CE16u);                                        /* 0x02CE10 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02CE16:
    goto L_02CDE6;                                                     /* 0x02CE16 bra.b $2cde6 */
L_02CE18:
    if ((int16_t)r->d[3] > 0x58) goto L_02CE06;                        /* 0x02CE18 cmpi.w #$58, d3; 0x02CE1C bgt.b $2ce06 */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x02CE1E move.w #$18, d0 */
    push_long(m, r, 0x0002CE28u);                                        /* 0x02CE22 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02CE28:
    return leave(r, 0x0002C068u);                                        /* 0x02CE28 bra.w $2c068 */
}
