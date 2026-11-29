/* ROM 0x003136: run the per-type effect handler for the table row whose index
 * is the stack word at SP+4: A0 = *(A5-0x7EB4)[index], the row's first byte
 * selects one of the five 0x0A/0x0A/0x42/0x7E/0x7E word offsets at 0x316E, and
 * the handler is entered at 0x316E + offset with A0 = row+1. The DPRAM word at
 * 0xC00480 is halved across the handler (bit 0 is dropped when it is written
 * back doubled). */
#include "ea_auto.h"

/* ROM 0x3178: for the row's second byte, look the entry up in the byte table at
 * A5-0x7EAC; when it is set, clear it and queue the 0x0486/0x0382 sound records
 * built from that byte. */
static void s_3178(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0 = 0u, d2 = r->d[2];
    uint32_t a2;
    uint8_t v;

    d0 = rd8(m, a0);                                   /* 0x00317A move.b (a0),d0 */
    d0 = (d0 & 0xFFFFFF00u) | (d0 & 0x7Fu);            /* 0x00317C andi.b #$7f,d0 */
    a2 = a5 - 0x7EACu;                                 /* 0x003180 lea.l -$7eac(a5),a2 */
    v = rd8(m, a2 + (uint16_t)d0);                     /* 0x003184 move.b (a2,d0.w),d2 */
    d2 = (d2 & 0xFFFFFF00u) | v;
    r->d[0] = d0;
    r->d[2] = d2;
    if (v == 0u) {                                     /* 0x003188 beq $31ae */
        r->a[7] += 4u;                                 /* 0x0031AE rts */
        return;
    }
    wr8(m, a2 + (uint16_t)d0, 0u);                     /* 0x00318A clr.b (a2,d0.w) */

    a2 = a5 - 0x7E2Cu;                                 /* 0x00318E lea.l -$7e2c(a5),a2 */
    wr16(m, a2, 0x0486u);                              /* 0x003192 move.w #$486,(a2)+ */
    a2 += 2u;
    wr8(m, a2, (uint8_t)d2);                           /* 0x003196 move.b d2,(a2)+ */
    a2 += 1u;
    wr8(m, a2, 0u);                                    /* 0x003198 move.b #$0,(a2)+ */
    a2 += 1u;
    push_long(m, r, 0x0031A0u);                        /* 0x00319C bsr.w $2e8c */
    Ea_002E8C(m, r);
    r->a[2] = a2;

    a2 = a5 - 0x7E2Cu;                                 /* 0x0031A0 lea.l -$7e2c(a5),a2 */
    wr16(m, a2, 0x0382u);                              /* 0x0031A4 move.w #$382,(a2)+ */
    a2 += 2u;
    wr8(m, a2, (uint8_t)d2);                           /* 0x0031A8 move.b d2,(a2)+ */
    a2 += 1u;
    push_long(m, r, 0x0031AEu);                        /* 0x0031AA bsr.w $2e8c */
    Ea_002E8C(m, r);
    r->a[2] = a2;

    r->a[7] += 4u;                                     /* 0x0031AE rts */
}

/* ROM 0x0031B0: consume one pending entry of the request table indexed by the
 * object bytes at (A0)/(A0+2): if the word slot at A5-0x6152+idx*2 is set and
 * the byte slot at A5-0x6171+idx is non-zero, clear both and stage a 0x058F
 * message (index, sub-index, saved byte) at A5-0x7E2C, then flush it with the
 * 0x002E8C queue copy. (Table entry 2 of the 0x316E dispatch.) */
