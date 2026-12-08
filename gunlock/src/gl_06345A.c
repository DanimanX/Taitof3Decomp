/* ROM 0x06345A: (re)spawn step of the A4 object. If the global gate A5-0x5CE4
 * is set the object is just disabled (clr.w (a4)). Otherwise the mode byte
 * A5-0x34EF & 3 selects one of the 0x06347E / 0x06348E / 0x06349E arms through
 * the 0x063476 offset table (word offsets 0x01A4, 0x0008, 0x0018, 0x0028 used
 * as BYTE offsets by the following jmp, tab entry 0 = the 0x06361A rts), which
 * picks a speed byte D5. The rest is setup: A4+0x36 speed, A4+0x1C sub-pixel
 * velocity -0x280 (then +0xE), the 0x063504 handler pointer, scale A4+0x28/2C,
 * sprite A4+0x64 from A1+8, and the A4+0x68/0x6C scrolling pair. It then turns
 * the A4+0x38 angle into the X position through the 0x009E4E sine table, runs
 * the box test 0x025632, and finally clips and queues the sprite with 0x02D784
 * / 0x02B07C.
 *
 *   0x06345E bne.w 0x06361A (gate)      0x06346C table + 0x063472 jmp
 *   0x0634A8..0x063526 the setup block  0x063528..0x063546 X from the sine
 *   0x06354A..0x063560 the scroll integration
 *   0x063564 a second gate test (jmp 0x03B370, not translated)
 *   0x063570 jsr 0x025632 ; 0x06357E hit points ; 0x063584 the 0x0100 hit
 *            effect (needs 0x0B562A / 0x03B370)
 *   0x0635B2..0x063618 the sprite: 0x02D784 screen test then 0x02B07C
 *   0x06361A clr.w (a4) ; rts
 * Every captured pair leaves through the 0x06361A rts (the 0x0635EA bmi),
 * so the 0x063584 / 0x06356A paths are not counted.
 */
#include "gl_auto.h"

/* ROM 0x009E4E: D0 = ext.l(word at 0x009EF6 + (D0 & 0xFF)*2); A0 is clobbered.
 * (Not in gl_auto.h; the 0x009E5E twin differs only in the 0x009F76 table.) */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];

    r->a[0] = 0x00009EF6u;                          /* 0x009E4E lea $9ef6(pc),a0 */
    d0 = (d0 & 0xFFFF0000u) | (d0 & 0x00FFu);       /* 0x009E52 andi.w #$ff,d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, 0x00009EF6u + (d0 & 0xFFFFu) * 2u); /* 0x009E56 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu); /* 0x009E5A ext.l d0 */
    r->a[7] = sp + 4u;                              /* 0x009E5C rts */
}

