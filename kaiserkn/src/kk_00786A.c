/* ROM 0x00786A: check input history buffer at a2+0x70 for dash/special motion sequence toward target (a2+0x6C). */
#include "kk_auto.h"

int Kk_00786A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = rd32(m, a2 + 0x6Cu);                             /* 0x00786A movea.l $6c(a2),a0 */
    uint32_t d4 = rd32(m, a0 + 4u);                                /* 0x00786E move.l $4(a0),d4 */
    uint32_t d1;
    uint32_t d2;
    uint32_t d3 = r->d[3];
    uint16_t d0_w = (uint16_t)r->d[0];

    if ((int32_t)d4 > (int32_t)rd32(m, a2 + 4u)) {                 /* 0x00787E (no capture reaches it yet, not counted) */
        d1 = 3u;
        d2 = 2u;
    } else {
        d1 = 2u;                                                   /* 0x007878 moveq #$2,d1 */
        d2 = 3u;                                                   /* 0x00787A moveq #$3,d2 */
    }

    if ((rd8(m, a2 + 2u) & 0x80u) != 0u) {                         /* 0x007888 (no capture reaches it yet, not counted) */
        r->d[0] = 0xFFFFFFFFu;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[4] = d4;
        r->a[0] = a0;
        r->a[7] += 4u;
        return 0;
    }

    d4 = (d4 & 0xFFFF0000u) | 0x0007u;                             /* 0x00788A move.w #$7,d4 */
    a0 = rd32(m, a2 + 0x70u);                                      /* 0x00788E movea.l $70(a2),a0 */

    for (;;) {
        uint8_t inv = (uint8_t)~rd8(m, a0);                        /* 0x007892..0x007894 move.b (a0),d3 ; not.b d3 */
        d3 = (d3 & 0xFFFFFF00u) | inv;
        if ((d3 & (1u << d2)) != 0u)                               /* 0x007896 btst.l d2,d3 ; 0x007898 bne.b $78a2 */
            break;
        a0 += 1u;                                                  /* 0x00789A addq.w #$1,a0 */
        d4 = (d4 & 0xFFFF0000u) | (uint16_t)(d4 - 1u);             /* 0x00789C dbra d4,$7892 */
        if ((uint16_t)d4 == 0xFFFFu) {
            r->d[0] = 0xFFFFFFFFu;                                 /* 0x0078BC moveq #$ff,d0 */
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = d4;
            r->a[0] = a0;
            r->a[7] += 4u;                                         /* 0x0078BE rts */
            return 0;
        }
    }

    a0 += 0x0Au;                                                   /* 0x0078A2 adda.w #$a,a0 */
    d0_w = (uint16_t)(d0_w - 0x0Au);                               /* 0x0078A6 subi.w #$a,d0 */

    for (;;) {
        uint8_t inv = (uint8_t)~rd8(m, a0);                        /* 0x0078AA..0x0078AC move.b (a0),d3 ; not.b d3 */
        d3 = (d3 & 0xFFFFFF00u) | inv;
        if ((d3 & (1u << d1)) == 0u) {                             /* 0x0078AE btst.l d1,d3 ; 0x0078B0 beq.b $78bc */
            r->d[0] = 0xFFFFFFFFu;                                 /* 0x0078BC moveq #$ff,d0 */
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = d4;
            r->a[0] = a0;
            r->a[7] += 4u;                                         /* 0x0078BE rts */
            return 0;
        }
        a0 += 1u;                                                  /* 0x0078B2 addq.w #$1,a0 */
        d0_w = (uint16_t)(d0_w - 1u);                              /* 0x0078B4 dbra d0,$78aa */
        if (d0_w == 0xFFFFu)
            break;
    }

    r->d[0] = 1u;                                                  /* 0x0078B8 (no capture reaches it yet, not counted) */
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0;
}
