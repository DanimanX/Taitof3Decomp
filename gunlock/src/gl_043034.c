/* ROM 0x043034: advance the eight-pair trail at A4+0x80 by one slot: add the
 * A4+0x18/+0x1C velocity to the head pair, scale the A4+0x72 clock down and
 * derive the per-step D5/D6 increments from the sin/cos tables, then copy the
 * seven old pairs +8 bytes and add the increments to each. A0 is pushed and
 * restored with (a7)+. */
#include "gl_auto.h"

/* ROM 0x009E5E: D0 = sign-extended word from the sine table at 0x9F76. */
static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x009F76u;                        /* 0x009E5E lea.l $9f76(pc),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)      /* 0x009E52..0x009E5C */
              rd16(m, r->a[0] + 2u * (r->d[0] & 0xFFu));
    r->a[7] += 4u;                              /* 0x009E5C rts */
}

/* ROM 0x009E4E: D0 = sign-extended word from the cosine table at 0x9EF6. */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x009EF6u;                        /* 0x009E4E lea.l $9ef6(pc),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)      /* 0x009E42..0x009E4C */
              rd16(m, r->a[0] + 2u * (r->d[0] & 0xFFu));
    r->a[7] += 4u;                              /* 0x009E4C rts */
}

int Gl_043034(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3;
    uint16_t d0w;
    uint32_t d5, d6, v0 = 0u, v1 = 0u;

    push_long(m, r, r->a[0]);                   /* 0x043034 move.l a0,-(a7) */
    r->d[0] = rd32(m, a4 + 0x18u);              /* 0x043036 move.l $18(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x1Cu);              /* 0x04303A move.l $1c(a4),d1 */
    a3 = a4 + 0x80u;                            /* 0x04303E lea.l $80(a4),a3 */
    wr32(m, a3, rd32(m, a3) + r->d[0]);         /* 0x043042 add.l d0,(a3) */
    wr32(m, a3 + 4u, rd32(m, a3 + 4u) + r->d[1]); /* 0x043044 add.l d1,$4(a3) */

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x6Cu)); /* 0x043048 move.w $6c(a4),d1 */
    wr16(m, a4 + 0x72u, (uint16_t)(rd16(m, a4 + 0x72u) + (uint16_t)r->d[1])); /* 0x04304C */
    r->d[1] = set_word(0u, rd16(m, a4 + 0x72u)); /* 0x043050 / 0x043052 */
    r->d[0] = set_word(0u, rd8(m, a4 + 0x42u)); /* 0x043056 / 0x043058 move.b $42(a4),d0 */
    if ((uint16_t)r->d[0] == 0u)                /* 0x04305C bne.b $43062 */
        r->d[0] = set_word(r->d[0], 1u);        /* 0x04305E move.w #$1,d0 */
    if ((int16_t)(uint16_t)r->d[0] > 8)         /* 0x043062 cmpi.w #$8,d0 ; ble */
        r->d[0] = set_word(r->d[0], 8u);        /* 0x043068 move.w #$8,d0 */

    d0w = (uint16_t)r->d[0];
    d0w = (uint16_t)((d0w & 0xFF00u) | ((d0w - 1u) & 0xFFu)); /* 0x04306C subq.b #$1,d0 */
    d0w = (uint16_t)((d0w >> 4) | (d0w << 12)); /* 0x04306E ror.w #$4,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)(uint16_t)r->d[1] > (int16_t)d0w) { /* 0x043070 cmp.w d0,d1 ; ble */
        r->d[1] = set_word(r->d[1], d0w);       /* 0x043074 move.w d0,d1 */
        wr16(m, a4 + 0x72u, d0w);               /* 0x043076 move.w d1,$72(a4) */
    }

    /* 0x04307A divs.w #$7,d1 : quotient in the low word, remainder in the high word */
    {
        int32_t dv = (int32_t)r->d[1];
        int32_t q = dv / 7, rm = dv % 7;

        if (q >= -32768 && q <= 32767) {
            r->d[1] = ((uint32_t)(uint16_t)rm << 16) | (uint32_t)(uint16_t)q;
        }
    }

    {
        /* 0x04307E move.b $38(a4),d2 ; 0x043082 addi.b #$80,d2 */
        uint8_t d2 = (uint8_t)(rd8(m, a4 + 0x38u) + 0x80u);

        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d2; /* 0x043086 move.b d2,d0 */
        push_long(m, r, 0x04308Eu);             /* 0x043088 jsr $9e5e.l */
        sGl_009E5E(m, r);
        r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[1]); /* 0x04308E */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);  /* 0x043090 asr.l #$8,d0 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);  /* 0x043092 asr.l #$6,d0 */
        d5 = r->d[0];                           /* 0x043094 move.l d0,d5 */
        r->d[5] = d5;

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)d2; /* 0x043096 move.b d2,d0 */
        push_long(m, r, 0x04309Eu);             /* 0x043098 jsr $9e4e.l */
        sGl_009E4E(m, r);
        r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[1]); /* 0x04309E */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);  /* 0x0430A0 asr.l #$8,d0 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);  /* 0x0430A2 asr.l #$6,d0 */
        d6 = r->d[0];                           /* 0x0430A4 move.l d0,d6 */
        r->d[6] = d6;
    }

    a3 = a4 + 0x80u;                            /* 0x0430A6 lea.l $80(a4),a3 */
    r->d[7] = 0x00000006u;                      /* 0x0430AE move.w #$6,d7 */
    {
        uint32_t a2 = a3;                       /* 0x0430AA movea.l a3,a2 */
        uint16_t d7w = 6u;
        int i;

        a3 += 8u;                               /* 0x0430AC addq.l #$8,a3 */
        for (i = 0; i < 7; i++) {               /* 0x0430C8 dbra d7,$430b2 */
            v0 = rd32(m, a2) + d5;              /* 0x0430B2 / 0x0430B8 */
            v1 = rd32(m, a2 + 4u) + d6;         /* 0x0430B4 / 0x0430BA */
            wr32(m, a3, v0);                    /* 0x0430BC move.l d0,(a3) */
            wr32(m, a3 + 4u, v1);               /* 0x0430BE move.l d1,$4(a3) */
            a2 = a3;                            /* 0x0430C2 movea.l a3,a2 */
            a3 += 8u;                           /* 0x0430C4 lea.l $8(a3),a3 */
            d7w = (uint16_t)(d7w - 1u);
        }
        r->d[0] = v0;
        r->d[1] = v1;
        r->d[7] = set_word(r->d[7], d7w);
        r->a[2] = a2;
    }
    r->a[3] = a3;

    r->a[0] = rd32(m, r->a[7]);                 /* 0x0430CC movea.l (a7)+,a0 */
    r->a[7] += 4u;

    r->a[7] += 4u;                              /* 0x0430CE rts */
    return 0;
}
