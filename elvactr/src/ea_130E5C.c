/* ROM 0x130E5C: per-frame music/sound sequencer step. It counts the A5+0x34E8
 * timer down; when it expires it reloads the (step, timer) pair of entry
 * A5+0x34EC from the two interleaved word columns at 0x130EFA/0x130EFC (entry
 * stride 4 bytes, a negative step = 0xFFFF ends the sequence), advances the
 * entry and fires sound 0x29 at the end of the sequence (entry 2). Then it
 * pushes two display-list records onto the A5+0x1D00 list: the first with the
 * per-step long from the 0x130F10 table (only while A5+0x1CF0 has slots), the
 * second a fixed 0x2292E record:
 *
 *   130E5C  subq.w #1,A5+0x34E8 ; bgt 0x130E9A
 *   130E64  d0 = w[A5+0x34EC]
 *   130E68  w[A5+0x34EA] = w[0x130EFA + d0.w*4]   (full-format PC-indexed)
 *   130E72  if negative: rts                       (sequence finished)
 *   130E76  w[A5+0x34E8] = w[0x130EFC + d0.w*4]
 *   130E80  w[A5+0x34EC] += 1 ; if == 2: jsr 0x2F3A with 0x29
 *   130E9A  d0 = w[A5+0x34EA] ; two 18-byte records onto the +0x1D00 list,
 *           the first carrying l[0x130F10 + d0.w*4]
 *   130EF8  rts
 */
#include "ea_auto.h"

/* ROM 0x003706: slope-corrected pitch byte from A5-0x7F2A, stored at
 * A5-0x7E18 (D0 is preserved; A5-0x7E1C picks the sign of the correction). */
static void s_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a5 - 0x7F2Au);
    int16_t v;

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {                    /* 0x003710 */
        v = (int16_t)(uint16_t)(d0 - 0x20u);              /* 0x003716 */
        if (v >= 0) {                                     /* 0x00371A bge */
            v = (int16_t)rd16(m, a5 - 0x7E1Au);
        } else {
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);
            v = (int16_t)(uint16_t)(p >> 8);              /* 0x00371C/0x003720 */
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au));
        }
    } else {
        v = (int16_t)(uint16_t)(d0 - 0x20u);              /* 0x003728 */
        if (v > 0) {                                      /* 0x00372C ble */
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);
            v = (int16_t)(uint16_t)(p >> 8);              /* 0x00372E/0x003732 */
            v = (int16_t)(uint16_t)(0u - (uint16_t)v);    /* 0x003734 neg.w */
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au));
        } else {
            v = (int16_t)rd16(m, a5 - 0x7E1Au);           /* 0x00373C */
        }
    }
    wr8(m, a5 - 0x7E18u, (uint8_t)((uint8_t)v & 0x7Fu));  /* 0x003740/0x003744 */
    r->a[7] += 4u;                                        /* 0x00374C rts */
}

/* ROM 0x002F8E: handler 0 (object command 0x1E), single or double note. */
static void h_2F8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint32_t d0 = (uint32_t)rd8(m, a0);                   /* 0x002F8E/0x002F90 */
    uint8_t note;
    uint8_t alt;

    if ((int8_t)d0 < 0)                                   /* 0x002F92 bmi.b $2fd0 */
        goto L2FD0;

    /* 0x002F94 lea.l -$7eac(a5),a2 ; 0x002F98 move.b (a0),(a2,d0.w) */
    wr8(m, a5 - 0x7EACu + d0, (uint8_t)rd8(m, a0));
    /* 0x002F9C..0x002FA6 record 0x381 with byte (a0) */
    wr16(m, a5 - 0x7E2Cu, 0x0381u);
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x002FAAu);
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0u);                            /* 0x002FAA */
    wr16(m, a5 - 0x7E1Au, 0u);                            /* 0x002FAE */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));                /* 0x002FB2 */
    push_long(m, r, 0x002FBCu);                           /* 0x002FB8 bsr.w $3706 */
    s_3706(m, r);

    /* 0x002FBC..0x002FCA record 0x486 with byte (a0) and the pitch */
    wr16(m, a5 - 0x7E2Cu, 0x0486u);
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x002FCEu);
    Ea_002E8C(m, r);
    r->a[7] += 4u;                                        /* 0x002FCE rts */
    return;

