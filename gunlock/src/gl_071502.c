/* ROM 0x071502: advance the boss approach and phase scripts, update articulated
 * hitboxes, apply damage and draw the surviving parts. */
#include "gl_auto.h"

/* ROM 0x009E4E: D0 = ext.l(word at 0x9EF6 + (D0 & 0xFF)*2), A0 = 0x9EF6. */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009EF6u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009EF6u + (uint32_t)(uint16_t)r->d[0] * 2u);
    r->a[7] += 4u;
}

/* ROM 0x009E5E: D0 = ext.l(word at 0x9F76 + (D0 & 0xFF)*2), A0 = 0x9F76. */
static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009F76u + (uint32_t)(uint16_t)r->d[0] * 2u);
    r->a[7] += 4u;
}

/* ROM 0x04B638 (local register-faithful copy preserving high bits of D2/D3): D1 = sin*D1, D0 = cos*D1. */
static void sGl_04B638(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d2 = (uint8_t)r->d[0];
    uint16_t d3 = (uint16_t)r->d[1];

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;                 /* 0x04B638 move.b d0, d2 */
    r->d[3] = set_word(r->d[3], d3);                        /* 0x04B63A move.w d1, d3 */

    push_long(m, r, 0x0004B642u);                           /* 0x04B63C jsr $9e4e.l */
    sGl_009E4E(m, r);
    r->d[1] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[1]);
    r->d[1] <<= 2;
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d2;                 /* 0x04B64A move.b d2, d0 */
    push_long(m, r, 0x0004B652u);                           /* 0x04B64C jsr $9e5e.l */
    sGl_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)d3 * (int32_t)(int16_t)r->d[0]);
    r->d[0] <<= 2;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);

    r->a[7] += 4u;                                          /* 0x04B65A rts */
}

/* ROM 0x0B55EA: copy one length-prefixed packet into the sound ring. */
static uint16_t copy_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t fifo, uint16_t ring)
{
    unsigned length = rd8(m, fifo);
    for (unsigned i = 0; i < length; ++i) {
        wr8(m, r->a[1] + (uint32_t)(int16_t)ring, rd8(m, fifo + i));
        ring = (ring + 1u) & 0x03FFu;
    }
    r->a[7] += 4u;
    return ring;
}

/* ROM 0x0B574E: send a sound command and update its channel cache. */
static void send_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t index = (uint16_t)((rd8(m, a0) - 1u) * 8u);
    index = (index & 0xFF00u) | (uint8_t)(index + rd8(m, a0 + 2u));
    uint32_t cache = r->a[5] + 0x7075u + (uint32_t)(int16_t)index;
    push_long(m, r, cache);
    uint8_t old = rd8(m, cache);
    uint32_t fifo = r->a[5] + 0x7122u;
    uint16_t ring = (uint16_t)r->d[1];
    const uint16_t headers[] = {0x058Fu, 0x068Du, 0x068Eu};
    const uint32_t returns[] = {0x0B577Eu, 0x0B5798u, 0x0B57B2u};
    const uint8_t fields[][4] = {
        {rd8(m, a0), rd8(m, a0 + 2u), old, 0u},
        {rd8(m, a0), rd8(m, a0 + 2u), rd8(m, a0 + 3u), rd8(m, a0 + 4u)},
        {rd8(m, a0), rd8(m, a0 + 2u), rd8(m, a0 + 5u), rd8(m, a0 + 1u)},
    };
    for (unsigned packet = old == 0u ? 1u : 0u; packet < 3u; ++packet) {
        unsigned len = headers[packet] >> 8;
        wr16(m, fifo, headers[packet]);
        for (unsigned i = 0; i < len - 2u; ++i)
            wr8(m, fifo + 2u + i, fields[packet][i]);
        push_long(m, r, returns[packet]);
        ring = copy_sound_packet(m, r, fifo, ring);
    }
    r->d[1] = set_word(r->d[1], ring);
    wr8(m, rd32(m, r->a[7]), rd8(m, a0 + 5u));
    r->a[7] += 8u;
}

/* ROM 0x0B563E: dispatch an enabled sound request through the sound table. */
static int dispatch_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    int16_t sound = (int16_t)rd16(m, r->a[7] + 0x1Cu);
    if (rd8(m, a5 + 0x70A0u) == 0u && sound >= 0 &&
        sound <= (int16_t)rd16(m, 0x0B5EB4u)) {
        r->a[1] = 0xC00000u;
        r->d[1] = set_word(r->d[1], rd16(m, 0xC00480u) >> 1);
        uint32_t a0 = rd32(m, rd32(m, a5 + 0x709Cu) + 4u * (uint16_t)sound);
        uint32_t target = 0x0B568Eu + (uint32_t)(int16_t)rd16(m, 0x0B568Eu + 2u * rd8(m, a0));
        r->a[0] = a0 + 1u;
        push_long(m, r, 0x0B5682u);
        if (target != 0x0B574Eu)
            return -1;
        send_sound(m, r);
        wr16(m, 0xC00480u, (uint16_t)(r->d[1] * 2u));
    }
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;
    return 0;
}

/* ROM 0x0B562A: gate a sound request on the current game and sound state. */
static int request_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) != 0u ||
        (rd8(m, a5 - 0x5D50u) != 0u && rd8(m, a5 - 0x5CF7u) != 0u))
        return dispatch_sound(m, r);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0307F4: accumulate active locks on this object. */
static int sub_0307F4(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x3Cu;
    return Gl_0307F8(m, r);
}

/* ROM 0x030880: detach the two banks of locks, preserving both BSR frames. */
static int sub_030880(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x3Cu;
    return Gl_030884(m, r);

}

/* ROM 0x03A3B8: allocate a slot, alternating forward and backward scans. */
static int sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[7]);
    uint32_t toggle = r->a[5] + 0x6209u;
    uint8_t flip = (uint8_t)~rd8(m, toggle);
    wr8(m, toggle, flip);
    for (unsigned i = 0; i < 48u; ++i) {
        uint32_t slot = flip & 0x80u ? 0x418A08u - (i + 1u) * 0x180u : 0x414208u + i * 0x180u;
        if (rd16(m, slot)) continue;
        r->a[1] = slot;
        wr16(m, slot, r->d[3]);
        wr32(m, slot + 4u, rd32(m, 0x3904Cu + (int16_t)r->d[3] * 4u));
        for (unsigned j = 0; j < 3; ++j) wr32(m, slot + 8u + j * 4u, r->d[j]);
        wr32(m, slot + 0x40u, r->d[4]);
        wr32(m, slot + 0x3Cu, 0u);
        wr16(m, slot + 0x34u, 0u);
        wr16(m, slot + 0x3Au, 0u);
        wr32(m, slot + 0x24u, 0x07FF07FFu);
        r->a[7] += 8u;
        return 0;
    }
    r->a[1] = 0;
    r->a[7] += 8u;
    return 0;
}

/* ROM 0x025676: bounding-box player-shot collision probe (0x0256AA + 0x025930) */
static int sub_025676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002567Au);                  /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0) {
        return -1;
    }
    return Gl_025930(m, r);                        /* 0x02567A bra.w $25930 */
}

/* ROM 0x049E5C: initialize limb timer record at (A3) with period D0.b */
static void sub_049E5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];

    wr8(m, a3, 0u);                                /* 0x049E5C sf.b (a3) */
    wr8(m, a3 + 1u, (uint8_t)r->d[0]);             /* 0x049E5E move.b d0,$1(a3) */
    wr16(m, a3 + 2u, 0u);                          /* 0x049E62 clr.w $2(a3) */
    r->a[7] += 4u;                                 /* 0x049E66 rts */
}

/* ROM 0x03A8EA: select nearest active player slot into A1 */
static void sub_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint8_t d4b;

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x03A8EA movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    d4b = rd8(m, a5 - 0x34EEu);                    /* 0x03A8F0 move.b -$34ee(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    if (d4b == 0u || (d4b & 2u) == 0u) {           /* 0x03A8F4..0x03A8FA */
        r->a[1] = a5 - 0x34ECu;                    /* 0x03A92A */
        r->a[7] += 4u;
        return;
    }
    if ((d4b & 1u) == 0u) {                        /* 0x03A8FC..0x03A900 */
        r->a[1] = a5 - 0x33ECu;                    /* 0x03A930 */
        r->a[7] += 4u;
        return;
    }
    push_long(m, r, r->d[1]);                      /* 0x03A902 */
    push_long(m, r, r->d[0]);
    r->d[2] = rd32(m, a5 - 0x34E4u);
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);
    Gl_00B7B6(m, r);
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, a5 - 0x33E4u);
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);
    Gl_00B7B6(m, r);
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[4]) {
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);
    r->a[1] = a5 - 0x34ECu;
    r->a[7] += 4u;
}

/* 0x0256A2: Test additional player hitboxes. */
static int sub_0256A2(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0256A2 jsr     $257ea(pc)                 */ push_long(m, r, 0x0256A6u);
    if (Gl_0257EA(m, r) < 0) return -1;
    /* 0x0256A6 bra.w   $25930                     */ return Gl_025930(m, r);
}

/* 0x005938: Set the stage event flag. */
static int sub_005938(const f3mem_t *m, f3regs_t *r)
{
    /* 0x005938 move.w  #$ffff, -$5cf2(a5)         */ wr16(m, r->a[5] - 0x5CF2u, 0xFFFFu);
    /* 0x00593E rts                                */ r->a[7] += 4u;
    return 0;
}

/* 0x07356C: run an immediate part script, preserving the caller's A1. */
static int sub_07356C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t tbl, a4 = r->a[4], a0 = r->a[0], a1 = r->a[1];

    for (;;) {
        uint16_t cmd, d1, d2, d3;

        cmd = rd16(m, a0);                          /* 0x07356C move.w (a0)+,d0 */
        a0 += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | cmd;
        if ((int16_t)cmd < 0) {                     /* 0x07356E bpl.b $73574 */
            r->d[0] = 0u;                           /* 0x073570 moveq #0,d0 */
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;                          /* 0x073572 rts */
            return 0;
        }

        d1 = rd16(m, a0);                           /* 0x073574 move.w (a0)+,d1 */
        d2 = rd16(m, a0 + 2u);                      /* 0x073576 move.w (a0)+,d2 */
        d3 = rd16(m, a0 + 4u);                      /* 0x073578 move.w (a0)+,d3 */
        a0 += 6u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;

        tbl = (uint32_t)(int32_t)(int16_t)cmd;      /* 0x07357A jmp ([$7362a,pc,d0.w*4]) */
        switch (tbl) {
        case 0u:                                    /* 0x073580 */
            if ((int16_t)rd16(m, a4 + 0x00B6u) >= 0) /* 0x073582 tst.w $b6(a4) ; bmi */
                wr16(m, a4 + 0x00BCu, d1);          /* 0x073586 move.w d1,$bc(a4) */
            wr16(m, a4 + 0x00ACu, d2);              /* 0x07358A movem.w d2-d3,$ac(a4) */
            wr16(m, a4 + 0x00AEu, d3);
            break;
        case 1u:                                    /* 0x073592 */
            if ((int16_t)rd16(m, a4 + 0x00D6u) < 0) /* 0x073594 tst.w $d6(a4) ; bpl */
                d1 = (uint16_t)(d1 + 7u);           /* 0x073598 addq.w #$7,d1 */
            wr16(m, a4 + 0x00DCu, d1);              /* 0x07359A move.w d1,$dc(a4) */
            wr16(m, a4 + 0x00CCu, d2);              /* 0x07359E movem.w d2-d3,$cc(a4) */
            wr16(m, a4 + 0x00CEu, d3);
            break;
        case 2u:                                    /* 0x0735A6 */
            if ((int16_t)rd16(m, a4 + 0x00F6u) < 0) /* 0x0735A8 tst.w $f6(a4) ; bpl */
                d1 = (uint16_t)(d1 + 7u);           /* 0x0735AC addq.w #$7,d1 */
            wr16(m, a4 + 0x00FCu, d1);              /* 0x0735AE move.w d1,$fc(a4) */
            wr16(m, a4 + 0x00ECu, d2);              /* 0x0735B2 movem.w d2-d3,$ec(a4) */
            wr16(m, a4 + 0x00EEu, d3);
            break;
        case 3u:                                    /* 0x0735BA */
            if ((int16_t)rd16(m, a4 + 0x0116u) >= 0) { /* 0x0735BC tst.w $116(a4) ; bmi */
                wr16(m, a4 + 0x011Cu, d1);          /* 0x0735C0 move.w d1,$11c(a4) */
                wr16(m, a4 + 0x010Cu, d2);          /* 0x0735C4 movem.w d2-d3,$10c(a4) */
                wr16(m, a4 + 0x010Eu, d3);
            }
            break;
        case 4u:                                    /* 0x0735CC */
            if ((int16_t)rd16(m, a4 + 0x0136u) >= 0) { /* 0x0735CE tst.w $136(a4) ; bmi */
                wr16(m, a4 + 0x013Cu, d1);          /* 0x0735D2 move.w d1,$13c(a4) */
                wr16(m, a4 + 0x012Cu, d2);          /* 0x0735D6 movem.w d2-d3,$12c(a4) */
                wr16(m, a4 + 0x012Eu, d3);
            }
            break;
        case 5u:                                    /* 0x0735DE */
            wr16(m, a4 + 0x014Eu, d1);              /* 0x0735DE move.w d1,$14e(a4) */
            wr16(m, a4 + 0x0148u, d2);              /* 0x0735E2 movem.w d2-d3,$148(a4) */
            wr16(m, a4 + 0x014Au, d3);
            break;
        case 6u:                                    /* 0x0735EA */
            wr16(m, a4 + 0x015Eu, d1);              /* 0x0735EA move.w d1,$15e(a4) */
            wr16(m, a4 + 0x0158u, d2);              /* 0x0735EE movem.w d2-d3,$158(a4) */
            wr16(m, a4 + 0x015Au, d3);
            break;
        case 7u:                                    /* 0x0735F8 */
            wr16(m, a4 + 0x016Eu, d1);              /* 0x0735F8 move.w d1,$16e(a4) */
            break;
        case 8u:                                    /* 0x073600 */
            wr16(m, a4 + 0x017Eu, d1);              /* 0x073600 move.w d1,$17e(a4) */
            wr16(m, a4 + 0x0178u, d2);              /* 0x073604 movem.w d2-d3,$178(a4) */
            wr16(m, a4 + 0x017Au, d3);
            break;
        case 9u:                                    /* 0x07360E */
            wr16(m, a4 + 0x018Eu, d1);              /* 0x07360E move.w d1,$18e(a4) */
            wr16(m, a4 + 0x0188u, d2);              /* 0x073612 movem.w d2-d3,$188(a4) */
            wr16(m, a4 + 0x018Au, d3);
            break;
        case 10u:                                   /* 0x07361C */
            wr16(m, a4 + 0x019Eu, d1);              /* 0x07361C move.w d1,$19e(a4) */
            wr16(m, a4 + 0x0198u, d2);              /* 0x073620 movem.w d2-d3,$198(a4) */
            wr16(m, a4 + 0x019Au, d3);
            break;
        default:                                    /* past the 11 table entries */
            break;
        }
    }
}

