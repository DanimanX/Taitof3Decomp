/* ROM 0x0AFED8: draw the mode's background strip: per sub-index D0 = 1, 0 it
 * spawns the 0xFA panel, the 0x108 body, the 0x138 shadow from the tables at
 * 0x0AFD98/0x0B0210..0x0B0270 and queues its palette copy (Line-A 0xA01F);
 * then the 0x136 title with its palette (0x0B0182/0x446B80) and the 0x45DDA
 * queue from 0x0B0202, and finally the 0x11C sparkle. Mode 1 uses the 0xFA
 * row loop at 0x0B02E0, modes 0xB..0x11 the 0x135 pair at 0x0B00A8.
 * fixed: entry movem.l d0-d4/a1-a2 frame added and d0-d4 are live (set_word) before the 0x0AFC24 sparkle calls, so its saved movem frame matches.
 */
#include "bb_auto.h"

/* Line-A 0xA01F (handler 0x0ED85C, palette copy job queue), see bb_0004F6.c. */
static int sLineA_a01f(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_a6 = r->a[6], frame;

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);      /* 0x0EA2BC frame */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);
    r->a[7] = frame + 12u;
    return 0;
}

/* 0x0AFC24 (value, x, y) spawn helper; returns 1 on carry (no free slot). */
static int sparkle(const f3mem_t *m, f3regs_t *r, uint16_t value, uint16_t x, uint16_t y, uint32_t ret)
{
    push_word(m, r, value);
    push_word(m, r, x);
    push_word(m, r, y);
    push_long(m, r, ret);
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    return (r->sr & 1u) ? 1 : 0;
}

int Bb_0AFED8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2], sv_d3 = r->d[3];
    uint32_t sv_d4 = r->d[4], sv_a1 = r->a[1], sv_a2 = r->a[2];
    uint16_t d0, d1, d2, d3 = 0, d4;
    uint32_t a1, a2, a3;
    int rc;

    r->a[7] -= 28u;                              /* 0x0AFED8 movem.l d0-d4/a1-a2,-(a7) */
    wr32(m, r->a[7] + 0x00u, sv_d0);
    wr32(m, r->a[7] + 0x04u, sv_d1);
    wr32(m, r->a[7] + 0x08u, sv_d2);
    wr32(m, r->a[7] + 0x0Cu, sv_d3);
    wr32(m, r->a[7] + 0x10u, sv_d4);
    wr32(m, r->a[7] + 0x14u, sv_a1);
    wr32(m, r->a[7] + 0x18u, sv_a2);
    wr8(m, a5 + 0x6CE4u, 0u);                    /* 0x0AFEDC clr.b $6ce4(a5) */
    d0 = rd16(m, a5 + 0x00F6u);                  /* 0x0AFEE0-0x0AFEE2 move.w $f6(a5),d0 */
    if (d0 == 1u)                                 /* 0x0AFEE6 cmpi.w #1 ; 0x0AFEEA beq.w */
        goto mode1;
    if ((int16_t)d0 < 0x000B)                     /* 0x0AFEEE cmpi.w #$b ; 0x0AFEF2 blt.w */
        goto main_body;
    if ((int16_t)d0 < 0x0012)                     /* 0x0AFEF6 cmpi.w #$12 ; 0x0AFEFA blt.w */
        goto modeB;
