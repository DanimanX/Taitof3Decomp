/* ROM 0x04F13E: initialize 5-part stage sprite object (A2), advance animation index via table 0x04F202, and draw 5 parts via Kk_003E3C. */
#include "kk_auto.h"

int Kk_04F13E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3 = rd32(m, a2 - 8u);
    uint32_t a0;
    uint16_t d0w, d1w, d2w, d3w, d5w, d6w, d7w;
    int rc;

    wr16(m, a2 - 4u, 0x0004u);                                     /* 0x04F13E move.w #$4,-$4(a2) */
    wr16(m, a2, rd16(m, a3 + 0x0Au));                              /* 0x04F144 move.w ([$fff8,a2],$a),(a2) */
    wr8(m, a2 + 2u, rd8(m, a3 + 0x0Du));                           /* 0x04F14C move.b ([$fff8,a2],$d),$2(a2) */
    wr8(m, a2 + 3u, 0u);                                           /* 0x04F156 sf.b $3(a2) */
    wr32(m, a2 - 0x0Cu, 0x0004F162u);                              /* 0x04F15A move.l #$4f162,-$c(a2) */

    if (rd8(m, a5 + 0x5EA2u) != 0u) {                              /* 0x04F162..0x04F166 tst.b $5ea2(a5) ; beq.b $4f19c */
        /* 0x04F168..0x04F16C tst.b $3(a2) ; bne.b $4f174: $3(a2) was cleared at 0x04F156 */
        wr8(m, a2 + 3u, 0xFFu);                                    /* 0x04F16E st.b $3(a2) */
    }

    if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                       /* 0x04F19C..0x04F1A2 btst.b #$0,$13a9(a5) ; bne.w $4f1b8 */
        d0w = (uint16_t)(rd16(m, a2) + 1u);                        /* 0x04F1A6..0x04F1A8 move.w (a2),d0 ; addq.w #$1,d0 */
        if (rd8(m, a2 + 2u) == 0u) {                               /* 0x04F1AA..0x04F1AE tst.b $2(a2) ; bne.b $4f1b2 */
            d0w = (uint16_t)(d0w + 1u);                            /* 0x04F1B0 addq.w #$1,d0 */
        }
        d0w &= 0x001Fu;                                            /* 0x04F1B2 andi.w #$1f,d0 */
        wr16(m, a2, d0w);                                          /* 0x04F1B6 move.w d0,(a2) */
    }

    d0w = (uint16_t)(rd16(m, a2) & 0x001Eu);                       /* 0x04F1B8..0x04F1BA move.w (a2),d0 ; andi.w #$1e,d0 */
    d1w = d0w;                                                     /* 0x04F1BE move.w d0,d1 */
    d0w = (uint16_t)(d0w + d0w + d1w);                             /* 0x04F1C0..0x04F1C2 add.w d0,d0 ; add.w d1,d0 */
    a0 = (uint32_t)(0x0004F202 + (int32_t)(int16_t)d0w);           /* 0x04F1C4 lea.l $4f202(pc,d0.w),a0 */

    a3 = rd32(m, a2 - 8u);                                         /* 0x04F1C8 movea.l -$8(a2),a3 */
    d2w = (uint16_t)(rd16(m, a3) - rd16(m, a5 - 0x7EC4u));         /* 0x04F1CC..0x04F1CE move.w (a3),d2 ; sub.w -$7ec4(a5),d2 */
    d3w = (uint16_t)(rd16(m, a3 + 2u) - rd16(m, a5 - 0x7ECCu));    /* 0x04F1D2..0x04F1D6 move.w $2(a3),d3 ; sub.w -$7ecc(a5),d3 */
    d0w = (uint16_t)(rd16(m, a3 + 4u) + rd16(m, a0));              /* 0x04F1DA..0x04F1DE move.w $4(a3),d0 ; add.w (a0)+,d0 */
    a0 += 2u;
    d5w = (uint16_t)((rd16(m, a0) & 0xFF00u) | rd8(m, a3 + 9u));   /* 0x04F1E0..0x04F1E2 move.w (a0)+,d5 ; move.b $9(a3),d5 */
    a0 += 2u;
    d6w = rd16(m, a0);                                             /* 0x04F1E6 move.w (a0)+,d6 */
    a0 += 2u;

    r->a[0] = a0;
    r->a[3] = a3;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = (uint32_t)rd16(m, a3 + 6u);                          /* 0x04F1E8..0x04F1EA moveq #$0,d4 ; move.w $6(a3),d4 */
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = 4u;                                                  /* 0x04F1EE moveq #$4,d7 */

    for (;;) {
        push_long(m, r, 0x0004F1F6u);                              /* 0x04F1F0 jsr $3e3c.l */
        rc = Kk_003E3C(m, r);
        if (rc < 0) {
            return rc;
        }
        d2w = (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[6]);   /* 0x04F1F6 add.w d6,d2 */
        d3w = (uint16_t)((uint16_t)r->d[3] + 0x0020u);             /* 0x04F1F8 addi.w #$20,d3 */
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                  /* 0x04F1FC dbra d7,$4f1f0 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                                 /* 0x04F200 rts */
    return 0;
}
