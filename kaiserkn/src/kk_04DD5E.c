/* ROM 0x04DD50: also translated in this file (lines with its addresses) */
/* ROM 0x04DD5E: scenery object with one frame, drawn always; init 0x04DD50. 0x04DD08 / 0x04DD16: only with A5+0x13A5 bit 0 set; 0x04DD2C / 0x04DD3A: only with it clear */
#include "kk_auto.h"

/* ROM 0x04DC16: add the position A6+0/+2 of the scenery object to D2/D3 and take away the scroll of its layer (A6+4), or its parallax row (A6+5) */
static int sKk_04DC16(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->d[1] = set_word(r->d[1], 0u);                                   /* 0x04DC16 clr.w d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[6] + 0x5u);        /* 0x04DC18..0x04DC1C move.b $5(a6), d1 ; bpl.b $4dc58 */
    if ((int8_t)((uint8_t)r->d[1]) >= 0) goto L_04DC58;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[6] + 0x4u);        /* 0x04DC1E move.b $4(a6), d1 */
    switch ((uint16_t)r->d[1]) {                                       /* 0x04DC22 jmp ([$5dc06, pc, d1.w * 4]) */
    case 0u: goto L_04DC28;
    case 1u: goto L_04DC38;
    case 2u: goto L_04DC28;
    case 3u: goto L_04DC48;
    default: return -1;
    }
L_04DC28:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, r->a[6]))); /* 0x04DC28 add.w (a6), d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, r->a[6] + 0x2u))); /* 0x04DC2A add.w $2(a6), d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 - 0x7EC4u))); /* 0x04DC2E sub.w -$7ec4(a5), d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, a5 - 0x7ECCu))); /* 0x04DC32 sub.w -$7ecc(a5), d3 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DC36 rts  */
    return 0;
L_04DC38:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, r->a[6]))); /* 0x04DC38 add.w (a6), d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, r->a[6] + 0x2u))); /* 0x04DC3A add.w $2(a6), d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 - 0x7ED4u))); /* 0x04DC3E sub.w -$7ed4(a5), d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, a5 - 0x7EDCu))); /* 0x04DC42 sub.w -$7edc(a5), d3 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DC46 rts  */
    return 0;
L_04DC48:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, r->a[6]))); /* 0x04DC48 add.w (a6), d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, r->a[6] + 0x2u))); /* 0x04DC4A add.w $2(a6), d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 - 0x7EB4u))); /* 0x04DC4E sub.w -$7eb4(a5), d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, a5 - 0x7EBCu))); /* 0x04DC52 sub.w -$7ebc(a5), d3 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DC56 rts  */
    return 0;
