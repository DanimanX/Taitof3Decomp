/* ROM 0x032404: duplicate low byte of D4 into high byte of D4.w, select 64-byte coordinate table at 0x035050 + D4.b*64 in A2, and emit (A1)+ + 1 sprite strips via Gl_032696. */
#include "gl_auto.h"

int Gl_032404(const f3mem_t *m, f3regs_t *r)
{
    uint8_t idx = (uint8_t)r->d[4];                                    /* 0x032404 moveq #$0, d0 ; 0x032406 move.b d4, d0 */
    uint16_t d4w = (uint16_t)(((r->d[4] & 0xFFFFu) << 8) | idx);       /* 0x032408 lsl.w #$8, d4 ; 0x03240A move.b d0, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;

    uint16_t off = (uint16_t)(idx << 6);                               /* 0x03240C lsl.w #$6, d0 */
    r->d[0] = off;
    r->a[2] = 0x00035050u + (uint32_t)(int32_t)(int16_t)off;           /* 0x03240E lea.l $2c40(pc, d0.w), a2 */

    uint16_t count = rd16(m, r->a[1]);                                 /* 0x032414 move.w (a1)+, -(a7) */
    r->a[1] += 2u;
    push_word(m, r, count);

    for (;;) {
        push_long(m, r, 0x0003241Au);                                  /* 0x032416 jsr $32696(pc) */
        if (Gl_032696(m, r) < 0)
            return -1;
        uint16_t rem = (uint16_t)(rd16(m, r->a[7]) - 1u);              /* 0x03241A subq.w #$1, (a7) */
        wr16(m, r->a[7], rem);
        if ((int16_t)rem < 0)                                          /* 0x03241C bpl.b $32416 */
            break;
    }

    r->a[7] += 2u;                                                     /* 0x03241E addq.l #$2, a7 */
    r->a[7] += 4u;                                                     /* 0x032420 rts */
    return 0;
}
