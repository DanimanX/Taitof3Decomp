/* ROM 0x0C446C: kick one object script step. The RNG long at A5-0x785E picks
 * one of 32 directions; the two long sines at ROM 0x1C54 (one quarter turn
 * apart) become the X/Y speeds at A2+0x10/+0x12, the Y speed raised by the
 * target box height at (A4+0x42)+0x1A. The code then falls through (Ghidra
 * splits the listing at 0x0C44CA) into the move/collision body: integrate the
 * speeds into the 16.16 position, bounce off the boxed objects, queue a sprite
 * and re-arm the script at A2+4 with 0x0C44CA. A2+2 == 0 or an overlap both
 * branch to 0x0C3EDA (clr.l (a3) ; clr.w (a2) ; rts).
 *
 *   0C446C  move.w #$2,$14(a2) ; jsr 0x1338 (RNG step)
 *   0C4478  rol.w #4 / andi.l / lsl.l #5 / swap / subi.w / ext.w / *4
 *   0C4494  lea $1c54.w,a0 ; the two (a0,Dn.w) longs, doubled, asr.l #8
 *   0C44CA  subq.w #1,$2(a2) ; bmi abort
 *   0C44D2  move.w $8/$c(a2) -> collision test 0x0BD546
 *   0C44E8  position += speed<<8 ; collision tests / bounces
 *   0C45D2  D1 = x - $1bc4(a5) - 7 ; D2 = y - $1bc6(a5) - 7
 *   0C45E6  lea $c466a(pc),a1 ; 8-byte script entries (ptr, delay, mask)
 *   0C465C  move.l #$c44ca,$4(a2) ; rts
 *   0C4666  bra.w $c3eda -> clr.l (a3) ; clr.w (a2) ; rts */
#include "ea_auto.h"

/* CMP2.W: C is set when the register value is outside the unsigned range
 * [ (EA), (EA)+2 ]. */
static int s_cmp2_out(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    return (v < rd16(m, ea)) || (v > rd16(m, ea + 2u));
}

/* ROM 0x0BD546: hit test for the point (D0.w, D1.w). First the A5 screen/tile
 * probe at 0x0BD516; a hit returns 0xFFFF. Otherwise walk the $41B818+1 object
 * pointers at 0x41B81C: 1 = point inside the box at +0x34/+0x3c, 2 = inside
 * the second box at +0x24/+0x2c, 0 = outside every box. D0/D1/D2/A1 are
 * restored (D0/D1 through movem.w, i.e. sign-extended words); A0 keeps the
 * last object tested. */
static int s_bd546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv0 = r->d[0], sv1 = r->d[1];             /* 0x0BD546 movem.w d0-d1,-(a7) */
    uint32_t d1, d2 = r->d[2], a0 = r->a[0], a1;
    uint16_t cnt, w;
    int zero, res;

    r->a[7] = sp - 4u;
    wr16(m, r->a[7] + 0u, (uint16_t)sv0);
    wr16(m, r->a[7] + 2u, (uint16_t)sv1);

    push_long(m, r, 0x000BD54Cu);                      /* 0x0BD54A bsr $bd516 */
    Ea_0BD516(m, r);
    zero = (r->d[0] == 0u);                            /* Z of 0x0BD516's ext.w/moveq */
    r->a[7] = sp;

    /* 0x0BD54C movem.w (a7)+,d0-d1 : word loads sign-extend into the longs */
    if (!zero) {                                       /* 0x0BD550 bne.b $bd59c */
        r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)sv0;
        r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)sv1;
        return 0;                                      /* 0x0BD59C rts */
    }
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)sv1;

    w = rd16(m, 0x0041B818u);                          /* 0x0BD552 tst.w $41b818.l */
    if ((int16_t)w < 0) {                              /* 0x0BD558 bmi.b $bd59a */
        r->d[0] = 0u;                                  /* 0x0BD59A moveq #$0,d0 */
        r->d[1] = d1;
        return 0;
    }

    r->a[7] = sp - 8u;                                 /* 0x0BD55A movem.l d2/a1,-(a7) */
    wr32(m, r->a[7] + 0u, d2);
    wr32(m, r->a[7] + 4u, r->a[1]);

    d2 = (d2 & 0xFFFF0000u) | w;                       /* 0x0BD55E move.w $41b818.l,d2 */
    a1 = 0x0041B81Cu;                                  /* 0x0BD564 lea.l $41b81c.l,a1 */
    cnt = w;
    for (;;) {
        a0 = rd32(m, a1);                              /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (!s_cmp2_out(m, a0 + 0x0034u, (uint16_t)sv0)) {     /* 0x0BD56C ; 0x0BD572 bcs */
            if (!s_cmp2_out(m, a0 + 0x003Cu, (uint16_t)d1)) {  /* 0x0BD574 ; 0x0BD57A bcc */
                res = 1;
                goto out;                          /* 0x0BD5A6 moveq #$1,d0 */
            }
        }
        if (rd32(m, a0 + 0x0024u) != 0u) {             /* 0x0BD57C tst.l $24(a0) ; beq */
            if (!s_cmp2_out(m, a0 + 0x0024u, (uint16_t)sv0)) { /* 0x0BD582 bcs */
                if (!s_cmp2_out(m, a0 + 0x002Cu, (uint16_t)d1)) { /* 0x0BD58A bcc */
                    res = 2;
                    goto out;                      /* 0x0BD59E moveq #$2,d0 */
                }
            }
        }
        if (--cnt == 0xFFFFu)                          /* 0x0BD592 dbra d2,$bd56a */
            break;
    }
    res = 0;                                           /* 0x0BD596 -> 0x0BD59A */

