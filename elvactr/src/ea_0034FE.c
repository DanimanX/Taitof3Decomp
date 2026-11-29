/* ROM 0x0034FE: queue one sound command. The long argument at SP+4 (high word =
 * index, low byte = volume seed) indexes the
 * ROM pointer table at A5-0x7EB4; the record it points at (skipping its first byte)
 * is validated against the byte map at A5-0x6171 and against its own +5 byte,
 * and when it matches, the 6-byte command 0x0690,<+0>,<+2>,<+5>,volume is
 * staged at A5-0x7E2C and appended to the 0x400-byte sound ring at 0xC00000
 * (the byte argument at SP+7 is the volume seed). 0x3706 derives the volume
 * byte from A5-0x7F2A into A5-0x7E18. The updated ring index * 2 goes back to
 * the sound port A1+0x480. */
#include "ea_auto.h"

/* 0x003706: volume ramp. A5-0x7E1C selects the direction, A5-0x7E1A the step;
 * the D0 byte of the result (A5-0x7F2A - 0x20, scaled) is masked to 7 bits and
 * stored at A5-0x7E18. */
static void s_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    push_long(m, r, r->d[0]);                      /* 0x3706 movem.l d0,-(a7) */
    d0 = 0u;                                       /* 0x370A moveq #$0,d0 */
    d0 = set_word(d0, rd16(m, a5 - 0x7F2Au));      /* 0x370C move.w -$7f2a(a5),d0 */
    if (rd16(m, a5 - 0x7E1Cu) != 0u) {             /* 0x3710 tst.w ; 0x3714 beq.b */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x0020u)); /* 0x3716 subi.w #$20 */
        if ((int16_t)(uint16_t)d0 < 0) {           /* 0x371A bge.b */
            /* 0x371C muls.w -$7e1a(a5),d0 */
            d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 *
                            (int32_t)(int16_t)rd16(m, a5 - 0x7E1Au));
            d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 8)); /* 0x3720 asr.w */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 +
                                         rd16(m, a5 - 0x7E1Au)));      /* 0x3722 */
        } else {
            d0 = set_word(d0, rd16(m, a5 - 0x7E1Au)); /* 0x373C move.w -$7e1a(a5),d0 */
        }
    } else {
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x0020u)); /* 0x3728 subi.w #$20 */
        if ((int16_t)(uint16_t)d0 > 0) {           /* 0x372C ble.b */
            /* 0x372E muls.w -$7e1a(a5),d0 ; 0x3732 asr.w #$8 ; 0x3734 neg.w */
            d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 *
                            (int32_t)(int16_t)rd16(m, a5 - 0x7E1Au));
            d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 8));
            d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 +
                                         rd16(m, a5 - 0x7E1Au)));      /* 0x3736 */
        } else {
            d0 = set_word(d0, rd16(m, a5 - 0x7E1Au)); /* 0x373C move.w -$7e1a(a5),d0 */
        }
    }
    d0 = (d0 & 0xFFFFFF00u) | ((d0 & 0x000000FFu) & 0x7Fu); /* 0x3740 andi.b #$7f,d0 */
    wr8(m, a5 - 0x7E18u, (uint8_t)d0);             /* 0x3744 move.b d0,-$7e18(a5) */
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x3748 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x374C rts */
}

int Ea_0034FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;
    uint32_t a0, a2;

    /* 0x0034FE movem.l d0-d1/a0-a2,-(a7) */
    r->a[7] = sp - 20u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);

    d0 = set_word(r->d[0], rd16(m, sp + 4u));      /* 0x3502 move.w $18(a7),d0 */
    a0 = rd32(m, a5 - 0x7EB4u);                    /* 0x3506 movea.l -$7eb4(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x350A */
    a0 += 1u;                                      /* 0x350E adda.w #$1,a0 */

    d0 = 0u;                                       /* 0x3512 moveq #$0,d0 */
    d0 = set_word(d0, (uint16_t)rd8(m, a0));       /* 0x3514 move.b (a0),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u)); /* 0x3516 subi.w #$1,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 3)); /* 0x351A asl.w #$3,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd8(m, a0 + 2u))); /* 0x351C add.b */
    /* 0x3520 move.b $9e8f(a5,d0.w),d0 (A5+0x9E8F = A5-0x6171) */
    d0 = (d0 & 0xFFFFFF00u) |
         rd8(m, a5 - 0x6171u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0);
    if ((uint8_t)d0 == 0u) goto l_356e;            /* 0x3526 beq.b */
    if ((uint8_t)d0 != rd8(m, a0 + 5u)) goto l_356e; /* 0x3528 cmp.b ; 0x352C bne.b */

    r->a[1] = 0x00C00000u;                         /* 0x352E lea.l $c00000.l,a1 */
    d1 = set_word(r->d[1], rd16(m, 0x00C00480u));  /* 0x3534 move.w $480(a1),d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 >> 1)); /* 0x3538 lsr.w #$1,d1 */
    r->d[1] = d1;
    wr16(m, a5 - 0x7E1Cu, 0xFFFFu);                /* 0x353A move.w #$ffff */
    wr16(m, a5 - 0x7E1Au, 0u);                     /* 0x3540 clr.w */
    wr8(m, a5 - 0x7E19u, rd8(m, sp + 7u));         /* 0x3544 move.b $1b(a7),-$7e19(a5) */
    push_long(m, r, 0x354Eu);                      /* 0x354A bsr.w $3706 */
    s_3706(m, r);

    a2 = a5 - 0x7E2Cu;                             /* 0x354E lea.l -$7e2c(a5),a2 */
    wr16(m, a2, 0x0690u);                          /* 0x3552 move.w #$690,(a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                        /* 0x3556 move.b (a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));                   /* 0x3558 move.b $2(a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 5u));                   /* 0x355C move.b $5(a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a5 - 0x7E18u));              /* 0x3560 move.b -$7e18(a5),(a2)+ */
    a2 += 1u;
    r->a[2] = a2;
    push_long(m, r, 0x3568u);                      /* 0x3564 bsr.w $2e8c */
    (void)Ea_002E8C(m, r);
    d1 = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 1)); /* 0x3568 add.w d1,d1 */
    r->d[1] = d1;
    wr16(m, 0x00C00480u, (uint16_t)d1);            /* 0x356A move.w d1,$480(a1) */

l_356e:
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x356E movem.l (a7)+,d0-d1/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                             /* 0x3572 rts */
    return 0;
}
