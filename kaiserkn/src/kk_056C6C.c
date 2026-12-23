/* ROM 0x056C6C: if A5+0x6364 is non-zero, trigger sound command via 0x096ED4 and clear A5+0x6364. */
#include "kk_auto.h"

/* ROM 0x096C5C: copy length-prefixed command packet from A5+0x76A2 into DPRAM ring buffer (A1 + D1.w & 0x3FF). */
static int helper_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[5] + 0x76A2u;                               /* 0x096C5C lea.l $76a2(a5),a2 */
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w = (uint16_t)rd8(m, a2);                           /* 0x096C60..0x096C62 moveq #0,d0 ; move.b (a2)+,d0 */
    a2 += 1u;

    wr8(m, a1 + (int32_t)(int16_t)d1w, (uint8_t)d0w);              /* 0x096C64 move.b d0,(a1,d1.w) */
    d0w = (uint16_t)(d0w - 1u);                                    /* 0x096C68 subq.w #1,d0 */
    for (;;) {                                                     /* 0x096C6A bra.b $96c70 */
        d1w = (uint16_t)((d1w + 1u) & 0x03FFu);                    /* 0x096C70..0x096C72 addq.w #1,d1 ; andi.w #$3ff,d1 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x096C76 dbra d0,$96c6c */
        if (d0w == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (int32_t)(int16_t)d1w, rd8(m, a2));            /* 0x096C6C move.b (a2)+,(a1,d1.w) */
        a2 += 1u;
    }

    r->a[2] = a2;
    r->d[0] = 0x0000FFFFu;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x096C7A rts */
    return 0;
}

/* ROM 0x096F16: stop active sound channel from A5+0x7622[A0[0]&0x7F] and queue 0x0486/0x0382 DPRAM packets. */
static int helper_096F16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t idx = (uint16_t)(rd8(m, r->a[0]) & 0x7Fu);            /* 0x096F16..0x096F1A moveq #0,d0 ; move.b (a0),d0 ; andi.b #$7f,d0 */
    uint32_t slot = a5 + 0x7622u + idx;                            /* 0x096F1E lea.l $7622(a5),a2 */
    uint8_t ch = rd8(m, slot);                                     /* 0x096F22 move.b (a2,d0.w),d2 */

    r->d[0] = (uint32_t)idx;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | ch;
    r->a[2] = slot;
    if (ch != 0u) {                                                /* 0x096F26 beq.b $96f4c */
        uint32_t pkt = a5 + 0x76A2u;
        wr8(m, slot, 0u);                                          /* 0x096F28 clr.b (a2,d0.w) */
        wr16(m, pkt + 0u, 0x0486u);                                /* 0x096F2C..0x096F30 lea $76a2(a5),a2 ; move.w #$486,(a2)+ */
        wr8(m, pkt + 2u, ch);                                      /* 0x096F34 move.b d2,(a2)+ */
        wr8(m, pkt + 3u, 0u);                                      /* 0x096F36 move.b #0,(a2)+ */
        r->a[2] = pkt + 4u;
        push_long(m, r, 0x00096F3Eu);                              /* 0x096F3A bsr.w $96c5c */
        helper_096C5C(m, r);

        wr16(m, pkt + 0u, 0x0382u);                                /* 0x096F3E..0x096F42 lea $76a2(a5),a2 ; move.w #$382,(a2)+ */
        wr8(m, pkt + 2u, ch);                                      /* 0x096F46 move.b d2,(a2)+ */
        r->a[2] = pkt + 3u;
        push_long(m, r, 0x00096F4Cu);                              /* 0x096F48 bsr.w $96c5c */
        helper_096C5C(m, r);
    }

    r->a[7] += 4u;                                                 /* 0x096F4C rts */
    return 0;
}

/* ROM 0x096ED4: dispatch sound table command (SP+4) into DPRAM 0xC00000. */
static int helper_096ED4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint16_t arg0 = rd16(m, sp + 4u);                             /* 0x096ED8 move.w $20(a7),d0 (after 28-byte movem) */
    uint32_t a1 = 0x00C00000u;                                     /* 0x096EDC lea.l $c00000.l,a1 */
    uint16_t d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);         /* 0x096EE2..0x096EE6 move.w $480(a1),d1 ; lsr.w #1,d1 */
    uint32_t tbl = rd32(m, a5 + 0x761Cu);                          /* 0x096EE8 movea.l $761c(a5),a0 */
    uint32_t a0 = rd32(m, tbl + (uint32_t)((int32_t)(int16_t)arg0 * 4)); /* 0x096EEC movea.l (a0,d0.w*4),a0 */
    uint8_t type = rd8(m, a0);                                     /* 0x096EF0..0x096EF2 moveq #0,d0 ; move.b (a0)+,d0 */
    uint16_t disp = rd16(m, 0x00096F0Cu + (uint32_t)type * 2u);    /* 0x096EF4 move.w $96f0c(pc,d0.w*2),d0 */
    uint32_t target = (uint32_t)(0x00096F0C + (int32_t)(int16_t)disp);

    r->a[7] = sp - 28u;                                            /* 0x096ED4 movem.l d0-d2/a0-a3,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);
    wr32(m, r->a[7] + 24u, r->a[3]);

    r->a[0] = a0 + 1u;
    r->a[1] = a1;
    r->d[0] = (uint32_t)disp;
    r->d[1] = set_word(r->d[1], d1w);

    push_long(m, r, 0x00096F00u);                                  /* 0x096EFC jsr $96f0c(pc,d0.w) */
    if (target == 0x00096F16u) {
        helper_096F16(m, r);
    } else if (target == 0x00096F4Eu) {
        Kk_096F4E(m, r);
    } else if (target == 0x00096F8Au) {
        r->a[7] += 4u;                                             /* 0x096F8A rts */
    } else {
        return -1; /* not counted: impossible, the table holds only the handlers above */
    }

    d1w = (uint16_t)((uint16_t)r->d[1] << 1);                      /* 0x096F00 add.w d1,d1 */
    wr16(m, a1 + 0x0480u, d1w);                                    /* 0x096F02 move.w d1,$480(a1) */

    r->d[0] = rd32(m, sp - 28u + 0u);                              /* 0x096F06 movem.l (a7)+,d0-d2/a0-a3 */
    r->d[1] = rd32(m, sp - 28u + 4u);
    r->d[2] = rd32(m, sp - 28u + 8u);
    r->a[0] = rd32(m, sp - 28u + 12u);
    r->a[1] = rd32(m, sp - 28u + 16u);
    r->a[2] = rd32(m, sp - 28u + 20u);
    r->a[3] = rd32(m, sp - 28u + 24u);
    r->a[7] = sp + 4u;                                             /* 0x096F0A rts */
    return 0;
}

int Kk_056C6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cmd = rd16(m, a5 + 0x6364u);                          /* 0x056C6C tst.w $6364(a5) */

    if (cmd != 0u) {                                               /* 0x056C70 beq.b $56c84 */
        push_word(m, r, cmd);                                      /* 0x056C72 move.w $6364(a5),-(a7) */
        push_long(m, r, 0x00056C7Cu);                              /* 0x056C76 jsr $96ed4.l */
        if (helper_096ED4(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                                             /* 0x056C7C addq.l #2,a7 */
        wr16(m, a5 + 0x6364u, 0u);                                 /* 0x056C7E move.w #0,$6364(a5) */
    }

    r->a[7] += 4u;                                                 /* 0x056C84 rts */
    return 0;
}