/* 0x073656: Clamp both long velocities and recompute the articulated part positions. */
static int sub_073656(const f3mem_t *m, f3regs_t *r)
{
    /* 0x073656 movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x07365C cmpi.l  #$80, d0                   */
    /* 0x073662 blt.b   $73678                     */ if ((int32_t)r->d[0] < (int32_t)0x80u) goto L073678;
    /* 0x073664 neg.l   d0                         */ r->d[0] = 0u - r->d[0];
    /* 0x073666 add.l   d0, d0                     */ r->d[0] = r->d[0] + r->d[0];
    /* 0x073668 cmpi.l  #$fffffc00, d0             */
    /* 0x07366E bgt.b   $73694                     */ if ((int32_t)r->d[0] > (int32_t)0xFFFFFC00u) goto L073694;
    /* 0x073670 move.l  #$fffffc00, d0             */ r->d[0] = 0xFFFFFC00u;
    /* 0x073676 bra.b   $73694                     */ goto L073694;
L073678:
    /* 0x073678 cmpi.l  #$ffffff80, d0             */
    /* 0x07367E bgt.b   $73692                     */ if ((int32_t)r->d[0] > (int32_t)0xFFFFFF80u) goto L073692;
    /* 0x073680 neg.l   d0                         */ r->d[0] = 0u - r->d[0];
    /* 0x073682 cmpi.l  #$400, d0                  */
    /* 0x073688 blt.b   $73694                     */ if ((int32_t)r->d[0] < (int32_t)0x400u) goto L073694;
    /* 0x07368A move.l  #$400, d0                  */ r->d[0] = 0x400u;
    /* 0x073690 bra.b   $73694                     */ goto L073694;
L073692:
    /* 0x073692 clr.l   d0                         */ r->d[0] = 0u;
L073694:
    /* 0x073694 cmpi.l  #$80, d1                   */
    /* 0x07369A blt.b   $736b0                     */ if ((int32_t)r->d[1] < (int32_t)0x80u) goto L0736B0;
    /* 0x07369C neg.l   d1                         */ r->d[1] = 0u - r->d[1];
    /* 0x07369E add.l   d1, d1                     */ r->d[1] = r->d[1] + r->d[1];
    /* 0x0736A0 cmpi.l  #$fffffc00, d1             */
    /* 0x0736A6 bgt.b   $736ce                     */ if ((int32_t)r->d[1] > (int32_t)0xFFFFFC00u) goto L0736CE;
    /* 0x0736A8 move.l  #$fffffc00, d1             */ r->d[1] = 0xFFFFFC00u;
    /* 0x0736AE bra.b   $736ce                     */ goto L0736CE;
L0736B0:
    /* 0x0736B0 cmpi.l  #$ffffff80, d1             */
    /* 0x0736B6 bgt.b   $736cc                     */ if ((int32_t)r->d[1] > (int32_t)0xFFFFFF80u) goto L0736CC;
    /* 0x0736B8 neg.l   d1                         */ r->d[1] = 0u - r->d[1];
    /* 0x0736BA add.l   d1, d1                     */ r->d[1] = r->d[1] + r->d[1];
    /* 0x0736BC cmpi.l  #$400, d1                  */
    /* 0x0736C2 blt.b   $736ce                     */ if ((int32_t)r->d[1] < (int32_t)0x400u) goto L0736CE;
    /* 0x0736C4 move.l  #$400, d1                  */ r->d[1] = 0x400u;
    /* 0x0736CA bra.b   $736ce                     */ goto L0736CE;
L0736CC:
    /* 0x0736CC clr.l   d1                         */ r->d[1] = 0u;
L0736CE:
    /* 0x0736CE movem.l d0-d1, $90(a4)             */ wr32(m, r->a[4] + 0x90u, r->d[0]);
    wr32(m, r->a[4] + 0x90u + 4u, r->d[1]);
    /* 0x0736D4 movem.l $8(a4), d0-d1              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    /* 0x0736DA move.l  $10(a4), d4                */ r->d[4] = rd32(m, r->a[4] + 0x10u);
    /* 0x0736DE movem.w $ac(a4), d2-d3             */ r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0xACu);
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0xACu + 2u);
    /* 0x0736E4 ext.l   d2                         */ r->d[2] = (int32_t)(int16_t)r->d[2];
    /* 0x0736E6 ext.l   d3                         */ r->d[3] = (int32_t)(int16_t)r->d[3];
    /* 0x0736E8 add.l   d0, d2                     */ r->d[2] = r->d[2] + r->d[0];
    /* 0x0736EA add.l   d1, d3                     */ r->d[3] = r->d[3] + r->d[1];
    /* 0x0736EC movem.l d2-d4, $a0(a4)             */ wr32(m, r->a[4] + 0xA0u, r->d[2]);
    wr32(m, r->a[4] + 0xA0u + 4u, r->d[3]);
    wr32(m, r->a[4] + 0xA0u + 8u, r->d[4]);
    /* 0x0736F2 movem.w $cc(a4), d2-d3             */ r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0xCCu);
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0xCCu + 2u);
    /* 0x0736F8 ext.l   d2                         */ r->d[2] = (int32_t)(int16_t)r->d[2];
    /* 0x0736FA ext.l   d3                         */ r->d[3] = (int32_t)(int16_t)r->d[3];
    /* 0x0736FC add.l   d0, d2                     */ r->d[2] = r->d[2] + r->d[0];
    /* 0x0736FE add.l   d1, d3                     */ r->d[3] = r->d[3] + r->d[1];
    /* 0x073700 movem.l d2-d4, $c0(a4)             */ wr32(m, r->a[4] + 0xC0u, r->d[2]);
    wr32(m, r->a[4] + 0xC0u + 4u, r->d[3]);
    wr32(m, r->a[4] + 0xC0u + 8u, r->d[4]);
    /* 0x073706 movem.w $ec(a4), d2-d3             */ r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0xECu);
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0xECu + 2u);
    /* 0x07370C ext.l   d2                         */ r->d[2] = (int32_t)(int16_t)r->d[2];
    /* 0x07370E ext.l   d3                         */ r->d[3] = (int32_t)(int16_t)r->d[3];
    /* 0x073710 add.l   d0, d2                     */ r->d[2] = r->d[2] + r->d[0];
    /* 0x073712 add.l   d1, d3                     */ r->d[3] = r->d[3] + r->d[1];
    /* 0x073714 movem.l d2-d4, $e0(a4)             */ wr32(m, r->a[4] + 0xE0u, r->d[2]);
    wr32(m, r->a[4] + 0xE0u + 4u, r->d[3]);
    wr32(m, r->a[4] + 0xE0u + 8u, r->d[4]);
    /* 0x07371A movem.w $10c(a4), d2-d3            */ r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x10Cu);
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x10Cu + 2u);
    /* 0x073720 ext.l   d2                         */ r->d[2] = (int32_t)(int16_t)r->d[2];
    /* 0x073722 ext.l   d3                         */ r->d[3] = (int32_t)(int16_t)r->d[3];
    /* 0x073724 add.l   d0, d2                     */ r->d[2] = r->d[2] + r->d[0];
    /* 0x073726 add.l   d1, d3                     */ r->d[3] = r->d[3] + r->d[1];
    /* 0x073728 movem.l d2-d4, $100(a4)            */ wr32(m, r->a[4] + 0x100u, r->d[2]);
    wr32(m, r->a[4] + 0x100u + 4u, r->d[3]);
    wr32(m, r->a[4] + 0x100u + 8u, r->d[4]);
    /* 0x07372E movem.w $12c(a4), d2-d3            */ r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x12Cu);
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x12Cu + 2u);
    /* 0x073734 ext.l   d2                         */ r->d[2] = (int32_t)(int16_t)r->d[2];
    /* 0x073736 ext.l   d3                         */ r->d[3] = (int32_t)(int16_t)r->d[3];
    /* 0x073738 add.l   d0, d2                     */ r->d[2] = r->d[2] + r->d[0];
    /* 0x07373A add.l   d1, d3                     */ r->d[3] = r->d[3] + r->d[1];
    /* 0x07373C movem.l d2-d4, $120(a4)            */ wr32(m, r->a[4] + 0x120u, r->d[2]);
    wr32(m, r->a[4] + 0x120u + 4u, r->d[3]);
    wr32(m, r->a[4] + 0x120u + 8u, r->d[4]);
    /* 0x073742 movem.w $148(a4), d2-d3            */ r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x148u);
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x148u + 2u);
    /* 0x073748 ext.l   d2                         */ r->d[2] = (int32_t)(int16_t)r->d[2];
    /* 0x07374A ext.l   d3                         */ r->d[3] = (int32_t)(int16_t)r->d[3];
    /* 0x07374C add.l   d0, d2                     */ r->d[2] = r->d[2] + r->d[0];
    /* 0x07374E add.l   d1, d3                     */ r->d[3] = r->d[3] + r->d[1];
    /* 0x073750 movem.l d2-d3, $140(a4)            */ wr32(m, r->a[4] + 0x140u, r->d[2]);
    wr32(m, r->a[4] + 0x140u + 4u, r->d[3]);
    /* 0x073756 movem.w $158(a4), d2-d3            */ r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x158u);
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x158u + 2u);
    /* 0x07375C ext.l   d2                         */ r->d[2] = (int32_t)(int16_t)r->d[2];
    /* 0x07375E ext.l   d3                         */ r->d[3] = (int32_t)(int16_t)r->d[3];
    /* 0x073760 add.l   d0, d2                     */ r->d[2] = r->d[2] + r->d[0];
    /* 0x073762 add.l   d1, d3                     */ r->d[3] = r->d[3] + r->d[1];
    /* 0x073764 movem.l d2-d3, $150(a4)            */ wr32(m, r->a[4] + 0x150u, r->d[2]);
    wr32(m, r->a[4] + 0x150u + 4u, r->d[3]);
    /* 0x07376A movem.w $178(a4), d2-d3            */ r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x178u);
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x178u + 2u);
    /* 0x073770 ext.l   d2                         */ r->d[2] = (int32_t)(int16_t)r->d[2];
    /* 0x073772 ext.l   d3                         */ r->d[3] = (int32_t)(int16_t)r->d[3];
    /* 0x073774 add.l   d0, d2                     */ r->d[2] = r->d[2] + r->d[0];
    /* 0x073776 add.l   d1, d3                     */ r->d[3] = r->d[3] + r->d[1];
    /* 0x073778 movem.l $90(a4), d4-d5             */ r->d[4] = rd32(m, r->a[4] + 0x90u);
    r->d[5] = rd32(m, r->a[4] + 0x90u + 4u);
    /* 0x07377E asr.l   #$1, d4                    */ r->d[4] = (int32_t)r->d[4] >> 1u;
    /* 0x073780 asr.l   #$1, d5                    */ r->d[5] = (int32_t)r->d[5] >> 1u;
    /* 0x073782 add.l   d4, d2                     */ r->d[2] = r->d[2] + r->d[4];
    /* 0x073784 add.l   d5, d3                     */ r->d[3] = r->d[3] + r->d[5];
    /* 0x073786 movem.l d2-d3, $170(a4)            */ wr32(m, r->a[4] + 0x170u, r->d[2]);
    wr32(m, r->a[4] + 0x170u + 4u, r->d[3]);
    /* 0x07378C movem.w $188(a4), d2-d3            */ r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x188u);
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x188u + 2u);
    /* 0x073792 ext.l   d2                         */ r->d[2] = (int32_t)(int16_t)r->d[2];
    /* 0x073794 ext.l   d3                         */ r->d[3] = (int32_t)(int16_t)r->d[3];
    /* 0x073796 add.l   $90(a4), d2                */ r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x90u);
    /* 0x07379A add.l   $94(a4), d3                */ r->d[3] = r->d[3] + rd32(m, r->a[4] + 0x94u);
    /* 0x07379E add.l   d0, d2                     */ r->d[2] = r->d[2] + r->d[0];
    /* 0x0737A0 add.l   d1, d3                     */ r->d[3] = r->d[3] + r->d[1];
    /* 0x0737A2 movem.l d2-d3, $180(a4)            */ wr32(m, r->a[4] + 0x180u, r->d[2]);
    wr32(m, r->a[4] + 0x180u + 4u, r->d[3]);
    /* 0x0737A8 movem.w $198(a4), d2-d3            */ r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x198u);
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x198u + 2u);
    /* 0x0737AE ext.l   d2                         */ r->d[2] = (int32_t)(int16_t)r->d[2];
    /* 0x0737B0 ext.l   d3                         */ r->d[3] = (int32_t)(int16_t)r->d[3];
    /* 0x0737B2 add.l   $90(a4), d2                */ r->d[2] = r->d[2] + rd32(m, r->a[4] + 0x90u);
    /* 0x0737B6 add.l   $94(a4), d3                */ r->d[3] = r->d[3] + rd32(m, r->a[4] + 0x94u);
    /* 0x0737BA add.l   d0, d2                     */ r->d[2] = r->d[2] + r->d[0];
    /* 0x0737BC add.l   d1, d3                     */ r->d[3] = r->d[3] + r->d[1];
    /* 0x0737BE movem.l d2-d3, $190(a4)            */ wr32(m, r->a[4] + 0x190u, r->d[2]);
    wr32(m, r->a[4] + 0x190u + 4u, r->d[3]);
    /* 0x0737C4 rts                                */ r->a[7] += 4u;
    return 0;
}

/* ROM 0x073968: MOVEQ clears the upper half before the DBRA scan. */
static int sub_073968(const f3mem_t *m, f3regs_t *r)
{
    r->d[7] = 7u;
    return Gl_073968(m, r);
}

/* ROM 0x049E74: the two attachment timers use sprite list 1. */
static int sub_049E74(const f3mem_t *m, f3regs_t *r)
{
    r->d[7] = 1u;                                    /* 0x049E74 */
    return Gl_049E88(m, r);                          /* 0x049E76 */
}

/* ROM 0x07388A: update the two emitters, mirrored around the boss. */
static int tick_emitters(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    if (!rd8(m, r->a[5] - 0x34EFu) || rd8(m, obj + 0x71u))
        return Gl_07388A(m, r);                      /* 0x07388A..0x0738A6 */

    for (unsigned side = 0; side < 2; ++side) {
        /* 0x0738A8..0x0738C2 and 0x0738CE..0x0738E8 */
        uint32_t part = obj + 0x140u + side * 16u;
        uint16_t index = rd16(m, part + 14u) - 10u;
        r->d[0] = set_word(r->d[0], index);
        if ((int16_t)index < 0) continue;
        uint32_t table = 0x0738F6u + 4u * (int16_t)(index * 2u);
        uint32_t dx = rd32(m, table);
        r->a[0] = table + 4u;
        r->d[0] = rd32(m, part) + (side ? dx : 0u - dx);
        r->d[1] = rd32(m, part + 4u) - rd32(m, table + 4u);
        r->a[3] = obj + 0x2B0u + side * 12u;         /* 0x0738C4, 0x0738EA */
        if (side) return sub_049E74(m, r);           /* 0x0738EE */
        push_long(m, r, 0x0738CEu);                  /* 0x0738C8 */
        if (sub_049E74(m, r) < 0) return -1;
    }
    r->a[7] += 4u;                                   /* 0x0738F4 */
    return 0;
}

/* ROM 0x047E32: the two side copies use the 16-direction table and
 * dispatch to 02A04E. The main sprite uses the shared 029BD8 path. */
static int draw_copy(const f3mem_t *m, f3regs_t *r)
{
    uint32_t part = r->a[3];
    if (rd32(m, part + 12u) != 0x02A04Eu || rd16(m, part + 2u) != 1u)
        return Gl_047E32(m, r);
    r->d[2] += 0x100u;                               /* 0x047E32 */
    uint32_t sequence = rd32(m, part + 4u);          /* 0x047E38 */
    uint16_t frame = rd16(m, part) + 1u;             /* 0x047E3C..0x047E40 */
    wr16(m, part, frame);
    uint16_t row = rd16(m, sequence + 2u * (int16_t)frame);
    if ((int16_t)row < 0) {                          /* 0x047E44..0x047E48 */
        row = 0;
        r->d[6] = 0;
        wr16(m, part, 0u);
    }
    /* 0x047E4A..0x047E50, 0x047E76..0x047E80 */
    uint16_t offset = row << 4;
    r->d[5] = set_word(r->d[5], (uint8_t)(r->d[5] + 8u) >> 4);
    /* 0x047EAE..0x047ECA */
    r->d[3] = ((uint32_t)offset << 17) | ((r->d[3] & 0xC0u) + 0x12u);
    r->d[6] = set_word(r->d[6], offset * 6u);
    r->a[0] = rd32(m, part + 8u) + (int16_t)r->d[6];
    r->a[3] = rd32(m, part + 12u);
    return Gl_02A04E(m, r);
}

/* ROM 0x0737D0: draw up to three copies of the object at A4 (main sprite plus
 * the two shadow/side copies at A4+0x2E0/0x2F0), each positioned from the
 * direction byte table at 0x0737C6 through the 8-way sine lookup helper at
 * 0x048FA0 and the packed vertex script via 0x047E32. */

/* ROM 0x048FA0: 8-way (d0 byte, quadrant) sine/cosine lookup.
 * D0.b selects the angle slice, D1 = radius: D1 = 40*D1, D0 = ((D0+4)&0xF8),
 * the slice handler rotates/negates the byte, EA = 0x49078 + (D0+D1).w, and the
 * two longs there come back in D0/D1 (order and signs per handler). A0 = EA+4.
 * Its jump table at 0x048FB8 has 8 entries: 0x48FD8 0x48FE6 0x48FFA 0x4900E
 * 0x49024 0x4903A 0x49052 0x49066. */
static void s048FA0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = d1w;
    uint32_t ea, v0, v1;
    uint8_t  b;
    int      h;

    d1w = (uint16_t)(d1w << 2);            /* 0x048FA2 lsl.w #2,d1 */
    d1w = (uint16_t)(d1w + d2w);           /* 0x048FA4 add.w d2,d1 */
    d1w = (uint16_t)(d1w << 3);            /* 0x048FA6 lsl.w #3,d1 */

    d0w = (uint16_t)(uint8_t)((uint8_t)d0w + 4u);  /* 0x048FA8 addq.b #4,d0 */
    d0w = (uint16_t)(d0w & 0x00F8u);               /* 0x048FAA andi.w #$f8,d0 */
    h = (int)((d0w >> 5) & 7u);                    /* 0x048FAE..0x048FB2 */

    b = (uint8_t)d0w;
    switch (h) {
    case 0:                                        /* 0x048FD8 */
        break;
    case 1:                                        /* 0x048FE6 */
        b = (uint8_t)(0u - b);                     /* neg.b d0 */
        b = (uint8_t)(b + 0x40u);                  /* addi.b #$40 */
        break;
    case 2:                                        /* 0x048FFA */
        b = (uint8_t)(b - 0x40u);                  /* subi.b #$40 */
        break;
    case 3:                                        /* 0x04900E */
        b = (uint8_t)(0u - b);                     /* neg.b d0 */
        b = (uint8_t)(b + 0x80u);                  /* addi.b #$80 */
        break;
    case 4:                                        /* 0x049024 */
        b = (uint8_t)(b - 0x80u);                  /* subi.b #$80 */
        break;
    case 5:                                        /* 0x04903A */
        b = (uint8_t)(0u - b);                     /* neg.b d0 */
        b = (uint8_t)(b + 0xC0u);                  /* addi.b #$c0 */
        break;
    case 6:                                        /* 0x049052 */
        b = (uint8_t)(b - 0xC0u);                  /* subi.b #$c0 */
        break;
    default:                                       /* 0x049066 */
        b = (uint8_t)(0u - b);                     /* neg.b d0 */
        break;
    }
    d0w = (uint16_t)((d0w & 0xFF00u) | b);
    d0w = (uint16_t)(d0w + d1w);                   /* add.w d1,d0 */
    ea = 0x049078u + (uint32_t)(int32_t)(int16_t)d0w;

    v0 = rd32(m, ea);                              /* move.l (a0)+,... */
    v1 = rd32(m, ea + 4u);                         /* move.l (a0),... */

    switch (h) {
    case 0:                                        /* d0 = [ea], d1 = [ea+4] */
        r->d[0] = v0;
        r->d[1] = v1;
        break;
    case 1:                                        /* d1 = [ea], d0 = [ea+4] */
        r->d[1] = v0;
        r->d[0] = v1;
        break;
    case 2:                                        /* d1 = [ea], d0 = -[ea+4] */
        r->d[1] = v0;
        r->d[0] = 0u - v1;
        break;
    case 3:                                        /* d0 = [ea], d1 = [ea+4], -d0 */
        r->d[0] = 0u - v0;
        r->d[1] = v1;
        break;
    case 4:                                        /* d0 = [ea], d1 = [ea+4], both neg */
        r->d[0] = 0u - v0;
        r->d[1] = 0u - v1;
        break;
    case 5:                                        /* d1 = [ea], d0 = [ea+4], both neg */
        r->d[1] = 0u - v0;
        r->d[0] = 0u - v1;
        break;
    case 6:                                        /* d1 = [ea], d0 = [ea+4], -d1 */
        r->d[1] = 0u - v0;
        r->d[0] = v1;
        break;
    default:                                       /* d0 = [ea], d1 = [ea+4], -d1 */
        r->d[0] = v0;
        r->d[1] = 0u - v1;
        break;
    }
    r->a[0] = ea + 4u;
    r->a[7] += 4u;                                 /* rts */
}

static int draw_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    if ((rd16(m, a4 + 0x0036u) & 0x8000u) != 0u) { /* 0x0737D0 tst.w $36(a4) / bmi */
        r->a[7] += 4u;                             /* 0x073888 rts */
        return 0;
    }

    /* 0x0737D8: D0.b = byte of the direction table at 0x737C6 */
    w = rd16(m, a4 + 0x016Eu);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;         /* move.w $16e(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x0737C6u + (uint32_t)(int32_t)(int16_t)w); /* move.b (d0,pc),d0 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x0737E0 move.b d0,d5 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0022u;   /* 0x0737E2 move.w #$22,d1 */

    push_long(m, r, 0x0737ECu);                    /* 0x0737E6 jsr 0x48FA0 */
    s048FA0(m, r);

    r->d[0] += rd32(m, a4 + 0x0008u);              /* 0x0737EC add.l $8(a4),d0 */
    r->d[1] += rd32(m, a4 + 0x000Cu);              /* 0x0737F0 add.l $c(a4),d1 */
    r->d[2] = rd32(m, a4 + 0x0010u);               /* 0x0737F4 move.l $10(a4),d2 */
    if (r->d[2] != 0u)                             /* 0x0737F8 beq */
        r->d[2] += 0x00000200u;                    /* 0x0737FA addi.l #$200,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u); /* 0x073800 */
    r->a[3] = a4 + 0x02D0u;                        /* 0x073804 lea.l $2d0(a4),a3 */

    push_long(m, r, 0x07380Eu);                    /* 0x073808 jsr 0x47E32 */
    if (draw_copy(m, r) < 0)
        return -1;

    if (rd8(m, a4 + 0x0070u) == 0u) {              /* 0x07380E tst.b $70(a4) / beq */
        r->a[7] += 4u;                             /* 0x073888 rts */
        return 0;
    }

    r->d[4] = 0u;                                  /* 0x073814 moveq #0,d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u); /* 0x073816 move.b $44(a4),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((r->d[4] & 0xFFFFu) + 0x0060u); /* 0x07381A */
    if ((r->d[4] & 0xFFFFu) > 0x00FFu)             /* 0x07381E cmpi.w #$ff / bls */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x00FFu;   /* 0x073824 move.w #$ff,d4 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (r->d[4] & 0xFFFFu); /* 0x073828 move.w d4,d7 */

    r->d[2] = rd32(m, a4 + 0x0010u);               /* 0x07382A move.l $10(a4),d2 */
    if (r->d[2] != 0u)                             /* 0x07382E beq */
        r->d[2] += 0x00000400u;                    /* 0x073830 addi.l #$400,d2 */

    r->d[0] = rd32(m, a4 + 0x0180u);               /* 0x073836 movem.l $180(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0184u);
    r->d[0] -= 0x00000E00u;                        /* 0x07383C subi.l #$e00,d0 */
    r->d[1] -= 0x00002000u;                        /* 0x073842 subi.l #$2000,d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u); /* 0x073848 */
    r->d[5] = 0x00000070u;                         /* 0x07384C moveq #$70,d5 */
    r->a[3] = a4 + 0x02E0u;                        /* 0x07384E lea.l $2e0(a4),a3 */

    push_long(m, r, 0x073858u);                    /* 0x073852 jsr 0x47E32 */
    if (draw_copy(m, r) < 0)
        return -1;

    r->d[4] = (r->d[4] & 0xFFFF0000u) | (r->d[7] & 0xFFFFu); /* 0x073858 move.w d7,d4 */

    r->d[2] = rd32(m, a4 + 0x0010u);               /* 0x07385A move.l $10(a4),d2 */
    if (r->d[2] != 0u)                             /* 0x07385E beq */
        r->d[2] += 0x00000400u;                    /* 0x073860 addi.l #$400,d2 */

    r->d[0] = rd32(m, a4 + 0x0190u);               /* 0x073866 movem.l $190(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0194u);
    r->d[0] += 0x00000E00u;                        /* 0x07386C addi.l #$e00,d0 */
    r->d[1] -= 0x00002000u;                        /* 0x073872 subi.l #$2000,d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u); /* 0x073878 */
    r->d[5] = 0x00000010u;                         /* 0x07387C moveq #$10,d5 */
    r->a[3] = a4 + 0x02F0u;                        /* 0x07387E lea.l $2f0(a4),a3 */

    return draw_copy(m, r);                        /* 0x073882 jmp 0x47E32 (tail) */
}