L2FD0:
    /* 0x002FD0 andi.b #$7f,d0 ; 0x002FD8 move.b (a0),(a2,d0.w) ;
     * 0x002FDC move.b d0,d2 */
    d0 = (uint32_t)((uint8_t)d0 & 0x7Fu);
    note = (uint8_t)rd8(m, a0);
    alt = (uint8_t)d0;
    wr8(m, a5 - 0x7EACu + d0, note);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | alt;

    /* 0x002FDE..0x002FE8 */
    wr16(m, a5 - 0x7E2Cu, 0x0381u);
    wr8(m, a5 - 0x7E2Au, note);
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x002FECu);
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0u);                            /* 0x002FEC */
    wr16(m, a5 - 0x7E1Au, 0u);                            /* 0x002FF0 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));                /* 0x002FF4 */
    push_long(m, r, 0x002FFEu);                           /* 0x002FFA bsr.w $3706 */
    s_3706(m, r);

    /* 0x002FFE..0x00300C: 0x486 with the note */
    wr16(m, a5 - 0x7E2Cu, 0x0486u);
    wr8(m, a5 - 0x7E2Au, note);
    wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x003010u);
    Ea_002E8C(m, r);

    /* 0x003010..0x00301E: 0x486 with the second note */
    wr16(m, a5 - 0x7E2Cu, 0x0486u);
    wr8(m, a5 - 0x7E2Au, alt);
    wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x003022u);
    Ea_002E8C(m, r);
    r->a[7] += 4u;                                        /* 0x003022 rts */
}

/* ROM 0x003024: handler 1, 0x381 + 0x486 pitch + 0x488 with +2(a0). */
static void h_3024(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint32_t d0 = (uint32_t)rd8(m, a0) & 0x7Fu;           /* 0x003024..0x003028 */

    wr8(m, a5 - 0x7EACu + d0, rd8(m, a0));                /* 0x00302C/0x003030 */
    wr16(m, a5 - 0x7E2Cu, 0x0381u);                       /* 0x003034..0x00303C */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x003042u);
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0u);                            /* 0x003042 */
    wr16(m, a5 - 0x7E1Au, 0u);                            /* 0x003046 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));                /* 0x00304A */
    push_long(m, r, 0x003054u);                           /* 0x003050 bsr.w $3706 */
    s_3706(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x0486u);                       /* 0x003054..0x003062 */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a5 - 0x7E18u));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x003066u);
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x0488u);                       /* 0x003066..0x003074 */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));
    r->a[2] = a5 - 0x7E28u;
    push_long(m, r, 0x003078u);
    Ea_002E8C(m, r);
    r->a[7] += 4u;                                        /* 0x003078 rts */
}

/* ROM 0x00307A: handler 2, live-track lookup plus 0x68D/0x68E and a
 * duration written through the two addresses pushed on the stack. */