out:
    /* 0x0BD596 / 0x0BD5A6 / 0x0BD59E movem.l (a7)+,d2/a1 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp;
    r->d[0] = (uint32_t)res;
    r->d[1] = d1;
    r->a[0] = a0;
    return 0;
}

int Ea_0C446C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a2 = r->a[2], a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t idx;
    uint16_t w, b;

    wr16(m, a2 + 0x0014u, 2u);                         /* 0x0C446C move.w #$2,$14(a2) */

    push_long(m, r, 0x000C4478u);                      /* 0x0C4472 jsr $1338.l */
    Ea_001338(m, r);
    d0 = r->d[0];

    /* 0x0C4478..0x0C448C: RNG word -> 32-step angle *4 */
    w = (uint16_t)d0;                                  /* 0x0C4478 rol.w #$4,d0 */
    w = (uint16_t)((w << 4) | (w >> 12));
    d0 = w;                                            /* 0x0C447A andi.l #$ffff,d0 */
    d0 <<= 5;                                          /* 0x0C4480 lsl.l #$5,d0 */
    d0 = (d0 << 16) | (d0 >> 16);                      /* 0x0C4482 swap d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x0030u));   /* 0x0C4484 subi.w #$30 */
    d0 = set_word(d0, (uint16_t)(int16_t)(int8_t)(uint8_t)d0); /* 0x0C4488 ext.w d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0)); /* 0x0C448A add.w */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0)); /* 0x0C448C add.w */
    d1 = set_word(d1, (uint16_t)d0);                   /* 0x0C448E move.w d0,d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 0x0100u));   /* 0x0C4490 subi.w #$100 */

    /* 0x0C4494..0x0C44A2: table longs at 0x1C54, indexed by the signed words */
    d1 = rd32(m, 0x00001C54u + (uint32_t)(int32_t)(int16_t)(uint16_t)d1); /* 0x0C4498 */
    d0 = rd32(m, 0x00001C54u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0); /* 0x0C449C */
    d0 += d0;                                          /* 0x0C44A0 add.l d0,d0 */
    d1 += d1;                                          /* 0x0C44A2 add.l d1,d1 */

    if (rd8(m, a2 + 1u) == 0u)                         /* 0x0C44A4 tst.b $1(a2) ; 0x0C44A8 bne */
        d0 = 0u - d0;                                  /* 0x0C44AA neg.l d0 */

    /* 0x0C44AC..0x0C44BC: raise the Y speed by the box height * 65536 */
    d2 = rd32(m, a4 + 0x0042u);                        /* 0x0C44AC move.l $42(a4),d2 */
    if ((int32_t)d2 > 0) {                             /* 0x0C44B0 ble.b $c44be */
        a0 = d2;                                       /* 0x0C44B2 movea.l d2,a0 */
        d2 = set_word(d2, rd16(m, a0 + 0x001Au));      /* 0x0C44B4 move.w $1a(a0),d2 */
        d2 = (d2 << 16) | (d2 >> 16);                  /* 0x0C44B8 swap d2 */
        d2 &= 0xFFFF0000u;                             /* 0x0C44BA clr.w d2 */
        d1 += d2;                                      /* 0x0C44BC add.l d2,d1 */
    }

    d0 = (uint32_t)((int32_t)d0 >> 8);                 /* 0x0C44BE asr.l #$8,d0 */
    wr16(m, a2 + 0x0010u, (uint16_t)d0);               /* 0x0C44C0 move.w d0,$10(a2) */
    d1 = (uint32_t)((int32_t)d1 >> 8);                 /* 0x0C44C4 asr.l #$8,d1 */
    wr16(m, a2 + 0x0012u, (uint16_t)d1);               /* 0x0C44C6 move.w d1,$12(a2) */

    /* 0x0C44CA: lifetime counter; expired -> clear the object */
    w = (uint16_t)(rd16(m, a2 + 0x0002u) - 1u);        /* 0x0C44CA subq.w #$1,$2(a2) */
    wr16(m, a2 + 0x0002u, w);
    if ((int16_t)w < 0)                                /* 0x0C44CE bmi.w $c4666 */
        goto clear_obj;

    /* 0x0C44D2..0x0C44E4: is the object itself already on a box? */
    d2 = set_word(d2, rd16(m, a2 + 0x0008u));          /* 0x0C44D2 move.w $8(a2),d2 */
    d3 = set_word(d3, rd16(m, a2 + 0x000Cu));          /* 0x0C44D6 move.w $c(a2),d3 */
    d1 = set_word(d1, (uint16_t)d3);                   /* 0x0C44DA move.w d3,d1 */
    d0 = set_word(d0, (uint16_t)d2);                   /* 0x0C44DC move.w d2,d0 */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->a[0] = a0; r->a[1] = a1;
    push_long(m, r, 0x000C44E4u);                      /* 0x0C44DE jsr $bd546.l */
    s_bd546(m, r);
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
    d4 = r->d[4]; d5 = r->d[5]; a0 = r->a[0]; a1 = r->a[1]; a2 = r->a[2];
    if (d0 != 0u)                                      /* 0x0C44E4 bne.w $c4666 */
        goto clear_obj;

    /* 0x0C44E8..0x0C4504: integrate the speeds into the 16.16 position */
    d0 = set_word(d0, rd16(m, a2 + 0x0010u));          /* 0x0C44E8 move.w $10(a2),d0 */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;     /* 0x0C44EC ext.l d0 */
    d0 <<= 8;                                          /* 0x0C44EE lsl.l #$8,d0 */
    wr32(m, a2 + 0x0008u, rd32(m, a2 + 0x0008u) + d0); /* 0x0C44F0 add.l d0,$8(a2) */
    wr16(m, a2 + 0x0012u,                             /* 0x0C44F4 addi.w #$20,$12(a2) */
         (uint16_t)(rd16(m, a2 + 0x0012u) + 0x0020u));
    d0 = set_word(d0, rd16(m, a2 + 0x0012u));          /* 0x0C44FA move.w $12(a2),d0 */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;     /* 0x0C44FE ext.l d0 */
    d0 <<= 8;                                          /* 0x0C4500 lsl.l #$8,d0 */
    wr32(m, a2 + 0x000Cu, rd32(m, a2 + 0x000Cu) + d0); /* 0x0C4502 add.l d0,$c(a2) */
    d4 = set_word(d4, rd16(m, a2 + 0x0008u));          /* 0x0C4506 move.w $8(a2),d4 */
    d5 = set_word(d5, rd16(m, a2 + 0x000Cu));          /* 0x0C450A move.w $c(a2),d5 */
    d1 = set_word(d1, (uint16_t)d5);                   /* 0x0C450E move.w d5,d1 */
    d0 = set_word(d0, (uint16_t)d4);                   /* 0x0C4510 move.w d4,d0 */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->a[0] = a0; r->a[1] = a1;
    push_long(m, r, 0x000C4518u);                      /* 0x0C4512 jsr $bd546.l */
    s_bd546(m, r);
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
    d4 = r->d[4]; d5 = r->d[5]; a0 = r->a[0]; a1 = r->a[1]; a2 = r->a[2];
    if (d0 == 0u)                                      /* 0x0C4518 beq.w $c45d2 */
        goto show;

    d1 = set_word(d1, (uint16_t)d3);                   /* 0x0C451C move.w d3,d1 */
    d0 = set_word(d0, (uint16_t)d4);                   /* 0x0C451E move.w d4,d0 */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->a[0] = a0; r->a[1] = a1;
    push_long(m, r, 0x000C4526u);                      /* 0x0C4520 jsr $bd546.l */
    s_bd546(m, r);
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
    d4 = r->d[4]; d5 = r->d[5]; a0 = r->a[0]; a1 = r->a[1]; a2 = r->a[2];
    if (d0 == 0u)                                      /* 0x0C4526 beq.b $c4572 */
        goto bounce_y;

    /* 0x0C4528..0x0C455C: bounce off the X wall, flip the direction flag */
    if (rd8(m, a2 + 1u) == 0u) {                       /* 0x0C4528 tst.b $1(a2) ; 0x0C452C bne */
        d0 = set_word(d0, (uint16_t)d3);               /* 0x0C452E move.w d3,d0 */
        d1 = set_word(d1, (uint16_t)d2);               /* 0x0C4530 move.w d2,d1 */
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
        r->d[4] = d4; r->d[5] = d5; r->a[0] = a0; r->a[1] = a1;
        push_long(m, r, 0x000C4538u);                  /* 0x0C4532 jsr $bd8a4.l */
        Ea_0BD8A4(m, r);
        d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
        d4 = r->d[4]; d5 = r->d[5]; a0 = r->a[0]; a1 = r->a[1]; a2 = r->a[2];
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u));      /* 0x0C4538 addq.w #$1,d0 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0)); /* 0x0C453A add.w d0,d0 */
    } else {
        d0 = set_word(d0, (uint16_t)d3);               /* 0x0C453E move.w d3,d0 */
        d1 = set_word(d1, (uint16_t)d2);               /* 0x0C4540 move.w d2,d1 */
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
        r->d[4] = d4; r->d[5] = d5; r->a[0] = a0; r->a[1] = a1;
        push_long(m, r, 0x000C4548u);                  /* 0x0C4542 jsr $bd9c8.l */
        Ea_0BD9C8(m, r);
        d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
        d4 = r->d[4]; d5 = r->d[5]; a0 = r->a[0]; a1 = r->a[1]; a2 = r->a[2];
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u));      /* 0x0C4548 subq.w #$1,d0 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0)); /* 0x0C454A add.w d0,d0 */
    }

    d0 = (d0 << 16) | (d0 >> 16);                      /* 0x0C454C swap d0 */
    d0 &= 0xFFFF0000u;                                 /* 0x0C454E clr.w d0 */
    wr32(m, a2 + 0x0008u, 0u - rd32(m, a2 + 0x0008u)); /* 0x0C4550 neg.l $8(a2) */
    wr32(m, a2 + 0x0008u, rd32(m, a2 + 0x0008u) + d0); /* 0x0C4554 add.l d0,$8(a2) */
    wr16(m, a2 + 0x0010u,                             /* 0x0C4558 neg.w $10(a2) */
         (uint16_t)(0u - rd16(m, a2 + 0x0010u)));
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) ^ 1u));  /* 0x0C455C eori.b #$1,$1(a2) */

    d1 = set_word(d1, (uint16_t)d5);                   /* 0x0C4562 move.w d5,d1 */
    d0 = set_word(d0, (uint16_t)d2);                   /* 0x0C4564 move.w d2,d0 */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->a[0] = a0; r->a[1] = a1;
    push_long(m, r, 0x000C456Cu);                      /* 0x0C4566 jsr $bd546.l */
    s_bd546(m, r);
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
    d4 = r->d[4]; d5 = r->d[5]; a0 = r->a[0]; a1 = r->a[1]; a2 = r->a[2];
    if (d0 == 0u)                                      /* 0x0C456C beq.b $c45d2 */
        goto show;
    d4 = set_word(d4, rd16(m, a2 + 0x0008u));          /* 0x0C456E move.w $8(a2),d4 */