main_body:
    d0 = 1;                                       /* 0x0AFEFE move.w #$1,d0 */
    r->d[0] = 1u;
    d3 = 0;                                       /* 0x0AFF02 clr.w d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u);
    for (;;) {
        /* 0x0AFF04 loop head */
        d4 = rd16(m, a5 + 0x00F6u);               /* 0x0AFF04 */
        d4 = (uint16_t)(d4 - 1u);                 /* 0x0AFF08 subq.w #1,d4 */
        d4 = (uint16_t)((uint32_t)d4 << 4);       /* 0x0AFF0A lsl.l #4,d4 */
        d4 = (uint16_t)(d4 + (uint16_t)((uint32_t)d0 << 2)); /* 0x0AFF0C-0x0AFF10 */
        d1 = rd16(m, 0x000AFD98u + (uint32_t)(int32_t)(int16_t)d4); /* 0x0AFF12 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        d2 = rd16(m, 0x000AFD9Au + (uint32_t)(int32_t)(int16_t)d4); /* 0x0AFF18 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        rc = sparkle(m, r, 0x00FAu, d1, d2, 0x000AFF2Au);   /* 0x0AFF1E-0x0AFF2A */
        if (rc < 0)
            return -1;
        if (rc > 0)                               /* 0x0AFF2E bcs.w $b002a */
            goto next_d0;
        a3 = r->a[3];
        wr8(m, a3 + 0x28u, (uint8_t)d3);          /* 0x0AFF32 move.b d3,$28(a3) */
        d2 = (uint16_t)(d2 + 0x28u);              /* 0x0AFF36 addi.w #$28,d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        d4 = rd16(m, 0x000B0224u + (uint32_t)(int16_t)d0 * 2u); /* 0x0AFF3A */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
        d1 = (uint16_t)(d1 + d4);                 /* 0x0AFF40 add.w d4,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        rc = sparkle(m, r, 0x0108u, d1, d2, 0x000AFF4Eu);   /* 0x0AFF42-0x0AFF4E */
        if (rc < 0)
            return -1;
        if (rc > 0)                               /* 0x0AFF52 bcs.w $b002a */
            goto next_d0;
        a3 = r->a[3];
        wr16(m, a3 + 0x2Cu, 1u);                  /* 0x0AFF56 move.w #$1,$2c(a3) */
        if (d0 != 0u)                             /* 0x0AFF5C tst.w d0 ; 0x0AFF5E beq */
            wr8(m, a3, (uint8_t)(rd8(m, a3) | 2u)); /* 0x0AFF60 bset.b #1,(a3) */
        a2 = a3;                                  /* 0x0AFF64 movea.l a3,a2 */
        d2 = (uint16_t)(d2 - 8u);                 /* 0x0AFF66 subq.w #$8,d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        rc = sparkle(m, r, 0x0138u, d1, d2, 0x000AFF74u);   /* 0x0AFF68-0x0AFF74 */
        if (rc < 0)
            return -1;
        if (rc > 0)                               /* 0x0AFF78 bcs.w $b002a */
            goto next_d0;
        a3 = r->a[3];
        wr16(m, a3 + 0x12u, rd16(m, a2 + 0x12u));  /* 0x0AFF7C move.w $12(a2),$12(a3) */
        wr16(m, a3 + 0x12u, (uint16_t)(rd16(m, a3 + 0x12u) + 0x787u)); /* 0x0AFF82 */
        d4 = rd16(m, a5 + 0x00F6u);               /* 0x0AFF88 */
        d4 = (uint16_t)(d4 - 1u);                 /* 0x0AFF8C */
        d4 = (uint16_t)(d4 + d4);                 /* 0x0AFF8E */
        d4 = (uint16_t)(d4 + d0);                 /* 0x0AFF90 */
        d4 = rd16(m, 0x000B0270u + (uint32_t)(int16_t)d4 * 2u); /* 0x0AFF92 */
        wr16(m, a3 + 4u, rd16(m, 0x000B022Cu + (uint32_t)(int16_t)d4 * 4u)); /* 0x0AFF98 */
        d4 = rd16(m, 0x000B0214u + (uint32_t)(int16_t)d0 * 2u); /* 0x0AFFA0 */
        wr16(m, a3 + 6u, (uint16_t)(rd16(m, a3 + 6u) + d4)); /* 0x0AFFA6 */
        rc = sparkle(m, r, 0x0138u, d1, d2, 0x000AFFB6u);   /* 0x0AFFAA-0x0AFFB6 */
        if (rc < 0)
            return -1;
        if (rc > 0)                               /* 0x0AFFBA bcs.b $b002a */
            goto next_d0;
        a3 = r->a[3];
        wr16(m, a3 + 0x12u, rd16(m, a2 + 0x12u));  /* 0x0AFFBC */
        wr16(m, a3 + 0x12u, (uint16_t)(rd16(m, a3 + 0x12u) + 0x787u)); /* 0x0AFFC2 */
        d4 = rd16(m, a5 + 0x00F6u);               /* 0x0AFFC8 */
        d4 = (uint16_t)(d4 - 1u);
        d4 = (uint16_t)(d4 + d4);
        d4 = (uint16_t)(d4 + d0);
        d4 = rd16(m, 0x000B0270u + (uint32_t)(int16_t)d4 * 2u); /* 0x0AFFD2 */
        wr16(m, a3 + 4u, rd16(m, 0x000B022Eu + (uint32_t)(int16_t)d4 * 4u)); /* 0x0AFFD8 */
        a2 = rd32(m, 0x000B00CAu + (uint32_t)(int16_t)d4 * 4u); /* 0x0AFFE0 */
        d4 = rd16(m, 0x000B021Cu + (uint32_t)(int16_t)d0 * 2u); /* 0x0AFFE6 */
        wr16(m, a3 + 6u, (uint16_t)(rd16(m, a3 + 6u) + d4)); /* 0x0AFFEC */
        d4 = rd16(m, 0x000B0210u + (uint32_t)(int16_t)d0 * 2u); /* 0x0AFFF0 */
        wr8(m, a3 + 0x0Eu, (uint8_t)d4);          /* 0x0AFFF6 */
        d4 = (uint16_t)(((uint32_t)d4 & 0xFFu) << 6); /* 0x0AFFFA-0x0B0000 */
        a1 = 0x00444000u + (uint32_t)(int32_t)(int16_t)d4; /* 0x0B0002-0x0B0008 */
        push_long(m, r, d0);                      /* 0x0B000A move.l d0,-(a7) */
        push_long(m, r, a2);                      /* 0x0B000C pea.l (a2) */
        push_long(m, r, a1);                      /* 0x0B000E pea.l (a1) */
        push_word(m, r, 0x0020u);                 /* 0x0B0010 */
        push_word(m, r, 4u);
        push_word(m, r, 4u);
        push_word(m, r, 4u);
        if (sLineA_a01f(m, r, 0x000B0024u) < 0)   /* 0x0B0020 dc.w $a01f */
            return -1;
        r->a[7] += 0x10u;                         /* 0x0B0024 adda.w #$10,a7 */
        d0 = (uint16_t)rd32(m, r->a[7]);          /* 0x0B0028 move.l (a7)+,d0 */
        r->a[7] += 4u;