static void h_307A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint32_t sp = r->a[7];
    uint32_t d0;
    uint32_t adr1, adr2;
    uint8_t b0;

    /* 0x00307A..0x003084: d0 = ((byte(a0) - 1) << 3) + byte $2(a0) */
    d0 = (uint32_t)rd8(m, a0);
    d0 = (d0 - 1u) & 0xFFFFu;
    d0 = (d0 << 3) & 0xFFFFu;
    d0 = (d0 + (uint32_t)rd8(m, a0 + 2u)) & 0xFFFFu;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    /* 0x003088 pea.l $9eae(a5,d0.w*2) ; 0x00308E pea.l $9e8f(a5,d0.w) */
    adr2 = a5 + 0x9EAEu + d0 * 2u;
    adr1 = a5 + 0x9E8Fu + d0;
    r->a[7] = sp - 8u;
    wr32(m, r->a[7], adr2);
    wr32(m, r->a[7] + 4u, adr1);

    /* 0x003094 tst.w ; 0x00309A beq.b $30b8 */
    if (rd16(m, adr2) == 0u || rd8(m, adr1) == 0u)        /* 0x00309C/0x0030A2 */
        goto L30B8;

    b0 = rd8(m, adr1);                                    /* 0x00309C move.b ... ,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)b0;
    wr16(m, a5 - 0x7E2Cu, 0x058Fu);                       /* 0x0030A4..0x0030B4 */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));
    wr8(m, a5 - 0x7E28u, b0);
    r->a[2] = a5 - 0x7E27u;
    push_long(m, r, 0x0030B8u);
    Ea_002E8C(m, r);

