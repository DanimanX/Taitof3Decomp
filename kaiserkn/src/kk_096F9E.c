/* ROM 0x096F9E: flush pending sound-command queues into DPRAM ring buffer at 0xC00000 */
#include "kk_auto.h"

/* ROM 0x096C5C: append length-prefixed packet at a5+0x76A2 to DPRAM ring (a1,d1) */
static void helper_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[5] + 0x76A2u;                    /* 0x096C5C lea $76a2(a5),a2 */
    uint32_t d1 = r->d[1];
    uint32_t d0 = (uint32_t)rd8(m, a2++);               /* 0x096C60..0x096C62 moveq #0,d0; move.b (a2)+,d0 */
    uint16_t w;

    wr8(m, a1 + (uint32_t)(int16_t)(d1 & 0xFFFFu), (uint8_t)(d0 & 0xFFu)); /* 0x096C64 move.b d0,(a1,d1.w) */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - 1u); /* 0x096C68 subq.w #1,d0 */

    for (;;) {                                          /* 0x096C6A bra.b 0x96c70 */
        w = (uint16_t)(((d1 & 0xFFFFu) + 1u) & 0x03FFu); /* 0x096C70..0x096C72 addq.w #1,d1; andi.w #$3ff,d1 */
        d1 = (d1 & 0xFFFF0000u) | w;
        w = (uint16_t)(d0 & 0xFFFFu);
        if (w == 0u) {                                  /* 0x096C76 dbra d0,0x96c6c */
            d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;
            break;
        }
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(w - 1u);
        wr8(m, a1 + (uint32_t)(int16_t)(d1 & 0xFFFFu), rd8(m, a2++)); /* 0x096C6C move.b (a2)+,(a1,d1.w) */
    }
    r->a[2] = a2;
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                      /* 0x096C7A rts */
}

int Kk_096F9E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a1, a2, a3;
    uint32_t d0, d1, d2, d3, d4;
    uint16_t w;
    int i;

    r->a[7] = save_sp - 36u;                            /* 0x096F9E movem.l d0-d4/a0-a3,-(a7) */
    for (i = 0; i < 5; i++)
        wr32(m, r->a[7] + (uint32_t)(i * 4), r->d[i]);
    for (i = 0; i < 4; i++)
        wr32(m, r->a[7] + 20u + (uint32_t)(i * 4), r->a[i]);

    a1 = 0x00C00000u;                                   /* 0x096FA2 lea $c00000.l,a1 */
    r->a[1] = a1;
    d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, a1 + 0x0480u) >> 1); /* 0x096FA8..0x096FAC */
    d3 = 0u;                                            /* 0x096FAE moveq #0,d3 */
    d0 = 0u;                                            /* 0x096FB0 moveq #0,d0 */
    d2 = 0x0000007Fu;                                   /* 0x096FB2 moveq #$7f,d2 */
    d4 = r->d[4];

    for (;;) {
        a2 = a5 + 0x7622u;                              /* 0x096FB4 lea $7622(a5),a2 */
        {
            uint32_t idx = (uint32_t)(int16_t)(d3 & 0xFFFFu);
            uint8_t b = rd8(m, a2 + idx);               /* 0x096FB8 move.b (a2,d3.w),d4 */
            d4 = (d4 & 0xFFFFFF00u) | b;
            if (b != 0u) {                              /* 0x096FBC beq.b 0x96fe2 */
                wr8(m, a2 + idx, 0u);                   /* 0x096FBE clr.b (a2,d3.w) */
                a2 = a5 + 0x76A2u;                      /* 0x096FC2 lea $76a2(a5),a2 */
                wr16(m, a2, 0x0486u); a2 += 2u;         /* 0x096FC6 move.w #$486,(a2)+ */
                wr8(m, a2, b); a2 += 1u;                /* 0x096FCA move.b d4,(a2)+ */
                wr8(m, a2, 0u); a2 += 1u;               /* 0x096FCC move.b #0,(a2)+ */
                r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3; r->d[4] = d4;
                r->a[1] = a1; r->a[2] = a2;
                push_long(m, r, 0x096FD4u);             /* 0x096FD0 bsr.w 0x96c5c */
                helper_096C5C(m, r);
                d0 = r->d[0]; d1 = r->d[1];

                a2 = a5 + 0x76A2u;                      /* 0x096FD4 lea $76a2(a5),a2 */
                wr16(m, a2, 0x0382u); a2 += 2u;         /* 0x096FD8 move.w #$382,(a2)+ */
                wr8(m, a2, b); a2 += 1u;                /* 0x096FDC move.b d4,(a2)+ */
                r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3; r->d[4] = d4;
                r->a[1] = a1; r->a[2] = a2;
                push_long(m, r, 0x096FE2u);             /* 0x096FDE bsr.w 0x96c5c */
                helper_096C5C(m, r);
                d0 = r->d[0]; d1 = r->d[1];
            }
        }
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((d3 & 0xFFFFu) + 1u); /* 0x096FE2 addq.w #1,d3 */
        w = (uint16_t)(d2 & 0xFFFFu);
        if (w == 0u) {                                  /* 0x096FE4 dbra d2,0x96fb4 */
            d2 = (d2 & 0xFFFF0000u) | 0xFFFFu;
            break;
        }
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(w - 1u);
    }

    d2 = (d2 & 0xFFFF0000u) | 1u;                       /* 0x096FE8 move.w #1,d2 */
    d4 = (d4 & 0xFFFF0000u) | 2u;                       /* 0x096FEC move.w #2,d4 */
    goto L_097032;                                      /* 0x096FF0 bra.b 0x97032 */