static void s_31B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a2, a3;
    uint32_t d0 = 0u;
    int32_t idx;

    r->d[0] = 0u;                                     /* 0x0031B0 moveq #$0,d0 */
    d0 = rd8(m, a0);                                  /* 0x0031B2 move.b (a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d0 & 0xFFu);

    d0 = (uint16_t)(d0 - 1u);                         /* 0x0031B4 subi.w #$1,d0 */
    d0 = (uint16_t)(d0 << 3);                         /* 0x0031B8 asl.w #$3,d0 */

    /* 0x0031BA add.b $2(a0),d0 */
    d0 = (d0 & ~0xFFu) | ((d0 + rd8(m, a0 + 2u)) & 0xFFu);
    r->d[0] = d0;

    idx = (int32_t)(int16_t)(uint16_t)d0;              /* d0.w sign-extended */

    a3 = a5 + (uint32_t)(int32_t)(int16_t)0x9EAEu + (uint32_t)(idx * 2); /* 0x0031BE */
    if (rd16(m, a3) == 0u) {                          /* 0x0031C4 tst.w (a3) ; beq */
        r->a[3] = a3;
        r->a[7] += 4u;
        return;
    }

    a2 = a5 + (uint32_t)(int32_t)(int16_t)0x9E8Fu + (uint32_t)idx; /* 0x0031C8 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a2);             /* 0x0031CE move.b (a2),d0 */
    r->d[0] = d0;
    if ((d0 & 0xFFu) == 0u) {                         /* 0x0031D0 beq */
        r->a[2] = a2;
        r->a[3] = a3;
        r->a[7] += 4u;
        return;
    }

    wr16(m, a3, 0u);                                  /* 0x0031D2 clr.w (a3) */
    wr8(m, a2, 0u);                                   /* 0x0031D4 clr.b (a2) */

    a2 = a5 - 0x7E2Cu;                                /* 0x0031D6 lea.l -$7e2c(a5),a2 */
    wr16(m, a2, 0x058Fu);                             /* 0x0031DA move.w #$58f,(a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                           /* 0x0031DE move.b (a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));                      /* 0x0031E0 move.b $2(a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, (uint8_t)d0);                          /* 0x0031E4 move.b d0,(a2)+ */
    a2 += 1u;

    push_long(m, r, 0x0031ECu);                       /* 0x0031E6 bsr.w $2e8c */
    Ea_002E8C(m, r);

    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;                                    /* 0x0031EA rts */
    }

int Ea_003136(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2], a3 = r->a[3];
    uint32_t a1v, ofs;

    /* 0x003136 movem.l d0-d2/a0-a3,-(a7) */
    r->a[7] = sp - 28u;
    wr32(m, sp - 28u, d0);
    wr32(m, sp - 24u, d1);
    wr32(m, sp - 20u, d2);
    wr32(m, sp - 16u, a0);
    wr32(m, sp - 12u, a1);
    wr32(m, sp - 8u, a2);
    wr32(m, sp - 4u, a3);

    d0 = (d0 & 0xFFFF0000u) | rd16(m, sp + 4u);        /* 0x00313A move.w $20(a7),d0 */
    a1v = 0x00C00000u;                                 /* 0x00313E lea.l $c00000.l,a1 */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a1v + 0x0480u);  /* 0x003144 move.w $480(a1),d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 >> 1); /* 0x003148 lsr.w #1,d1 */

    a0 = rd32(m, a5 - 0x7EB4u);                        /* 0x00314A movea.l -$7eb4(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)(((int32_t)(int16_t)(uint16_t)d0) * 4)); /* 0x00314E */

    d0 = 0u;                                           /* 0x003152 moveq #$0,d0 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a0);              /* 0x003154 move.b (a0)+,d0 */
    a0 += 1u;
    ofs = (uint16_t)d0;
    /* 0x003156 move.w $316e(pc,d0.w*2),d0 -- five-entry word table at 0x316E */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, 0x0000316Eu + (uint32_t)(((int32_t)(int16_t)ofs) * 2));

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1v;                                     /* A1 = the 0xC00000 DPRAM base */
    push_long(m, r, 0x003162u);                        /* 0x00315E jsr $316e(pc,d0.w) */
    if ((uint16_t)d0 == 0x000Au)
        s_3178(m, r);                                  /* idx 0/1 -> 0x3178 */
    else if ((uint16_t)d0 == 0x0042u)
        s_31B0(m, r);                         /* idx 2 -> 0x31B0 */
    else
        r->a[7] += 4u;                                 /* idx 3/4 -> 0x31EC bare rts */

    d1 = r->d[1];
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 * 2u); /* 0x003162 add.w d1,d1 */
    wr16(m, a1v + 0x0480u, (uint16_t)d1);              /* 0x003164 move.w d1,$480(a1) */

    /* 0x003168 movem.l (a7)+,d0-d2/a0-a3 */
    r->d[0] = rd32(m, sp - 28u);
    r->d[1] = rd32(m, sp - 24u);
    r->d[2] = rd32(m, sp - 20u);
    r->a[0] = rd32(m, sp - 16u);
    r->a[1] = rd32(m, sp - 12u);
    r->a[2] = rd32(m, sp - 8u);
    r->a[3] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                                 /* 0x00316C rts */
    return 0;
}