L30B8:
    wr16(m, a5 - 0x7E2Cu, 0x068Du);                       /* 0x0030B8..0x0030CA */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));
    wr8(m, a5 - 0x7E28u, rd8(m, a0 + 3u));
    wr8(m, a5 - 0x7E27u, rd8(m, a0 + 4u));
    r->a[2] = a5 - 0x7E26u;
    push_long(m, r, 0x0030D2u);
    Ea_002E8C(m, r);

    wr16(m, a5 - 0x7E1Cu, 0xFFFFu);                       /* 0x0030D2 move.w #$ffff */
    wr16(m, a5 - 0x7E1Au, 0u);                            /* 0x0030D8 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));                /* 0x0030DC */
    push_long(m, r, 0x0030E6u);                           /* 0x0030E2 bsr.w $3706 */
    s_3706(m, r);

    wr16(m, a5 - 0x7E2Cu, 0x068Eu);                       /* 0x0030E6..0x0030FC */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));
    wr8(m, a5 - 0x7E28u, rd8(m, a0 + 5u));
    wr8(m, a5 - 0x7E27u, rd8(m, a5 - 0x7E18u));
    r->a[2] = a5 - 0x7E26u;
    push_long(m, r, 0x003100u);
    Ea_002E8C(m, r);

    /* 0x003100 movea.l (a7)+,a2 ; 0x003102 move.b $5(a0),(a2) */
    r->a[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    wr8(m, r->a[2], rd8(m, a0 + 5u));

    /* 0x003106 movea.l (a7)+,a2 ; 0x003108..0x00310E d0 = ext.w(byte $6(a0)) */
    r->a[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)(int8_t)rd8(m, a0 + 6u);
    /* 0x003110 bmi.b $311a */
    if ((int16_t)r->d[0] >= 0) {
        /* 0x003112 bne.b $3116 ; 0x003114 moveq #$1,d0 */
        if ((int16_t)r->d[0] == 0)
            r->d[0] = 1u;
        /* 0x003116 muls.w #$3c,d0 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)((int16_t)r->d[0] * 0x3C);
    }
    /* 0x00311A move.w d0,(a2) */
    wr16(m, r->a[2], (uint16_t)r->d[0]);
    r->a[7] += 4u;                                        /* 0x00311C rts */
}

/* ROM 0x002F3A: sound-command dispatcher. Arg word at $1C(a7) indexes the
 * object table at l[A5-0x7EB4]; the object's first byte selects one of the
 * five handlers in the offset table at 0x2F84 (0x2F8E, 0x3024, 0x307A,
 * 0x311E, 0x3134), then the DPRAM counter at 0xC00480 is doubled back. */
static int s_2F3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1, d0;
    uint16_t off;

    /* 0x002F3A movem.l d0-d2/a0-a2,-(a7) */
    r->a[7] = sp - 24u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    /* 0x002F3E tst.b -$7eb0(a5) ; 0x002F42 bne.b $2f7e */
    if (rd8(m, a5 - 0x7EB0u) == 0u) {
        /* 0x002F44 move.w $1c(a7),d0 ; 0x002F48 bmi.b $2f7e */
        d0 = (uint32_t)rd16(m, r->a[7] + 0x1Cu);
        r->d[0] = d0;
        if ((int16_t)d0 >= 0) {
            /* 0x002F4A move.w $8334.l,d2 ; 0x002F50 cmp.w d2,d0 ; 0x002F52 bgt */
            r->d[2] = (uint32_t)rd16(m, 0x00008334u);
            if ((int16_t)d0 <= (int16_t)r->d[2]) {
                /* 0x002F54 lea.l $c00000.l,a1 ; 0x002F5A move.w $480(a1),d1 ;
                 * 0x002F5E lsr.w #$1,d1 */
                a1 = 0xC00000u;
                r->a[1] = a1;
                r->d[1] = (uint32_t)(rd16(m, a1 + 0x0480u) >> 1);
                r->a[0] = rd32(m, a5 - 0x7EB4u);       /* 0x002F60 */
                r->a[0] = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4));
                r->d[0] = 0u;                          /* 0x002F68 moveq #$0,d0 */
                r->d[0] = (uint32_t)rd8(m, r->a[0]);   /* 0x002F6A move.b (a0)+,d0 */
                r->a[0] += 1u;

                /* 0x002F6C move.w $2f84(pc,d0.w),d0 — brief PC-indexed EA,
                 * base 0x2F6E + 0x16 = 0x2F84, byte offset from the command */
                off = rd16(m, 0x002F84u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]);
                r->d[0] = (uint32_t)off;

                /* 0x002F74 jsr $2f84(pc,d0.w) — target 0x2F84 + offset */
                switch (off) {
                case 0x000Au:                          /* 0x002F8E */
                    push_long(m, r, 0x002F78u);
                    h_2F8E(m, r);
                    break;
                case 0x00A0u:                          /* 0x003024 */
                    push_long(m, r, 0x002F78u);
                    h_3024(m, r);
                    break;
                case 0x00F6u:                          /* 0x00307A */
                    push_long(m, r, 0x002F78u);
                    h_307A(m, r);
                    break;
                case 0x019Au:                          /* 0x00311E */
                    push_long(m, r, 0x002F78u);
                    Ea_00311E(m, r);
                    break;
                case 0x01B0u:                          /* 0x003134: bare rts */
                    break;
                default:
                    r->a[7] += 4u;                     /* 0x002F82 rts */
                    return -1;                         /* outside the table */
                }

                /* 0x002F78 add.w d1,d1 ; 0x002F7A move.w d1,$480(a1) */
                r->d[1] = (r->d[1] + r->d[1]) & 0xFFFFu;
                wr16(m, a1 + 0x0480u, (uint16_t)r->d[1]);
            }
        }
    }

    /* 0x002F7E movem.l (a7)+,d0-d2/a0-a2 ; 0x002F82 rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;
    return 0;
}

int Ea_130E5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t idx;

    /* 0x130E5C subq.w #$1,$34e8(a5) ; 0x130E60 bgt.w $130e9a */
    wr16(m, a5 + 0x34E8u, (uint16_t)(rd16(m, a5 + 0x34E8u) - 1u));
    if ((int16_t)rd16(m, a5 + 0x34E8u) > 0)
        goto L4E9A;

    /* 0x130E64 move.w $34ec(a5),d0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x34ECu));
    idx = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];

    /* 0x130E68 move.w (0x90,PC,D0.w*4),$34ea(a5) — full-format indexed EA,
     * base = extension word 0x130E6A + 0x90 = 0x130EFA */
    r->d[0] = set_word(r->d[0], rd16(m, 0x130EFAu + idx * 4u));
    wr16(m, a5 + 0x34EAu, (uint16_t)r->d[0]);
    /* 0x130E70 nop ; 0x130E72 bmi.w $130ef8 */
    if ((int16_t)r->d[0] < 0) {
        r->a[7] += 4u;                              /* 0x130EF8 rts */
        return 0;
    }

    /* 0x130E76 move.w (0x84,PC,D0.w*4),$34e8(a5) — base 0x130E78 + 0x84 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x130EFCu + idx * 4u));
    wr16(m, a5 + 0x34E8u, (uint16_t)r->d[0]);
    /* 0x130E7E nop */

    /* 0x130E80 addq.w #$1,$34ec(a5) ; 0x130E84 cmpi.w #$2,$34ec(a5) ;
     * 0x130E8A bne.w $130e9a */
    wr16(m, a5 + 0x34ECu, (uint16_t)(rd16(m, a5 + 0x34ECu) + 1u));
    if (rd16(m, a5 + 0x34ECu) == 2u) {
        /* 0x130E8E move.w #$29,-(a7) ; 0x130E92 jsr $2f3a.l ; 0x130E98 addq */
        push_word(m, r, 0x0029u);
        push_long(m, r, 0x00130E98u);
        s_2F3A(m, r);
        r->a[7] += 2u;
    }