L_04DC58:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, r->a[6]))); /* 0x04DC58 add.w (a6), d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, r->a[6] + 0x2u))); /* 0x04DC5A add.w $2(a6), d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x00A0u)); /* 0x04DC5E subi.w #$a0, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 - 0x7EC4u))); /* 0x04DC62 sub.w -$7ec4(a5), d2 */
    r->d[2] = (uint32_t)((int32_t)(int16_t)rd16(m, a5 + 0x5694u + (uint32_t)(int32_t)(int16_t)r->d[1] * 2u) * (int32_t)(int16_t)r->d[2]); /* 0x04DC66 muls.w $5694(a5, d1.w * 2), d2 */
    r->d[2] = (uint32_t)(r->d[2] << 4);                                /* 0x04DC6C asl.l #$4, d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x04DC6E swap d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x00A0u)); /* 0x04DC70 addi.w #$a0, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, a5 - 0x7ECCu))); /* 0x04DC74 sub.w -$7ecc(a5), d3 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DC78 rts  */
    return 0;
}
/* ROM 0x04DBA4: draw the current frame of a scenery object when it is in the 320 pixels of the screen */
static int sKk_04DBA4(const f3mem_t *m, f3regs_t *r)
{

    push_long(m, r, 0x0004DBA8u);                                      /* 0x04DBA4 jsr $4dc16(pc) */
    if (sKk_04DC16(m, r) < 0) return -1;
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x4u));              /* 0x04DBA8 move.w $4(a2), d1 */
    r->d[0] = 0u;                                                      /* 0x04DBAC moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[6] + (uint32_t)(int32_t)(int16_t)r->d[1]); /* 0x04DBAE move.b (a6, d1.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[6] + 0x6u))); /* 0x04DBB2 add.w $6(a6), d0 */
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x04DBB6 move.w d0, -(a7) */
    r->a[0] = 0x000A3FC4u;                                             /* 0x04DBB8 lea.l $a3fc4.l, a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x00000004u + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x04DBBE move.w $4(a0, d0.w), d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, rd32(m, r->a[0] + 0x0u + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u) + 0x0u); /* 0x04DBC2 move.b ([a0, d0.w * 8]), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]);   /* 0x04DBC6 ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x04DBC8..0x04DBCA addq.w #$1, d0 ; beq.b $4dc02 */
    if ((uint16_t)r->d[0] == 0u) goto L_04DC02;
    if ((r->d[5] & 0x100u) == 0u) goto L_04DBEC;                       /* 0x04DBCC..0x04DBD0 btst.b #$8, d5 ; beq.b $4dbec */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4));   /* 0x04DBD2 lsl.w #$4, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x04DBD4 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x04DBD6 neg.w d0 */
    if ((int16_t)r->d[2] <= (int16_t)r->d[0]) goto L_04DC02;           /* 0x04DBD8..0x04DBDA cmp.w d0, d2 ; ble.b $4dc02 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));   /* 0x04DBDC neg.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0140u)); /* 0x04DBDE addi.w #$140, d1 */
    if ((int16_t)r->d[2] >= (int16_t)r->d[1]) goto L_04DC02;           /* 0x04DBE2..0x04DBE4 cmp.w d1, d2 ; bge.b $4dc02 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));                     /* 0x04DBE6 move.w (a7)+, d0 */
    r->a[7] += 2u;
    { const uint32_t ret = rd32(m, r->a[7]); if (Kk_003E3C(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x04DBE8 jmp $3e3c.w */
L_04DBEC:
    if ((int16_t)r->d[2] <= (int16_t)r->d[1]) goto L_04DC02;           /* 0x04DBEC..0x04DBEE cmp.w d1, d2 ; ble.b $4dc02 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4));   /* 0x04DBF0 lsl.w #$4, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x04DBF2 add.w d1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0140u)); /* 0x04DBF4 addi.w #$140, d0 */
    if ((int16_t)r->d[2] >= (int16_t)r->d[0]) goto L_04DC02;           /* 0x04DBF8..0x04DBFA cmp.w d0, d2 ; bge.b $4dc02 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));                     /* 0x04DBFC move.w (a7)+, d0 */
    r->a[7] += 2u;
    { const uint32_t ret = rd32(m, r->a[7]); if (Kk_003E3C(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x04DBFE jmp $3e3c.w */
L_04DC02:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));                     /* 0x04DC02 move.w (a7)+, d0 */
    r->a[7] += 2u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DC04 rts  */
    return 0;
}

int Kk_04DD5E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0004DD08u: goto L_04DD08;
    case 0x0004DD16u: goto L_04DD16;
    case 0x0004DD2Cu: goto L_04DD2C;
    case 0x0004DD3Au: goto L_04DD3A;
    case 0x0004DD50u: goto L_04DD50;
    default: goto L_04DD5E;
    }

L_04DD08:
    wr32(m, r->a[2] - 0xCu, 0x0004DD16u);                              /* 0x04DD08 move.l #$4dd16, -$c(a2) */
    push_long(m, r, 0x0004DD14u);                                      /* 0x04DD10 jsr $4dab2(pc) */
    if (Kk_04DAB2(m, r) < 0) return -1;
    goto L_04DD22;                                                     /* 0x04DD14 bra.b $4dd22 */
L_04DD16:
    r->a[6] = rd32(m, r->a[2] - 0x8u);                                 /* 0x04DD16 movea.l -$8(a2), a6 */
    r->a[4] = r->a[6];                                                 /* 0x04DD1A movea.l a6, a4 */
    r->a[4] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2]);           /* 0x04DD1C adda.w (a2), a4 */
    push_long(m, r, 0x0004DD22u);                                      /* 0x04DD1E jsr $4dc7c(pc) */
    r->pc = 0x0004DC7Cu;
    { const int k = Kk_04DC7C(m, r); if (k != 0) return k < 0 ? -1 : 0; } /* 1: the script went to a new handler, which has returned to our caller */