int Gl_06345A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t sp = r->a[7];
    uint32_t off;
    uint16_t w;

    if (rd16(m, a5 - 0x5CE4u) != 0u) {              /* 0x06345A tst.w -$5ce4(a5) ; 0x06345E bne.w */
        wr16(m, a4, 0u);                            /* 0x06361A clr.w (a4) */
        r->a[7] = sp + 4u;                          /* 0x06361C rts */
        return 0;
    }

    r->d[5] = 0x00000000u;                          /* 0x063462 moveq #$0,d5 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint32_t)(rd8(m, a5 - 0x34EFu) & 3u); /* 0x063464 move.b -$34ef(a5),d0 ; 0x063468 andi.w #$3,d0 */
    w = rd16(m, 0x063476u + (r->d[0] & 0x0003u) * 2u); /* 0x06346C move.w $63476(pc,d0.w),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    off = (uint32_t)(int32_t)(int16_t)w;            /* 0x063472 jmp $63476(pc,d0.w): byte offset */

    if (off == 0x01A4u) {                           /* -> 0x06361A */
        wr16(m, a4, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }
    if (off == 0x0008u) {
        /* 0x06347E */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint32_t)rd8(m, a5 - 0x346Au);
        if (rd16(m, a5 - 0x34EAu) != 0u) {          /* 0x063482 ; 0x063486 beq */
            r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint32_t)rd8(m, a5 - 0x336Au); /* 0x063488 */
        }
    } else if (off == 0x0018u) {
        /* 0x06348E */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint32_t)rd8(m, a5 - 0x336Au);
        if (rd16(m, a5 - 0x33EAu) == 0u) {          /* 0x063492 ; 0x063496 bne */
            r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint32_t)rd8(m, a5 - 0x346Au); /* 0x063498 */
        }
    } else if (off == 0x0028u) {
        /* 0x06349E */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint32_t)rd8(m, a5 - 0x346Au);
        r->d[5] = (r->d[5] & 0xFFFFFF00u)
                | (uint32_t)(uint8_t)((r->d[5] & 0x00FFu) + rd8(m, a5 - 0x336Au)); /* 0x0634A2 add.b */
        r->d[5] = (r->d[5] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((int16_t)(r->d[5] & 0xFFFFu) >> 1); /* 0x0634A6 asr.w #1,d5 */
    } else {
        return -1;                                  /* no other table entry exists */
    }

    /* 0x0634A8 */
    r->d[5] = (r->d[5] & 0xFFFFu) * 0x00000006u;    /* 0x0634A8 mulu.w #$6,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint16_t)((r->d[5] & 0xFFFFu) + 0x003Cu);    /* 0x0634AC addi.w #$3c,d5 */
    wr16(m, a4 + 0x0036u, (uint16_t)r->d[5]);       /* 0x0634B0 move.w d5,$36(a4) */
    wr32(m, a4 + 0x001Cu, 0xFFFFFD80u);             /* 0x0634B4 move.l #$fffffd80,$1c(a4) */
    wr32(m, a4 + 0x0004u, 0x00063504u);             /* 0x0634BC move.l #$63504,$4(a4) */
    wr32(m, a4 + 0x0028u, 0x00000800u);             /* 0x0634C4 move.l #$800,$28(a4) */
    wr32(m, a4 + 0x002Cu, 0x00000800u);             /* 0x0634CC move.l #$800,$2c(a4) */
    wr16(m, a4 + 0x0060u, 0u);                      /* 0x0634D4 clr.w $60(a4) */
    wr16(m, a4 + 0x0046u, 0x0018u);                 /* 0x0634D8 move.w #$18,$46(a4) */
    wr16(m, a4 + 0x003Au, 0xFFFFu);                 /* 0x0634DE move.w #$ffff,$3a(a4) */
    wr32(m, a4 + 0x0064u, rd32(m, a1 + 0x0008u));   /* 0x0634E4 move.l $8(a1),$64(a4) */
    wr16(m, a4 + 0x0062u, 0x0030u);                 /* 0x0634EA move.w #$30,$62(a4) */
    wr32(m, a4 + 0x006Cu, rd32(m, a4 + 0x0008u));   /* 0x0634F0 move.l $8(a4),$6c(a4) */
    wr32(m, a4 + 0x0068u, 0x00000280u);             /* 0x0634F6 move.l #$280,$68(a4) */
    wr16(m, a4 + 0x003Au, 0xFFFFu);                 /* 0x0634FE move.w #$ffff,$3a(a4) */

    if ((int32_t)rd32(m, a4 + 0x0068u) < 0x780) {   /* 0x063504 cmpi.l #$780,$68(a4) ; 0x06350C bpl */
        wr32(m, a4 + 0x0068u, rd32(m, a4 + 0x0068u) + 0x00000078u); /* 0x06350E */
    }
    if ((int32_t)rd32(m, a4 + 0x001Cu) < (int32_t)0xFFFFFF00u) { /* 0x063516 ; 0x06351E bpl */
        wr32(m, a4 + 0x001Cu, rd32(m, a4 + 0x001Cu) + 0x0000000Eu); /* 0x063520 */
    }

    wr16(m, a4 + 0x0038u, (uint16_t)(rd16(m, a4 + 0x0038u) + 0x0160u)); /* 0x063528 addi.w #$160,$38(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd8(m, a4 + 0x0038u); /* 0x06352E move.b $38(a4),d0 */
    push_long(m, r, 0x00063538u);                   /* 0x063532 jsr $9e4e.l */
    sGl_009E4E(m, r);

    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);    /* 0x063538 asr.l #$5,d0 */
    r->d[1] = (uint32_t)((int32_t)rd32(m, a4 + 0x0068u) >> 8); /* 0x06353A..0x06353E */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[1] & 0xFFFFu)
                       * (int32_t)(int16_t)(r->d[0] & 0xFFFFu)); /* 0x063540 muls.w d1,d0 */
    r->d[0] += rd32(m, a4 + 0x006Cu);               /* 0x063542 add.l $6c(a4),d0 */
    wr32(m, a4 + 0x0008u, r->d[0]);                 /* 0x063546 move.l d0,$8(a4) */

    r->d[0] = (uint32_t)((int32_t)rd32(m, a4 + 0x0018u) >> 6); /* 0x06354A..0x06354E */
    wr32(m, a4 + 0x0018u, rd32(m, a4 + 0x0018u) - r->d[0]); /* 0x063550 sub.l d0,$18(a4) */
    r->d[0] = rd32(m, a4 + 0x0018u);                /* 0x063554 move.l $18(a4),d0 */
    wr32(m, a4 + 0x006Cu, rd32(m, a4 + 0x006Cu) + r->d[0]); /* 0x063558 add.l d0,$6c(a4) */
    r->d[1] = rd32(m, a4 + 0x001Cu);                /* 0x06355C move.l $1c(a4),d1 */
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + r->d[1]); /* 0x063560 add.l d1,$c(a4) */

    if (rd16(m, a5 - 0x5CE4u) != 0u) {              /* 0x063564 tst.w ; 0x063568 beq */
        return -1;                                  /* 0x06356A jmp $3b370: not translated */
    }
    push_long(m, r, 0x00063576u);                   /* 0x063570 jsr $25632.l */
    if (Gl_025632(m, r) < 0) {
        return -1;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x063576 move.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00003FFFu); /* 0x063578 andi.w #$3fff,d0 */
    if ((r->d[0] & 0xFFFFu) != 0u) {                /* 0x06357C beq.b $635b2 */
        w = (uint16_t)(rd16(m, a4 + 0x0036u) - (uint16_t)r->d[0]); /* 0x06357E sub.w d0,$36(a4) */
        wr16(m, a4 + 0x0036u, w);
        if ((w & 0x8000u) != 0u) {                  /* 0x063582 bpl.b $635a6 */
            /* 0x063584 hit effect: needs 0x0B562A and 0x03B370, not translated
             * (no capture reaches it yet, not counted) */
            return -1;
        }
        /* 0x0635A6 */
        if ((rd16(m, a4 + 0x003Au) & 0x8000u) == 0u) { /* 0x0635A6 tst.w $3a(a4) ; 0x0635AA bpl */
            goto L_635B2;
        }
        wr16(m, a4 + 0x003Au, 0x0001u);             /* 0x0635AC move.w #$1,$3a(a4) */
    }

