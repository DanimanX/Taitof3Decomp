/* ROM 0x017256: fighter move start: throw check, then turn to the opponent and run the move loop. */
#include "kk_auto.h"

/* 0x007A58 (no capture reaches it yet, not counted): grab test against the opponent A3;
 * D0 = -1 when no grab (only D1 = 1 is used here). */
static int Kk_017256_7A58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = rd32(m, a2 + 0x6Cu);        /* 0x007A58 */
    uint8_t d1;

    r->a[3] = a3;
    if (rd8(m, a3) & 0x80u) goto fail;                      /* 0x007A5C */
    if ((rd8(m, a3) & 0x10u) && rd16(m, a3 + 0x1Au)) goto fail; /* 0x007A64 */
    if (rd8(m, a3 + 1u) & 0x04u) goto fail;                 /* 0x007A78 */
    if (rd8(m, a3) & 0x04u) goto fail;                      /* 0x007A80 */
    if (rd16(m, a3 + 0xA6u)) goto fail;                     /* 0x007A88 */
    d1 = (uint8_t)(~rd8(m, a2 + 0x67u) & 0x0Fu);            /* 0x007ACE */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;
    if (d1 == 4u || d1 == 8u)
        return -1;                                          /* 0x007AE6 */
fail:
    r->d[0] = 0xFFFFFFFFu;                                  /* 0x007A54 */
    r->a[7] += 4u;
    return 0;
}

int Kk_017256(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], sp = r->a[7];

    push_long(m, r, 0x0001725Au);                           /* 0x017256 */
    if (Kk_006A32(m, r)) return -1;
    if (rd8(m, a2 + 1u) & 0x20u)                            /* 0x01725A */
        return -1;                                          /* 0x017262 -> 0x016B3E (no capture reaches it yet) */
    push_long(m, r, 0x00017270u);                           /* 0x01726C */
    if (Kk_007722(m, r)) return -1;
    if ((int16_t)r->d[0] <= 0x3E) {                         /* 0x017270 */
        /* 0x017276..0x017280 (no capture reaches it yet) */
        r->d[0] = 0x13u;
        r->d[1] = 1u;
        push_long(m, r, 0x0001727Eu);
        if (Kk_017256_7A58(m, r)) return -1;
        if (!(r->d[0] & 0x8000u))
            return -1;                                      /* 0x017A00 */
    }
    push_long(m, r, r->d[0]);                               /* 0x017284 */
    r->d[0] = set_word(r->d[0], 0x00ADu);                   /* 0x017288 */
    push_long(m, r, 0x00017292u);                           /* 0x01728C */
    if (Kk_007C16(m, r)) return -1;
    r->d[0] = rd32(m, r->a[7]);                             /* 0x017292 */
    r->a[7] += 4u;
    push_long(m, r, 0x0001729Au);                           /* 0x017296 */
    if (Kk_0076F0(m, r)) return -1;
    push_long(m, r, 0x0001729Eu);                           /* 0x01729A */
    if (Kk_007722(m, r)) return -1;
    if ((int16_t)r->d[0] > 0x2D)                            /* 0x01729E */
        wr16(m, a2 + 0x5Au, 0x0026u);                       /* 0x0172A4 */
    else
        wr16(m, a2 + 0x5Au, 0x001Cu);                       /* 0x0172AE (no capture reaches it yet) */

    /* 0x0172AA / 0x0172B4 jmp 0x005B72 (moveq #4,d7 ; bra 0x005B7C): the move loop waits
     * for the next frame inside 0x0066DE, where the segment ends. */
    if (Kk_005B76(m, r) == 0) return -1;                    /* left by jmp $78(a2): no capture */
    if (r->a[7] != sp - 4u || rd32(m, r->a[7]) != 0x00005BEEu) return -1;
    push_word(m, r, 1u);                                    /* 0x006902 */
    push_long(m, r, 0x0000690Au);                           /* 0x006906 jsr $a86 */
    r->pc = 0x000A86u;
    return 0;
}