next_d0:
        d3 = (uint16_t)(d3 + 1u);                 /* 0x0B002A addq.b #1,d3 */
        d0--;                                     /* 0x0B002C dbra d0,$aff04 */
        if (d0 == 0xFFFFu)
            break;
    }
    rc = sparkle(m, r, 0x0136u, 0x00A0u, 0x0038u, 0x000B0040u); /* 0x0B0030-0x0B0040 */
    if (rc < 0)
        return -1;
    if (rc == 0) {                                /* 0x0B0044 bcs.b $b0086 */
        a3 = r->a[3];
        wr16(m, a3 + 0x12u, (uint16_t)(rd16(m, a3 + 0x12u) - 0x7D0u)); /* 0x0B0046 */
        wr8(m, a3 + 0x0Eu, 0xAEu);                /* 0x0B004C */
        wr16(m, a3 + 0x2Cu, 3u);                  /* 0x0B0052 */
        push_long(m, r, 0x000B0182u);             /* 0x0B0058 pea.l $b0182(pc) */
        push_long(m, r, 0x00446B80u);             /* 0x0B005E pea.l $446b80 */
        push_word(m, r, 0x0020u);                 /* 0x0B0064 */
        push_word(m, r, 4u);
        push_word(m, r, 4u);
        push_word(m, r, 4u);
        if (sLineA_a01f(m, r, 0x000B0078u) < 0)   /* 0x0B0074 dc.w $a01f */
            return -1;
        r->a[7] += 0x10u;                         /* 0x0B0078 adda.w #$10,a7 */
        push_long(m, r, 0x000B0202u);             /* 0x0B007C pea.l $b0202(pc) */
        push_long(m, r, 0x000B0086u);             /* 0x0B0080 jsr $45dda (rtd #4) */
        if (Bb_045DDA(m, r) < 0)
            return -1;
    }
    /* 0x0B0086 */
    rc = sparkle(m, r, 0x011Cu, 0x00A0u, 0x0050u, 0x000B0096u); /* 0x0B008E-0x0B0096 */
    if (rc < 0)
        return -1;
    if (rc == 0) {                                /* 0x0B009A bcs.b $b00a2 */
        a3 = r->a[3];
        wr16(m, a3 + 0x12u, (uint16_t)(rd16(m, a3 + 0x12u) - 0x7D0u)); /* 0x0B009C */
    }
    goto epilogue;

