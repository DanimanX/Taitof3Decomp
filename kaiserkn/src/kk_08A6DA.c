/* ROM 0x08A6DA: task counting frames against 3-word threshold table at 0x08A710[A5+0x760D], incrementing A5+0x760E after each threshold, yielding 1 frame via 0x000A86, and exiting via 0x000CFE (0x000A92). */
#include "kk_auto.h"

/* DATA 0x08A710-0x08A757: 12 rows of three frame counts (words); row A5+0x760D is taken by the lea at 0x08A6E6 and read by the cmp.w (a0)
 * at 0x08A6FE, three words per run. */
int Kk_08A6DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d6w, d7w;

    switch (r->pc) {
    case 0x0008A6DAu:
        d0w = (uint16_t)rd8(m, a5 + 0x760Du);                      /* 0x08A6DA moveq #0,d0 ; 0x08A6DC move.b $760d(a5),d0 */
        r->d[0] = (uint32_t)d0w;
        d1w = d0w;                                                 /* 0x08A6E0 move.w d0,d1 */
        r->d[1] = set_word(r->d[1], d1w);
        d0w = (uint16_t)(d0w + d0w);                               /* 0x08A6E2 add.w d0,d0 */
        d0w = (uint16_t)(d0w + d1w);                               /* 0x08A6E4 add.w d1,d0 */
        r->d[0] = (uint32_t)d0w;
        /* 0x08A6E6 lea.l $8a710(pc, d0.w*2), a0 (ext 0x0228: scale=2, base=0x08A6E8+0x28=0x08A710) */
        r->a[0] = (uint32_t)((int32_t)0x0008A710u + (int32_t)(int16_t)d0w * 2);
        /* 0x08A6EA nop ; 0x08A6EC nop */
        r->d[7] = 2u;                                              /* 0x08A6EE moveq #$2, d7 */
        r->d[6] = 0u;                                              /* 0x08A6F0 moveq #$0, d6 */
        goto L_08A6F2;

    case 0x0008A6FAu:
        r->a[7] += 2u;                                             /* 0x08A6FA addq.l #$2, a7 */
        d6w = (uint16_t)((r->d[6] & 0xFFFFu) + 1u);                /* 0x08A6FC addq.w #$1, d6 */
        r->d[6] = set_word(r->d[6], d6w);
        if (d6w < rd16(m, r->a[0])) {                              /* 0x08A6FE..0x08A700 cmp.w (a0), d6 ; bcs.b $8a6f2 */
            goto L_08A6F2;
        }
        wr8(m, a5 + 0x760Eu, (uint8_t)(rd8(m, a5 + 0x760Eu) + 1u));/* 0x08A702 addq.b #$1, $760e(a5) */
        r->a[0] += 2u;                                             /* 0x08A706 addq.l #$2, a0 */
        d7w = (uint16_t)((r->d[7] & 0xFFFFu) - 1u);                /* 0x08A708 dbra d7, $8a6f2 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w != 0xFFFFu) {
            goto L_08A6F2;
        }
        /* 0x08A70C jsr $cfe.w -> 0x000CFE..0x000D08: deactivate slot, bra.w $a92 */
        push_long(m, r, 0x0008A710u);
        r->a[6] = rd32(m, 0x0040E162u);                            /* 0x000CFE movea.l $40e162.l, a6 */
        wr16(m, r->a[6] - 2u, 0u);                                 /* 0x000D04 clr.w -$2(a6) */
        r->pc = 0x00000A92u;                                       /* 0x000D08 bra.w $a92 */
        return 0;

    default:
        return -1;
    }

L_08A6F2:
    push_word(m, r, 0x0001u);                                      /* 0x08A6F2 move.w #$1, -(a7) */
    push_long(m, r, 0x0008A6FAu);                                  /* 0x08A6F6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
