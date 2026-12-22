/* ROM 0x041FB6: queue D7+1 sprite entries from table A4 relative to object A6 into the sprite list. */
#include "kk_auto.h"

int Kk_041FB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    int32_t d3s;
    uint16_t d7w;

    push_word(m, r, (uint16_t)(r->d[7] & 0xFFFFu));               /* 0x041FB6 move.w d7,-(a7) */
    r->a[3] = r->a[4];                                             /* 0x041FB8 lea.l (a4),a3 */

    r->d[3] = rd32(m, a6 - 0x10u);                                 /* 0x041FBA move.l -$10(a6),d3 */
    r->d[0] = r->d[3];                                             /* 0x041FBE move.l d3,d0 */
    d3s = (int32_t)r->d[0];
    r->d[0] = (d3s < 0) ? (uint32_t)(~((~r->d[0]) >> 3)) : (r->d[0] >> 3); /* 0x041FC0 asr.l #$3,d0 */
    r->d[3] += r->d[0];                                            /* 0x041FC2 add.l d0,d3 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);                   /* 0x041FC4 swap d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((r->d[3] & 0xFFFFu) + 0x00C0u)); /* 0x041FC6 addi.w #$c0,d3 */

    if (rd8(m, a6 - 0x0Cu) == 0u) {                                /* 0x041FCA..0x041FCE tst.b -$c(a6) ; bne.b */
        r->d[6] = set_word(r->d[6], (uint16_t)(0x0128u + rd16(m, a6 - 0x10u))); /* 0x041FD0..0x041FD4 ; 0x041FD8 bra.b $41fe2 */
    } else {
        r->d[6] = set_word(r->d[6], (uint16_t)(0x0018u - rd16(m, a6 - 0x10u))); /* 0x041FDA..0x041FDE */
    }

    for (;;) {
        r->d[2] = set_word(r->d[2], (uint16_t)((r->d[6] & 0xFFFFu) + rd16(m, r->a[3]))); /* 0x041FE2..0x041FE4 */
        r->a[3] += 2u;
        r->d[4] = 0x000000A0u;                                     /* 0x041FE6 move.l #$a0,d4 */
        r->d[5] = set_word(r->d[5], 0x032Cu);                      /* 0x041FEC move.w #$32c,d5 */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));             /* 0x041FF0 move.w (a3)+,d0 */
        r->a[3] += 2u;

        push_long(m, r, 0x00041FF8u);                              /* 0x041FF2 jsr $3e3c.l */
        if (Kk_003E3C(m, r) < 0) {
            return -1;
        }

        d7w = (uint16_t)((r->d[7] & 0xFFFFu) - 1u);                /* 0x041FF8 dbra d7,$41fe2 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));                 /* 0x041FFC move.w (a7)+,d7 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                                 /* 0x041FFE rts */
    return 0;
}
