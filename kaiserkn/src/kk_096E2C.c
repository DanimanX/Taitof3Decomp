/* ROM 0x096E2C: queue 0x068D and 0x068E sound-channel commands to DPRAM A1+D1 via 0x096C5C (cancelling any pending timed 0x058F slot first) and arm the slot timer/cmd at A5+0x7C0E/7BFF. */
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

int Kk_096E2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a5 = r->a[5];
    uint16_t idx;
    uint32_t timer_addr, cmd_addr, a2, d0;
    int16_t d0w;

    idx = (uint16_t)((uint16_t)(rd8(m, a0) - 1u) << 3);            /* 0x096E2C..0x096E34 moveq #0,d0 ; move.b (a0),d0 ; subi.w #1,d0 ; asl.w #3,d0 */
    idx = (idx & 0xFF00u) | (uint8_t)((idx & 0xFFu) + rd8(m, a0 + 2u)); /* 0x096E36 add.b $2(a0),d0 */
    r->d[0] = (uint32_t)idx;

    timer_addr = a5 + 0x7C0Eu + (uint32_t)((int32_t)(int16_t)idx * 2); /* 0x096E3A pea.l $7c0e(a5,d0.w*2) */
    push_long(m, r, timer_addr);
    cmd_addr = a5 + 0x7BFFu + (uint32_t)(int32_t)(int16_t)idx;     /* 0x096E40 pea.l $7bff(a5,d0.w) */
    push_long(m, r, cmd_addr);

    if (rd16(m, timer_addr) != 0u) {                               /* 0x096E46..0x096E4C tst.w $7c0e(a5,d0.w*2) ; beq.b $96e6a */
        uint8_t cmd = rd8(m, cmd_addr);                            /* 0x096E4E move.b $7bff(a5,d0.w),d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | cmd;
        if (cmd != 0u) {                                           /* 0x096E54 beq.b $96e6a */
            a2 = a5 + 0x76A2u;                                     /* 0x096E56 lea.l $76a2(a5),a2 */
            wr16(m, a2 + 0u, 0x058Fu);                             /* 0x096E5A move.w #$58f,(a2)+ */
            wr8(m, a2 + 2u, rd8(m, a0));                           /* 0x096E5E move.b (a0),(a2)+ */
            wr8(m, a2 + 3u, rd8(m, a0 + 2u));                      /* 0x096E60 move.b $2(a0),(a2)+ */
            wr8(m, a2 + 4u, cmd);                                  /* 0x096E64 move.b d0,(a2)+ */
            r->a[2] = a2 + 5u;
            push_long(m, r, 0x00096E6Au);                          /* 0x096E66 bsr.w $96c5c */
            sKk_096C5C(m, r);
        }
    }

    a2 = a5 + 0x76A2u;                                             /* 0x096E6A lea.l $76a2(a5),a2 */
    wr16(m, a2 + 0u, 0x068Du);                                     /* 0x096E6E move.w #$68d,(a2)+ */
    wr8(m, a2 + 2u, rd8(m, a0));                                   /* 0x096E72 move.b (a0),(a2)+ */
    wr8(m, a2 + 3u, rd8(m, a0 + 2u));                              /* 0x096E74 move.b $2(a0),(a2)+ */
    wr8(m, a2 + 4u, rd8(m, a0 + 3u));                              /* 0x096E78 move.b $3(a0),(a2)+ */
    wr8(m, a2 + 5u, rd8(m, a0 + 4u));                              /* 0x096E7C move.b $4(a0),(a2)+ */
    r->a[2] = a2 + 6u;
    push_long(m, r, 0x00096E84u);                                  /* 0x096E80 bsr.w $96c5c */
    sKk_096C5C(m, r);

    a2 = a5 + 0x76A2u;                                             /* 0x096E84 lea.l $76a2(a5),a2 */
    wr16(m, a2 + 0u, 0x068Eu);                                     /* 0x096E88 move.w #$68e,(a2)+ */
    wr8(m, a2 + 2u, rd8(m, a0));                                   /* 0x096E8C move.b (a0),(a2)+ */
    wr8(m, a2 + 3u, rd8(m, a0 + 2u));                              /* 0x096E8E move.b $2(a0),(a2)+ */
    wr8(m, a2 + 4u, rd8(m, a0 + 5u));                              /* 0x096E92 move.b $5(a0),(a2)+ */
    wr8(m, a2 + 5u, rd8(m, a0 + 1u));                              /* 0x096E96 move.b $1(a0),(a2)+ */
    r->a[2] = a2 + 6u;
    push_long(m, r, 0x00096E9Eu);                                  /* 0x096E9A bsr.w $96c5c */
    sKk_096C5C(m, r);

    a2 = rd32(m, r->a[7]);                                         /* 0x096E9E movea.l (a7)+,a2 */
    r->a[7] += 4u;
    wr8(m, a2, rd8(m, a0 + 5u));                                   /* 0x096EA0 move.b $5(a0),(a2) */
    a2 = rd32(m, r->a[7]);                                         /* 0x096EA4 movea.l (a7)+,a2 */
    r->a[7] += 4u;

    d0w = (int16_t)(int8_t)rd8(m, a0 + 6u);                        /* 0x096EA6..0x096EAC moveq #0,d0 ; move.b $6(a0),d0 ; ext.w d0 */
    d0 = (uint16_t)d0w;
    if (d0w >= 0) {                                                /* 0x096EAE bmi.b $96eb8 */
        if (d0w == 0) {                                            /* 0x096EB0 bne.b $96eb4 */
            /* 0x096EB2 (not run in this copy, not counted here: validated in another file) */
            d0w = 1;
        }
        d0 = (uint32_t)((int32_t)d0w * 0x003C);                    /* 0x096EB4 muls.w #$3c,d0 */
    }
    wr16(m, a2, (uint16_t)d0);                                     /* 0x096EB8 move.w d0,(a2) */

    r->d[0] = d0;
    r->a[2] = a2;
    r->a[7] += 4u;                                                 /* 0x096EBA rts */
    return 0;
}
