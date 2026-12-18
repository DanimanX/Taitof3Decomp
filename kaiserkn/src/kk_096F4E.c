/* ROM 0x096F4E: look up sound-effect slot from (A0[0], A0[2]), clear active trigger in A5+0x7C0E/7BFF, and queue 5-byte command 0x058F to sound DPRAM A1+D1 via 0x096C5C. */
#include "kk_auto.h"

/* ROM 0x096C5C: copy length-prefixed command packet from A5+0x76A2 into DPRAM ring buffer (A1 + D1.w & 0x3FF). */
static int sKk_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[5] + 0x76A2u;                               /* 0x096C5C lea.l $76a2(a5),a2 */
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w = (uint16_t)rd8(m, a2);                           /* 0x096C60..0x096C62 moveq #$0,d0 ; move.b (a2)+,d0 */
    a2 += 1u;

    wr8(m, a1 + (int32_t)(int16_t)d1w, (uint8_t)d0w);              /* 0x096C64 move.b d0,(a1,d1.w) */
    d0w = (uint16_t)(d0w - 1u);                                    /* 0x096C68 subq.w #$1,d0 */
    for (;;) {                                                     /* 0x096C6A bra.b $96c70 */
        d1w = (uint16_t)((d1w + 1u) & 0x03FFu);                    /* 0x096C70..0x096C72 addq.w #$1,d1 ; andi.w #$3ff,d1 */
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

int Kk_096F4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a5 = r->a[5];
    uint16_t idx;
    uint32_t a2, a3;
    uint8_t val;

    idx = (uint16_t)((uint16_t)(rd8(m, a0) - 1u) << 3);            /* 0x096F4E..0x096F56 moveq #0,d0 ; move.b (a0),d0 ; subi.w #1,d0 ; asl.w #3,d0 */
    idx = (idx & 0xFF00u) | (uint8_t)((idx & 0xFFu) + rd8(m, a0 + 2u)); /* 0x096F58 add.b $2(a0),d0 */
    r->d[0] = (uint32_t)idx;

    a3 = a5 + 0x7C0Eu + (uint32_t)((int32_t)(int16_t)idx * 2);     /* 0x096F5C lea.l $7c0e(a5,d0.w*2),a3 */
    r->a[3] = a3;
    if (rd16(m, a3) == 0u) {                                       /* 0x096F62..0x096F64 tst.w (a3) ; beq.b $96f88 */
        /* 0x096F88 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                             /* 0x096F88 rts */
        return 0;
    }

    a2 = a5 + 0x7BFFu + (uint32_t)(int32_t)(int16_t)idx;           /* 0x096F66 lea.l $7bff(a5,d0.w),a2 */
    r->a[2] = a2;
    val = rd8(m, a2);                                              /* 0x096F6C move.b (a2),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | val;
    if (val == 0u) {                                               /* 0x096F6E beq.b $96f88 */
        r->a[7] += 4u;                                             /* 0x096F88 rts */
        return 0;
    }

    wr16(m, a3, 0u);                                               /* 0x096F70 clr.w (a3) */
    wr8(m, a2, 0u);                                                /* 0x096F72 clr.b (a2) */
    a2 = a5 + 0x76A2u;                                             /* 0x096F74 lea.l $76a2(a5),a2 */
    wr16(m, a2 + 0u, 0x058Fu);                                     /* 0x096F78 move.w #$58f,(a2)+ */
    wr8(m, a2 + 2u, rd8(m, a0));                                   /* 0x096F7C move.b (a0),(a2)+ */
    wr8(m, a2 + 3u, rd8(m, a0 + 2u));                              /* 0x096F7E move.b $2(a0),(a2)+ */
    wr8(m, a2 + 4u, val);                                          /* 0x096F82 move.b d0,(a2)+ */
    r->a[2] = a2 + 5u;
    push_long(m, r, 0x00096F88u);                                  /* 0x096F84 bsr.w $96c5c */
    sKk_096C5C(m, r);
    r->a[7] += 4u;                                                 /* 0x096F88 rts */
    return 0;
}