L_04DD22:
    if ((rd8(m, a5 + 0x13A5u) & 0x1u) != 0u) goto L_04DD6A;            /* 0x04DD22..0x04DD28 btst.b #$0, $13a5(a5) ; bne.b $4dd6a */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DD2A rts  */
    return 0;
L_04DD2C:
    wr32(m, r->a[2] - 0xCu, 0x0004DD3Au);                              /* 0x04DD2C move.l #$4dd3a, -$c(a2) */
    push_long(m, r, 0x0004DD38u);                                      /* 0x04DD34 jsr $4dab2(pc) */
    if (Kk_04DAB2(m, r) < 0) return -1;
    goto L_04DD46;                                                     /* 0x04DD38 bra.b $4dd46 */
L_04DD3A:
    r->a[6] = rd32(m, r->a[2] - 0x8u);                                 /* 0x04DD3A movea.l -$8(a2), a6 */
    r->a[4] = r->a[6];                                                 /* 0x04DD3E movea.l a6, a4 */
    r->a[4] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2]);           /* 0x04DD40 adda.w (a2), a4 */
    push_long(m, r, 0x0004DD46u);                                      /* 0x04DD42 jsr $4dc7c(pc) */
    r->pc = 0x0004DC7Cu;
    { const int k = Kk_04DC7C(m, r); if (k != 0) return k < 0 ? -1 : 0; } /* 1: the script went to a new handler, which has returned to our caller */
L_04DD46:
    if ((rd8(m, a5 + 0x13A5u) & 0x1u) == 0u) goto L_04DD6A;            /* 0x04DD46..0x04DD4C btst.b #$0, $13a5(a5) ; beq.b $4dd6a */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04DD4E rts  */
    return 0;
L_04DD50:
    wr32(m, r->a[2] - 0xCu, 0x0004DD5Eu);                              /* 0x04DD50 move.l #$4dd5e, -$c(a2) */
    push_long(m, r, 0x0004DD5Cu);                                      /* 0x04DD58 jsr $4dab2(pc) */
    if (Kk_04DAB2(m, r) < 0) return -1;
    goto L_04DD6A;                                                     /* 0x04DD5C bra.b $4dd6a */
L_04DD5E:
    r->a[6] = rd32(m, r->a[2] - 0x8u);                                 /* 0x04DD5E movea.l -$8(a2), a6 */
    r->a[4] = r->a[6];                                                 /* 0x04DD62 movea.l a6, a4 */
    r->a[4] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2]);           /* 0x04DD64 adda.w (a2), a4 */
    push_long(m, r, 0x0004DD6Au);                                      /* 0x04DD66 jsr $4dc7c(pc) */
    r->pc = 0x0004DC7Cu;
    { const int k = Kk_04DC7C(m, r); if (k != 0) return k < 0 ? -1 : 0; } /* 1: the script went to a new handler, which has returned to our caller */
L_04DD6A:
    r->d[2] = 0u;                                                      /* 0x04DD6A moveq #$0, d2 */
    r->d[3] = 0u;                                                      /* 0x04DD6C moveq #$0, d3 */
    r->d[4] = 0u;                                                      /* 0x04DD6E moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[6] + 0x8u));              /* 0x04DD70 move.w $8(a6), d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[6] + 0xAu));              /* 0x04DD74 move.w $a(a6), d5 */
    { const uint32_t ret = rd32(m, r->a[7]); if (sKk_04DBA4(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x04DD78 bra.w $4dba4 */
}