L_635B2:
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u); /* 0x0635B2 move.w $46(a4),d3 */
    if ((rd16(m, a4 + 0x003Au) & 0x8000u) != 0u) {  /* 0x0635B6 tst.w $3a(a4) ; 0x0635BA bmi */
        goto L_635C4;
    }
    w = (uint16_t)(rd16(m, a4 + 0x003Au) - 1u);     /* 0x0635BC subq.w #1,$3a(a4) */
    wr16(m, a4 + 0x003Au, w);
    if ((w & 0x8000u) != 0u) {                      /* 0x0635C0 bmi */
        goto L_635C4;
    }
    r->d[3] = 0x00000002u;                          /* 0x0635C2 moveq #$2,d3 */

L_635C4:
    r->d[0] = rd32(m, a4 + 0x0008u);                /* 0x0635C4 move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x000Cu);                /* 0x0635C8 move.l $c(a4),d1 */
    wr16(m, a4 + 0x0060u, (uint16_t)(rd16(m, a4 + 0x0060u) + 1u)); /* 0x0635CC addq.w #$1,$60(a4) */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x0060u); /* 0x0635D0 move.w $60(a4),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((int16_t)(r->d[5] & 0xFFFFu) >> 2); /* 0x0635D4 asr.w #$2,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0x0007u); /* 0x0635D6 andi.w #$7,d5 */
    r->a[0] = 0x000C36ECu;                          /* 0x0635DA lea $c36ec.l,a0 */
    push_long(m, r, 0x000635E6u);                   /* 0x0635E0 jsr $2d784.l */
    if (Gl_02D784(m, r) < 0) {
        return -1;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint16_t)((r->d[0] & 0xFFFFu) + 0x0090u); /* 0x0635E6 addi.w #$90,d0 */
    if ((r->d[0] & 0x8000u) != 0u) {                /* 0x0635EA bmi.b */
        goto L_6361A;
    }
    if ((int16_t)(r->d[0] & 0xFFFFu) > 0x0120) {    /* 0x0635EC cmpi.w #$120,d0 ; 0x0635F0 bgt */
        goto L_6361A;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u)
            | (uint16_t)((r->d[1] & 0xFFFFu) + 0x0120u); /* 0x0635F2 addi.w #$120,d1 */
    if ((r->d[1] & 0x8000u) != 0u) {                /* 0x0635F6 bmi.b */
        goto L_6361A;
    }
    if ((int16_t)(r->d[1] & 0xFFFFu) > 0x0240) {    /* 0x0635F8 cmpi.w #$240,d1 ; 0x0635FC bgt */
        goto L_6361A;
    }
    r->d[0] = rd32(m, a4 + 0x0008u);                /* 0x0635FE move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x000Cu);                /* 0x063602 move.l $c(a4),d1 */
    r->d[2] = 0x00000000u;                          /* 0x063606 moveq #$0,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u); /* 0x063608 move.w $46(a4),d3 */
    r->a[0] = 0x000C36ECu;                          /* 0x06360C lea $c36ec.l,a0 */
    push_long(m, r, 0x00063618u);                   /* 0x063612 jsr $2b07c.l */
    if (Gl_02B07C(m, r) < 0) {
        return -1;
    }
    r->a[7] = sp + 4u;                              /* 0x063618 rts */
    return 0;

L_6361A:
    wr16(m, a4, 0u);                                /* 0x06361A clr.w (a4) */
    r->a[7] = sp + 4u;                              /* 0x06361C rts */
    return 0;
}
