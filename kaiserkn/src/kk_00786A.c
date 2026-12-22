/* ROM 0x00786A: charge command: D0 = 1 if "forward" (seen from A2) is in the last 8 inputs of the ring A2+0x70 after holding "back" long enough, else -1. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

int Kk_00786A(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[2] + 0x6Cu);                              /* 0x00786A movea.l $6c(a2), a0 */
    r->d[4] = rd32(m, r->a[0] + 4u);                                 /* 0x00786E move.l $4(a0), d4 */
    if ((int32_t)r->d[4] > (int32_t)rd32(m, r->a[2] + 4u)) goto L_00787E; /* 0x007872 cmp.l $4(a2), d4 ; 0x007876 bgt.b $787e */
    r->d[1] = 2u;                                                    /* 0x007878 moveq #$2, d1 */
    r->d[2] = 3u;                                                    /* 0x00787A moveq #$3, d2 */
    goto L_007882;                                                   /* 0x00787C bra.b $7882 */
L_00787E:
    r->d[1] = 3u;                                                    /* 0x00787E moveq #$3, d1 */
    r->d[2] = 2u;                                                    /* 0x007880 moveq #$2, d2 */
L_007882:
    if ((rd8(m, r->a[2] + 2u) & 0x80u) != 0u) goto L_0078BC;         /* 0x007882 btst.b #$7, $2(a2) ; 0x007888 bne.b $78bc */
    r->d[4] = set_word(r->d[4], 7u);                                 /* 0x00788A move.w #$7, d4 */
    r->a[0] = rd32(m, r->a[2] + 0x70u);                              /* 0x00788E movea.l $70(a2), a0 */
L_007892:
    r->d[3] = set_byte(r->d[3], (uint8_t)(rd8(m, r->a[0])));         /* 0x007892 move.b (a0), d3 */
    r->d[3] = set_byte(r->d[3], (uint8_t)~r->d[3]);                  /* 0x007894 not.b d3 */
    if (((r->d[3] >> (r->d[2] & 31u)) & 1u) != 0u) goto L_0078A2;    /* 0x007896 btst.l d2, d3 ; 0x007898 bne.b $78a2 */
    r->a[0] += 1u;                                                   /* 0x00789A addq.w #$1, a0 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));           /* 0x00789C dbra d4, $7892 */
    if ((uint16_t)r->d[4] != 0xFFFFu) goto L_007892;
    goto L_0078BC;                                                   /* 0x0078A0 bra.b $78bc */
L_0078A2:
    r->a[0] += 0xAu;                                                 /* 0x0078A2 adda.w #$a, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0xAu));         /* 0x0078A6 subi.w #$a, d0 */
L_0078AA:
    r->d[3] = set_byte(r->d[3], (uint8_t)(rd8(m, r->a[0])));         /* 0x0078AA move.b (a0), d3 */
    r->d[3] = set_byte(r->d[3], (uint8_t)~r->d[3]);                  /* 0x0078AC not.b d3 */
    if (((r->d[3] >> (r->d[1] & 31u)) & 1u) == 0u) goto L_0078BC;    /* 0x0078AE btst.l d1, d3 ; 0x0078B0 beq.b $78bc */
    r->a[0] += 1u;                                                   /* 0x0078B2 addq.w #$1, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x0078B4 dbra d0, $78aa */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_0078AA;
    r->d[0] = 1u;                                                    /* 0x0078B8 moveq #$1, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0078BA rts */
    r->a[7] += 4u;
    return 0;
L_0078BC:
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x0078BC moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0078BE rts */
    r->a[7] += 4u;
    return 0;
}