bounce_y:                                              /* 0x0C4572 */
    /* 0x0C4572..0x0C45B6: bounce off the Y floor, damp both speeds */
    if ((int16_t)rd16(m, a2 + 0x0012u) < 0) {          /* 0x0C4572 tst.w $12(a2) ; 0x0C4576 bpl */
        d1 = set_word(d1, (uint16_t)d3);               /* 0x0C4578 move.w d3,d1 */
        d0 = set_word(d0, (uint16_t)d4);               /* 0x0C457A move.w d4,d0 */
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
        r->d[4] = d4; r->d[5] = d5; r->a[0] = a0; r->a[1] = a1;
        push_long(m, r, 0x000C4582u);                  /* 0x0C457C jsr $bd8ce.l */
        Ea_0BD8CE(m, r);
        d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
        d4 = r->d[4]; d5 = r->d[5]; a0 = r->a[0]; a1 = r->a[1]; a2 = r->a[2];
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u));      /* 0x0C4582 addq.w #$1,d0 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0)); /* 0x0C4584 add.w d0,d0 */
    } else {
        d1 = set_word(d1, (uint16_t)d3);               /* 0x0C4588 move.w d3,d1 */
        d0 = set_word(d0, (uint16_t)d4);               /* 0x0C458A move.w d4,d0 */
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
        r->d[4] = d4; r->d[5] = d5; r->a[0] = a0; r->a[1] = a1;
        push_long(m, r, 0x000C4592u);                  /* 0x0C458C jsr $bd9f2.l */
        Ea_0BD9F2(m, r);
        d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
        d4 = r->d[4]; d5 = r->d[5]; a0 = r->a[0]; a1 = r->a[1]; a2 = r->a[2];
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u));      /* 0x0C4592 subq.w #$1,d0 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0)); /* 0x0C4594 add.w d0,d0 */
    }

    d0 = (d0 << 16) | (d0 >> 16);                      /* 0x0C4596 swap d0 */
    d0 &= 0xFFFF0000u;                                 /* 0x0C4598 clr.w d0 */
    wr32(m, a2 + 0x000Cu, 0u - rd32(m, a2 + 0x000Cu)); /* 0x0C459A neg.l $c(a2) */
    wr32(m, a2 + 0x000Cu, rd32(m, a2 + 0x000Cu) + d0); /* 0x0C459E add.l d0,$c(a2) */

    d0 = set_word(d0, rd16(m, a2 + 0x0012u));          /* 0x0C45A2 move.w $12(a2),d0 */
    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 1)); /* 0x0C45A6 asr.w #$1 */
    wr16(m, a2 + 0x0012u,                             /* 0x0C45A8 sub.w d0,$12(a2) */
         (uint16_t)(rd16(m, a2 + 0x0012u) - (uint16_t)d0));
    wr16(m, a2 + 0x0012u,                             /* 0x0C45AC neg.w $12(a2) */
         (uint16_t)(0u - rd16(m, a2 + 0x0012u)));
    d0 = set_word(d0, rd16(m, a2 + 0x0010u));          /* 0x0C45B0 move.w $10(a2),d0 */
    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 2)); /* 0x0C45B4 asr.w #$2 */
    wr16(m, a2 + 0x0010u,                             /* 0x0C45B6 sub.w d0,$10(a2) */
         (uint16_t)(rd16(m, a2 + 0x0010u) - (uint16_t)d0));

    push_long(m, r, 0x000C45C0u);                      /* 0x0C45BA jsr $1338.l */
    Ea_001338(m, r);
    d0 = r->d[0];
    /* 0x0C45C0 bftst -$785e(a5){2:2}: bits 13-12 of the RNG high word */
    if ((rd16(m, a5 - 0x785Eu) & 0x3000u) != 0u)       /* 0x0C45C6 bne.b $c45d2 */
        goto show;
    wr16(m, a2 + 0x0010u,                              /* 0x0C45C8 neg.w $10(a2) */
         (uint16_t)(0u - rd16(m, a2 + 0x0010u)));
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) ^ 1u));  /* 0x0C45CC eori.b #$1,$1(a2) */

