/* ROM 0x04B154: first arming of an object: size/tint $28, cull flag $36=$DF,
 * display timer $3A=-1, the position at A4+8..0x14 projected through the
 * 0x02A0D4 scaler into the vertex pair at A4+0x48, the flip/anim byte copied
 * from $41(a4) into $38/$64/$66/$68/$6A, then fall into the shared body at
 * 0x04B322 (which queues the sprite through 0x02A514 and tails into
 * 0x03058A's draw path). */
#include "gl_auto.h"

/* ROM 0x02A0D4: D0 = D0 / (signed word at 0x403F04), D1 = (D1 - long at
 * 0x403F00) / (same divisor); both as 16-bit signed divisions (divs.w). */
static uint32_t s_divs_w(uint32_t dv, int16_t div)
{
    int32_t num = (int32_t)dv, q;

    if (div == 0)                                     /* trap: leaves Dn alone */
        return dv;
    q = num / div;
    if (q < -32768 || q > 32767)                      /* overflow: Dn unchanged */
        return dv;
    return ((uint32_t)(num % div) << 16) | (uint32_t)(q & 0xFFFF);
}

static void s02A0D4(const f3mem_t *m, f3regs_t *r)
{
    int16_t div;

    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, 0x403F04u); /* 0x02A0D4 move.w -$40fc(a5),d2 */
    div = (int16_t)(r->d[2] & 0xFFFFu);
    r->d[0] = s_divs_w(r->d[0], div);                  /* 0x02A0D8 divs.w d2,d0 */
    r->d[1] = r->d[1] - rd32(m, 0x403F00u);            /* 0x02A0DA sub.l -$4100(a5),d1 */
    r->d[1] = s_divs_w(r->d[1], div);                  /* 0x02A0DE divs.w d2,d1 */
    r->a[7] += 4u;                                     /* 0x02A0E0 rts */
}