L_096FF2:
    d3 = 1u;                                            /* 0x096FF2 moveq #1,d3 */
    for (;;) {
        uint16_t idxw = (uint16_t)(((d2 & 0xFFFFu) - 1u) << 3); /* 0x096FF4..0x096FFA */
        idxw = (uint16_t)((idxw & 0xFF00u) | ((idxw + (d3 & 0xFFu)) & 0xFFu)); /* 0x096FFC add.b d3,d0 */
        d0 = (d0 & 0xFFFF0000u) | idxw;
        a3 = a5 + 0x7C0Eu + (uint32_t)((int32_t)(int16_t)idxw * 2); /* 0x096FFE lea $7c0e(a5,d0.w*2),a3 */
        if (rd16(m, a3) != 0u) {                        /* 0x097004 tst.w (a3); beq.b 0x97028 ; 0x097006 beq.b $97028 */
            a2 = a5 + 0x7BFFu + (uint32_t)(int32_t)(int16_t)idxw; /* 0x097008 lea $7bff(a5,d0.w),a2 */
            {
                uint8_t b = rd8(m, a2);                 /* 0x09700E move.b (a2),d0 */
                d0 = (d0 & 0xFFFFFF00u) | b;
                if (b != 0u) {                          /* 0x097010 beq.b 0x97028 */
                    wr16(m, a3, 0u);                    /* 0x097012 clr.w (a3) */
                    wr8(m, a2, 0u);                     /* 0x097014 clr.b (a2) */
                    a2 = a5 + 0x76A2u;                  /* 0x097016 lea $76a2(a5),a2 */
                    wr16(m, a2, 0x058Fu); a2 += 2u;     /* 0x09701A move.w #$58f,(a2)+ */
                    wr8(m, a2, (uint8_t)(d2 & 0xFFu)); a2 += 1u; /* 0x09701E move.b d2,(a2)+ */
                    wr8(m, a2, (uint8_t)(d3 & 0xFFu)); a2 += 1u; /* 0x097020 move.b d3,(a2)+ */
                    wr8(m, a2, b); a2 += 1u;            /* 0x097022 move.b d0,(a2)+ */
                    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3; r->d[4] = d4;
                    r->a[1] = a1; r->a[2] = a2; r->a[3] = a3;
                    push_long(m, r, 0x097028u);         /* 0x097024 bsr.w 0x96c5c */
                    helper_096C5C(m, r);
                    d0 = r->d[0]; d1 = r->d[1];
                }
            }
        }
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((d3 & 0xFFFFu) + 1u); /* 0x097028 addq.w #1,d3 */
        if ((uint16_t)(d3 & 0xFFFFu) > 8u)              /* 0x09702A cmpi.w #8,d3; bls.b 0x96ff4 ; 0x09702E bls.b $96ff4 */
            break;
    }
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) + 1u); /* 0x097030 addq.w #1,d2 */

L_097032:
    w = (uint16_t)(d4 & 0xFFFFu);
    if (w != 0u) {                                      /* 0x097032 dbra d4,0x96ff2 */
        d4 = (d4 & 0xFFFF0000u) | (uint16_t)(w - 1u);
        goto L_096FF2;
    }

    w = (uint16_t)((d1 & 0xFFFFu) << 1);                /* 0x097036 add.w d1,d1 */
    wr16(m, a1 + 0x0480u, w);                           /* 0x097038 move.w d1,$480(a1) */

    r->a[7] = save_sp - 36u;                            /* 0x09703C movem.l (a7)+,d0-d4/a0-a3 */
    for (i = 0; i < 5; i++)
        r->d[i] = rd32(m, r->a[7] + (uint32_t)(i * 4));
    for (i = 0; i < 4; i++)
        r->a[i] = rd32(m, r->a[7] + 20u + (uint32_t)(i * 4));
    r->a[7] = save_sp + 4u;                             /* 0x097040 rts */
    return 0;
}