int Gl_071502(const f3mem_t *m, f3regs_t *r)
{
    /* The object runner calls the frame routine saved at A4+4.
     * Dispatch by entry PC so a fresh call still runs the initializer. */
    switch (r->pc) {
    case 0x07153Cu: goto L07153C;
    case 0x07160Cu: goto L07160C;
    case 0x071620u: goto L071620;
    case 0x07164Cu: goto L07164C;
    case 0x0716EEu: goto L0716EE;
    case 0x071754u: goto L071754;
    case 0x0717B8u: goto L0717B8;
    case 0x07181Au: goto L07181A;
    case 0x07197Au: goto L07197A;
    case 0x0719C2u: goto L0719C2;
    case 0x071A42u: goto L071A42;
    case 0x071AC2u: goto L071AC2;
    case 0x071B42u: goto L071B42;
    case 0x071BECu: goto L071BEC;
    case 0x071BFAu: goto L071BFA;
    case 0x071C44u: goto L071C44;
    case 0x071CECu: goto L071CEC;
    default: break;
    }

    /* 0x071502 move.l  #$7153c, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x7153Cu);
    /* 0x07150A sf.b    $71(a4)                    */ wr8(m, r->a[4] + 0x71u, 0u);
    /* 0x07150E move.w  $64(a4), $66(a4)           */ wr16(m, r->a[4] + 0x66u, rd16(m, r->a[4] + 0x64u));
    /* 0x071514 move.w  #$9, $64(a4)               */ wr16(m, r->a[4] + 0x64u, 9u);
    /* 0x07151A move.w  #$28, $60(a4)              */ wr16(m, r->a[4] + 0x60u, 0x28u);
    /* 0x071520 move.l  ([$6c, a4], $8), d0        */ r->d[0] = rd32(m, rd32(m, r->a[4] + 0x6Cu) + 8u);
    /* 0x071528 asr.l   #$2, d0                    */ r->d[0] = (int32_t)r->d[0] >> 2u;
    /* 0x07152A move.b  #$0, $80(a4)               */ wr8(m, r->a[4] + 0x80u, 0u);
    /* 0x071530 sub.l   $8(a4), d0                 */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 8u);
    /* 0x071534 bpl.b   $7153c                     */ if ((int32_t)r->d[0] >= 0) goto L07153C;
    /* 0x071536 move.b  #$80, $80(a4)              */ wr8(m, r->a[4] + 0x80u, 0x80u);

    /* Approach the clamped target until close enough or the timer expires. */
L07153C:
    /* 0x07153C subq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - 1u);
    /* 0x071540 bmi.b   $715be                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) < 0) goto L0715BE;
    /* 0x071542 movem.l $8(a4), d0-d1              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    /* 0x071548 movem.l ([$6c, a4], $8), d2-d3     */ r->d[2] = rd32(m, rd32(m, r->a[4] + 0x6Cu) + 8u);
    r->d[3] = rd32(m, rd32(m, r->a[4] + 0x6Cu) + 8u + 4u);
    /* 0x071552 asr.l   #$2, d2                    */ r->d[2] = (int32_t)r->d[2] >> 2u;
    /* 0x071554 addi.l  #$8000, d3                 */ r->d[3] = r->d[3] + 0x8000u;
    /* 0x07155A cmpi.l  #$4000, d3                 */
    /* 0x071560 bge.b   $7156a                     */ if ((int32_t)r->d[3] >= (int32_t)0x4000u) goto L07156A;
    /* 0x071562 move.l  #$4000, d3                 */ r->d[3] = 0x4000u;
    /* 0x071568 bra.b   $71578                     */ goto L071578;
L07156A:
    /* 0x07156A cmpi.l  #$8000, d3                 */
    /* 0x071570 ble.b   $71578                     */ if ((int32_t)r->d[3] <= (int32_t)0x8000u) goto L071578;
    /* 0x071572 move.l  #$8000, d3                 */ r->d[3] = 0x8000u;
L071578:
    /* 0x071578 jsr     $a6c2.l                    */ push_long(m, r, 0x07157Eu);
    if (Gl_00A6C2(m, r) < 0) return -1;
    /* 0x07157E cmpi.w  #$10, d1                   */
    /* 0x071582 bls.b   $715be                     */ if ((uint16_t)r->d[1] <= 0x10u) goto L0715BE;
    /* 0x071584 move.w  #$200, $82(a4)             */ wr16(m, r->a[4] + 0x82u, 0x200u);
    /* 0x07158A move.w  #$140, d1                  */ r->d[1] = set_word(r->d[1], 0x140u);
    /* 0x07158E move.b  $80(a4), d2                */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x80u));
    /* 0x071592 sub.b   d0, d2                     */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(r->d[2] - r->d[0]);
    /* 0x071594 addi.b  #$18, d2                   */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(r->d[2] + 0x18u);
    /* 0x071598 cmpi.b  #$30, d2                   */
    /* 0x07159C bls.w   $715aa                     */ if ((uint8_t)r->d[2] <= 0x30u) goto L0715AA;
    /* 0x0715A0 move.w  #$e0, $82(a4)              */ wr16(m, r->a[4] + 0x82u, 0xE0u);
    /* 0x0715A6 move.w  #$500, d1                  */ r->d[1] = set_word(r->d[1], 0x500u);
L0715AA:
    /* 0x0715AA move.b  d0, d2                     */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(r->d[0]);
    /* 0x0715AC move.w  $80(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x80u));
    /* 0x0715B0 jsr     $3a982.l                   */ push_long(m, r, 0x0715B6u);
    if (Gl_03A982(m, r) < 0) return -1;
    /* 0x0715B6 move.w  d0, $80(a4)                */ wr16(m, r->a[4] + 0x80u, r->d[0]);
    /* 0x0715BA bra.w   $71d2c                     */ goto L071D2C;
L0715BE:
    /* 0x0715BE tst.b   -$34ef(a5)                 */
    /* 0x0715C2 beq.w   $71d94                     */ if (rd8(m, r->a[5] - 0x34EFu) == 0) goto L071D94;
    /* 0x0715C6 move.l  #$7160c, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x7160Cu);
    /* 0x0715CE clr.w   $7a(a4)                    */ wr16(m, r->a[4] + 0x7Au, 0u);
    /* 0x0715D2 move.l  #$71826, $7c(a4)           */ wr32(m, r->a[4] + 0x7Cu, 0x71826u);
    /* 0x0715DA move.w  -$5cf0(a5), d0             */ r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x5CF0u));
    /* 0x0715DE lsr.w   #$1, d0                    */ r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 1u);
    /* 0x0715E0 neg.w   d0                         */ r->d[0] = set_word(r->d[0], 0u - r->d[0]);
    /* 0x0715E2 addq.w  #$7, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] + 7u);
    /* 0x0715E4 move.w  d0, $60(a4)                */ wr16(m, r->a[4] + 0x60u, r->d[0]);
    /* 0x0715E8 addi.w  #$34, d0                   */ r->d[0] = set_word(r->d[0], r->d[0] + 0x34u);
    /* 0x0715EC lea.l   $2b0(a4), a3               */ r->a[3] = r->a[4] + 0x2B0u;
    /* 0x0715F0 jsr     $49e5c.l                   */ push_long(m, r, 0x0715F6u);
    sub_049E5C(m, r);
    /* 0x0715F6 lea.l   $2bc(a4), a3               */ r->a[3] = r->a[4] + 0x2BCu;
    /* 0x0715FA jsr     $49e5c.l                   */ push_long(m, r, 0x071600u);
    sub_049E5C(m, r);
    /* 0x071600 move.w  #$4f, -(a7)                */ push_word(m, r, 0x4Fu);
    /* 0x071604 jsr     $b562a.l                   */ push_long(m, r, 0x07160Au);
    if (request_sound(m, r) < 0) return -1;
    /* 0x07160A addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;

    /* Wait for the opening script, then time the sweep. */
L07160C:
    /* 0x07160C jsr     $7388a(pc)                 */ push_long(m, r, 0x071610u);
    if (tick_emitters(m, r) < 0) return -1;
    /* 0x071610 jsr     $73542(pc)                 */ push_long(m, r, 0x071614u);
    if (Gl_073542(m, r) < 0) return -1;
    /* 0x071614 bpl.w   $71de0                     */ if ((int16_t)rd16(m, r->a[4] + 0x7Au) >= 0) goto L071DE0;
    /* 0x071618 move.l  #$71620, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x71620u);
L071620:
    /* 0x071620 subq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - 1u);
    /* 0x071624 bmi.b   $7162e                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) < 0) goto L07162E;
    /* 0x071626 jsr     $7388a(pc)                 */ push_long(m, r, 0x07162Au);
    if (tick_emitters(m, r) < 0) return -1;
    /* 0x07162A bra.w   $71de0                     */ goto L071DE0;
L07162E:
    /* 0x07162E move.l  #$7164c, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x7164Cu);
    /* 0x071636 clr.w   $7a(a4)                    */ wr16(m, r->a[4] + 0x7Au, 0u);
    /* 0x07163A move.l  #$71834, $7c(a4)           */ wr32(m, r->a[4] + 0x7Cu, 0x71834u);
    /* 0x071642 move.w  #$4000, $80(a4)            */ wr16(m, r->a[4] + 0x80u, 0x4000u);
    /* 0x071648 clr.w   $82(a4)                    */ wr16(m, r->a[4] + 0x82u, 0u);
L07164C:
    /* 0x07164C jsr     $73542(pc)                 */ push_long(m, r, 0x071650u);
    if (Gl_073542(m, r) < 0) return -1;
    /* 0x071650 bmi.b   $71670                     */ if ((int16_t)rd16(m, r->a[4] + 0x7Au) < 0) goto L071670;
    /* 0x071652 jsr     $7388a(pc)                 */ push_long(m, r, 0x071656u);
    if (tick_emitters(m, r) < 0) return -1;
    /* 0x071656 addi.w  #$20, $82(a4)              */ wr16(m, r->a[4] + 0x82u, rd16(m, r->a[4] + 0x82u) + 0x20u);
    /* 0x07165C cmpi.w  #$1a0, $82(a4)             */
    /* 0x071662 bls.w   $71d60                     */ if (rd16(m, r->a[4] + 0x82u) <= 0x1A0u) goto L071D60;
    /* 0x071666 move.w  #$1a0, $82(a4)             */ wr16(m, r->a[4] + 0x82u, 0x1A0u);
    /* 0x07166C bra.w   $71d60                     */ goto L071D60;

    /* Emit paired shots from the two moving parts. */
L071670:
    /* 0x071670 move.l  #$716ee, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x716EEu);
    /* 0x071678 clr.w   $7a(a4)                    */ wr16(m, r->a[4] + 0x7Au, 0u);
    /* 0x07167C move.l  #$7184e, $7c(a4)           */ wr32(m, r->a[4] + 0x7Cu, 0x7184Eu);
    /* 0x071684 move.w  #$3, $60(a4)               */ wr16(m, r->a[4] + 0x60u, 3u);
    /* 0x07168A tst.b   $71(a4)                    */
    /* 0x07168E bne.w   $71812                     */ if (rd8(m, r->a[4] + 0x71u) != 0) goto L071812;
    /* 0x071692 move.w  #$4f, -(a7)                */ push_word(m, r, 0x4Fu);
    /* 0x071696 jsr     $b57d2.l                   */ push_long(m, r, 0x07169Cu);
    if (Gl_0B57D2(m, r) < 0) return -1;
    /* 0x07169C addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x07169E movem.l $140(a4), d0-d1            */ r->d[0] = rd32(m, r->a[4] + 0x140u);
    r->d[1] = rd32(m, r->a[4] + 0x140u + 4u);
    /* 0x0716A4 subi.l  #$1500, d0                 */ r->d[0] = r->d[0] - 0x1500u;
    /* 0x0716AA subi.l  #$4500, d1                 */ r->d[1] = r->d[1] - 0x4500u;
    /* 0x0716B0 move.b  #$98, d5                   */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(0x98u);
    /* 0x0716B4 lea.l   $8(a4), a0                 */ r->a[0] = r->a[4] + 8u;
    /* 0x0716B8 jsr     $74c7a.l                   */ push_long(m, r, 0x0716BEu);
    if (Gl_074C7A(m, r) < 0) return -1;
    /* 0x0716BE movem.l $150(a4), d0-d1            */ r->d[0] = rd32(m, r->a[4] + 0x150u);
    r->d[1] = rd32(m, r->a[4] + 0x150u + 4u);
    /* 0x0716C4 addi.l  #$1500, d0                 */ r->d[0] = r->d[0] + 0x1500u;
    /* 0x0716CA subi.l  #$4500, d1                 */ r->d[1] = r->d[1] - 0x4500u;
    /* 0x0716D0 move.b  #$e8, d5                   */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(0xE8u);
    /* 0x0716D4 lea.l   $8(a4), a0                 */ r->a[0] = r->a[4] + 8u;
    /* 0x0716D8 jsr     $74c7a.l                   */ push_long(m, r, 0x0716DEu);
    if (Gl_074C7A(m, r) < 0) return -1;
    /* 0x0716DE move.w  #$1f, -(a7)                */ push_word(m, r, 0x1Fu);
    /* 0x0716E2 jsr     $b562a.l                   */ push_long(m, r, 0x0716E8u);
    if (request_sound(m, r) < 0) return -1;
    /* 0x0716E8 addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x0716EA bra.w   $7181a                     */ goto L07181A;
L0716EE:
    /* 0x0716EE subq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - 1u);
    /* 0x0716F2 bpl.w   $7181a                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) >= 0) goto L07181A;
    /* 0x0716F6 move.l  #$71754, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x71754u);
    /* 0x0716FE move.w  #$3, $60(a4)               */ wr16(m, r->a[4] + 0x60u, 3u);
    /* 0x071704 movem.l $140(a4), d0-d1            */ r->d[0] = rd32(m, r->a[4] + 0x140u);
    r->d[1] = rd32(m, r->a[4] + 0x140u + 4u);
    /* 0x07170A subi.l  #$1400, d0                 */ r->d[0] = r->d[0] - 0x1400u;
    /* 0x071710 subi.l  #$4600, d1                 */ r->d[1] = r->d[1] - 0x4600u;
    /* 0x071716 move.b  #$b0, d5                   */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(0xB0u);
    /* 0x07171A lea.l   $8(a4), a0                 */ r->a[0] = r->a[4] + 8u;
    /* 0x07171E jsr     $74c7a.l                   */ push_long(m, r, 0x071724u);
    if (Gl_074C7A(m, r) < 0) return -1;
    /* 0x071724 movem.l $150(a4), d0-d1            */ r->d[0] = rd32(m, r->a[4] + 0x150u);
    r->d[1] = rd32(m, r->a[4] + 0x150u + 4u);
    /* 0x07172A addi.l  #$1400, d0                 */ r->d[0] = r->d[0] + 0x1400u;
    /* 0x071730 subi.l  #$4600, d1                 */ r->d[1] = r->d[1] - 0x4600u;
    /* 0x071736 move.b  #$d0, d5                   */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(0xD0u);
    /* 0x07173A lea.l   $8(a4), a0                 */ r->a[0] = r->a[4] + 8u;
    /* 0x07173E jsr     $74c7a.l                   */ push_long(m, r, 0x071744u);
    if (Gl_074C7A(m, r) < 0) return -1;
    /* 0x071744 move.w  #$1f, -(a7)                */ push_word(m, r, 0x1Fu);
    /* 0x071748 jsr     $b562a.l                   */ push_long(m, r, 0x07174Eu);
    if (request_sound(m, r) < 0) return -1;
    /* 0x07174E addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x071750 bra.w   $7181a                     */ goto L07181A;
L071754:
    /* 0x071754 subq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - 1u);
    /* 0x071758 bpl.w   $7181a                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) >= 0) goto L07181A;
    /* 0x07175C move.l  #$717b8, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x717B8u);
    /* 0x071764 move.w  #$3, $60(a4)               */ wr16(m, r->a[4] + 0x60u, 3u);
    /* 0x07176A movem.l $140(a4), d0-d1            */ r->d[0] = rd32(m, r->a[4] + 0x140u);
    r->d[1] = rd32(m, r->a[4] + 0x140u + 4u);
    /* 0x071770 subi.l  #$1300, d0                 */ r->d[0] = r->d[0] - 0x1300u;
    /* 0x071776 subi.l  #$4600, d1                 */ r->d[1] = r->d[1] - 0x4600u;
    /* 0x07177C move.b  #$c8, d5                   */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(0xC8u);
    /* 0x071780 lea.l   $8(a4), a0                 */ r->a[0] = r->a[4] + 8u;
    /* 0x071784 jsr     $74c7a.l                   */ push_long(m, r, 0x07178Au);
    if (Gl_074C7A(m, r) < 0) return -1;
    /* 0x07178A movem.l $150(a4), d0-d1            */ r->d[0] = rd32(m, r->a[4] + 0x150u);
    r->d[1] = rd32(m, r->a[4] + 0x150u + 4u);
    /* 0x071790 addi.l  #$1300, d0                 */ r->d[0] = r->d[0] + 0x1300u;
    /* 0x071796 subi.l  #$4600, d1                 */ r->d[1] = r->d[1] - 0x4600u;
    /* 0x07179C move.b  #$b8, d5                   */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(0xB8u);
    /* 0x0717A0 lea.l   $8(a4), a0                 */ r->a[0] = r->a[4] + 8u;
    /* 0x0717A4 jsr     $74c7a.l                   */ push_long(m, r, 0x0717AAu);
    if (Gl_074C7A(m, r) < 0) return -1;
    /* 0x0717AA move.w  #$1f, -(a7)                */ push_word(m, r, 0x1Fu);
    /* 0x0717AE jsr     $b562a.l                   */ push_long(m, r, 0x0717B4u);
    if (request_sound(m, r) < 0) return -1;
    /* 0x0717B4 addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x0717B6 bra.b   $7181a                     */ goto L07181A;
