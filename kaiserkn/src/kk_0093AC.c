/* ROM 0x0093AC: poll and debounce service/test-mode input at A5+0x138B against A5+0x138A using repeat timer A5+0x27D8, returning D0.b (0xFF while repeating < 0x19 frames). */
#include "kk_auto.h"

int Kk_0093AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d0b = rd8(m, a5 + 0x138Bu);                            /* 0x0093AC move.b $138b(a5),d0 */
    uint16_t cnt;

    if ((d0b & 0x01u) == 0u || (d0b & 0x02u) == 0u) {              /* 0x0093B0..0x0093BA btst.b #$0/$1,d0 */
        d0b |= 0x0Cu;                                              /* 0x0093BC ori.b #$c,d0 */
    }

    if (d0b != rd8(m, a5 + 0x138Au) || d0b == 0xFFu) {             /* 0x0093C0..0x0093D0 cmp.b $138a(a5),d0 / cmpi.b #$ff,d0 */
        wr16(m, a5 + 0x27D8u, 0u);                                 /* 0x0093C6 clr.w $27d8(a5) */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        r->a[7] += 4u;                                             /* 0x0093CA rts */
        return 0;
    }

    cnt = (uint16_t)(rd16(m, a5 + 0x27D8u) + 1u);                  /* 0x0093D2 addq.w #$1,$27d8(a5) */
    wr16(m, a5 + 0x27D8u, cnt);
    if (cnt < 0x0019u) {                                           /* 0x0093D6..0x0093DC cmpi.w #$19,$27d8(a5) ; bcs.b $93e0 */
        d0b = 0xFFu;                                               /* 0x0093E0 st.b d0 */
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->a[7] += 4u;                                                 /* 0x0093DE/0x0093E2 rts */
    return 0;
}
