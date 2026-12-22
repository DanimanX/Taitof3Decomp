/* ROM 0x04F162: animate and draw a 5-segment vertical column sprite effect */
#include "kk_auto.h"

int Kk_04F162(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a0, a3;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint32_t d6 = r->d[6];
    uint16_t w, cnt;

    if (rd8(m, a5 + 0x5EA2u) != 0u) {                   /* 0x04F162 tst.b $5ea2(a5); beq.b 0x4f19c */
        if (rd8(m, a2 + 3u) == 0u) {                    /* 0x04F168 tst.b 3(a2); bne.b 0x4f174 */
            wr8(m, a2 + 3u, 0xFFu);                     /* 0x04F16E st.b 3(a2) ; 0x04F172 bra.b $4f19c */
        } else {
            uint8_t c = (uint8_t)(rd8(m, a2 + 2u) + 1u); /* 0x04F174 addq.b #1,2(a2) */
            wr8(m, a2 + 2u, c);
            if (c >= 2u) {                              /* 0x04F178 cmpi.b #2,2(a2); bcs.b 0x4f19c ; 0x04F17E bcs.b $4f19c */
                uint32_t ptr = rd32(m, a2 - 8u);        /* 0x04F180 tst.b ([$fff8,a2],$d) */
                if (rd8(m, ptr + 0x0Du) == 0u) {        /* 0x04F188 bne.b 0x4f192 */
                    wr8(m, a2 + 2u, 1u);                /* 0x04F18A move.b #1,2(a2) ; 0x04F190 bra.b $4f19c */
                } else {
                    wr32(m, a2 - 0x0Cu, 0x00047AE0u);   /* 0x04F192 move.l #$47ae0,-$c(a2) */
                    r->a[7] += 4u;                      /* 0x04F19A rts */
                    return 0;
                }
            }
        }
    }

    if ((rd8(m, a5 + 0x13A9u) & 0x01u) == 0u) {         /* 0x04F19C btst #0,$13a9(a5); bne.w 0x4f1b8 */
        w = (uint16_t)(rd16(m, a2) + 1u);               /* 0x04F1A6..0x04F1A8 */
        if (rd8(m, a2 + 2u) == 0u) {                    /* 0x04F1AA tst.b 2(a2); bne.b 0x4f1b2 */
            w = (uint16_t)(w + 1u);                     /* 0x04F1B0 addq.w #1,d0 */
        }
        w &= 0x001Fu;                                   /* 0x04F1B2 andi.w #$1f,d0 */
        d0 = (d0 & 0xFFFF0000u) | w;
        wr16(m, a2, w);                                 /* 0x04F1B6 move.w d0,(a2) */
    }

    w = (uint16_t)(rd16(m, a2) & 0x001Eu);              /* 0x04F1B8..0x04F1BA */
    d1 = (d1 & 0xFFFF0000u) | w;                        /* 0x04F1BE move.w d0,d1 */
    w = (uint16_t)((w + w) + w);                        /* 0x04F1C0..0x04F1C2 add.w d0,d0; add.w d1,d0 */
    a0 = (uint32_t)(0x04F202 + (int16_t)w);             /* 0x04F1C4 lea $4f202(pc,d0.w),a0 */
    a3 = rd32(m, a2 - 8u);                              /* 0x04F1C8 movea.l -$8(a2),a3 */

    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(rd16(m, a3) - rd16(m, a5 - 0x7EC4u)); /* 0x04F1CC..0x04F1CE */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)(rd16(m, a3 + 2u) - rd16(m, a5 - 0x7ECCu)); /* 0x04F1D2..0x04F1D6 */
    w = (uint16_t)(rd16(m, a3 + 4u) + rd16(m, a0));     /* 0x04F1DA..0x04F1DE */
    a0 += 2u;
    d0 = (d0 & 0xFFFF0000u) | w;
    w = rd16(m, a0);                                    /* 0x04F1E0 move.w (a0)+,d5 */
    a0 += 2u;
    w = (uint16_t)((w & 0xFF00u) | rd8(m, a3 + 9u));    /* 0x04F1E2 move.b $9(a3),d5 */
    d5 = (d5 & 0xFFFF0000u) | w;
    d6 = (d6 & 0xFFFF0000u) | rd16(m, a0);              /* 0x04F1E6 move.w (a0)+,d6 */
    a0 += 2u;
    d4 = (uint32_t)rd16(m, a3 + 6u);                    /* 0x04F1E8..0x04F1EA moveq #0,d4; move.w 6(a3),d4 */

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->d[3] = d3; r->d[4] = d4; r->d[5] = d5;
    r->d[6] = d6; r->a[0] = a0; r->a[3] = a3;

    cnt = 4u;                                           /* 0x04F1EE moveq #4,d7 */
    for (;;) {
        r->d[7] = (uint32_t)cnt;
        push_long(m, r, 0x04F1F6u);                     /* 0x04F1F0 jsr $3e3c.l */
        if (Kk_003E3C(m, r) != 0) return -1;
        w = (uint16_t)((r->d[2] & 0xFFFFu) + (r->d[6] & 0xFFFFu)); /* 0x04F1F6 add.w d6,d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | w;
        w = (uint16_t)((r->d[3] & 0xFFFFu) + 0x0020u);  /* 0x04F1F8 addi.w #$20,d3 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | w;
        if (cnt == 0u) break;                           /* 0x04F1FC dbra d7,0x4f1f0 */
        cnt--;
    }
    r->d[7] = 0x0000FFFFu;
    r->a[7] += 4u;                                      /* 0x04F200 rts */
    return 0;
}