L0717B8:
    /* 0x0717B8 subq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - 1u);
    /* 0x0717BC bpl.b   $7181a                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) >= 0) goto L07181A;
    /* 0x0717BE cmpi.w  #$f, -$5cf0(a5)            */
    /* 0x0717C4 bcs.b   $71812                     */ if (rd16(m, r->a[5] - 0x5CF0u) < 0xFu) goto L071812;
    /* 0x0717C6 movem.l $140(a4), d0-d1            */ r->d[0] = rd32(m, r->a[4] + 0x140u);
    r->d[1] = rd32(m, r->a[4] + 0x140u + 4u);
    /* 0x0717CC subi.l  #$1200, d0                 */ r->d[0] = r->d[0] - 0x1200u;
    /* 0x0717D2 subi.l  #$4500, d1                 */ r->d[1] = r->d[1] - 0x4500u;
    /* 0x0717D8 move.b  #$e0, d5                   */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(0xE0u);
    /* 0x0717DC lea.l   $8(a4), a0                 */ r->a[0] = r->a[4] + 8u;
    /* 0x0717E0 jsr     $74c7a.l                   */ push_long(m, r, 0x0717E6u);
    if (Gl_074C7A(m, r) < 0) return -1;
    /* 0x0717E6 movem.l $150(a4), d0-d1            */ r->d[0] = rd32(m, r->a[4] + 0x150u);
    r->d[1] = rd32(m, r->a[4] + 0x150u + 4u);
    /* 0x0717EC addi.l  #$1200, d0                 */ r->d[0] = r->d[0] + 0x1200u;
    /* 0x0717F2 subi.l  #$4500, d1                 */ r->d[1] = r->d[1] - 0x4500u;
    /* 0x0717F8 move.b  #$a0, d5                   */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(0xA0u);
    /* 0x0717FC lea.l   $8(a4), a0                 */ r->a[0] = r->a[4] + 8u;
    /* 0x071800 move.w  #$1f, -(a7)                */ push_word(m, r, 0x1Fu);
    /* 0x071804 jsr     $b562a.l                   */ push_long(m, r, 0x07180Au);
    if (request_sound(m, r) < 0) return -1;
    /* 0x07180A addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x07180C jsr     $74c7a.l                   */ push_long(m, r, 0x071812u);
    if (Gl_074C7A(m, r) < 0) return -1;
L071812:
    /* 0x071812 move.l  #$7181a, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x7181Au);
L07181A:
    /* 0x07181A jsr     $73542(pc)                 */ push_long(m, r, 0x07181Eu);
    if (Gl_073542(m, r) < 0) return -1;
    /* 0x07181E bmi.w   $6ef2e                     */ if ((int16_t)rd16(m, r->a[4] + 0x7Au) < 0) goto dispatch;
    /* 0x071822 bra.w   $71de0                     */ goto L071DE0;

    /* DATA 0x071826-0x071979: duration/pointer lists and part commands for 0x073542, selected at 0x0715D2, 0x07163A and 0x07167C. */
L07197A:
    /* 0x07197A move.w  #$a, $64(a4)               */ wr16(m, r->a[4] + 0x64u, 0xAu);
    /* 0x071980 move.l  #$71994, $7c(a4)           */ wr32(m, r->a[4] + 0x7Cu, 0x71994u);
    /* 0x071988 move.l  #$0, $18(a4)               */ wr32(m, r->a[4] + 0x18u, 0u);
    /* 0x071990 bra.w   $71bc0                     */ goto L071BC0;

    /* DATA 0x071994-0x0719C1: part script loaded at 0x071980. */
L0719C2:
    /* 0x0719C2 move.w  #$b, $64(a4)               */ wr16(m, r->a[4] + 0x64u, 0xBu);
    /* 0x0719C8 move.l  #$719dc, $7c(a4)           */ wr32(m, r->a[4] + 0x7Cu, 0x719DCu);
    /* 0x0719D0 move.l  #$80, $18(a4)              */ wr32(m, r->a[4] + 0x18u, 0x80u);
    /* 0x0719D8 bra.w   $71bc0                     */ goto L071BC0;

    /* DATA 0x0719DC-0x071A41: part script loaded at 0x0719C8. */
L071A42:
    /* 0x071A42 move.w  #$c, $64(a4)               */ wr16(m, r->a[4] + 0x64u, 0xCu);
    /* 0x071A48 move.l  #$71a5c, $7c(a4)           */ wr32(m, r->a[4] + 0x7Cu, 0x71A5Cu);
    /* 0x071A50 move.l  #$ffffff80, $18(a4)        */ wr32(m, r->a[4] + 0x18u, 0xFFFFFF80u);
    /* 0x071A58 bra.w   $71bc0                     */ goto L071BC0;

    /* DATA 0x071A5C-0x071AC1: part script loaded at 0x071A48. */
L071AC2:
    /* 0x071AC2 move.w  #$d, $64(a4)               */ wr16(m, r->a[4] + 0x64u, 0xDu);
    /* 0x071AC8 move.l  #$71adc, $7c(a4)           */ wr32(m, r->a[4] + 0x7Cu, 0x71ADCu);
    /* 0x071AD0 move.l  #$c0, $18(a4)              */ wr32(m, r->a[4] + 0x18u, 0xC0u);
    /* 0x071AD8 bra.w   $71bc0                     */ goto L071BC0;

    /* DATA 0x071ADC-0x071B41: part script loaded at 0x071AC8. */
L071B42:
    /* 0x071B42 move.w  #$e, $64(a4)               */ wr16(m, r->a[4] + 0x64u, 0xEu);
    /* 0x071B48 move.l  #$71b5a, $7c(a4)           */ wr32(m, r->a[4] + 0x7Cu, 0x71B5Au);
    /* 0x071B50 move.l  #$ffffff40, $18(a4)        */ wr32(m, r->a[4] + 0x18u, 0xFFFFFF40u);
    /* 0x071B58 bra.b   $71bc0                     */ goto L071BC0;

    /* DATA 0x071B5A-0x071BBF: part script loaded at 0x071B48. */
L071BC0:
    /* 0x071BC0 move.w  #$4f, -(a7)                */ push_word(m, r, 0x4Fu);
    /* 0x071BC4 jsr     $b57d2.l                   */ push_long(m, r, 0x071BCAu);
    if (Gl_0B57D2(m, r) < 0) return -1;
    /* 0x071BCA addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x071BCC move.l  #$71bec, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x71BECu);
    /* 0x071BD4 clr.w   $7a(a4)                    */ wr16(m, r->a[4] + 0x7Au, 0u);
    /* 0x071BD8 move.w  #$fe0, $80(a4)             */ wr16(m, r->a[4] + 0x80u, 0xFE0u);
    /* 0x071BDE move.w  #$300, $82(a4)             */ wr16(m, r->a[4] + 0x82u, 0x300u);
    /* 0x071BE4 move.l  #$300, $1c(a4)             */ wr32(m, r->a[4] + 0x1Cu, 0x300u);
L071BEC:
    /* 0x071BEC jsr     $73542(pc)                 */ push_long(m, r, 0x071BF0u);
    if (Gl_073542(m, r) < 0) return -1;
    /* 0x071BF0 bpl.b   $71c04                     */ if ((int16_t)rd16(m, r->a[4] + 0x7Au) >= 0) goto L071C04;
    /* 0x071BF2 move.l  #$71bfa, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x71BFAu);
L071BFA:
    /* 0x071BFA moveq   #$28, d2                   */ r->d[2] = 0x28u;
    /* 0x071BFC cmp.b   $80(a4), d2                */
    /* 0x071C00 beq.w   $71c32                     */ if ((uint8_t)r->d[2] == rd8(m, r->a[4] + 0x80u)) goto L071C32;
L071C04:
    /* 0x071C04 move.w  $80(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x80u));
    /* 0x071C08 move.w  #$140, d1                  */ r->d[1] = set_word(r->d[1], 0x140u);
    /* 0x071C0C moveq   #$28, d2                   */ r->d[2] = 0x28u;
    /* 0x071C0E jsr     $4b6ea.l                   */ push_long(m, r, 0x071C14u);
    if (Gl_04B6EA(m, r) < 0) return -1;
    /* 0x071C14 move.w  d0, $80(a4)                */ wr16(m, r->a[4] + 0x80u, r->d[0]);
    /* 0x071C18 move.b  $80(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x80u));
    /* 0x071C1C subi.w  #$c, $82(a4)               */ wr16(m, r->a[4] + 0x82u, rd16(m, r->a[4] + 0x82u) - 0xCu);
    /* 0x071C22 cmpi.w  #$100, $82(a4)             */
    /* 0x071C28 bcc.b   $71c96                     */ if (rd16(m, r->a[4] + 0x82u) >= 0x100u) goto L071C96;
    /* 0x071C2A move.w  #$100, $82(a4)             */ wr16(m, r->a[4] + 0x82u, 0x100u);
    /* 0x071C30 bra.b   $71c96                     */ goto L071C96;
L071C32:
    /* 0x071C32 move.l  #$71c44, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x71C44u);
    /* 0x071C3A st.b    $70(a4)                    */ wr8(m, r->a[4] + 0x70u, 0xFFu);
    /* 0x071C3E move.w  #$7000, $80(a4)            */ wr16(m, r->a[4] + 0x80u, 0x7000u);

    /* Accelerate in depth and return to the dispatcher after settling. */
L071C44:
    /* 0x071C44 tst.l   $10(a4)                    */
    /* 0x071C48 bmi.w   $71cd6                     */ if ((int32_t)rd32(m, r->a[4] + 0x10u) < 0) goto L071CD6;
    /* 0x071C4C move.w  $80(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x80u));
    /* 0x071C50 move.w  #$180, d1                  */ r->d[1] = set_word(r->d[1], 0x180u);
    /* 0x071C54 move.b  #$c0, d2                   */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(0xC0u);
    /* 0x071C58 jsr     $4b6ea.l                   */ push_long(m, r, 0x071C5Eu);
    if (Gl_04B6EA(m, r) < 0) return -1;
    /* 0x071C5E move.w  d0, $80(a4)                */ wr16(m, r->a[4] + 0x80u, r->d[0]);
    /* 0x071C62 move.b  $80(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x80u));
    /* 0x071C66 move.l  $10(a4), d1                */ r->d[1] = rd32(m, r->a[4] + 0x10u);
    /* 0x071C6A lsr.l   #$4, d1                    */ r->d[1] = r->d[1] >> 4u;
    /* 0x071C6C cmpi.l  #$300, d1                  */
    /* 0x071C72 bls.b   $71c7a                     */ if (r->d[1] <= 0x300u) goto L071C7A;
    /* 0x071C74 move.w  #$300, d1                  */ r->d[1] = set_word(r->d[1], 0x300u);
    /* 0x071C78 bra.b   $71c86                     */ goto L071C86;
L071C7A:
    /* 0x071C7A cmpi.l  #$100, d1                  */
    /* 0x071C80 bcc.b   $71c86                     */ if (r->d[1] >= 0x100u) goto L071C86;
    /* 0x071C82 move.w  #$100, d1                  */ r->d[1] = set_word(r->d[1], 0x100u);
L071C86:
    /* 0x071C86 move.w  d1, $82(a4)                */ wr16(m, r->a[4] + 0x82u, r->d[1]);
    /* 0x071C8A move.w  $82(a4), d1                */ r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x82u));
    /* 0x071C8E jsr     $4b638.l                   */ push_long(m, r, 0x071C94u);
    sGl_04B638(m, r);
    /* 0x071C94 bra.b   $71ca2                     */ goto L071CA2;
L071C96:
    /* 0x071C96 move.w  $82(a4), d1                */ r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x82u));
    /* 0x071C9A jsr     $4b638.l                   */ push_long(m, r, 0x071CA0u);
    sGl_04B638(m, r);
    /* 0x071CA0 asr.l   #$1, d1                    */ r->d[1] = (int32_t)r->d[1] >> 1u;
L071CA2:
    /* 0x071CA2 sub.l   $1c(a4), d0                */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x1Cu);
    /* 0x071CA6 sub.l   $20(a4), d1                */ r->d[1] = r->d[1] - rd32(m, r->a[4] + 0x20u);
    /* 0x071CAA asr.l   #$3, d0                    */ r->d[0] = (int32_t)r->d[0] >> 3u;
    /* 0x071CAC asr.l   #$3, d1                    */ r->d[1] = (int32_t)r->d[1] >> 3u;
    /* 0x071CAE add.l   d0, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) + r->d[0]);
    /* 0x071CB2 add.l   d1, $20(a4)                */ wr32(m, r->a[4] + 0x20u, rd32(m, r->a[4] + 0x20u) + r->d[1]);
    /* 0x071CB6 move.l  $18(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    /* 0x071CBA asr.l   #$5, d0                    */ r->d[0] = (int32_t)r->d[0] >> 5u;
    /* 0x071CBC sub.l   d0, $18(a4)                */ wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) - r->d[0]);
    /* 0x071CC0 movem.l $18(a4), d0-d2             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x18u + 8u);
    /* 0x071CC6 add.l   d0, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
    /* 0x071CCA add.l   d1, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x071CCE add.l   d2, $10(a4)                */ wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) + r->d[2]);
    /* 0x071CD2 bra.w   $71e2a                     */ goto L071E2A;
L071CD6:
    /* 0x071CD6 move.l  #$71cec, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x71CECu);
    /* 0x071CDE move.w  #$14, $60(a4)              */ wr16(m, r->a[4] + 0x60u, 0x14u);
    /* 0x071CE4 clr.l   $10(a4)                    */ wr32(m, r->a[4] + 0x10u, 0u);
    /* 0x071CE8 clr.l   $20(a4)                    */ wr32(m, r->a[4] + 0x20u, 0u);
L071CEC:
    /* 0x071CEC subq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - 1u);
    /* 0x071CF0 bpl.b   $71cfe                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) >= 0) goto L071CFE;
    /* 0x071CF2 clr.l   $18(a4)                    */ wr32(m, r->a[4] + 0x18u, 0u);
    /* 0x071CF6 clr.l   $1c(a4)                    */ wr32(m, r->a[4] + 0x1Cu, 0u);
    /* 0x071CFA bra.w   $6ef2e                     */ goto dispatch;
L071CFE:
    /* 0x071CFE movem.l $18(a4), d0-d2             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x18u + 8u);
    /* 0x071D04 asr.l   #$3, d0                    */ r->d[0] = (int32_t)r->d[0] >> 3u;
    /* 0x071D06 asr.l   #$3, d1                    */ r->d[1] = (int32_t)r->d[1] >> 3u;
    /* 0x071D08 asr.l   #$3, d2                    */ r->d[2] = (int32_t)r->d[2] >> 3u;
    /* 0x071D0A sub.l   d0, $18(a4)                */ wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) - r->d[0]);
    /* 0x071D0E sub.l   d1, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) - r->d[1]);
    /* 0x071D12 sub.l   d2, $20(a4)                */ wr32(m, r->a[4] + 0x20u, rd32(m, r->a[4] + 0x20u) - r->d[2]);
    /* 0x071D16 movem.l $18(a4), d0-d2             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x18u + 8u);
    /* 0x071D1C add.l   d0, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
    /* 0x071D20 add.l   d1, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x071D24 add.l   d2, $10(a4)                */ wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) + r->d[2]);
    /* 0x071D28 bra.w   $71e2a                     */ goto L071E2A;

    /* Follow the current angle and speed, smoothing the velocity. */
L071D2C:
    /* 0x071D2C move.b  $80(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x80u));
    /* 0x071D30 move.w  $82(a4), d1                */ r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x82u));
    /* 0x071D34 jsr     $4b638.l                   */ push_long(m, r, 0x071D3Au);
    sGl_04B638(m, r);
    /* 0x071D3A sub.l   $18(a4), d0                */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x18u);
    /* 0x071D3E sub.l   $1c(a4), d1                */ r->d[1] = r->d[1] - rd32(m, r->a[4] + 0x1Cu);
    /* 0x071D42 asr.l   #$3, d0                    */ r->d[0] = (int32_t)r->d[0] >> 3u;
    /* 0x071D44 asr.l   #$3, d1                    */ r->d[1] = (int32_t)r->d[1] >> 3u;
    /* 0x071D46 add.l   d0, $18(a4)                */ wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) + r->d[0]);
    /* 0x071D4A add.l   d1, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) + r->d[1]);
    /* 0x071D4E movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x071D54 add.l   d0, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
    /* 0x071D58 add.l   d1, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x071D5C bra.w   $71e2a                     */ goto L071E2A;
L071D60:
    /* 0x071D60 move.b  $80(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x80u));
    /* 0x071D64 move.w  $82(a4), d1                */ r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x82u));
    /* 0x071D68 jsr     $4b638.l                   */ push_long(m, r, 0x071D6Eu);
    sGl_04B638(m, r);
    /* 0x071D6E sub.l   $18(a4), d0                */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x18u);
    /* 0x071D72 sub.l   $1c(a4), d1                */ r->d[1] = r->d[1] - rd32(m, r->a[4] + 0x1Cu);
    /* 0x071D76 asr.l   #$4, d0                    */ r->d[0] = (int32_t)r->d[0] >> 4u;
    /* 0x071D78 asr.l   #$4, d1                    */ r->d[1] = (int32_t)r->d[1] >> 4u;
    /* 0x071D7A add.l   d0, $18(a4)                */ wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) + r->d[0]);
    /* 0x071D7E add.l   d1, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) + r->d[1]);
    /* 0x071D82 movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x071D88 add.l   d0, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
    /* 0x071D8C add.l   d1, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x071D90 bra.w   $71e2a                     */ goto L071E2A;
L071D94:
    /* 0x071D94 movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x071D9A asr.l   #$3, d0                    */ r->d[0] = (int32_t)r->d[0] >> 3u;
    /* 0x071D9C asr.l   #$3, d1                    */ r->d[1] = (int32_t)r->d[1] >> 3u;
    /* 0x071D9E cmpi.l  #$1, d0                    */
    /* 0x071DA4 bgt.b   $71dc8                     */ if ((int32_t)r->d[0] > (int32_t)1u) goto L071DC8;
    /* 0x071DA6 cmpi.l  #$ffffffff, d0             */
    /* 0x071DAC blt.b   $71dc8                     */ if ((int32_t)r->d[0] < (int32_t)0xFFFFFFFFu) goto L071DC8;
    /* 0x071DAE cmpi.l  #$1, d1                    */
    /* 0x071DB4 bgt.b   $71dc8                     */ if ((int32_t)r->d[1] > (int32_t)1u) goto L071DC8;
    /* 0x071DB6 cmpi.l  #$ffffffff, d1             */
    /* 0x071DBC blt.b   $71dc8                     */ if ((int32_t)r->d[1] < (int32_t)0xFFFFFFFFu) goto L071DC8;
    /* 0x071DBE clr.l   $18(a4)                    */ wr32(m, r->a[4] + 0x18u, 0u);
    /* 0x071DC2 clr.l   $1c(a4)                    */ wr32(m, r->a[4] + 0x1Cu, 0u);
    /* 0x071DC6 bra.b   $71e2a                     */ goto L071E2A;
L071DC8:
    /* 0x071DC8 sub.l   d0, $18(a4)                */ wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) - r->d[0]);
    /* 0x071DCC sub.l   d1, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) - r->d[1]);
    /* 0x071DD0 movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x071DD6 add.l   d0, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
    /* 0x071DDA add.l   d1, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x071DDE bra.b   $71e2a                     */ goto L071E2A;
L071DE0:
    /* 0x071DE0 movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x071DE6 asr.l   #$4, d0                    */ r->d[0] = (int32_t)r->d[0] >> 4u;
    /* 0x071DE8 asr.l   #$4, d1                    */ r->d[1] = (int32_t)r->d[1] >> 4u;
    /* 0x071DEA cmpi.l  #$1, d0                    */
    /* 0x071DF0 bgt.b   $71e14                     */ if ((int32_t)r->d[0] > (int32_t)1u) goto L071E14;
    /* 0x071DF2 cmpi.l  #$ffffffff, d0             */
    /* 0x071DF8 blt.b   $71e14                     */ if ((int32_t)r->d[0] < (int32_t)0xFFFFFFFFu) goto L071E14;
    /* 0x071DFA cmpi.l  #$1, d1                    */
    /* 0x071E00 bgt.b   $71e14                     */ if ((int32_t)r->d[1] > (int32_t)1u) goto L071E14;
    /* 0x071E02 cmpi.l  #$ffffffff, d1             */
    /* 0x071E08 blt.b   $71e14                     */ if ((int32_t)r->d[1] < (int32_t)0xFFFFFFFFu) goto L071E14;
    /* 0x071E0A clr.l   $18(a4)                    */ wr32(m, r->a[4] + 0x18u, 0u);
    /* 0x071E0E clr.l   $1c(a4)                    */ wr32(m, r->a[4] + 0x1Cu, 0u);
    /* 0x071E12 bra.b   $71e2a                     */ goto L071E2A;
