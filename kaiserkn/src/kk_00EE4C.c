/* ROM 0x00EE4C: clear fighter A2's timer A2+0x1A and flag bit 2 of A2+1, then dispatch via the 16-entry jump table at 0x00EE64 indexed by A2+0x58. */
#include "kk_auto.h"

int Kk_00EE4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;
    uint32_t target;

    wr16(m, a2 + 0x1Au, 0u);                                       /* 0x00EE4C clr.w $1a(a2) */
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x04u));          /* 0x00EE50 bclr.b #$2,$1(a2) */
    d0w = rd16(m, a2 + 0x58u);                                     /* 0x00EE56 move.w $58(a2),d0 */
    d0w = (uint16_t)(d0w + d0w);                                   /* 0x00EE5A add.w d0,d0 */
    d0w = rd16(m, 0x0000EE64u + (uint32_t)(int32_t)(int16_t)d0w);  /* 0x00EE5C move.w $ee64(pc,d0.w),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    target = 0x0000EE64u + (uint32_t)(int32_t)(int16_t)d0w;        /* 0x00EE60 jmp $ee64(pc,d0.w) */

    switch (target) {
    case 0x0000EEE0u: return Kk_00EEE0(m, r);                      /* 0x00EE64[0] -> 0x00EEE0 */
    case 0x0000EEE4u: return Kk_00EEE4(m, r);                      /* 0x00EE64[1] -> 0x00EEE4 */
    case 0x0000EEE8u: return Kk_00EEE8(m, r);                      /* 0x00EE64[2] -> 0x00EEE8 */
    case 0x0000EEECu: return Kk_00EEEC(m, r);                      /* 0x00EE64[3] -> 0x00EEEC */
    case 0x0000EF5Au: return -1;                                   /* 0x00EE64[4] 0x00EF5A (no capture reaches it yet, not counted) */
    case 0x0000EF6Au: return -1;                                   /* 0x00EE64[5] 0x00EF6A (no capture reaches it yet, not counted) */
    case 0x0000EF7Au: return -1;                                   /* 0x00EE64[6] 0x00EF7A (no capture reaches it yet, not counted) */
    case 0x0000EF8Au: return Kk_00EF8A(m, r);                      /* 0x00EE64[7] (no capture reaches it yet, not counted) */
    case 0x0000EFC6u: return Kk_00EFC6(m, r);                      /* 0x00EE64[8] (no capture reaches it yet, not counted) */
    case 0x0000F04Au: return Kk_00F04A(m, r);                      /* 0x00EE64[9] (no capture reaches it yet, not counted) */
    case 0x0000F0CEu: return Kk_00F0CE(m, r);                      /* 0x00EE64[10] (no capture reaches it yet, not counted) */
    case 0x0000F134u: return Kk_00F134(m, r);                      /* 0x00EE64[11] (no capture reaches it yet, not counted) */
    case 0x0000F1B2u: return Kk_00F1B2(m, r);                      /* 0x00EE64[12] (no capture reaches it yet, not counted) */
    case 0x0000F1E4u: return Kk_00F1E4(m, r);                      /* 0x00EE64[13] (no capture reaches it yet, not counted) */
    case 0x0000F216u: return Kk_00F216(m, r);                      /* 0x00EE64[14] (no capture reaches it yet, not counted) */
    case 0x0000F278u: return -1;                                   /* 0x00EE64[15] 0x00F278 (no capture reaches it yet, not counted) */
    default:          return -1;
    }
}
