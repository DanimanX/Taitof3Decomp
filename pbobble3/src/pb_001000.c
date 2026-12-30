/* ROM 0x001000: complete 68020 exception stack frame from saved SR at A5-0x250C and fall into TRAP #1 handler 0x001006. */
#include "pb_auto.h"

/* ROM 0x001006: TRAP #1 handler; allocate task slot D0 (or scan 0..15 / 15..0), initialize task stack frame at 0x0014F2[slot], and record stack pointer in A5-0x29FC. */
static int sub_001006(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint32_t a1 = a5 - 0x29B8u;                     /* 0x00100E lea.l -$29b8(a5), a1 */
    uint32_t d6 = rd32(m, a1);                      /* 0x001012 move.l (a1), d6 */
    uint32_t d0 = rd32(m, save_sp + 0x1Cu);         /* 0x001014 move.l $1c(a7), d0 */
    int ok = 1;

    r->sr |= 0x0700u;                               /* 0x001006 ori.w #$700, sr */
    r->a[7] = save_sp;                              /* 0x00100A movem.l d6-d7/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[6]);
    wr32(m, save_sp + 4u, r->d[7]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    if (d0 == 0u) {                                 /* 0x001018 bne.b $102a */
        ok = 0;
        while ((uint16_t)d0 < 0x0010u) {            /* 0x00101A..0x001024 btst d0, d6 ; beq.b $103e ; addq.w #1, d0 ; cmpi.w #$10, d0 ; bcs.b $101a */
            if ((d6 & (1u << (d0 & 31u))) == 0u) {
                ok = 1;
                break;
            }
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u));
        }
    } else if ((uint16_t)d0 >= 0x0010u) {           /* 0x00102A..0x00102E cmpi.w #$10, d0 ; bcs.b $103e */
        uint16_t cnt = 0x000Fu;                     /* 0x001030 moveq #$f, d0 */
        ok = 0;
        for (;;) {                                  /* 0x001032..0x001036 btst d0, d6 ; beq.b $103e ; dbra d0, $1032 */
            if ((d6 & (1u << (cnt & 31u))) == 0u) {
                d0 = (uint32_t)cnt;
                ok = 1;
                break;
            }
            if (cnt == 0u) {
                break;
            }
            cnt--;
        }
    }

    if (ok) {
        uint16_t d7w = (uint16_t)d0;                /* 0x00103E move.w d0, d7 */
        uint32_t bit = 1u << (d7w & 31u);
        if ((d6 & bit) != 0u) {                     /* 0x001040..0x001042 bset d7, d6 ; beq.b $1048 */
            d0 = 0u;                                /* 0x001044 moveq #$0, d0 */
        } else {
            uint32_t a0 = a5 - 0x292Cu;             /* 0x00104A lea.l -$292c(a5), a0 */
            uint32_t tstack;

            d6 |= bit;
            wr32(m, a1, d6);                        /* 0x001048 move.l d6, (a1) */
            d7w = (uint16_t)(d7w + d7w);            /* 0x00104E add.w d7, d7 */
            if (d7w < 0x0020u) {                    /* 0x001050..0x001054 cmpi.w #$20, d7 ; bcc.b $105c */
                wr16(m, a0 + (uint32_t)(int32_t)(int16_t)d7w, 0xFFFFu); /* 0x001056 */
            }
            d7w = (uint16_t)(d7w + d7w);            /* 0x00105C add.w d7, d7 */
            d6 = (uint32_t)rd16(m, a5 - 0x29BAu) << 16; /* 0x00105E..0x001064 */
            wr32(m, a1 + 0x0Cu + (uint32_t)(int32_t)(int16_t)d7w, d6); /* 0x001066 */

            tstack = rd32(m, 0x000014F2u + (uint32_t)(int32_t)(int16_t)d7w); /* 0x00106A..0x00106E */
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x20u)); /* 0x001072 move.l $20(a7), -(a1) */
            tstack -= 4u; wr32(m, tstack, 0x00000FD8u);              /* 0x001076 move.l #$fd8, -(a1) */
            tstack -= 2u; wr16(m, tstack, 0u);                       /* 0x00107C clr.w -(a1) */
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x18u)); /* 0x00107E move.l $18(a7), -(a1) */
            tstack -= 2u; wr16(m, tstack, 0x2000u);                  /* 0x001082 move.w #$2000, -(a1) */
            tstack -= 20u;                                           /* 0x001086 movem.l a2-a6, -(a1) */
            wr32(m, tstack + 0u, r->a[2]);
            wr32(m, tstack + 4u, r->a[3]);
            wr32(m, tstack + 8u, r->a[4]);
            wr32(m, tstack + 12u, r->a[5]);
            wr32(m, tstack + 16u, r->a[6]);
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x0Cu)); /* 0x00108A move.l $c(a7), -(a1) */
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x08u)); /* 0x00108E move.l $8(a7), -(a1) */
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x04u)); /* 0x001092 move.l $4(a7), -(a1) */
            tstack -= 4u; wr32(m, tstack, rd32(m, save_sp + 0x00u)); /* 0x001096 move.l (a7), -(a1) */
            tstack -= 24u;                                           /* 0x001098 movem.l d0-d5, -(a1) */
            wr32(m, tstack + 0u, d0);
            wr32(m, tstack + 4u, r->d[1]);
            wr32(m, tstack + 8u, r->d[2]);
            wr32(m, tstack + 12u, r->d[3]);
            wr32(m, tstack + 16u, r->d[4]);
            wr32(m, tstack + 20u, r->d[5]);

            a0 = a5 - 0x29FCu;                      /* 0x00109C lea.l -$29fc(a5), a0 */
            wr32(m, a0 + (uint32_t)(int32_t)(int16_t)d7w, tstack); /* 0x0010A0 move.l a1, (a0, d7.w) */
        }
    } else {
        d0 = 0u;                                    /* 0x001026 / 0x00103A moveq #$0, d0 */
    }

    r->d[0] = d0;
    r->d[6] = rd32(m, save_sp + 0u);                /* 0x0010A4 movem.l (a7)+, d6-d7/a0-a1 */
    r->d[7] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->sr = rd16(m, sp);                            /* 0x0010A8 rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}

int Pb_001000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t saved_sr = rd16(m, r->a[5] - 0x250Cu);

    r->a[7] = sp - 2u;                              /* 0x001000 subq.l #$2, a7 */
    push_word(m, r, saved_sr);                      /* 0x001002 move.w -$250c(a5), -(a7) */

    return sub_001006(m, r);                        /* 0x001006 TRAP #1 handler */
}