L071E14:
    /* 0x071E14 sub.l   d0, $18(a4)                */ wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) - r->d[0]);
    /* 0x071E18 sub.l   d1, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) - r->d[1]);
    /* 0x071E1C movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x071E22 add.l   d0, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
    /* 0x071E26 add.l   d1, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);

    /* Rebuild part positions. At depth zero, resolve core and limb collisions. */
L071E2A:
    /* 0x071E2A jsr     $73656(pc)                 */ push_long(m, r, 0x071E2Eu);
    if (sub_073656(m, r) < 0) return -1;
    /* 0x071E2E tst.l   $10(a4)                    */
    /* 0x071E32 bne.w   $72968                     */ if (rd32(m, r->a[4] + 0x10u) != 0) goto L072968;
    /* 0x071E36 jsr     $25632.l                   */ push_long(m, r, 0x071E3Cu);
    if (Gl_025632(m, r) < 0) return -1;
    /* 0x071E3C move.w  d1, d0                     */ r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x071E3E beq.w   $71ed4                     */ if ((uint16_t)r->d[0] == 0) goto L071ED4;
    /* 0x071E42 andi.w  #$3fff, d0                 */ r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x071E46 tst.w   $b6(a4)                    */
    /* 0x071E4A bmi.b   $71ec0                     */ if ((int16_t)rd16(m, r->a[4] + 0xB6u) < 0) goto L071EC0;
    /* 0x071E4C cmpi.w  #$7, $bc(a4)               */
    /* 0x071E52 bcs.b   $71e56                     */ if (rd16(m, r->a[4] + 0xBCu) < 7u) goto L071E56;
    /* 0x071E54 add.w   d0, d0                     */ r->d[0] = set_word(r->d[0], r->d[0] + r->d[0]);
L071E56:
    /* 0x071E56 tst.w   $74(a4)                    */
    /* 0x071E5A bne.b   $71e70                     */ if (rd16(m, r->a[4] + 0x74u) != 0) goto L071E70;
    /* 0x071E5C sub.w   d0, $b6(a4)                */ wr16(m, r->a[4] + 0xB6u, rd16(m, r->a[4] + 0xB6u) - r->d[0]);
    /* 0x071E60 cmpi.w  #$437, $b6(a4)             */
    /* 0x071E66 bge.b   $71eb2                     */ if ((int16_t)rd16(m, r->a[4] + 0xB6u) >= (int16_t)0x437u) goto L071EB2;
    /* 0x071E68 move.w  #$437, $b6(a4)             */ wr16(m, r->a[4] + 0xB6u, 0x437u);
    /* 0x071E6E bra.b   $71eb2                     */ goto L071EB2;
L071E70:
    /* 0x071E70 sub.w   d0, $b6(a4)                */ wr16(m, r->a[4] + 0xB6u, rd16(m, r->a[4] + 0xB6u) - r->d[0]);
    /* 0x071E74 bpl.b   $71eb2                     */ if ((int16_t)rd16(m, r->a[4] + 0xB6u) >= 0) goto L071EB2;
    /* 0x071E76 move.l  #$10000, d0                */ r->d[0] = 0x10000u;
    /* 0x071E7C jsr     $1f24.l                    */ push_long(m, r, 0x071E82u);
    if (Gl_001F24(m, r) < 0) return -1;
    /* 0x071E82 addq.w  #$5, -$4732(a5)            */ wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + 5u);
    /* 0x071E86 lea.l   $a0(a4), a0                */ r->a[0] = r->a[4] + 0xA0u;
    /* 0x071E8A moveq   #$0, d0                    */ r->d[0] = 0u;
    /* 0x071E8C moveq   #$0, d4                    */ r->d[4] = 0u;
    /* 0x071E8E jsr     $732e0(pc)                 */ push_long(m, r, 0x071E92u);
    if (Gl_0732E0(m, r) < 0) return -1;
    /* 0x071E92 move.l  #$1500, $28(a4)            */ wr32(m, r->a[4] + 0x28u, 0x1500u);
    /* 0x071E9A move.l  #$f00, $2c(a4)             */ wr32(m, r->a[4] + 0x2Cu, 0xF00u);
    /* 0x071EA2 move.w  #$7, $bc(a4)               */ wr16(m, r->a[4] + 0xBCu, 7u);
    /* 0x071EA8 move.l  #$7197a, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x7197Au);
    /* 0x071EB0 bra.b   $71ed4                     */ goto L071ED4;
L071EB2:
    /* 0x071EB2 tst.b   $b4(a4)                    */
    /* 0x071EB6 bpl.b   $71ed4                     */ if ((int8_t)rd8(m, r->a[4] + 0xB4u) >= 0) goto L071ED4;
    /* 0x071EB8 move.b  #$1, $b4(a4)               */ wr8(m, r->a[4] + 0xB4u, 1u);
    /* 0x071EBE bra.b   $71ed4                     */ goto L071ED4;
L071EC0:
    /* 0x071EC0 sub.w   d0, $36(a4)                */ wr16(m, r->a[4] + 0x36u, rd16(m, r->a[4] + 0x36u) - r->d[0]);
    /* 0x071EC4 bmi.w   $72e30                     */ if ((int16_t)rd16(m, r->a[4] + 0x36u) < 0) goto L072E30;
    /* 0x071EC8 tst.b   $3a(a4)                    */
    /* 0x071ECC bpl.b   $71ed4                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) >= 0) goto L071ED4;
    /* 0x071ECE move.b  #$1, $3a(a4)               */ wr8(m, r->a[4] + 0x3Au, 1u);
L071ED4:
    /* 0x071ED4 tst.w   $d6(a4)                    */
    /* 0x071ED8 bmi.w   $71f80                     */ if ((int16_t)rd16(m, r->a[4] + 0xD6u) < 0) goto L071F80;
    /* 0x071EDC move.w  $dc(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xDCu));
    /* 0x071EE0 cmpi.w  #$6, d0                    */
    /* 0x071EE4 bls.b   $71ee8                     */ if ((uint16_t)r->d[0] <= 6u) goto L071EE8;
    /* 0x071EE6 moveq   #$3, d0                    */ r->d[0] = 3u;
L071EE8:
    /* 0x071EE8 lsl.w   #$2, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] << 2u);
    /* 0x071EEA lea.l   $71fd0(pc, d0.w * 4), a0     */ r->a[0] = 0x71FD0u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u;
    /* 0x071EF0 move.l  $c0(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0xC0u);
    /* 0x071EF4 move.l  $c4(a4), d4                */ r->d[4] = rd32(m, r->a[4] + 0xC4u);
    /* 0x071EF8 move.l  d2, d3                     */ r->d[3] = r->d[2];
    /* 0x071EFA move.l  d4, d5                     */ r->d[5] = r->d[4];
    /* 0x071EFC add.l   (a0)+, d2                  */ r->d[2] = r->d[2] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x071EFE add.l   (a0)+, d3                  */ r->d[3] = r->d[3] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x071F00 add.l   (a0)+, d4                  */ r->d[4] = r->d[4] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x071F02 add.l   (a0), d5                   */ r->d[5] = r->d[5] + rd32(m, r->a[0]);
    /* 0x071F04 jsr     $25676.l                   */ push_long(m, r, 0x071F0Au);
    if (sub_025676(m, r) < 0) return -1;
    /* 0x071F0A move.w  d1, d0                     */ r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x071F0C beq.w   $720b0                     */ if ((uint16_t)r->d[0] == 0) goto L0720B0;
    /* 0x071F10 andi.w  #$3fff, d0                 */ r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x071F14 cmpi.w  #$e, $dc(a4)               */
    /* 0x071F1A bcs.b   $71f1e                     */ if (rd16(m, r->a[4] + 0xDCu) < 0xEu) goto L071F1E;
    /* 0x071F1C add.w   d0, d0                     */ r->d[0] = set_word(r->d[0], r->d[0] + r->d[0]);
L071F1E:
    /* 0x071F1E tst.w   $74(a4)                    */
    /* 0x071F22 bne.b   $71f38                     */ if (rd16(m, r->a[4] + 0x74u) != 0) goto L071F38;
    /* 0x071F24 sub.w   d0, $d6(a4)                */ wr16(m, r->a[4] + 0xD6u, rd16(m, r->a[4] + 0xD6u) - r->d[0]);
    /* 0x071F28 cmpi.w  #$437, $d6(a4)             */
    /* 0x071F2E bge.b   $71f66                     */ if ((int16_t)rd16(m, r->a[4] + 0xD6u) >= (int16_t)0x437u) goto L071F66;
    /* 0x071F30 move.w  #$437, $d6(a4)             */ wr16(m, r->a[4] + 0xD6u, 0x437u);
    /* 0x071F36 bra.b   $71f66                     */ goto L071F66;
L071F38:
    /* 0x071F38 sub.w   d0, $d6(a4)                */ wr16(m, r->a[4] + 0xD6u, rd16(m, r->a[4] + 0xD6u) - r->d[0]);
    /* 0x071F3C bpl.b   $71f66                     */ if ((int16_t)rd16(m, r->a[4] + 0xD6u) >= 0) goto L071F66;
    /* 0x071F3E move.l  #$10000, d0                */ r->d[0] = 0x10000u;
    /* 0x071F44 jsr     $1f24.l                    */ push_long(m, r, 0x071F4Au);
    if (Gl_001F24(m, r) < 0) return -1;
    /* 0x071F4A addq.w  #$5, -$4732(a5)            */ wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + 5u);
    /* 0x071F4E lea.l   $c0(a4), a0                */ r->a[0] = r->a[4] + 0xC0u;
    /* 0x071F52 moveq   #$1, d0                    */ r->d[0] = 1u;
    /* 0x071F54 moveq   #$0, d4                    */ r->d[4] = 0u;
    /* 0x071F56 jsr     $732e0(pc)                 */ push_long(m, r, 0x071F5Au);
    if (Gl_0732E0(m, r) < 0) return -1;
    /* 0x071F5A move.l  #$719c2, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x719C2u);
    /* 0x071F62 bra.w   $720b0                     */ goto L0720B0;
L071F66:
    /* 0x071F66 tst.b   $3a(a4)                    */
    /* 0x071F6A bpl.w   $720b0                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) >= 0) goto L0720B0;
    /* 0x071F6E tst.b   $d4(a4)                    */
    /* 0x071F72 bpl.w   $720b0                     */ if ((int8_t)rd8(m, r->a[4] + 0xD4u) >= 0) goto L0720B0;
    /* 0x071F76 move.b  #$1, $d4(a4)               */ wr8(m, r->a[4] + 0xD4u, 1u);
    /* 0x071F7C bra.w   $720b0                     */ goto L0720B0;
L071F80:
    /* 0x071F80 move.w  $dc(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xDCu));
    /* 0x071F84 subq.w  #$7, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] - 7u);
    /* 0x071F86 bpl.b   $71f8a                     */ if ((int16_t)r->d[0] >= 0) goto L071F8A;
    /* 0x071F88 moveq   #$3, d0                    */ r->d[0] = 3u;
L071F8A:
    /* 0x071F8A lsl.w   #$2, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] << 2u);
    /* 0x071F8C lea.l   $72040(pc, d0.w * 4), a0     */ r->a[0] = 0x72040u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u;
    /* 0x071F92 move.l  $c0(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0xC0u);
    /* 0x071F96 move.l  $c4(a4), d4                */ r->d[4] = rd32(m, r->a[4] + 0xC4u);
    /* 0x071F9A move.l  d2, d3                     */ r->d[3] = r->d[2];
    /* 0x071F9C move.l  d4, d5                     */ r->d[5] = r->d[4];
    /* 0x071F9E add.l   (a0)+, d2                  */ r->d[2] = r->d[2] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x071FA0 add.l   (a0)+, d3                  */ r->d[3] = r->d[3] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x071FA2 add.l   (a0)+, d4                  */ r->d[4] = r->d[4] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x071FA4 add.l   (a0), d5                   */ r->d[5] = r->d[5] + rd32(m, r->a[0]);
    /* 0x071FA6 jsr     $25676.l                   */ push_long(m, r, 0x071FACu);
    if (sub_025676(m, r) < 0) return -1;
    /* 0x071FAC move.w  d1, d0                     */ r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x071FAE beq.w   $720b0                     */ if ((uint16_t)r->d[0] == 0) goto L0720B0;
    /* 0x071FB2 andi.w  #$3fff, d0                 */ r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x071FB6 sub.w   d0, $36(a4)                */ wr16(m, r->a[4] + 0x36u, rd16(m, r->a[4] + 0x36u) - r->d[0]);
    /* 0x071FBA bmi.w   $72e30                     */ if ((int16_t)rd16(m, r->a[4] + 0x36u) < 0) goto L072E30;
    /* 0x071FBE tst.b   $3a(a4)                    */
    /* 0x071FC2 bpl.w   $720b0                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) >= 0) goto L0720B0;
    /* 0x071FC6 move.b  #$1, $3a(a4)               */ wr8(m, r->a[4] + 0x3Au, 1u);
    /* 0x071FCC bra.w   $720b0                     */ goto L0720B0;

    /* DATA 0x071FD0-0x0720AF: two sets of seven bounding boxes at 0x071EEA and 0x071F8C. */
L0720B0:
    /* 0x0720B0 tst.w   $f6(a4)                    */
    /* 0x0720B4 bmi.w   $7215c                     */ if ((int16_t)rd16(m, r->a[4] + 0xF6u) < 0) goto L07215C;
    /* 0x0720B8 move.w  $fc(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xFCu));
    /* 0x0720BC cmpi.w  #$6, d0                    */
    /* 0x0720C0 bls.b   $720c4                     */ if ((uint16_t)r->d[0] <= 6u) goto L0720C4;
    /* 0x0720C2 moveq   #$3, d0                    */ r->d[0] = 3u;
L0720C4:
    /* 0x0720C4 lsl.w   #$2, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] << 2u);
    /* 0x0720C6 lea.l   $721ac(pc, d0.w * 4), a0     */ r->a[0] = 0x721ACu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u;
    /* 0x0720CC move.l  $e0(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0xE0u);
    /* 0x0720D0 move.l  $e4(a4), d4                */ r->d[4] = rd32(m, r->a[4] + 0xE4u);
    /* 0x0720D4 move.l  d2, d3                     */ r->d[3] = r->d[2];
    /* 0x0720D6 move.l  d4, d5                     */ r->d[5] = r->d[4];
    /* 0x0720D8 add.l   (a0)+, d2                  */ r->d[2] = r->d[2] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x0720DA add.l   (a0)+, d3                  */ r->d[3] = r->d[3] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x0720DC add.l   (a0)+, d4                  */ r->d[4] = r->d[4] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x0720DE add.l   (a0), d5                   */ r->d[5] = r->d[5] + rd32(m, r->a[0]);
    /* 0x0720E0 jsr     $25676.l                   */ push_long(m, r, 0x0720E6u);
    if (sub_025676(m, r) < 0) return -1;
    /* 0x0720E6 move.w  d1, d0                     */ r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x0720E8 beq.w   $7228c                     */ if ((uint16_t)r->d[0] == 0) goto L07228C;
    /* 0x0720EC andi.w  #$3fff, d0                 */ r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x0720F0 cmpi.w  #$e, $fc(a4)               */
    /* 0x0720F6 bcs.b   $720fa                     */ if (rd16(m, r->a[4] + 0xFCu) < 0xEu) goto L0720FA;
    /* 0x0720F8 add.w   d0, d0                     */ r->d[0] = set_word(r->d[0], r->d[0] + r->d[0]);
L0720FA:
    /* 0x0720FA tst.w   $74(a4)                    */
    /* 0x0720FE bne.b   $72114                     */ if (rd16(m, r->a[4] + 0x74u) != 0) goto L072114;
    /* 0x072100 sub.w   d0, $f6(a4)                */ wr16(m, r->a[4] + 0xF6u, rd16(m, r->a[4] + 0xF6u) - r->d[0]);
    /* 0x072104 cmpi.w  #$437, $f6(a4)             */
    /* 0x07210A bge.b   $72142                     */ if ((int16_t)rd16(m, r->a[4] + 0xF6u) >= (int16_t)0x437u) goto L072142;
    /* 0x07210C move.w  #$437, $f6(a4)             */ wr16(m, r->a[4] + 0xF6u, 0x437u);
    /* 0x072112 bra.b   $72142                     */ goto L072142;
L072114:
    /* 0x072114 sub.w   d0, $f6(a4)                */ wr16(m, r->a[4] + 0xF6u, rd16(m, r->a[4] + 0xF6u) - r->d[0]);
    /* 0x072118 bpl.b   $72142                     */ if ((int16_t)rd16(m, r->a[4] + 0xF6u) >= 0) goto L072142;
    /* 0x07211A move.l  #$10000, d0                */ r->d[0] = 0x10000u;
    /* 0x072120 jsr     $1f24.l                    */ push_long(m, r, 0x072126u);
    if (Gl_001F24(m, r) < 0) return -1;
    /* 0x072126 addq.w  #$5, -$4732(a5)            */ wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + 5u);
    /* 0x07212A lea.l   $e0(a4), a0                */ r->a[0] = r->a[4] + 0xE0u;
    /* 0x07212E moveq   #$2, d0                    */ r->d[0] = 2u;
    /* 0x072130 moveq   #$1, d4                    */ r->d[4] = 1u;
    /* 0x072132 jsr     $732e0(pc)                 */ push_long(m, r, 0x072136u);
    if (Gl_0732E0(m, r) < 0) return -1;
    /* 0x072136 move.l  #$71a42, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x71A42u);
    /* 0x07213E bra.w   $7228c                     */ goto L07228C;
L072142:
    /* 0x072142 tst.b   $3a(a4)                    */
    /* 0x072146 bpl.w   $7228c                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) >= 0) goto L07228C;
    /* 0x07214A tst.b   $f4(a4)                    */
    /* 0x07214E bpl.w   $7228c                     */ if ((int8_t)rd8(m, r->a[4] + 0xF4u) >= 0) goto L07228C;
    /* 0x072152 move.b  #$1, $f4(a4)               */ wr8(m, r->a[4] + 0xF4u, 1u);
    /* 0x072158 bra.w   $7228c                     */ goto L07228C;
L07215C:
    /* 0x07215C move.w  $fc(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xFCu));
    /* 0x072160 subq.w  #$7, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] - 7u);
    /* 0x072162 bpl.b   $72166                     */ if ((int16_t)r->d[0] >= 0) goto L072166;
    /* 0x072164 moveq   #$3, d0                    */ r->d[0] = 3u;
L072166:
    /* 0x072166 lsl.w   #$2, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] << 2u);
    /* 0x072168 lea.l   $7221c(pc, d0.w * 4), a0     */ r->a[0] = 0x7221Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u;
    /* 0x07216E move.l  $e0(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0xE0u);
    /* 0x072172 move.l  $e4(a4), d4                */ r->d[4] = rd32(m, r->a[4] + 0xE4u);
    /* 0x072176 move.l  d2, d3                     */ r->d[3] = r->d[2];
    /* 0x072178 move.l  d4, d5                     */ r->d[5] = r->d[4];
    /* 0x07217A add.l   (a0)+, d2                  */ r->d[2] = r->d[2] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x07217C add.l   (a0)+, d3                  */ r->d[3] = r->d[3] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x07217E add.l   (a0)+, d4                  */ r->d[4] = r->d[4] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x072180 add.l   (a0), d5                   */ r->d[5] = r->d[5] + rd32(m, r->a[0]);
    /* 0x072182 jsr     $25676.l                   */ push_long(m, r, 0x072188u);
    if (sub_025676(m, r) < 0) return -1;
    /* 0x072188 move.w  d1, d0                     */ r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x07218A beq.w   $7228c                     */ if ((uint16_t)r->d[0] == 0) goto L07228C;
    /* 0x07218E andi.w  #$3fff, d0                 */ r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x072192 sub.w   d0, $36(a4)                */ wr16(m, r->a[4] + 0x36u, rd16(m, r->a[4] + 0x36u) - r->d[0]);
    /* 0x072196 bmi.w   $72e30                     */ if ((int16_t)rd16(m, r->a[4] + 0x36u) < 0) goto L072E30;
    /* 0x07219A tst.b   $3a(a4)                    */
    /* 0x07219E bpl.w   $7228c                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) >= 0) goto L07228C;
    /* 0x0721A2 move.b  #$1, $3a(a4)               */ wr8(m, r->a[4] + 0x3Au, 1u);
    /* 0x0721A8 bra.w   $7228c                     */ goto L07228C;

    /* DATA 0x0721AC-0x07228B: mirrored boxes selected at 0x0720C6 and 0x072168. */