show:                                                  /* 0x0C45D2 */
    d1 = set_word(d1, rd16(m, a2 + 0x0008u));          /* 0x0C45D2 move.w $8(a2),d1 */
    d2 = set_word(d2, rd16(m, a2 + 0x000Cu));          /* 0x0C45D6 move.w $c(a2),d2 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC4u))); /* 0x0C45DA */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x1BC6u))); /* 0x0C45DE */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 7u));  /* 0x0C45E2 subq.w #$7,d1 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 7u));  /* 0x0C45E4 subq.w #$7,d2 */
    a1 = 0x000C466Au;                                  /* 0x0C45E6 lea.l $c466a(pc),a1 */

    /* 0x0C45EA..0x0C461A: frame delay counter, script frame from the table */
    b = (uint8_t)(rd8(m, a2 + 0x0015u) - 1u);          /* 0x0C45EA subq.b #$1,$15(a2) */
    wr8(m, a2 + 0x0015u, b);
    if ((int8_t)b < 0) {                               /* 0x0C45EE bpl.b $c4620 */
        if (rd8(m, a2 + 1u) == 0u) {                   /* 0x0C45F0 tst.b $1(a2) ; bne */
            b = (uint8_t)(rd8(m, a2 + 0x0014u) + 1u);  /* 0x0C45F6 addq.b #$1,$14(a2) */
            wr8(m, a2 + 0x0014u, b);
            if ((uint8_t)b >= 6u)                      /* 0x0C45FA cmpi.b #$6 ; 0x0C4600 bcs */
                wr8(m, a2 + 0x0014u, 0u);              /* 0x0C4602 sf.b $14(a2) */
        } else {
            b = (uint8_t)(rd8(m, a2 + 0x0014u) - 1u);  /* 0x0C4608 subq.b #$1,$14(a2) */
            wr8(m, a2 + 0x0014u, b);
            if ((int8_t)b < 0)                         /* 0x0C460C bpl.b $c4614 */
                wr8(m, a2 + 0x0014u, 5u);              /* 0x0C460E move.b #$5,$14(a2) */
        }
        idx = (uint32_t)rd8(m, a2 + 0x0014u);          /* 0x0C4614 moveq #$0 ; 0x0C4616 move.b */
        d0 = idx;
        wr8(m, a2 + 0x0015u, rd8(m, a1 + idx * 8u + 5u)); /* 0x0C461A move.b $5(a1,d0.w*8) */
    }

    /* 0x0C4620..0x0C4632: handler pointer and sprite mask from the table */
    idx = (uint32_t)rd8(m, a2 + 0x0014u);              /* 0x0C4620 moveq #$0 ; 0x0C4622 */
    d0 = idx;
    d3 = set_word(d3, rd16(m, a1 + idx * 8u + 6u));    /* 0x0C4626 move.w $6(a1,d0.w*8),d3 */
    a1 = rd32(m, a1 + idx * 8u);                       /* 0x0C462A movea.l (a1,d0.w*8),a1 */
    d0 = rd8(m, a2 + 1u);                              /* 0x0C462E move.b $1(a2),d0 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 ^ (uint16_t)d0)); /* 0x0C4632 eor.w d0,d3 */

    /* 0x0C4634..0x0C4658: queue one 18-byte sprite entry if there is room */
    if (rd16(m, a5 + 0x1CF4u) != 0u) {                 /* 0x0C4634 tst.w $1cf4(a5) ; beq */
        a0 = rd32(m, a5 + 0x1D08u);                    /* 0x0C463A movea.l $1d08(a5),a0 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d3);           /* 0x0C463E move.w d3,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d3);           /* 0x0C4640 move.w d3,-(a0) */
        a0 -= 2u; wr16(m, a0, 0x0046u);                /* 0x0C4642 move.w #$46,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d2);           /* 0x0C4646 move.w d2,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);           /* 0x0C4648 move.w d1,-(a0) */
        a0 -= 2u; wr16(m, a0, 0x0000u);                /* 0x0C464A move.w #$0,-(a0) */
        a0 -= 2u; wr16(m, a0, 0x0000u);                /* 0x0C464E move.w #$0,-(a0) */
        a0 -= 4u; wr32(m, a0, a1);                     /* 0x0C4652 move.l a1,-(a0) */
        w = (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u);    /* 0x0C4654 subq.w #$1,$1cf4(a5) */
        wr16(m, a5 + 0x1CF4u, w);
        wr32(m, a5 + 0x1D08u, a0);                     /* 0x0C4658 move.l a0,$1d08(a5) */
    }

    wr32(m, a2 + 0x0004u, 0x000C44CAu);                /* 0x0C465C move.l #$c44ca,$4(a2) */
    goto done;                                         /* 0x0C4664 rts */

clear_obj:                                             /* 0x0C4666 bra.w $c3eda */
    wr32(m, r->a[3], 0u);                              /* 0x0C3EDA clr.l (a3) */
    wr16(m, a2, 0u);                                   /* 0x0C3EDC clr.w (a2) */

done:                                                  /* 0x0C4664 / 0x0C3EDE rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;
    return 0;
}