modeB:                                            /* 0x0B00A8 */
    d0 = (uint16_t)(d0 - 0x000Bu);                /* 0x0B00A8 subi.w #$b,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d1 = rd16(m, 0x000B02C0u + (uint32_t)(int16_t)d0 * 4u); /* 0x0B00AC */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;       /* move.w d1 live for the callee frame */
    d2 = rd16(m, 0x000B02C2u + (uint32_t)(int16_t)d0 * 4u); /* 0x0B00B2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    rc = sparkle(m, r, 0x0135u, d1, d2, 0x000B00C4u); /* 0x0B00B8-0x0B00C4 */
    if (rc < 0)
        return -1;
    goto epilogue;

mode1:                                            /* 0x0B02E0 */
    d0 = 2;                                       /* 0x0B02E0 move.w #$2,d0 */
    d3 = 0;                                       /* 0x0B02E4 clr.w d3 */
    for (;;) {
        d1 = rd16(m, 0x000B034Au + (uint32_t)(int16_t)d3 * 2u); /* 0x0B02E6 */
        d2 = rd16(m, 0x000B0352u + (uint32_t)(int16_t)d3 * 2u); /* 0x0B02EC */
        rc = sparkle(m, r, 0x00FAu, d1, d2, 0x000B02FEu);       /* 0x0B02F2-0x0B02FE */
        if (rc < 0)
            return -1;
        if (rc == 0) {                            /* 0x0B0302 bcs.w $b030c */
            wr8(m, r->a[3] + 0x28u, (uint8_t)d3); /* 0x0B0306 move.b d3,$28(a3) */
            d3 = (uint16_t)(d3 + 1u);             /* 0x0B030A addq.w #1,d3 */
        }
        d0--;                                     /* 0x0B030C dbra d0,$b02e6 */
        if (d0 == 0xFFFFu)
            break;
    }
    rc = sparkle(m, r, 0x0136u, 0x00A0u, 0x0030u, 0x000B0320u); /* 0x0B0310-0x0B0320 */
    if (rc < 0)
        return -1;
    if (rc == 0) {                                /* 0x0B0324 bcs.b $b0332 */
        a3 = r->a[3];
        wr8(m, a3 + 0x0Eu, 0x34u);                /* 0x0B0326 move.b #$34,$e(a3) */
        wr16(m, a3 + 0x2Cu, 2u);                  /* 0x0B032C move.w #$2,$2c(a3) */
    }
    rc = sparkle(m, r, 0x011Cu, 0x00A0u, 0x0048u, 0x000B0342u); /* 0x0B0332-0x0B0342 */
    if (rc < 0)
        return -1;
epilogue:
    /* 0x0B00A2 movem.l (a7)+,d0-d4/a1-a2 ; 0x0B00A6 rts */
    r->d[0] = sv_d0; r->d[1] = sv_d1; r->d[2] = sv_d2; r->d[3] = sv_d3;
    r->d[4] = sv_d4; r->a[1] = sv_a1; r->a[2] = sv_a2;
    r->a[7] += 28u;
    r->a[7] += 4u;
    return 0;
}