L07228C:
    /* 0x07228C tst.w   $116(a4)                   */
    /* 0x072290 bmi.w   $7253e                     */ if ((int16_t)rd16(m, r->a[4] + 0x116u) < 0) goto L07253E;
    /* 0x072294 move.w  $11c(a4), d0               */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x11Cu));
    /* 0x072298 lsl.w   #$2, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] << 2u);
    /* 0x07229A lea.l   $7235e(pc, d0.w * 4), a0     */ r->a[0] = 0x7235Eu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u;
    /* 0x0722A0 move.l  $100(a4), d2               */ r->d[2] = rd32(m, r->a[4] + 0x100u);
    /* 0x0722A4 move.l  $104(a4), d4               */ r->d[4] = rd32(m, r->a[4] + 0x104u);
    /* 0x0722A8 move.l  d2, d3                     */ r->d[3] = r->d[2];
    /* 0x0722AA move.l  d4, d5                     */ r->d[5] = r->d[4];
    /* 0x0722AC add.l   (a0)+, d2                  */ r->d[2] = r->d[2] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x0722AE add.l   (a0)+, d3                  */ r->d[3] = r->d[3] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x0722B0 add.l   (a0)+, d4                  */ r->d[4] = r->d[4] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x0722B2 add.l   (a0), d5                   */ r->d[5] = r->d[5] + rd32(m, r->a[0]);
    /* 0x0722B4 jsr     $25676.l                   */ push_long(m, r, 0x0722BAu);
    if (sub_025676(m, r) < 0) return -1;
    /* 0x0722BA move.w  d1, d0                     */ r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x0722BC beq.b   $722e6                     */ if ((uint16_t)r->d[0] == 0) goto L0722E6;
    /* 0x0722BE andi.w  #$3fff, d0                 */ r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x0722C2 sub.w   d0, $116(a4)               */ wr16(m, r->a[4] + 0x116u, rd16(m, r->a[4] + 0x116u) - r->d[0]);
    /* 0x0722C6 bpl.b   $722d4                     */ if ((int16_t)rd16(m, r->a[4] + 0x116u) >= 0) goto L0722D4;
    /* 0x0722C8 tst.b   $76(a4)                    */
    /* 0x0722CC beq.b   $72336                     */ if (rd8(m, r->a[4] + 0x76u) == 0) goto L072336;
    /* 0x0722CE move.w  #$1, $116(a4)              */ wr16(m, r->a[4] + 0x116u, 1u);
L0722D4:
    /* 0x0722D4 tst.b   $3a(a4)                    */
    /* 0x0722D8 bpl.b   $722e6                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) >= 0) goto L0722E6;
    /* 0x0722DA tst.b   $114(a4)                   */
    /* 0x0722DE bpl.b   $722e6                     */ if ((int8_t)rd8(m, r->a[4] + 0x114u) >= 0) goto L0722E6;
    /* 0x0722E0 move.b  #$1, $114(a4)              */ wr8(m, r->a[4] + 0x114u, 1u);

    /* Second shoulder probe and shared rendering tail beyond the nominal span. */
L0722E6:
    /* 0x0722E6 move.w  $11c(a4), d0               */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x11Cu));
    /* 0x0722EA lsl.w   #$2, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] << 2u);
    /* 0x0722EC lea.l   $7244e(pc, d0.w * 4), a0    */ r->a[0] = 0x7244Eu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u;
    /* 0x0722F2 move.l  $100(a4), d2               */ r->d[2] = rd32(m, r->a[4] + 0x100u);
    /* 0x0722F6 move.l  $104(a4), d4               */ r->d[4] = rd32(m, r->a[4] + 0x104u);
    /* 0x0722FA move.l  d2, d3                     */ r->d[3] = r->d[2];
    /* 0x0722FC move.l  d4, d5                     */ r->d[5] = r->d[4];
    /* 0x0722FE add.l   (a0)+, d2                  */ r->d[2] = r->d[2] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x072300 add.l   (a0)+, d3                  */ r->d[3] = r->d[3] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x072302 add.l   (a0)+, d4                  */ r->d[4] = r->d[4] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x072304 add.l   (a0), d5                   */ r->d[5] = r->d[5] + rd32(m, r->a[0]);
    /* 0x072306 jsr     $25676.l                   */ push_long(m, r, 0x07230Cu);
    if (sub_025676(m, r) < 0) return -1;
    /* 0x07230C move.w  d1, d0                     */ r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x07230E beq.w   $7253e                     */ if ((uint16_t)r->d[0] == 0) goto L07253E;
    /* 0x072312 andi.w  #$3fff, d0                 */ r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x072316 sub.w   d0, $116(a4)               */ wr16(m, r->a[4] + 0x116u, rd16(m, r->a[4] + 0x116u) - r->d[0]);
    /* 0x07231A bmi.b   $72336                     */ if ((int16_t)rd16(m, r->a[4] + 0x116u) < 0) goto L072336;
    /* 0x07231C tst.b   $3a(a4)                    */
    /* 0x072320 bpl.w   $7253e                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) >= 0) goto L07253E;
    /* 0x072324 tst.b   $114(a4)                   */
    /* 0x072328 bpl.w   $7253e                     */ if ((int8_t)rd8(m, r->a[4] + 0x114u) >= 0) goto L07253E;
    /* 0x07232C move.b  #$1, $114(a4)              */ wr8(m, r->a[4] + 0x114u, 1u);
    /* 0x072332 bra.w   $7253e                     */ goto L07253E;
L072336:
    /* 0x072336 move.l  #$10000, d0                */ r->d[0] = 0x10000u;
    /* 0x07233C jsr     $1f24.l                    */ push_long(m, r, 0x072342u);
    if (Gl_001F24(m, r) < 0) return -1;
    /* 0x072342 addq.w  #$8, -$4732(a5)            */ wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + 8u);
    /* 0x072346 lea.l   $100(a4), a0               */ r->a[0] = r->a[4] + 0x100u;
    /* 0x07234A moveq   #$3, d0                    */ r->d[0] = 3u;
    /* 0x07234C moveq   #$0, d4                    */ r->d[4] = 0u;
    /* 0x07234E jsr     $732e0(pc)                 */ push_long(m, r, 0x072352u);
    if (Gl_0732E0(m, r) < 0) return -1;
    /* 0x072352 move.l  #$71ac2, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x71AC2u);
    /* 0x07235A bra.w   $7253e                     */ goto L07253E;
L07253E:
    /* 0x07253E tst.w   $136(a4)                   */
    /* 0x072542 bmi.w   $727f0                     */ if ((int16_t)rd16(m, r->a[4] + 0x136u) < 0) goto L0727F0;
    /* 0x072546 move.w  $13c(a4), d0               */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x13Cu));
    /* 0x07254A lsl.w   #$2, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] << 2u);
    /* 0x07254C lea.l   $72610(pc, d0.w * 4), a0     */ r->a[0] = 0x72610u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u;
    /* 0x072552 move.l  $120(a4), d2               */ r->d[2] = rd32(m, r->a[4] + 0x120u);
    /* 0x072556 move.l  $124(a4), d4               */ r->d[4] = rd32(m, r->a[4] + 0x124u);
    /* 0x07255A move.l  d2, d3                     */ r->d[3] = r->d[2];
    /* 0x07255C move.l  d4, d5                     */ r->d[5] = r->d[4];
    /* 0x07255E add.l   (a0)+, d2                  */ r->d[2] = r->d[2] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x072560 add.l   (a0)+, d3                  */ r->d[3] = r->d[3] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x072562 add.l   (a0)+, d4                  */ r->d[4] = r->d[4] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x072564 add.l   (a0), d5                   */ r->d[5] = r->d[5] + rd32(m, r->a[0]);
    /* 0x072566 jsr     $25676.l                   */ push_long(m, r, 0x07256Cu);
    if (sub_025676(m, r) < 0) return -1;
    /* 0x07256C move.w  d1, d0                     */ r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x07256E beq.b   $72598                     */ if ((uint16_t)r->d[0] == 0) goto L072598;
    /* 0x072570 andi.w  #$3fff, d0                 */ r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x072574 sub.w   d0, $136(a4)               */ wr16(m, r->a[4] + 0x136u, rd16(m, r->a[4] + 0x136u) - r->d[0]);
    /* 0x072578 bpl.b   $72586                     */ if ((int16_t)rd16(m, r->a[4] + 0x136u) >= 0) goto L072586;
    /* 0x07257A tst.b   $76(a4)                    */
    /* 0x07257E beq.b   $725e8                     */ if (rd8(m, r->a[4] + 0x76u) == 0) goto L0725E8;
    /* 0x072580 move.w  #$1, $136(a4)              */ wr16(m, r->a[4] + 0x136u, 1u);
L072586:
    /* 0x072586 tst.b   $3a(a4)                    */
    /* 0x07258A bpl.b   $72598                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) >= 0) goto L072598;
    /* 0x07258C tst.b   $134(a4)                   */
    /* 0x072590 bpl.b   $72598                     */ if ((int8_t)rd8(m, r->a[4] + 0x134u) >= 0) goto L072598;
    /* 0x072592 move.b  #$1, $134(a4)              */ wr8(m, r->a[4] + 0x134u, 1u);
L072598:
    /* 0x072598 move.w  $13c(a4), d0               */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x13Cu));
    /* 0x07259C lsl.w   #$2, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] << 2u);
    /* 0x07259E lea.l   $72700(pc, d0.w * 4), a0    */ r->a[0] = 0x72700u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u;
    /* 0x0725A4 move.l  $120(a4), d2               */ r->d[2] = rd32(m, r->a[4] + 0x120u);
    /* 0x0725A8 move.l  $124(a4), d4               */ r->d[4] = rd32(m, r->a[4] + 0x124u);
    /* 0x0725AC move.l  d2, d3                     */ r->d[3] = r->d[2];
    /* 0x0725AE move.l  d4, d5                     */ r->d[5] = r->d[4];
    /* 0x0725B0 add.l   (a0)+, d2                  */ r->d[2] = r->d[2] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x0725B2 add.l   (a0)+, d3                  */ r->d[3] = r->d[3] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x0725B4 add.l   (a0)+, d4                  */ r->d[4] = r->d[4] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x0725B6 add.l   (a0), d5                   */ r->d[5] = r->d[5] + rd32(m, r->a[0]);
    /* 0x0725B8 jsr     $25676.l                   */ push_long(m, r, 0x0725BEu);
    if (sub_025676(m, r) < 0) return -1;
    /* 0x0725BE move.w  d1, d0                     */ r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x0725C0 beq.w   $727f0                     */ if ((uint16_t)r->d[0] == 0) goto L0727F0;
    /* 0x0725C4 andi.w  #$3fff, d0                 */ r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x0725C8 sub.w   d0, $136(a4)               */ wr16(m, r->a[4] + 0x136u, rd16(m, r->a[4] + 0x136u) - r->d[0]);
    /* 0x0725CC bmi.b   $725e8                     */ if ((int16_t)rd16(m, r->a[4] + 0x136u) < 0) goto L0725E8;
    /* 0x0725CE tst.b   $3a(a4)                    */
    /* 0x0725D2 bpl.w   $727f0                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) >= 0) goto L0727F0;
    /* 0x0725D6 tst.b   $134(a4)                   */
    /* 0x0725DA bpl.w   $727f0                     */ if ((int8_t)rd8(m, r->a[4] + 0x134u) >= 0) goto L0727F0;
    /* 0x0725DE move.b  #$1, $134(a4)              */ wr8(m, r->a[4] + 0x134u, 1u);
    /* 0x0725E4 bra.w   $727f0                     */ goto L0727F0;
L0725E8:
    /* 0x0725E8 move.l  #$10000, d0                */ r->d[0] = 0x10000u;
    /* 0x0725EE jsr     $1f24.l                    */ push_long(m, r, 0x0725F4u);
    if (Gl_001F24(m, r) < 0) return -1;
    /* 0x0725F4 addq.w  #$8, -$4732(a5)            */ wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + 8u);
    /* 0x0725F8 lea.l   $120(a4), a0               */ r->a[0] = r->a[4] + 0x120u;
    /* 0x0725FC moveq   #$4, d0                    */ r->d[0] = 4u;
    /* 0x0725FE moveq   #$1, d4                    */ r->d[4] = 1u;
    /* 0x072600 jsr     $732e0(pc)                 */ push_long(m, r, 0x072604u);
    if (Gl_0732E0(m, r) < 0) return -1;
    /* 0x072604 move.l  #$71b42, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x71B42u);
    /* 0x07260C bra.w   $727f0                     */ goto L0727F0;
L0727F0:
    /* 0x0727F0 cmpi.w  #$3, $64(a4)               */
    /* 0x0727F6 bne.w   $728ac                     */ if (rd16(m, r->a[4] + 0x64u) != 3u) goto L0728AC;
    /* 0x0727FA move.w  $14e(a4), d0               */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x14Eu));
    /* 0x0727FE subi.w  #$a, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] - 0xAu);
    /* 0x072802 bmi.w   $72968                     */ if ((int16_t)r->d[0] < 0) goto L072968;
    /* 0x072806 lsl.w   #$2, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] << 2u);
    /* 0x072808 lea.l   $7282c(pc, d0.w * 4), a0       */ r->a[0] = 0x7282Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u;
    /* 0x07280C nop                                */
    /* 0x07280E move.l  $140(a4), d2               */ r->d[2] = rd32(m, r->a[4] + 0x140u);
    /* 0x072812 move.l  $144(a4), d4               */ r->d[4] = rd32(m, r->a[4] + 0x144u);
    /* 0x072816 move.l  d2, d3                     */ r->d[3] = r->d[2];
    /* 0x072818 move.l  d4, d5                     */ r->d[5] = r->d[4];
    /* 0x07281A sub.l   (a0)+, d2                  */ r->d[2] = r->d[2] - rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x07281C add.l   (a0)+, d3                  */ r->d[3] = r->d[3] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x07281E sub.l   (a0)+, d4                  */ r->d[4] = r->d[4] - rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x072820 add.l   (a0), d5                   */ r->d[5] = r->d[5] + rd32(m, r->a[0]);
    /* 0x072822 jsr     $256a2.l                   */ push_long(m, r, 0x072828u);
    if (sub_0256A2(m, r) < 0) return -1;
    /* 0x072828 bra.w   $72968                     */ goto L072968;
L0728AC:
    /* 0x0728AC cmpi.w  #$4, $64(a4)               */
    /* 0x0728B2 bne.w   $72968                     */ if (rd16(m, r->a[4] + 0x64u) != 4u) goto L072968;
    /* 0x0728B6 move.w  $15e(a4), d0               */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x15Eu));
    /* 0x0728BA subi.w  #$a, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] - 0xAu);
    /* 0x0728BE bmi.w   $72968                     */ if ((int16_t)r->d[0] < 0) goto L072968;
    /* 0x0728C2 lsl.w   #$2, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] << 2u);
    /* 0x0728C4 lea.l   $728e8(pc, d0.w * 4), a0       */ r->a[0] = 0x728E8u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u;
    /* 0x0728C8 nop                                */
    /* 0x0728CA move.l  $150(a4), d2               */ r->d[2] = rd32(m, r->a[4] + 0x150u);
    /* 0x0728CE move.l  $154(a4), d4               */ r->d[4] = rd32(m, r->a[4] + 0x154u);
    /* 0x0728D2 move.l  d2, d3                     */ r->d[3] = r->d[2];
    /* 0x0728D4 move.l  d4, d5                     */ r->d[5] = r->d[4];
    /* 0x0728D6 sub.l   (a0)+, d2                  */ r->d[2] = r->d[2] - rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x0728D8 add.l   (a0)+, d3                  */ r->d[3] = r->d[3] + rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x0728DA sub.l   (a0)+, d4                  */ r->d[4] = r->d[4] - rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x0728DC add.l   (a0), d5                   */ r->d[5] = r->d[5] + rd32(m, r->a[0]);
    /* 0x0728DE jsr     $256a2.l                   */ push_long(m, r, 0x0728E4u);
    if (sub_0256A2(m, r) < 0) return -1;
    /* 0x0728E4 bra.w   $72968                     */ goto L072968;

    /* Apply lock damage, track the player and project each live part. */
L072968:
    /* 0x072968 jsr     $307f4.l                   */ push_long(m, r, 0x07296Eu);
    if (sub_0307F4(m, r) < 0) return -1;
    /* 0x07296E beq.w   $729ce                     */ if ((uint16_t)r->d[1] == 0) goto L0729CE;
    /* 0x072972 move.w  d1, d0                     */ r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x072974 andi.w  #$3fff, d0                 */ r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x072978 lsr.w   #$4, d0                    */ r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 4u);
    /* 0x07297A tst.w   $b6(a4)                    */
    /* 0x07297E bmi.b   $729a8                     */ if ((int16_t)rd16(m, r->a[4] + 0xB6u) < 0) goto L0729A8;
    /* 0x072980 cmpi.w  #$3c, $b6(a4)              */
    /* 0x072986 ble.b   $7299a                     */ if ((int16_t)rd16(m, r->a[4] + 0xB6u) <= (int16_t)0x3Cu) goto L07299A;
    /* 0x072988 sub.w   d0, $b6(a4)                */ wr16(m, r->a[4] + 0xB6u, rd16(m, r->a[4] + 0xB6u) - r->d[0]);
    /* 0x07298C cmpi.w  #$3c, $b6(a4)              */
    /* 0x072992 bge.b   $7299a                     */ if ((int16_t)rd16(m, r->a[4] + 0xB6u) >= (int16_t)0x3Cu) goto L07299A;
    /* 0x072994 move.w  #$3c, $b6(a4)              */ wr16(m, r->a[4] + 0xB6u, 0x3Cu);
L07299A:
    /* 0x07299A tst.b   $b4(a4)                    */
    /* 0x07299E bpl.b   $729ce                     */ if ((int8_t)rd8(m, r->a[4] + 0xB4u) >= 0) goto L0729CE;
    /* 0x0729A0 move.b  #$1, $b4(a4)               */ wr8(m, r->a[4] + 0xB4u, 1u);
    /* 0x0729A6 bra.b   $729ce                     */ goto L0729CE;
L0729A8:
    /* 0x0729A8 cmpi.w  #$3c, $36(a4)              */
    /* 0x0729AE ble.b   $729c2                     */ if ((int16_t)rd16(m, r->a[4] + 0x36u) <= (int16_t)0x3Cu) goto L0729C2;
    /* 0x0729B0 sub.w   d0, $36(a4)                */ wr16(m, r->a[4] + 0x36u, rd16(m, r->a[4] + 0x36u) - r->d[0]);
    /* 0x0729B4 cmpi.w  #$3c, $36(a4)              */
    /* 0x0729BA bge.b   $729c2                     */ if ((int16_t)rd16(m, r->a[4] + 0x36u) >= (int16_t)0x3Cu) goto L0729C2;
    /* 0x0729BC move.w  #$3c, $36(a4)              */ wr16(m, r->a[4] + 0x36u, 0x3Cu);
