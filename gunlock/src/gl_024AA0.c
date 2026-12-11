/* ROM 0x024AA0: stage-clear/boss-transition loop arm (case 0 of 0x024A8E) updating scroll/camera and yielding via 0x0014F2. */
#include "gl_auto.h"

/* ROM 0x0B562A: sound command dispatcher; returns early when audio flags are clear. */
static int s0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) < 0) {             /* 0x0B562A tst.b ; 0x0B562E bmi */
        /* 0x0B563E..0x0B57D0 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rd8(m, a5 - 0x5D50u) != 0u &&                   /* 0x0B5630 tst.b ; 0x0B5634 beq */
        rd8(m, a5 - 0x5CF7u) != 0u) {                   /* 0x0B5636 (no capture reaches it yet, not counted) */
        /* 0x0B563E..0x0B57D0 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                                      /* 0x0B563C rts */
    return 0;
}

int Gl_024AA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];

    if ((int32_t)r->d[4] < (int32_t)0xFF310000u) {      /* 0x024AA0 cmpi.l ; 0x024AA6 bge */
        r->d[6] = 1u;                                   /* 0x024AA8 moveq */
        if ((int16_t)rd16(m, a5 - 0x7F44u) <= 0x30)     /* 0x024ABE cmpi.w ; 0x024AC4 ble */
            goto L24B12;
        r->d[5] = 0x0000AAAAu;                          /* 0x024AC6 move.l */
        r->d[6] = 2u;                                   /* 0x024ACC moveq */
        push_word(m, r, 0x0050u);                       /* 0x024ACE move.w */
        push_long(m, r, 0x024AD8u);                     /* 0x024AD2 jsr */
        if (s0B562A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                  /* 0x024AD8 addq.l */
        wr16(m, a5 - 0x5CE2u, 1u);                      /* 0x024ADA move.w */

        r->d[0] = (uint32_t)((int32_t)(0xFFFE0000u - rd32(m, a5 - 0x7F44u)) >> 5);
                                                        /* 0x024AE0..0x024AEA */
        if ((int32_t)r->d[0] > (int32_t)r->d[5]) {      /* 0x024AEC cmp.l ; 0x024AEE ble */
            /* 0x024AF0 (no capture reaches it yet, not counted) */
            r->d[5] = r->d[0];
        } else {
            r->d[5] -= 0x0800u;                         /* 0x024AF4 subi.l */
            if ((int32_t)r->d[5] < (int32_t)0xFFFF6000u) { /* 0x024AFA cmpi.l ; 0x024B00 bge */
                /* 0x024B02 (no capture reaches it yet, not counted) */
                r->d[5] = 0xFFFF6000u;
            }
        }
        {
            uint32_t v = rd32(m, a5 - 0x7F44u) + r->d[5]; /* 0x024B08 add.l */
            wr32(m, a5 - 0x7F44u, v);
            if ((int32_t)v < 0) {                       /* 0x024B0C bpl */
                /* 0x024B0E..0x024D12 (no capture reaches it yet, not counted) */
                return -1;
            }
        }
        goto L24B26;
    } else {
        r->d[1] = r->d[4];                              /* 0x024AB2 move.l */
        r->d[0] = (uint32_t)((int32_t)(0xFF300000u - r->d[1]) >> 5); /* 0x024AAC..0x024AB6 */
        r->d[1] += r->d[0];                             /* 0x024AB8 add.l */
        r->d[4] = r->d[1];                              /* 0x024ABA move.l */
    }

L24B12:
    r->d[1] = rd32(m, a6 - 0x10u) + 0x0000AAAAu;        /* 0x024B12..0x024B16 */
    wr32(m, a6 - 0x10u, r->d[1]);                       /* 0x024B1C move.l */
    r->d[1] += r->d[4];                                 /* 0x024B20 add.l */
    wr32(m, a5 - 0x7F44u, r->d[1]);                     /* 0x024B22 move.l */

L24B26:
    r->d[1] = rd32(m, a6 - 0x2Cu);                      /* 0x024B2C move.l */
    r->d[0] = (uint32_t)((int32_t)(0x00080000u - r->d[1]) >> 5); /* 0x024B26..0x024B32 */
    r->d[1] += r->d[0];                                 /* 0x024B34 add.l */
    wr32(m, a6 - 0x2Cu, r->d[1]);                       /* 0x024B36 move.l */

    if ((uint16_t)r->d[6] != 2u &&                      /* 0x024B3A cmpi.w ; 0x024B3E beq */
        (int32_t)rd32(m, a6 - 0x18u) >= 0x00040000) {   /* 0x024B40 cmpi.l ; 0x024B48 bge */
        goto L24B8C;
    }

    if (r->d[7] == 0u) {                                /* 0x024B4A tst.l ; 0x024B4C bne */
        r->d[0] = rd32(m, a5 - 0x7F0Au);                /* 0x024B4E move.l */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[0] & 0x0Fu); /* 0x024B52 andi.b */
        if ((uint8_t)r->d[0] != 0u)                     /* 0x024B56 bne */
            goto L24B88;
        r->d[0] &= 0x000F0000u;                         /* 0x024B58 andi.l */
        r->d[0] += 0x00020000u;                         /* 0x024B5E addi.l */
        r->d[7] = r->d[0];                              /* 0x024B64 move.l */
        push_word(m, r, 0x0045u);                       /* 0x024B66 move.w */
        push_long(m, r, 0x024B70u);                     /* 0x024B6A jsr */
        if (s0B562A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                  /* 0x024B70 addq.l */
    } else {
        r->d[7] -= 0x00010000u;                         /* 0x024B74 subi.l */
        if (r->d[7] == 0u) {                            /* 0x024B7A bne */
            push_word(m, r, 0x0045u);                   /* 0x024B7C move.w */
            push_long(m, r, 0x024B86u);                 /* 0x024B80 jsr */
            if (Gl_0B57D2(m, r) < 0)
                return -1;
            r->a[7] += 2u;                              /* 0x024B86 addq.l */
        }
    }

L24B88:
    wr32(m, a6 - 0x24u, r->d[7]);                       /* 0x024B88 move.l */

L24B8C:
    if ((uint16_t)r->d[6] != 2u) {                      /* 0x024B8C cmpi.w ; 0x024B90 beq */
        r->d[1] = rd32(m, a6 - 0x18u);                  /* 0x024B98 move.l */
        r->d[0] = (uint32_t)((int32_t)(0x00018000u - r->d[1]) >> 5); /* 0x024B92..0x024B9E */
        r->d[1] += r->d[0];                             /* 0x024BA0 add.l */
        wr32(m, a6 - 0x18u, r->d[1]);                   /* 0x024BA2 move.l */
    } else {
        r->d[1] = rd32(m, a6 - 0x18u) + 0x00003000u;    /* 0x024BA8..0x024BAC */
        wr32(m, a6 - 0x18u, r->d[1]);                   /* 0x024BB2 move.l */
    }

    push_long(m, r, r->d[7]);                           /* 0x024BB6 movem.l d4-d7,-(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, 0x024BBEu);                         /* 0x024BBA jsr $24d18(pc) */
    if (Gl_024D18(m, r) < 0)
        return -1;
    r->d[4] = rd32(m, r->a[7]);                         /* 0x024BBE movem.l (a7)+,d4-d7 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    push_word(m, r, 1u);                                /* 0x024BC2 move.w */
    push_long(m, r, 0x024BCCu);                         /* 0x024BC6 jsr */
    return Gl_0014F2(m, r);
}