int Gl_04B154(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x0046u, 0x0028u);                    /* 0x04B154 move.w #$28,$46(a4) */
    wr16(m, a4 + 0x0036u, 0x00DFu);                    /* 0x04B15A move.w #$df,$36(a4) */
    wr16(m, a4 + 0x003Au, 0xFFFFu);                    /* 0x04B160 move.w #$ffff,$3a(a4) */

    r->d[0] = rd32(m, a4 + 0x0008u);                   /* 0x04B166 move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x0014u);                   /* 0x04B16A move.l $14(a4),d1 */
    push_long(m, r, 0x04B174u);                        /* 0x04B16E jsr 0x2A0D4 */
    s02A0D4(m, r);
    wr16(m, a4 + 0x0048u, (uint16_t)r->d[0]);          /* 0x04B174 movem.w d0-d1,$48(a4) */
    wr16(m, a4 + 0x004Au, (uint16_t)r->d[1]);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0041u); /* 0x04B17A move.b $41(a4),d0 */
    wr8(m, a4 + 0x0038u, (uint8_t)r->d[0]);            /* 0x04B17E move.b d0,$38(a4) */
    wr8(m, a4 + 0x0064u, (uint8_t)r->d[0]);            /* 0x04B182 */
    wr8(m, a4 + 0x0066u, (uint8_t)r->d[0]);            /* 0x04B186 */
    wr8(m, a4 + 0x0068u, (uint8_t)r->d[0]);            /* 0x04B18A */
    wr8(m, a4 + 0x006Au, (uint8_t)r->d[0]);            /* 0x04B18E */
    wr32(m, a4 + 0x0004u, 0x0004B19Eu);                /* 0x04B192 move.l #$4b19e,$4(a4) */

    /* ---- 0x04B19A bra.w $4B322: shared body ---- */
    r->d[0] = rd32(m, a4 + 0x0014u) - rd32(m, 0x40569Cu); /* 0x04B322..0x04B326 */
    wr32(m, a4 + 0x000Cu, r->d[0]);                    /* 0x04B32A move.l d0,$c(a4) */

    if (rd8(m, a4 + 0x0042u) == 0u) {                  /* 0x04B32E tst.b $42(a4) */
        /* path A */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0028u;   /* 0x04B334 move.w #$28,d3 */
        if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) {     /* 0x04B338 tst.w $3a(a4) */
            wr16(m, a4 + 0x003Au, (uint16_t)(rd16(m, a4 + 0x003Au) - 1u)); /* 0x04B33E subq */
            if ((int16_t)rd16(m, a4 + 0x003Au) < 0)     /* 0x04B342 bmi */
                ;
            else
                r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0002u; /* 0x04B344 moveq #2,d3 */
        }
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0048u); /* 0x04B346 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x004Au);
        r->d[5] = 0u;                                  /* 0x04B34C moveq #0,d5 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x0068u); /* 0x04B34E */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | ((r->d[5] & 0xFFu) >> 4); /* 0x04B352 lsr.b #4 */
        r->a[0] = 0x000C11A4u;                         /* 0x04B354 lea.l $c11a4,a0 */
        push_long(m, r, 0x04B360u);                    /* 0x04B35A jsr 0x2A514 */
        if (Gl_02A514(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x0024u, (uint16_t)r->d[0]);      /* 0x04B360 movem.w d0-d1,$24(a4) */
        wr16(m, a4 + 0x0026u, (uint16_t)r->d[1]);
    } else {
        /* path B */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0034u;   /* 0x04B368 move.w #$34,d3 */
        if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) {     /* 0x04B36C tst.w $3a(a4) */
            wr16(m, a4 + 0x003Au, (uint16_t)(rd16(m, a4 + 0x003Au) - 1u)); /* 0x04B372 subq */
            if ((int16_t)rd16(m, a4 + 0x003Au) < 0)     /* 0x04B376 bmi */
                ;
            else
                r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0002u; /* 0x04B378 moveq #2,d3 */
        }
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0048u); /* 0x04B37A */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x004Au);
        r->d[5] = 0u;                                  /* 0x04B380 moveq #0,d5 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x0068u); /* 0x04B382 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) >> 4); /* 0x04B386 lsr.w #4 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((r->d[5] & 0xFFu) + (r->d[5] & 0xFFu)); /* 0x04B388 add.b */
        r->a[0] = 0x000C2D34u;                         /* 0x04B38A lea.l $c2d34,a0 */
        push_long(m, r, 0x04B396u);                    /* 0x04B390 jsr 0x2A514 */
        if (Gl_02A514(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x0024u, (uint16_t)r->d[0]);      /* 0x04B396 */
        wr16(m, a4 + 0x0026u, (uint16_t)r->d[1]);

        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0048u); /* 0x04B39C */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x004Au);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0028u;   /* 0x04B3A2 moveq #$28,d3 */
        r->a[0] = 0x000C1198u;                         /* 0x04B3A4 lea.l $c1198,a0 */
        push_long(m, r, 0x04B3B0u);                    /* 0x04B3AA jsr 0x2A454 */
        if (Gl_02A454(m, r) < 0)
            return -1;

        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0026u;   /* 0x04B3B0 move.w #$26,d3 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0048u); /* 0x04B3B4 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x004Au);
        r->a[0] = 0x000C480Cu;                         /* 0x04B3BA lea.l $c480c,a0 */
        push_long(m, r, 0x04B3C6u);                    /* 0x04B3C0 jsr 0x2A454 */
        if (Gl_02A454(m, r) < 0)
            return -1;
    }

    /* 0x04B3C6 cmpi.w #$ff40,$26(a4) ; bge.b $4b3d8 */
    if ((int16_t)rd16(m, a4 + 0x0026u) < (int16_t)0xFF40) {
        /* 0x04B3CE jsr 0x30880 ; 0x04B3D4 clr.w (a4) ; rts -- callee not
         * translated yet, so this call counts as undecompiled. */
        return -1;
    }

    /* 0x04B3D8 (shared tail): tst.w $36(a4) ; bmi -> rts */
    if ((int16_t)rd16(m, a4 + 0x0036u) < 0) {
        r->a[7] += 4u;                                 /* 0x04B3EA rts */
        return 0;
    }
    r->d[4] = 0u;                                      /* 0x04B3DE moveq #0,d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0004u;       /* 0x04B3E0 move.w #$4,d2 */
    return Gl_03058A(m, r);                            /* 0x04B3E4 jmp $3058a (tail) */
}
