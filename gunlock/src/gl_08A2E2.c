/* ROM 0x08A2E2: compute target X coordinate around active player(s) or camera center with RNG jitter into D0. */
#include "gl_auto.h"

int Gl_08A2E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t pflags = rd8(m, a5 - 0x34EFu);
    uint32_t d0, d1;

    push_long(m, r, r->d[4]);                              /* 0x08A2E2 movem.l d4, -(a7) */

    if ((pflags & 0x02u) != 0u) {                          /* 0x08A2E6..0x08A2EC btst #1, -$34ef(a5) ; beq */
        if ((pflags & 0x01u) != 0u) {                      /* 0x08A2EE..0x08A2F4 btst #0, -$34ef(a5) ; beq */
            r->d[0] = rd32(m, a5 - 0x34E4u);               /* 0x08A30E move.l -$34e4(a5), d0 */
            r->d[1] = 0u;                                  /* 0x08A312 moveq #$0, d1 */
            r->d[2] = rd32(m, a5 - 0x33E4u);               /* 0x08A314 move.l -$33e4(a5), d2 */
            r->d[3] = 0u;                                  /* 0x08A318 moveq #$0, d3 */
            push_long(m, r, 0x0008A320u);                  /* 0x08A31A jsr $b7b6.l */
            if (Gl_00B7B6(m, r) < 0)
                return -1;
            d1 = (uint32_t)((int32_t)rd32(m, a5 - 0x33E4u) >> 1); /* 0x08A32C..0x08A330 / 0x08A33C..0x08A340 */
            d0 = (uint32_t)((int32_t)rd32(m, a5 - 0x34E4u) >> 1) + d1; /* 0x08A326..0x08A332 */
            if ((uint16_t)r->d[1] >= 0x0060u)              /* 0x08A320..0x08A324 cmpi.w #$60, d1 ; bcc $8a336 */
                goto add_jitter;                           /* 0x08A344 bra.b $8a3a2 */
            goto clamp_to_cam;                             /* 0x08A334 bra.b $8a346 */
        } else {
            d0 = rd32(m, a5 - 0x33E4u);                    /* 0x08A308 move.l -$33e4(a5), d0 */
            goto clamp_to_cam;
        }
    } else if ((pflags & 0x01u) != 0u) {                   /* 0x08A2F8..0x08A2FE */
        d0 = rd32(m, a5 - 0x34E4u);                        /* 0x08A302 move.l -$34e4(a5), d0 */
        goto clamp_to_cam;
    } else {
        d0 = rd32(m, a5 - 0x2968u);                        /* 0x08A388 move.l -$2968(a5), d0 */
        if ((rd8(m, a4 + 0x42u) & 0x01u) != 0u) {          /* 0x08A38C..0x08A392 */
            d0 += 0x00002000u;                             /* 0x08A394 addi.l #$2000, d0 */
        } else {
            d0 -= 0x00002000u;                             /* 0x08A39C subi.l #$2000, d0 */
        }
        goto add_jitter;
    }

clamp_to_cam:
    /* 0x08A346..0x08A386 */
    if ((int32_t)d0 < (int32_t)rd32(m, a5 - 0x2968u)) {    /* 0x08A34A..0x08A34E */
        d0 = rd32(m, a5 - 0x2968u) + 0x00005400u;          /* 0x08A350..0x08A354 */
        if (rd8(m, a4 + 0x41u) != 0u)                      /* 0x08A35A..0x08A360 */
            d0 += 0x00001C00u;                             /* 0x08A364 addi.l #$1c00, d0 */
    } else {
        d0 = rd32(m, a5 - 0x2968u) - 0x00005400u;          /* 0x08A36C..0x08A370 */
        if (rd8(m, a4 + 0x41u) != 0u)                      /* 0x08A376..0x08A37C */
            d0 -= 0x00001C00u;                             /* 0x08A380 subi.l #$1c00, d0 */
    }

add_jitter:
    /* 0x08A3A2..0x08A3B8 */
    d1 = ((uint32_t)rd16(m, a5 - 0x7F0Au) & 0x3FFFu) - 0x1FFFu; /* 0x08A3A2..0x08A3AC */
    d0 += d1;                                              /* 0x08A3B2 add.l d1, d0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = rd32(m, r->a[7]);                            /* 0x08A3B4 movem.l (a7)+, d4 */
    r->a[7] += 8u;                                         /* pop d4 + 0x08A3B8 rts */
    return 0;
}