L0729C2:
    /* 0x0729C2 tst.b   $3a(a4)                    */
    /* 0x0729C6 bpl.b   $729ce                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) >= 0) goto L0729CE;
    /* 0x0729C8 move.b  #$1, $3a(a4)               */ wr8(m, r->a[4] + 0x3Au, 1u);
L0729CE:
    /* 0x0729CE addq.w  #$1, $6a(a4)               */ wr16(m, r->a[4] + 0x6Au, rd16(m, r->a[4] + 0x6Au) + 1u);
    /* 0x0729D2 cmpi.w  #$7fff, $6a(a4)            */
    /* 0x0729D8 bls.b   $729e0                     */ if (rd16(m, r->a[4] + 0x6Au) <= 0x7FFFu) goto L0729E0;
    /* 0x0729DA move.w  #$7fff, $6a(a4)            */ wr16(m, r->a[4] + 0x6Au, 0x7FFFu);
L0729E0:
    /* 0x0729E0 addq.w  #$1, $72(a4)               */ wr16(m, r->a[4] + 0x72u, rd16(m, r->a[4] + 0x72u) + 1u);
    /* 0x0729E4 jsr     $3a8ea.l                   */ push_long(m, r, 0x0729EAu);
    sub_03A8EA(m, r);
    /* 0x0729EA move.l  a1, $6c(a4)                */ wr32(m, r->a[4] + 0x6Cu, r->a[1]);
    /* 0x0729EE tst.b   $3a(a4)                    */
    /* 0x0729F2 bmi.b   $729f8                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) < 0) goto L0729F8;
    /* 0x0729F4 subq.b  #$1, $3a(a4)               */ wr8(m, r->a[4] + 0x3Au, rd8(m, r->a[4] + 0x3Au) - 1u);
L0729F8:
    /* 0x0729F8 cmpi.w  #$e, $11c(a4)              */
    /* 0x0729FE bne.w   $72abe                     */ if (rd16(m, r->a[4] + 0x11Cu) != 0xEu) goto L072ABE;
    /* 0x072A02 tst.w   $116(a4)                   */
    /* 0x072A06 bmi.b   $72a60                     */ if ((int16_t)rd16(m, r->a[4] + 0x116u) < 0) goto L072A60;
    /* 0x072A08 move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x072A0C tst.b   $3a(a4)                    */
    /* 0x072A10 bmi.b   $72a1c                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) < 0) goto L072A1C;
    /* 0x072A12 moveq   #$2, d3                    */ r->d[3] = 2u;
    /* 0x072A14 move.b  #$ff, $114(a4)             */ wr8(m, r->a[4] + 0x114u, 0xFFu);
    /* 0x072A1A bra.b   $72a2a                     */ goto L072A2A;
L072A1C:
    /* 0x072A1C tst.b   $114(a4)                   */
    /* 0x072A20 bmi.b   $72a2a                     */ if ((int8_t)rd8(m, r->a[4] + 0x114u) < 0) goto L072A2A;
    /* 0x072A22 subq.b  #$1, $114(a4)              */ wr8(m, r->a[4] + 0x114u, rd8(m, r->a[4] + 0x114u) - 1u);
    /* 0x072A26 bmi.b   $72a2a                     */ if ((int8_t)rd8(m, r->a[4] + 0x114u) < 0) goto L072A2A;
    /* 0x072A28 moveq   #$2, d3                    */ r->d[3] = 2u;
L072A2A:
    /* 0x072A2A lea.l   $c3804.l, a0               */ r->a[0] = 0xC3804u;
    /* 0x072A30 move.w  $11c(a4), d5               */ r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x11Cu));
    /* 0x072A34 movem.l $100(a4), d0-d1            */ r->d[0] = rd32(m, r->a[4] + 0x100u);
    r->d[1] = rd32(m, r->a[4] + 0x100u + 4u);
    /* 0x072A3A move.l  $10(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x072A3E subi.l  #$100, d2                  */ r->d[2] = r->d[2] - 0x100u;
    /* 0x072A44 bpl.b   $72a54                     */ if ((int32_t)r->d[2] >= 0) goto L072A54;
    /* 0x072A46 jsr     $2db44.l                   */ push_long(m, r, 0x072A4Cu);
    if (Gl_02DB44(m, r) < 0) return -1;
    /* 0x072A4C movem.w d0-d1, $110(a4)            */ wr16(m, r->a[4] + 0x110u, r->d[0]);
    wr16(m, r->a[4] + 0x110u + 2u, r->d[1]);
    /* 0x072A52 bra.b   $72a60                     */ goto L072A60;
L072A54:
    /* 0x072A54 jsr     $29bd8.l                   */ push_long(m, r, 0x072A5Au);
    if (Gl_029BD8(m, r) < 0) return -1;
    /* 0x072A5A movem.w d0-d1, $110(a4)            */ wr16(m, r->a[4] + 0x110u, r->d[0]);
    wr16(m, r->a[4] + 0x110u + 2u, r->d[1]);
L072A60:
    /* 0x072A60 tst.w   $136(a4)                   */
    /* 0x072A64 bmi.b   $72abe                     */ if ((int16_t)rd16(m, r->a[4] + 0x136u) < 0) goto L072ABE;
    /* 0x072A66 move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x072A6A tst.b   $3a(a4)                    */
    /* 0x072A6E bmi.b   $72a7a                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) < 0) goto L072A7A;
    /* 0x072A70 moveq   #$2, d3                    */ r->d[3] = 2u;
    /* 0x072A72 move.b  #$ff, $134(a4)             */ wr8(m, r->a[4] + 0x134u, 0xFFu);
    /* 0x072A78 bra.b   $72a88                     */ goto L072A88;
L072A7A:
    /* 0x072A7A tst.b   $134(a4)                   */
    /* 0x072A7E bmi.b   $72a88                     */ if ((int8_t)rd8(m, r->a[4] + 0x134u) < 0) goto L072A88;
    /* 0x072A80 subq.b  #$1, $134(a4)              */ wr8(m, r->a[4] + 0x134u, rd8(m, r->a[4] + 0x134u) - 1u);
    /* 0x072A84 bmi.b   $72a88                     */ if ((int8_t)rd8(m, r->a[4] + 0x134u) < 0) goto L072A88;
    /* 0x072A86 moveq   #$2, d3                    */ r->d[3] = 2u;
L072A88:
    /* 0x072A88 lea.l   $c37aa.l, a0               */ r->a[0] = 0xC37AAu;
    /* 0x072A8E move.w  $13c(a4), d5               */ r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x13Cu));
    /* 0x072A92 movem.l $120(a4), d0-d1            */ r->d[0] = rd32(m, r->a[4] + 0x120u);
    r->d[1] = rd32(m, r->a[4] + 0x120u + 4u);
    /* 0x072A98 move.l  $10(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x072A9C subi.l  #$100, d2                  */ r->d[2] = r->d[2] - 0x100u;
    /* 0x072AA2 bpl.b   $72ab2                     */ if ((int32_t)r->d[2] >= 0) goto L072AB2;
    /* 0x072AA4 jsr     $2db44.l                   */ push_long(m, r, 0x072AAAu);
    if (Gl_02DB44(m, r) < 0) return -1;
    /* 0x072AAA movem.w d0-d1, $130(a4)            */ wr16(m, r->a[4] + 0x130u, r->d[0]);
    wr16(m, r->a[4] + 0x130u + 2u, r->d[1]);
    /* 0x072AB0 bra.b   $72abe                     */ goto L072ABE;
L072AB2:
    /* 0x072AB2 jsr     $29bd8.l                   */ push_long(m, r, 0x072AB8u);
    if (Gl_029BD8(m, r) < 0) return -1;
    /* 0x072AB8 movem.w d0-d1, $130(a4)            */ wr16(m, r->a[4] + 0x130u, r->d[0]);
    wr16(m, r->a[4] + 0x130u + 2u, r->d[1]);
L072ABE:
    /* 0x072ABE tst.b   $b5(a4)                    */
    /* 0x072AC2 beq.b   $72b0a                     */ if (rd8(m, r->a[4] + 0xB5u) == 0) goto L072B0A;
    /* 0x072AC4 move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x072AC8 tst.b   $3a(a4)                    */
    /* 0x072ACC bmi.b   $72ad8                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) < 0) goto L072AD8;
    /* 0x072ACE moveq   #$2, d3                    */ r->d[3] = 2u;
    /* 0x072AD0 move.b  #$ff, $b4(a4)              */ wr8(m, r->a[4] + 0xB4u, 0xFFu);
    /* 0x072AD6 bra.b   $72ae6                     */ goto L072AE6;
L072AD8:
    /* 0x072AD8 tst.b   $b4(a4)                    */
    /* 0x072ADC bmi.b   $72ae6                     */ if ((int8_t)rd8(m, r->a[4] + 0xB4u) < 0) goto L072AE6;
    /* 0x072ADE subq.b  #$1, $b4(a4)               */ wr8(m, r->a[4] + 0xB4u, rd8(m, r->a[4] + 0xB4u) - 1u);
    /* 0x072AE2 bmi.b   $72ae6                     */ if ((int8_t)rd8(m, r->a[4] + 0xB4u) < 0) goto L072AE6;
    /* 0x072AE4 moveq   #$2, d3                    */ r->d[3] = 2u;
L072AE6:
    /* 0x072AE6 lea.l   $c385e.l, a0               */ r->a[0] = 0xC385Eu;
    /* 0x072AEC move.w  $bc(a4), d5                */ r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0xBCu));
    /* 0x072AF0 movem.l $a0(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0xA0u);
    r->d[1] = rd32(m, r->a[4] + 0xA0u + 4u);
    /* 0x072AF6 move.l  $10(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x072AFA bne.b   $72b04                     */ if (r->d[2] != 0) goto L072B04;
    /* 0x072AFC jsr     $2db44.l                   */ push_long(m, r, 0x072B02u);
    if (Gl_02DB44(m, r) < 0) return -1;
    /* 0x072B02 bra.b   $72b0a                     */ goto L072B0A;
L072B04:
    /* 0x072B04 jsr     $29bd8.l                   */ push_long(m, r, 0x072B0Au);
    if (Gl_029BD8(m, r) < 0) return -1;
L072B0A:
    /* 0x072B0A tst.b   $d5(a4)                    */
    /* 0x072B0E beq.b   $72b62                     */ if (rd8(m, r->a[4] + 0xD5u) == 0) goto L072B62;
    /* 0x072B10 move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x072B14 tst.b   $3a(a4)                    */
    /* 0x072B18 bmi.b   $72b24                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) < 0) goto L072B24;
    /* 0x072B1A moveq   #$2, d3                    */ r->d[3] = 2u;
    /* 0x072B1C move.b  #$ff, $d4(a4)              */ wr8(m, r->a[4] + 0xD4u, 0xFFu);
    /* 0x072B22 bra.b   $72b32                     */ goto L072B32;
L072B24:
    /* 0x072B24 tst.b   $d4(a4)                    */
    /* 0x072B28 bmi.b   $72b32                     */ if ((int8_t)rd8(m, r->a[4] + 0xD4u) < 0) goto L072B32;
    /* 0x072B2A subq.b  #$1, $d4(a4)               */ wr8(m, r->a[4] + 0xD4u, rd8(m, r->a[4] + 0xD4u) - 1u);
    /* 0x072B2E bmi.b   $72b32                     */ if ((int8_t)rd8(m, r->a[4] + 0xD4u) < 0) goto L072B32;
    /* 0x072B30 moveq   #$2, d3                    */ r->d[3] = 2u;
L072B32:
    /* 0x072B32 lea.l   $c390c.l, a0               */ r->a[0] = 0xC390Cu;
    /* 0x072B38 move.w  $dc(a4), d5                */ r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0xDCu));
    /* 0x072B3C movem.l $c0(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0xC0u);
    r->d[1] = rd32(m, r->a[4] + 0xC0u + 4u);
    /* 0x072B42 move.l  $10(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x072B46 bne.b   $72b56                     */ if (r->d[2] != 0) goto L072B56;
    /* 0x072B48 jsr     $2db44.l                   */ push_long(m, r, 0x072B4Eu);
    if (Gl_02DB44(m, r) < 0) return -1;
    /* 0x072B4E movem.w d0-d1, $d0(a4)             */ wr16(m, r->a[4] + 0xD0u, r->d[0]);
    wr16(m, r->a[4] + 0xD0u + 2u, r->d[1]);
    /* 0x072B54 bra.b   $72b62                     */ goto L072B62;
L072B56:
    /* 0x072B56 jsr     $29bd8.l                   */ push_long(m, r, 0x072B5Cu);
    if (Gl_029BD8(m, r) < 0) return -1;
    /* 0x072B5C movem.w d0-d1, $d0(a4)             */ wr16(m, r->a[4] + 0xD0u, r->d[0]);
    wr16(m, r->a[4] + 0xD0u + 2u, r->d[1]);
L072B62:
    /* 0x072B62 tst.b   $f5(a4)                    */
    /* 0x072B66 beq.b   $72bba                     */ if (rd8(m, r->a[4] + 0xF5u) == 0) goto L072BBA;
    /* 0x072B68 move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x072B6C tst.b   $3a(a4)                    */
    /* 0x072B70 bmi.b   $72b7c                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) < 0) goto L072B7C;
    /* 0x072B72 moveq   #$2, d3                    */ r->d[3] = 2u;
    /* 0x072B74 move.b  #$ff, $f4(a4)              */ wr8(m, r->a[4] + 0xF4u, 0xFFu);
    /* 0x072B7A bra.b   $72b8a                     */ goto L072B8A;
L072B7C:
    /* 0x072B7C tst.b   $f4(a4)                    */
    /* 0x072B80 bmi.b   $72b8a                     */ if ((int8_t)rd8(m, r->a[4] + 0xF4u) < 0) goto L072B8A;
    /* 0x072B82 subq.b  #$1, $f4(a4)               */ wr8(m, r->a[4] + 0xF4u, rd8(m, r->a[4] + 0xF4u) - 1u);
    /* 0x072B86 bmi.b   $72b8a                     */ if ((int8_t)rd8(m, r->a[4] + 0xF4u) < 0) goto L072B8A;
    /* 0x072B88 moveq   #$2, d3                    */ r->d[3] = 2u;
L072B8A:
    /* 0x072B8A lea.l   $c38a6.l, a0               */ r->a[0] = 0xC38A6u;
    /* 0x072B90 move.w  $fc(a4), d5                */ r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0xFCu));
    /* 0x072B94 movem.l $e0(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0xE0u);
    r->d[1] = rd32(m, r->a[4] + 0xE0u + 4u);
    /* 0x072B9A move.l  $10(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x072B9E bne.b   $72bae                     */ if (r->d[2] != 0) goto L072BAE;
    /* 0x072BA0 jsr     $2db44.l                   */ push_long(m, r, 0x072BA6u);
    if (Gl_02DB44(m, r) < 0) return -1;
    /* 0x072BA6 movem.w d0-d1, $f0(a4)             */ wr16(m, r->a[4] + 0xF0u, r->d[0]);
    wr16(m, r->a[4] + 0xF0u + 2u, r->d[1]);
    /* 0x072BAC bra.b   $72bba                     */ goto L072BBA;
L072BAE:
    /* 0x072BAE jsr     $29bd8.l                   */ push_long(m, r, 0x072BB4u);
    if (Gl_029BD8(m, r) < 0) return -1;
    /* 0x072BB4 movem.w d0-d1, $f0(a4)             */ wr16(m, r->a[4] + 0xF0u, r->d[0]);
    wr16(m, r->a[4] + 0xF0u + 2u, r->d[1]);
L072BBA:
    /* 0x072BBA cmpi.w  #$e, $11c(a4)              */
    /* 0x072BC0 beq.w   $72c80                     */ if (rd16(m, r->a[4] + 0x11Cu) == 0xEu) goto L072C80;
    /* 0x072BC4 tst.w   $116(a4)                   */
    /* 0x072BC8 bmi.b   $72c22                     */ if ((int16_t)rd16(m, r->a[4] + 0x116u) < 0) goto L072C22;
    /* 0x072BCA move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x072BCE tst.b   $3a(a4)                    */
    /* 0x072BD2 bmi.b   $72bde                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) < 0) goto L072BDE;
    /* 0x072BD4 moveq   #$2, d3                    */ r->d[3] = 2u;
    /* 0x072BD6 move.b  #$ff, $114(a4)             */ wr8(m, r->a[4] + 0x114u, 0xFFu);
    /* 0x072BDC bra.b   $72bec                     */ goto L072BEC;
L072BDE:
    /* 0x072BDE tst.b   $114(a4)                   */
    /* 0x072BE2 bmi.b   $72bec                     */ if ((int8_t)rd8(m, r->a[4] + 0x114u) < 0) goto L072BEC;
    /* 0x072BE4 subq.b  #$1, $114(a4)              */ wr8(m, r->a[4] + 0x114u, rd8(m, r->a[4] + 0x114u) - 1u);
    /* 0x072BE8 bmi.b   $72bec                     */ if ((int8_t)rd8(m, r->a[4] + 0x114u) < 0) goto L072BEC;
    /* 0x072BEA moveq   #$2, d3                    */ r->d[3] = 2u;
L072BEC:
    /* 0x072BEC lea.l   $c3804.l, a0               */ r->a[0] = 0xC3804u;
    /* 0x072BF2 move.w  $11c(a4), d5               */ r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x11Cu));
    /* 0x072BF6 movem.l $100(a4), d0-d1            */ r->d[0] = rd32(m, r->a[4] + 0x100u);
    r->d[1] = rd32(m, r->a[4] + 0x100u + 4u);
    /* 0x072BFC move.l  $10(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x072C00 subi.l  #$100, d2                  */ r->d[2] = r->d[2] - 0x100u;
    /* 0x072C06 bpl.b   $72c16                     */ if ((int32_t)r->d[2] >= 0) goto L072C16;
    /* 0x072C08 jsr     $2db44.l                   */ push_long(m, r, 0x072C0Eu);
    if (Gl_02DB44(m, r) < 0) return -1;
    /* 0x072C0E movem.w d0-d1, $110(a4)            */ wr16(m, r->a[4] + 0x110u, r->d[0]);
    wr16(m, r->a[4] + 0x110u + 2u, r->d[1]);
    /* 0x072C14 bra.b   $72c22                     */ goto L072C22;
L072C16:
    /* 0x072C16 jsr     $29bd8.l                   */ push_long(m, r, 0x072C1Cu);
    if (Gl_029BD8(m, r) < 0) return -1;
    /* 0x072C1C movem.w d0-d1, $110(a4)            */ wr16(m, r->a[4] + 0x110u, r->d[0]);
    wr16(m, r->a[4] + 0x110u + 2u, r->d[1]);
L072C22:
    /* 0x072C22 tst.w   $136(a4)                   */
    /* 0x072C26 bmi.b   $72c80                     */ if ((int16_t)rd16(m, r->a[4] + 0x136u) < 0) goto L072C80;
    /* 0x072C28 move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x072C2C tst.b   $3a(a4)                    */
    /* 0x072C30 bmi.b   $72c3c                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) < 0) goto L072C3C;
    /* 0x072C32 moveq   #$2, d3                    */ r->d[3] = 2u;
    /* 0x072C34 move.b  #$ff, $134(a4)             */ wr8(m, r->a[4] + 0x134u, 0xFFu);
    /* 0x072C3A bra.b   $72c4a                     */ goto L072C4A;
L072C3C:
    /* 0x072C3C tst.b   $134(a4)                   */
    /* 0x072C40 bmi.b   $72c4a                     */ if ((int8_t)rd8(m, r->a[4] + 0x134u) < 0) goto L072C4A;
    /* 0x072C42 subq.b  #$1, $134(a4)              */ wr8(m, r->a[4] + 0x134u, rd8(m, r->a[4] + 0x134u) - 1u);
    /* 0x072C46 bmi.b   $72c4a                     */ if ((int8_t)rd8(m, r->a[4] + 0x134u) < 0) goto L072C4A;
    /* 0x072C48 moveq   #$2, d3                    */ r->d[3] = 2u;
