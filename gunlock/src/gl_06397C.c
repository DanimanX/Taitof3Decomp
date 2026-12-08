/* ROM 0x06397C: integrator + sprite emitter for the A4 object. It eases the
 * horizontal velocity A4+0x18 towards A4+0x7C, clamps it to +-0x700 and
 * applies it to the X position A4+8; builds the sprite's angle/scale word D6
 * out of |velocity| and starts the emitter at 0x0639FE:
 *
 *   0x0639FE gate A5-0x5CE4 -> 0x063754 (outside this routine)
 *   0x063A06 the A4+0x64 countdown: >= 0 copies A4+0x68/6C into A4+0x28 and
 *            reads the new corner pair through the memory-indirect
 *            movem.l (0x063A16); < 0 eases A4+0x28/2C towards 0 by 0x10
 *   0x063AA8 the D2/D3 pixel delta: positions, add.w into the 32 sprite
 *            attribute words at A4+0x80, then the 4-word record at A4+0x60
 *   0x063AF2 lea $63afc(pc),a0 ; jmp $2947A  -> queue the 0x063AFC callback
 *            (tail jump: 0x2947A's rts returns to our caller)
 */
#include "gl_auto.h"

int Gl_06397C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, d3, d4, d5, d6;
    uint32_t a0, a3, p;
    uint16_t w;
    int i;

    /* 0x06397C..0x0639A8: ease A4+0x18 towards A4+0x7C, clamp to +-0x700 */
    d1 = rd32(m, a4 + 0x007Cu);                     /* 0x06397C move.l $7c(a4),d1 */
    d0 = rd32(m, a4 + 0x0018u);                     /* 0x063980 move.l $18(a4),d0 */
    d1 -= d0;                                       /* 0x063984 sub.l d0,d1 */
    d1 = (uint32_t)((int32_t)d1 >> 4);              /* 0x063986 asr.l #$4,d1 */
    d0 += d1;                                       /* 0x063988 add.l d1,d0 */
    if ((int32_t)d0 > 0x700) {                      /* 0x06398A cmpi.l #$700,d0 ; 0x063990 ble */
        d0 = 0x00000700u;                           /* 0x063992 move.l #$700,d0 */
    } else if ((int32_t)d0 < (int32_t)0xFFFFF900u) { /* 0x06399A cmpi.l #$fffff900 ; 0x0639A0 bge */
        d0 = 0xFFFFF900u;                           /* 0x0639A2 move.l #$fffff900,d0 */
    }
    wr32(m, a4 + 0x0018u, d0);                      /* 0x0639A8 move.l d0,$18(a4) */
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + d0); /* 0x0639AC add.l d0,$8(a4) */
    r->d[0] = d0;
    r->d[1] = d1;

    d6 = rd32(m, a4 + 0x0018u);                     /* 0x0639B0 move.l $18(a4),d6 */
    if ((int32_t)d6 < 0) {                          /* 0x0639B4 bpl.b */
        d6 = (uint32_t)(-(int32_t)d6);              /* 0x0639B6 neg.l d6 */
    }
    d6 += 0x00000080u;                              /* 0x0639B8 addi.l #$80,d6 */
    d6 = (uint32_t)(-(int32_t)d6);                  /* 0x0639BE neg.l d6 */
    d6 = (d6 & 0xFFFF0000u)
       | (uint32_t)(uint16_t)((int16_t)(d6 & 0xFFFFu) >> 3); /* 0x0639C0 asr.w #$3,d6 */
    d6 = (d6 & 0xFFFF0000u)
       | (uint16_t)((d6 & 0xFFFFu) + 0x0100u);      /* 0x0639C2 addi.w #$100,d6 */
    w = (uint16_t)(d6 & 0xFFFFu);                   /* 0x0639C6 move.w d6,d0 */
    w = (uint16_t)(w >> 3);                         /* 0x0639C8 lsr.w #$3,d0 */
    d6 = (d6 & 0xFFFF0000u) | (uint16_t)((d6 & 0xFFFFu) - w);  /* 0x0639CA sub.w d0,d6 */
    d6 = (d6 & 0xFFFF0000u) | (uint16_t)((d6 & 0xFFFFu) << 8); /* 0x0639CC lsl.w #$8,d6 */
    r->d[7] = 0x00000001u;                          /* 0x0639CE moveq #$1,d7 */
    r->d[6] = d6;
    /* 0x0639D0 bra.w $639fe */

    if (rd16(m, a5 - 0x5CE4u) != 0u) {              /* 0x0639FE tst.w -$5ce4(a5) ; 0x063A02 bne.w */
        return -1;                                  /* 0x063754: outside this routine, not translated */
    }

    if ((rd16(m, a4 + 0x0064u) & 0x8000u) == 0u) {  /* 0x063A06 tst.w $64(a4) ; 0x063A0A bmi */
        /* 0x063A0C */
        wr16(m, a4 + 0x0064u, (uint16_t)(rd16(m, a4 + 0x0064u) - 1u));
        d0 = rd32(m, a4 + 0x0068u);                 /* 0x063A10 movem.l $68(a4),d0-d1 */
        d1 = rd32(m, a4 + 0x006Cu);
        /* 0x063A16 movem.l ([$30,a4]),d2-d3 : memory-indirect (ext 0x0161 + bd 0x0030) */
        p = rd32(m, a4 + 0x0030u);
        d2 = rd32(m, p);
        d3 = rd32(m, p + 4u);
        wr32(m, a4 + 0x0068u, d2);                  /* 0x063A1E movem.l d2-d3,$68(a4) */
        wr32(m, a4 + 0x006Cu, d3);
        d2 -= d0;                                   /* 0x063A24 sub.l d0,d2 */
        d3 -= d1;                                   /* 0x063A26 sub.l d1,d3 */
        wr32(m, a4 + 0x0028u, d2);                  /* 0x063A28 movem.l d2-d3,$28(a4) */
        wr32(m, a4 + 0x002Cu, d3);
        w = rd16(m, a4 + 0x0024u);                  /* 0x063A2E movem.w $24(a4),d0-d1 */
        d0 = (uint32_t)(int32_t)(int16_t)w;
        w = rd16(m, a4 + 0x0026u);
        d1 = (uint32_t)(int32_t)(int16_t)w;
        r->d[0] = d0;                               /* 0x063A2E movem.w $24(a4),d0-d1 */
        d2 = (d2 & 0xFFFF0000u) | rd16(m, a4 + 0x0069u); /* 0x063A34 move.w $69(a4),d2 */
        d3 = (d3 & 0xFFFF0000u) | rd16(m, a4 + 0x006Du); /* 0x063A38 move.w $6d(a4),d3 */
        wr16(m, a4 + 0x0024u, (uint16_t)d2);        /* 0x063A3C movem.w d2-d3,$24(a4) */
        wr16(m, a4 + 0x0026u, (uint16_t)d3);
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) - (d0 & 0xFFFFu)); /* 0x063A42 sub.w d0,d2 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((d3 & 0xFFFFu) - (d1 & 0xFFFFu)); /* 0x063A44 sub.w d1,d3 */
        /* 0x063A46 bra.b $63aa8 */
    } else {
        /* 0x063A48 */
        d4 = rd32(m, a4 + 0x0028u);                 /* 0x063A48 movem.l $28(a4),d4-d5 */
        d5 = rd32(m, a4 + 0x002Cu);
        if (d4 != 0u) {                             /* 0x063A4E tst.l d4 ; 0x063A50 beq */
            if ((int32_t)d4 >= 0) {                 /* 0x063A52 bmi */
                d4 -= 0x10u;                        /* 0x063A54 subi.l #$10,d4 */
                if ((int32_t)d4 < 0) {              /* 0x063A5A bpl */
                    d4 = 0u;                        /* 0x063A66 moveq #$0,d4 */
                }
            } else {
                d4 += 0x10u;                        /* 0x063A5E addi.l #$10,d4 */
                if ((int32_t)d4 >= 0) {             /* 0x063A64 bmi */
                    d4 = 0u;                        /* 0x063A66 moveq #$0,d4 */
                }
            }
        }
        if (d5 != 0u) {                             /* 0x063A68 tst.l d5 ; 0x063A6A beq */
            if ((int32_t)d5 >= 0) {                 /* 0x063A6C bmi */
                d5 -= 0x10u;                        /* 0x063A6E subi.l #$10,d5 */
                if ((int32_t)d5 < 0) {              /* 0x063A74 bpl */
                    d5 = 0u;                        /* 0x063A80 moveq #$0,d5 */
                }
            } else {
                d5 += 0x10u;                        /* 0x063A78 addi.l #$10,d5 */
                if ((int32_t)d5 >= 0) {             /* 0x063A7E bmi */
                    d5 = 0u;                        /* 0x063A80 moveq #$0,d5 */
                }
            }
        }
        wr32(m, a4 + 0x0028u, d4);                  /* 0x063A82 movem.l d4-d5,$28(a4) */
        wr32(m, a4 + 0x002Cu, d5);
        r->d[4] = d4;                               /* 0x063A48 movem.l $28(a4),d4-d5 + the easing */
        r->d[5] = d5;
        d2 = rd32(m, a4 + 0x0068u);                 /* 0x063A88 movem.l $68(a4),d2-d3 */
        d3 = rd32(m, a4 + 0x006Cu);
        d0 = d2;                                    /* 0x063A8E move.l d2,d0 */
        d1 = d3;                                    /* 0x063A90 move.l d3,d1 */
        d0 = (uint32_t)((int32_t)d0 >> 8);          /* 0x063A92 asr.l #$8,d0 */
        d1 = (uint32_t)((int32_t)d1 >> 8);          /* 0x063A94 asr.l #$8,d1 */
        r->d[0] = d0;                               /* 0x063A92 asr.l #$8,d0 */
        d2 += d4;                                   /* 0x063A96 add.l d4,d2 */
        d3 += d5;                                   /* 0x063A98 add.l d5,d3 */
        wr32(m, a4 + 0x0068u, d2);                  /* 0x063A9A movem.l d2-d3,$68(a4) */
        wr32(m, a4 + 0x006Cu, d3);
        d2 = (uint32_t)((int32_t)d2 >> 8);          /* 0x063AA0 asr.l #$8,d2 */
        d3 = (uint32_t)((int32_t)d3 >> 8);          /* 0x063AA2 asr.l #$8,d3 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) - (d0 & 0xFFFFu)); /* 0x063AA4 sub.w d0,d2 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((d3 & 0xFFFFu) - (d1 & 0xFFFFu)); /* 0x063AA6 sub.w d1,d3 */
    }

    /* 0x063AA8 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)(d2 & 0xFFFFu); /* 0x063AA8 ext.l d2 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)(d3 & 0xFFFFu); /* 0x063AAA ext.l d3 */
    d2 = r->d[2] << 8;                              /* 0x063AAC asl.l #$8,d2 */
    d3 = r->d[3] << 8;                              /* 0x063AAE asl.l #$8,d3 */
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + d2); /* 0x063AB0 add.l d2,$8(a4) */
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + d3); /* 0x063AB4 add.l d3,$c(a4) */
    d2 = (uint32_t)((int32_t)d2 >> 8);              /* 0x063AB8 asr.l #$8,d2 */
    d3 = (uint32_t)((int32_t)d3 >> 8);              /* 0x063ABA asr.l #$8,d3 */

    r->d[1] = 0x0000001Fu;                          /* 0x063ABC moveq #$1f,d1 */
    a0 = a4 + 0x0080u;                              /* 0x063ABE lea $80(a4),a0 */
    for (i = 0x1F; i >= 0; i--) {
        wr16(m, a0, (uint16_t)(rd16(m, a0) + (uint16_t)d2)); /* 0x063AC2 add.w d2,(a0)+ */
        a0 += 2u;
        wr16(m, a0, (uint16_t)(rd16(m, a0) + (uint16_t)d3)); /* 0x063AC4 add.w d3,(a0)+ */
        a0 += 2u;
        a0 += 4u;                                   /* 0x063AC6 lea $4(a0),a0 */
        /* 0x063ACA dbra d1 */
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;    /* 0x063ACA dbra d1 ends at $FFFF */

    a3 = rd32(m, a4 + 0x0060u);                     /* 0x063ACE movea.l $60(a4),a3 */
    a3 += 8u;                                       /* 0x063AD2 lea $8(a3),a3 */
    if (a3 >= a4 + 0x0180u) {                       /* 0x063AD6 lea $180(a4),a0 ; 0x063ADA cmpa.l ; 0x063ADC bcs */
        a3 = a4 + 0x0080u;                          /* 0x063ADE lea $80(a4),a3 */
    }
    wr32(m, a4 + 0x0060u, a3);                      /* 0x063AE2 move.l a3,$60(a4) */
    wr16(m, a3, rd16(m, a4 + 0x0009u));             /* 0x063AE6 move.w $9(a4),(a3)+ */
    a3 += 2u;
    wr16(m, a3, rd16(m, a4 + 0x000Du));             /* 0x063AEA move.w $d(a4),(a3)+ */
    a3 += 2u;
    wr16(m, a3, (uint16_t)r->d[7]);                 /* 0x063AEE move.w d7,(a3)+ */
    a3 += 2u;
    wr16(m, a3, (uint16_t)r->d[6]);                 /* 0x063AF0 move.w d6,(a3)+ */
    a3 += 2u;
    r->a[3] = a3;
    r->a[0] = 0x00063AFCu;                          /* 0x063AF2 lea $63afc(pc),a0 */
    if (Gl_02947A(m, r) < 0) {                      /* 0x063AF6 jmp $2947a.l (tail) */
        return -1;
    }
    return 0;                                       /* its rts pops our return address */
}
