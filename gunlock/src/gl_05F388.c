/* ROM 0x05F388: step the 30-frame animation counter at A4+0x82, derive the
 * frame index at A4+0xAC from it and re-issue the three sprite parts through
 * 0x29BD8 / 0x030446 / 0x02BC88 (extra record 0x0C4CCC while the low bit of
 * A4+0x138 is clear). */
#include "gl_auto.h"

/* ROM 0x05F4B6: re-issue the 0x29BD8 part and return to Gl_05F388's caller.
 * Reached only by the `bmi` at 0x05F4B2. */
static int Gl_05F4B6_(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 8u;                                  /* 0x05F4B6 movem.l d6-d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[6]);
    wr32(m, r->a[7] + 4u, r->d[7]);
    push_long(m, r, 0x05F4C0u);                         /* 0x05F4BA jsr 0x29BD8 */
    if (Gl_029BD8(m, r) < 0) {
        return -1;
    }
    r->d[6] = rd32(m, r->a[7] + 0u);                    /* 0x05F4C0 movem.l (a7)+,d6-d7 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                      /* 0x05F4C4 rts */
    return 0;
}

int Gl_05F388(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    if (rd8(m, a4 + 0x156u) != 0u) {                    /* 0x05F388 tst.b $156(a4) */
        if (((uint16_t)(rd16(m, a4 + 0x134u) - 0x18u) & 0x8000u) != 0u) {
            r->a[7] = sp + 4u;                          /* 0x05F396 rts */
            return 0;
        }
    }
    /* 0x05F398 */
    wr8(m, a4 + 0x138u, (uint8_t)(rd8(m, a4 + 0x138u) + 1u)); /* addq.b #1,$138(a4) */
    r->d[5] = 0u;                                       /* 0x05F39C moveq #0,d5 */
    wr16(m, a4 + 0x82u, (uint16_t)(rd16(m, a4 + 0x82u) + 1u)); /* 0x05F39E addq.w #1,$82(a4) */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x82u); /* 0x05F3A2 move.w $82(a4),d5 */
    if (((uint16_t)((uint16_t)r->d[5] - 0x30u) & 0x8000u) == 0u) { /* 0x05F3A6 cmpi.w #$30 ; bmi */
        wr16(m, a4 + 0x82u, 0u);                        /* 0x05F3AC clr.w $82(a4) */
        r->d[5] = 0u;                                   /* 0x05F3B0 moveq #0,d5 */
    }
    if (((uint16_t)((uint16_t)r->d[5] - 6u) & 0x8000u) != 0u) {
        r->d[5] = 0u;                                   /* 0x05F3B8 moveq #0,d5 */
    } else {
        /* 0x05F3BC divs.w #6,d5 */
        int32_t num = (int32_t)r->d[5];
        int32_t q = num / 6, rem = num % 6;
        if (q < -32768 || q > 32767) {
            /* overflow: d5 unchanged */
        } else {
            r->d[5] = ((uint32_t)(uint16_t)rem << 16) | (uint32_t)(uint16_t)q;
        }
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((uint16_t)r->d[5] & 7u); /* 0x05F3C0 andi.w #7,d5 */
    }
    wr16(m, a4 + 0xACu, (uint16_t)r->d[5]);             /* 0x05F3C4 move.w d5,$ac(a4) */

    r->d[3] = rd32(m, a4 + 0xA8u);                      /* 0x05F3C8 */
    r->d[0] = rd32(m, a4 + 0x08u);                      /* 0x05F3CC */
    r->d[1] = rd32(m, a4 + 0xA0u);                      /* 0x05F3D0 */
    r->d[2] = rd32(m, a4 + 0xA4u) + 0x100u;             /* 0x05F3D4..0x05F3D8 addi.l #$100,d2 */
    if ((int32_t)(r->d[2] - 0x8000u) >= 0) {            /* 0x05F3DE cmpi.l #$8000 ; bmi */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x70u;      /* 0x05F3E6 move.w #$70,d3 */
    }
    r->a[0] = 0x000C3070u;                              /* 0x05F3EA lea $c3070.l,a0 */
    r->a[7] = sp - 8u;                                  /* 0x05F3F0 movem.l d6/d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[6]);
    wr32(m, r->a[7] + 4u, r->d[7]);
    push_long(m, r, 0x05F3FAu);                         /* 0x05F3F4 jsr 0x29BD8 */
    if (Gl_029BD8(m, r) < 0) {
        return -1;
    }
    r->d[6] = rd32(m, r->a[7] + 0u);                    /* 0x05F3FA movem.l (a7)+,d6-d7 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    wr16(m, a4 + 0xAEu, (uint16_t)r->d[4]);             /* 0x05F3FE move.w d4,$ae(a4) */

    if (rd8(m, a4 + 0x87u) != 0u) {                     /* 0x05F402 tst.b $87(a4) */
        r->a[7] = sp - 8u;                              /* 0x05F408 movem.l d6/d7,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[6]);
        wr32(m, r->a[7] + 4u, r->d[7]);
        r->d[3] = rd32(m, a4 + 0xA4u);                  /* 0x05F40C move.l $a4(a4),d3 */
        r->d[3] = (r->d[3] >> 8) & 0x0000FFFFu;         /* 0x05F410 asr.l #8 ; 0x05F412 andi.w #$ffff */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] + 0x100u); /* 0x05F416 addi.w #$100,d3 */
        r->d[2] = rd32(m, a4 + 0xA0u) - 0x1000u;        /* 0x05F41A..0x05F41E */
        /* 0x05F424 divs.w d3,d2 */
        {
            int32_t num = (int32_t)r->d[2];
            int32_t den = (int32_t)(int16_t)(uint16_t)r->d[3];
            int32_t q = 0, rem = 0;
            int ovf = 0;
            if (den == 0) {
                ovf = 1;
            } else {
                int64_t qq = (int64_t)num / (int64_t)den;
                if (qq < -32768 || qq > 32767) {
                    ovf = 1;
                } else {
                    q = (int32_t)qq;
                    rem = num % den;
                }
            }
            if (!ovf) {
                r->d[2] = ((uint32_t)(uint16_t)rem << 16) | (uint32_t)(uint16_t)q;
            }
        }
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[2]; /* 0x05F426 move.w d2,d1 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a4 + 0x36u); /* 0x05F428 move.w $36(a4),d2 */
        r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);    /* 0x05F42C swap d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 4u;         /* 0x05F42E move.w #$4,d2 */
        r->d[3] = 4u;                                   /* 0x05F432 moveq #$4,d3 */
        r->d[5] = rd32(m, a4 + 0x08u);                  /* 0x05F434 move.l $8(a4),d5 */
        r->d[6] = rd32(m, a4 + 0xA0u) - 0x1000u;        /* 0x05F438..0x05F43C */
        r->d[7] = rd32(m, a4 + 0xA4u);                  /* 0x05F442 */
        r->a[0] = a4 + 0x3Cu;                           /* 0x05F446 lea $3c(a4),a0 */
        push_long(m, r, 0x05F450u);                     /* 0x05F44A jsr 0x30446 */
        if (Gl_030446(m, r) < 0) {
            return -1;
        }
        r->d[6] = rd32(m, r->a[7] + 0u);                /* 0x05F450 movem.l (a7)+,d6-d7 */
        r->d[7] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
    }
    /* 0x05F454 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0xA0u);
    r->d[2] = rd32(m, a4 + 0xA4u);
    r->d[3] = rd32(m, a4 + 0xA8u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0xACu);
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0xAEu);
    r->a[0] = 0x000C3070u;
    r->a[7] = sp - 8u;                                  /* 0x05F472 movem.l d6/d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[6]);
    wr32(m, r->a[7] + 4u, r->d[7]);
    push_long(m, r, 0x05F47Cu);                         /* 0x05F476 jsr 0x2BC88 */
    if (Gl_02BC88(m, r) < 0) {
        return -1;
    }
    r->d[6] = rd32(m, r->a[7] + 0u);
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    if ((rd8(m, a4 + 0x138u) & 1u) != 0u) {             /* 0x05F480 btst.b #0,$138(a4) ; bne 0x05F4C4 */
        r->a[7] = sp + 4u;                              /* rts */
        return 0;
    }
    /* 0x05F488 */
    r->d[3] = rd32(m, a4 + 0xA8u);
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0xA0u) - 0x1000u;
    r->d[2] = rd32(m, a4 + 0xA4u);
    r->a[0] = 0x000C4CCCu;
    r->d[5] = 9u;                                       /* 0x05F4A4 moveq #9,d5 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x2Eu;          /* 0x05F4A6 move.w #$2e,d3 */
    if ((int32_t)(rd32(m, a4 + 0x10u) - 0x6000u) < 0) { /* 0x05F4AA cmpi.l #$6000,$10(a4) ; bmi */
        return Gl_05F4B6_(m, r);                        /* 0x05F4B6 */
    }
    r->a[7] = sp + 4u;                                  /* 0x05F4B4 rts */
    return 0;
}