L072C4A:
    /* 0x072C4A lea.l   $c37aa.l, a0               */ r->a[0] = 0xC37AAu;
    /* 0x072C50 move.w  $13c(a4), d5               */ r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x13Cu));
    /* 0x072C54 movem.l $120(a4), d0-d1            */ r->d[0] = rd32(m, r->a[4] + 0x120u);
    r->d[1] = rd32(m, r->a[4] + 0x120u + 4u);
    /* 0x072C5A move.l  $10(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x072C5E subi.l  #$100, d2                  */ r->d[2] = r->d[2] - 0x100u;
    /* 0x072C64 bpl.b   $72c74                     */ if ((int32_t)r->d[2] >= 0) goto L072C74;
    /* 0x072C66 jsr     $2db44.l                   */ push_long(m, r, 0x072C6Cu);
    if (Gl_02DB44(m, r) < 0) return -1;
    /* 0x072C6C movem.w d0-d1, $130(a4)            */ wr16(m, r->a[4] + 0x130u, r->d[0]);
    wr16(m, r->a[4] + 0x130u + 2u, r->d[1]);
    /* 0x072C72 bra.b   $72c80                     */ goto L072C80;
L072C74:
    /* 0x072C74 jsr     $29bd8.l                   */ push_long(m, r, 0x072C7Au);
    if (Gl_029BD8(m, r) < 0) return -1;
    /* 0x072C7A movem.w d0-d1, $130(a4)            */ wr16(m, r->a[4] + 0x130u, r->d[0]);
    wr16(m, r->a[4] + 0x130u + 2u, r->d[1]);
L072C80:
    /* 0x072C80 tst.b   $14c(a4)                   */
    /* 0x072C84 beq.b   $72cbc                     */ if (rd8(m, r->a[4] + 0x14Cu) == 0) goto L072CBC;
    /* 0x072C86 move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x072C8A tst.b   $3a(a4)                    */
    /* 0x072C8E bmi.b   $72c92                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) < 0) goto L072C92;
    /* 0x072C90 moveq   #$2, d3                    */ r->d[3] = 2u;
L072C92:
    /* 0x072C92 lea.l   $c39de.l, a0               */ r->a[0] = 0xC39DEu;
    /* 0x072C98 move.w  $14e(a4), d5               */ r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x14Eu));
    /* 0x072C9C movem.l $140(a4), d0-d1            */ r->d[0] = rd32(m, r->a[4] + 0x140u);
    r->d[1] = rd32(m, r->a[4] + 0x140u + 4u);
    /* 0x072CA2 move.l  $10(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x072CA6 bne.b   $72cb0                     */ if (r->d[2] != 0) goto L072CB0;
    /* 0x072CA8 jsr     $2db44.l                   */ push_long(m, r, 0x072CAEu);
    if (Gl_02DB44(m, r) < 0) return -1;
    /* 0x072CAE bra.b   $72cbc                     */ goto L072CBC;
L072CB0:
    /* 0x072CB0 addi.l  #$100, d2                  */ r->d[2] = r->d[2] + 0x100u;
    /* 0x072CB6 jsr     $29bd8.l                   */ push_long(m, r, 0x072CBCu);
    if (Gl_029BD8(m, r) < 0) return -1;
L072CBC:
    /* 0x072CBC tst.b   $15c(a4)                   */
    /* 0x072CC0 beq.b   $72cf8                     */ if (rd8(m, r->a[4] + 0x15Cu) == 0) goto L072CF8;
    /* 0x072CC2 move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x072CC6 tst.b   $3a(a4)                    */
    /* 0x072CCA bmi.b   $72cce                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) < 0) goto L072CCE;
    /* 0x072CCC moveq   #$2, d3                    */ r->d[3] = 2u;
L072CCE:
    /* 0x072CCE lea.l   $c3972.l, a0               */ r->a[0] = 0xC3972u;
    /* 0x072CD4 move.w  $15e(a4), d5               */ r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x15Eu));
    /* 0x072CD8 movem.l $150(a4), d0-d1            */ r->d[0] = rd32(m, r->a[4] + 0x150u);
    r->d[1] = rd32(m, r->a[4] + 0x150u + 4u);
    /* 0x072CDE move.l  $10(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x072CE2 bne.b   $72cec                     */ if (r->d[2] != 0) goto L072CEC;
    /* 0x072CE4 jsr     $2db44.l                   */ push_long(m, r, 0x072CEAu);
    if (Gl_02DB44(m, r) < 0) return -1;
    /* 0x072CEA bra.b   $72cf8                     */ goto L072CF8;
L072CEC:
    /* 0x072CEC addi.l  #$100, d2                  */ r->d[2] = r->d[2] + 0x100u;
    /* 0x072CF2 jsr     $29bd8.l                   */ push_long(m, r, 0x072CF8u);
    if (Gl_029BD8(m, r) < 0) return -1;
L072CF8:
    /* 0x072CF8 tst.b   $16c(a4)                   */
    /* 0x072CFC beq.b   $72d4a                     */ if (rd8(m, r->a[4] + 0x16Cu) == 0) goto L072D4A;
    /* 0x072CFE move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x072D02 tst.b   $3a(a4)                    */
    /* 0x072D06 bmi.b   $72d0a                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) < 0) goto L072D0A;
    /* 0x072D08 moveq   #$2, d3                    */ r->d[3] = 2u;
L072D0A:
    /* 0x072D0A lea.l   $c3a4a.l, a0               */ r->a[0] = 0xC3A4Au;
    /* 0x072D10 move.w  $16e(a4), d5               */ r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x16Eu));
    /* 0x072D14 movem.l $8(a4), d0-d1              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    /* 0x072D1A move.l  $10(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x072D1E bne.b   $72d34                     */ if (r->d[2] != 0) goto L072D34;
    /* 0x072D20 jsr     $2db44.l                   */ push_long(m, r, 0x072D26u);
    if (Gl_02DB44(m, r) < 0) return -1;
    /* 0x072D26 movem.w d0-d1, $24(a4)             */ wr16(m, r->a[4] + 0x24u, r->d[0]);
    wr16(m, r->a[4] + 0x24u + 2u, r->d[1]);
    /* 0x072D2C move.b  #$0, $44(a4)               */ wr8(m, r->a[4] + 0x44u, 0u);
    /* 0x072D32 bra.b   $72d4a                     */ goto L072D4A;
L072D34:
    /* 0x072D34 addi.l  #$200, d2                  */ r->d[2] = r->d[2] + 0x200u;
    /* 0x072D3A jsr     $29bd8.l                   */ push_long(m, r, 0x072D40u);
    if (Gl_029BD8(m, r) < 0) return -1;
    /* 0x072D40 movem.w d0-d1, $24(a4)             */ wr16(m, r->a[4] + 0x24u, r->d[0]);
    wr16(m, r->a[4] + 0x24u + 2u, r->d[1]);
    /* 0x072D46 move.b  d4, $44(a4)                */ wr8(m, r->a[4] + 0x44u, r->d[4]);
L072D4A:
    /* 0x072D4A tst.b   $17c(a4)                   */
    /* 0x072D4E beq.b   $72d86                     */ if (rd8(m, r->a[4] + 0x17Cu) == 0) goto L072D86;
    /* 0x072D50 move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x072D54 tst.b   $3a(a4)                    */
    /* 0x072D58 bmi.b   $72d5c                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) < 0) goto L072D5C;
    /* 0x072D5A moveq   #$2, d3                    */ r->d[3] = 2u;
L072D5C:
    /* 0x072D5C lea.l   $c3a80.l, a0               */ r->a[0] = 0xC3A80u;
    /* 0x072D62 move.w  $17e(a4), d5               */ r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x17Eu));
    /* 0x072D66 movem.l $170(a4), d0-d1            */ r->d[0] = rd32(m, r->a[4] + 0x170u);
    r->d[1] = rd32(m, r->a[4] + 0x170u + 4u);
    /* 0x072D6C move.l  $10(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x072D70 bne.b   $72d7a                     */ if (r->d[2] != 0) goto L072D7A;
    /* 0x072D72 jsr     $2db44.l                   */ push_long(m, r, 0x072D78u);
    if (Gl_02DB44(m, r) < 0) return -1;
    /* 0x072D78 bra.b   $72d86                     */ goto L072D86;
L072D7A:
    /* 0x072D7A addi.l  #$300, d2                  */ r->d[2] = r->d[2] + 0x300u;
    /* 0x072D80 jsr     $29bd8.l                   */ push_long(m, r, 0x072D86u);
    if (Gl_029BD8(m, r) < 0) return -1;
L072D86:
    /* 0x072D86 tst.b   $18c(a4)                   */
    /* 0x072D8A beq.b   $72dc2                     */ if (rd8(m, r->a[4] + 0x18Cu) == 0) goto L072DC2;
    /* 0x072D8C move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x072D90 tst.b   $3a(a4)                    */
    /* 0x072D94 bmi.b   $72d98                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) < 0) goto L072D98;
    /* 0x072D96 moveq   #$2, d3                    */ r->d[3] = 2u;
L072D98:
    /* 0x072D98 lea.l   $c3a86.l, a0               */ r->a[0] = 0xC3A86u;
    /* 0x072D9E move.w  $18e(a4), d5               */ r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x18Eu));
    /* 0x072DA2 movem.l $180(a4), d0-d1            */ r->d[0] = rd32(m, r->a[4] + 0x180u);
    r->d[1] = rd32(m, r->a[4] + 0x180u + 4u);
    /* 0x072DA8 move.l  $10(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x072DAC bne.b   $72db6                     */ if (r->d[2] != 0) goto L072DB6;
    /* 0x072DAE jsr     $2d904.l                   */ push_long(m, r, 0x072DB4u);
    if (Gl_02D904(m, r) < 0) return -1;
    /* 0x072DB4 bra.b   $72dc2                     */ goto L072DC2;
L072DB6:
    /* 0x072DB6 addi.l  #$400, d2                  */ r->d[2] = r->d[2] + 0x400u;
    /* 0x072DBC jsr     $29ab2.l                   */ push_long(m, r, 0x072DC2u);
    if (Gl_029AB2(m, r) < 0) return -1;
L072DC2:
    /* 0x072DC2 tst.b   $19c(a4)                   */
    /* 0x072DC6 beq.b   $72dfe                     */ if (rd8(m, r->a[4] + 0x19Cu) == 0) goto L072DFE;
    /* 0x072DC8 move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
    /* 0x072DCC tst.b   $3a(a4)                    */
    /* 0x072DD0 bmi.b   $72dd4                     */ if ((int8_t)rd8(m, r->a[4] + 0x3Au) < 0) goto L072DD4;
    /* 0x072DD2 moveq   #$2, d3                    */ r->d[3] = 2u;
L072DD4:
    /* 0x072DD4 lea.l   $c3a8c.l, a0               */ r->a[0] = 0xC3A8Cu;
    /* 0x072DDA move.w  $19e(a4), d5               */ r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x19Eu));
    /* 0x072DDE movem.l $190(a4), d0-d1            */ r->d[0] = rd32(m, r->a[4] + 0x190u);
    r->d[1] = rd32(m, r->a[4] + 0x190u + 4u);
    /* 0x072DE4 move.l  $10(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x072DE8 bne.b   $72df2                     */ if (r->d[2] != 0) goto L072DF2;
    /* 0x072DEA jsr     $2d904.l                   */ push_long(m, r, 0x072DF0u);
    if (Gl_02D904(m, r) < 0) return -1;
    /* 0x072DF0 bra.b   $72dfe                     */ goto L072DFE;
L072DF2:
    /* 0x072DF2 addi.l  #$400, d2                  */ r->d[2] = r->d[2] + 0x400u;
    /* 0x072DF8 jsr     $29ab2.l                   */ push_long(m, r, 0x072DFEu);
    if (Gl_029AB2(m, r) < 0) return -1;
L072DFE:
    /* 0x072DFE jsr     $737d0(pc)                 */ push_long(m, r, 0x072E02u);
    if (draw_body(m, r) < 0) return -1;
    /* 0x072E02 jsr     $73968(pc)                 */ push_long(m, r, 0x072E06u);
    if (sub_073968(m, r) < 0) return -1;
    /* 0x072E06 cmpi.w  #$0, $64(a4)               */
    /* 0x072E0C beq.b   $72e2e                     */ if (rd16(m, r->a[4] + 0x64u) == 0u) goto L072E2E;
    /* 0x072E0E tst.w   $36(a4)                    */
    /* 0x072E12 bmi.b   $72e2e                     */ if ((int16_t)rd16(m, r->a[4] + 0x36u) < 0) goto L072E2E;
    /* 0x072E14 tst.l   $10(a4)                    */
    /* 0x072E18 bne.b   $72e22                     */ if (rd32(m, r->a[4] + 0x10u) != 0) goto L072E22;
    /* 0x072E1A jsr     $30738.l                   */ push_long(m, r, 0x072E20u);
    if (Gl_030738(m, r) < 0) return -1;
    /* 0x072E20 bra.b   $72e2e                     */ goto L072E2E;
L072E22:
    /* 0x072E22 move.b  $44(a4), d4                */ r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x44u));
    /* 0x072E26 moveq   #$5, d2                    */ r->d[2] = 5u;
    /* 0x072E28 jsr     $3058a.l                   */ push_long(m, r, 0x072E2Eu);
    if (Gl_03058A(m, r) < 0) return -1;
L072E2E:
    /* 0x072E2E rts                                */ r->a[7] += 4u;
    return 0;

    /* Start the destruction sequence. */
L072E30:
    /* 0x072E30 move.l  #$c000, d1                 */ r->d[1] = 0xC000u;
    /* 0x072E36 move.l  #$300000, d0               */ r->d[0] = 0x300000u;
    /* 0x072E3C jsr     $1f24.l                    */ push_long(m, r, 0x072E42u);
    if (Gl_001F24(m, r) < 0) return -1;
    /* 0x072E42 addi.w  #$1e, -$4732(a5)           */ wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + 0x1Eu);
    /* 0x072E48 jsr     $30880.l                   */ push_long(m, r, 0x072E4Eu);
    if (sub_030880(m, r) < 0) return -1;
    /* 0x072E4E move.w  #$4f, -(a7)                */ push_word(m, r, 0x4Fu);
    /* 0x072E52 jsr     $b57d2.l                   */ push_long(m, r, 0x072E58u);
    if (Gl_0B57D2(m, r) < 0) return -1;
    /* 0x072E58 addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x072E5A move.w  #$ffff, $36(a4)            */ wr16(m, r->a[4] + 0x36u, 0xFFFFu);
    /* 0x072E60 move.l  #$72eb4, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x72EB4u);
    /* 0x072E68 move.w  #$28, $60(a4)              */ wr16(m, r->a[4] + 0x60u, 0x28u);
    /* 0x072E6E jsr     $5938.l                    */ push_long(m, r, 0x072E74u);
    if (sub_005938(m, r) < 0) return -1;
    /* 0x072E74 lea.l   $6f038(pc), a0             */ r->a[0] = 0x6F038u;
    /* 0x072E78 jsr     $7356c(pc)                 */ push_long(m, r, 0x072E7Cu);
    if (sub_07356C(m, r) < 0) return -1;
    /* 0x072E7C move.b  #$1, -$5ce4(a5)            */ wr8(m, r->a[5] - 0x5CE4u, 1u);
    /* 0x072E82 clr.l   $18(a4)                    */ wr32(m, r->a[4] + 0x18u, 0u);
    /* 0x072E86 move.l  #$80, $1c(a4)              */ wr32(m, r->a[4] + 0x1Cu, 0x80u);
    /* 0x072E8E clr.l   $20(a4)                    */ wr32(m, r->a[4] + 0x20u, 0u);
    /* 0x072E92 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x072E98 moveq   #$b, d3                    */ r->d[3] = 0xBu;
    /* 0x072E9A moveq   #$0, d4                    */ r->d[4] = 0u;
    /* 0x072E9C jsr     $3a3b8.l                   */ push_long(m, r, 0x072EA2u);
    if (sub_03A3B8(m, r) < 0) return -1;
    /* 0x072EA2 beq.b   $72eb4                     */ if (r->a[1] == 0) goto L072EB4;
    /* 0x072EA4 lea.l   $8(a4), a0                 */ r->a[0] = r->a[4] + 8u;
    /* 0x072EA8 move.l  a0, $60(a1)                */ wr32(m, r->a[1] + 0x60u, r->a[0]);
    /* 0x072EAC lea.l   $72f9e(pc), a0             */ r->a[0] = 0x72F9Eu;
    /* 0x072EB0 move.l  a0, $64(a1)                */ wr32(m, r->a[1] + 0x64u, r->a[0]);
L072EB4:
    /* 0x072EB4 subq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - 1u);
    /* 0x072EB8 bpl.w   $72f60                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) >= 0) goto L072F60;
L072F60:
    /* 0x072F60 subi.l  #$8, $1c(a4)               */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) - 8u);
    /* 0x072F68 bpl.b   $72f6e                     */ if ((int32_t)rd32(m, r->a[4] + 0x1Cu) >= 0) goto L072F6E;
    /* 0x072F6A clr.l   $1c(a4)                    */ wr32(m, r->a[4] + 0x1Cu, 0u);
L072F6E:
    /* 0x072F6E addi.l  #$4, $20(a4)               */ wr32(m, r->a[4] + 0x20u, rd32(m, r->a[4] + 0x20u) + 4u);
    /* 0x072F76 cmpi.l  #$180, $20(a4)             */
    /* 0x072F7E bls.b   $72f88                     */ if (rd32(m, r->a[4] + 0x20u) <= 0x180u) goto L072F88;
    /* 0x072F80 move.l  #$180, $20(a4)             */ wr32(m, r->a[4] + 0x20u, 0x180u);
L072F88:
    /* 0x072F88 movem.l $1c(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x1Cu);
    r->d[1] = rd32(m, r->a[4] + 0x1Cu + 4u);
    /* 0x072F8E add.l   d0, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[0]);
    /* 0x072F92 add.l   d1, $10(a4)                */ wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) + r->d[1]);
    /* 0x072F96 jsr     $73656(pc)                 */ push_long(m, r, 0x072F9Au);
    if (sub_073656(m, r) < 0) return -1;
    /* 0x072F9A bra.w   $729ce                     */ goto L0729CE;

dispatch:
    /* 0x06EF2E..0x06EF3E. Both phase 6 and the timed exit from phase
     * 9 can enter phase 5, whose first frame rejoins this update. */
    {
        uint32_t obj = r->a[4];
        uint16_t phase = rd16(m, obj + 0x64u);
        int intact = (int16_t)rd16(m, obj + 0xB6u) >= 0;
        /* 0x06EFF0 and 0x06EFFC..0x06F008 */
        if (!intact || (phase != 6u && phase != 10u &&
            !(phase == 9u && rd16(m, obj + 0x6Au) < 0x4B0u)))
            return Gl_06EF2E(m, r);
        wr32(m, obj + 4u, 0x06EF3Au);
        wr8(m, obj + 0x70u, 0u);
        r->d[0] = set_word(r->d[0], phase);
        /* 0x0705A4..0x0705C2 */
        wr32(m, obj + 4u, 0x0705CAu);
        wr16(m, obj + 0x66u, phase);
        wr16(m, obj + 0x64u, 5u);
        wr16(m, obj + 0x7Au, 0u);
        wr32(m, obj + 0x7Cu, 0x0706E8u);
        if (!rd8(m, r->a[5] - 0x34EFu)) goto L071D94; /* 0x0705CA, 0x0705CE */
        wr32(m, obj + 4u, 0x0705DAu);                 /* 0x0705D2 */
        push_long(m, r, 0x0705DEu);                   /* 0x0705DA */
        if (Gl_073542(m, r) < 0) return -1;
        /* 0x0705DE, 0x07067E, 0x070682. The initial script has a
         * positive duration and leaves the core HP unchanged. */
        goto L071E2A;
    }

}

