/* ROM 0x048A9C: decrement active scroll lock slot at A5+0x6178 if camera X/Y reached target. */
#include "kk_auto.h"

int Kk_048A9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)(r->d[0] & 0xFFFFu);

    if ((int16_t)d0w < 0) {                                        /* 0x048A9C..0x048A9E tst.w d0 ; bpl.b $48aba */
        if ((rd8(m, a2 + 1u) & 0x01u) == 0u) {                     /* 0x048AA0..0x048AA6 btst #0,$1(a2) ; beq */
            r->d[0] = 0u;                                          /* 0x048AE8 moveq #$0,d0 */
            r->a[7] += 4u;                                         /* 0x048AEA rts */
            return 0;
        }
        d0w = (uint16_t)(rd16(m, a5 + 0x6156u) - rd16(m, a5 + 0x615Eu)); /* 0x048AA8..0x048AAC */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                           /* 0x048AB0 bne.b $48ae8 */
            r->d[0] = 0u;
            r->a[7] += 4u;
            return 0;
        }
        d0w = rd16(m, a5 + 0x618Au);                               /* 0x048AB2 move.w $618a(a5),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {                                           /* 0x048AB6 beq.b $48ae8 */
            r->d[0] = 0u;
            r->a[7] += 4u;
            return 0;
        }
        goto L_048AD6;                                             /* 0x048AB8 bra.b $48ad6 */
    } else {
        if ((rd8(m, a2 + 1u) & 0x02u) == 0u) {                     /* 0x048ABA..0x048AC0 btst #1,$1(a2) ; beq */
            r->d[0] = 0u;
            r->a[7] += 4u;
            return 0;
        }
        d0w = (uint16_t)(rd16(m, a5 + 0x6158u) - rd16(m, a5 + 0x615Eu)); /* 0x048AC2..0x048AC6 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                           /* 0x048ACA bne.b $48ae8 */
            r->d[0] = 0u;
            r->a[7] += 4u;
            return 0;
        }
        d0w = rd16(m, a5 + 0x618Cu);                               /* 0x048ACC move.w $618c(a5),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == rd16(m, a5 + 0x6188u)) {                        /* 0x048AD0..0x048AD4 cmp.w $6188(a5),d0 ; beq */
            r->d[0] = 0u;
            r->a[7] += 4u;
            return 0;
        }
    }

L_048AD6:
    r->a[0] = rd32(m, a5 + 0x6178u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x048AD6 movea.l $6178(a5,d0.w*4),a0 */
    wr8(m, r->a[0] + 1u, (uint8_t)(rd8(m, r->a[0] + 1u) - 1u));    /* 0x048ADC subq.b #$1,$1(a0) */
    wr8(m, r->a[0], 0xFFu);                                        /* 0x048AE0 st.b (a0) */
    r->d[0] = 0xFFFF0000u;                                         /* 0x048AE2..0x048AE4 moveq #$ff,d0 ; addq.w #1,d0 */
    r->a[7] += 4u;                                                 /* 0x048AE6 rts */
    return 0;
}