L4E9A:
    /* 0x130E9A move.w $34ea(a5),d0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x34EAu));

    /* 0x130E9E tst.w $1cf0(a5) ; 0x130EA2 beq.b $130ecc */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {
        /* 0x130EA4 movea.l $1d00(a5),a0 ; 7 word pushes + the table long */
        r->a[0] = rd32(m, a5 + 0x1D00u);
        r->a[0] -= 2u; wr16(m, r->a[0], 0u);
        r->a[0] -= 2u; wr16(m, r->a[0], 0u);
        r->a[0] -= 2u; wr16(m, r->a[0], 0x0102u);
        r->a[0] -= 2u; wr16(m, r->a[0], 0x0040u);
        r->a[0] -= 2u; wr16(m, r->a[0], 0x0078u);
        r->a[0] -= 2u; wr16(m, r->a[0], 0u);
        r->a[0] -= 2u; wr16(m, r->a[0], 0u);
        /* 0x130EBC move.l (0x52,PC,D0.w*4),-(a0) — base 0x130EBE + 0x52 */
        r->a[0] -= 4u;
        wr32(m, r->a[0],
             rd32(m, 0x130F10u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u));
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u)); /* 0x130EC4 */
        wr32(m, a5 + 0x1D00u, r->a[0]);                                /* 0x130EC8 */
    }

    /* 0x130ECC tst.w $1cf0(a5) ; 0x130ED0 beq.b $130ef8 */
    if (rd16(m, a5 + 0x1CF0u) == 0u) {
        r->a[7] += 4u;                              /* 0x130EF8 rts */
        return 0;
    }

    /* 0x130ED2 movea.l $1d00(a5),a0 — the fixed 0x2292E record */
    r->a[0] = rd32(m, a5 + 0x1D00u);
    r->a[0] -= 2u; wr16(m, r->a[0], 0u);
    r->a[0] -= 2u; wr16(m, r->a[0], 0u);
    r->a[0] -= 2u; wr16(m, r->a[0], 0x0102u);
    r->a[0] -= 2u; wr16(m, r->a[0], 0x0020u);
    r->a[0] -= 2u; wr16(m, r->a[0], 0x0088u);
    r->a[0] -= 2u; wr16(m, r->a[0], 0u);
    r->a[0] -= 2u; wr16(m, r->a[0], 0u);
    r->a[0] -= 4u; wr32(m, r->a[0], 0x0002292Eu);
    wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));     /* 0x130EF0 */
    wr32(m, a5 + 0x1D00u, r->a[0]);                                    /* 0x130EF4 */
    r->a[7] += 4u;                                  /* 0x130EF8 rts */
    return 0;
}
