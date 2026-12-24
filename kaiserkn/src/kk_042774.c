/* ROM 0x042774: reload character select palette block for A6 (index -$3E(A6), side -$40(A6)) via 0x0432CA and 0x0027FA when dirty. */
#include "kk_auto.h"

int Kk_042774(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t d0w, pal_off;
    uint32_t tbl_ptr;

    if (r->pc == 0x000427AAu) goto L_0427AA;                       /* the queue wait ended in another file */
    if (r->pc == 0x00040E54u) {                                    /* the frame of the wait is over */
        r->a[7] += 2u;                                             /* 0x040E54 addq.l #$2, a7 ; 0x040E56 bra.b $40e46 */
        if ((r->pc = 0x040E46u, Kk_040E46(m, r)) < 0) {
            return -1;
        }
        if (r->pc != 0x000427AAu) {                                /* it waits again, or another caller's return address */
            return 0;
        }
        goto L_0427AA;
    }

    if (rd16(m, a5 + 0x455Cu) == 0u && (int8_t)rd8(m, a6 - 0x3Cu) >= 0) { /* 0x042774..0x04277E */
        /* 0x0427AE */
        r->pc = rd32(m, r->a[7]);                                  /* 0x0427AE rts */
        r->a[7] += 4u;
        return 0;
    }

    d0w = rd16(m, a6 - 0x3Eu);                                     /* 0x042780 move.w -$3e(a6),d0 */
    tbl_ptr = rd32(m, 0x0003F1ACu + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x042784 movea.l ([$03F1AC,pc,d0.w*4],$8),a0 */
    r->a[0] = rd32(m, tbl_ptr + 8u);
    r->d[1] = set_word(r->d[1], d0w);                              /* 0x04278C move.w d0,d1 */
    d0w = rd16(m, a6 - 0x40u);                                     /* 0x04278E move.w -$40(a6),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x00042796u);                                  /* 0x042792 jsr $432ca(pc) */
    Kk_0432CA(m, r);

    pal_off = (uint16_t)((rd16(m, a6 - 0x40u) << 5) + 0x1240u);    /* 0x042796..0x04279C */
    r->d[0] = ((uint32_t)pal_off << 16) | 0x001Fu;                 /* 0x0427A0..0x0427A2 swap d0 ; move.w #$1f,d0 */
    push_long(m, r, 0x000427AAu);                                  /* 0x0427A6 jsr $40e46(pc) */
    if ((r->pc = 0x040E46u, Kk_040E46(m, r)) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) {                                      /* no free slot: it waits */
        return 0;
    }
L_0427AA:
    wr8(m, a6 - 0x3Cu, 0u);                                        /* 0x0427AA sf.b -$3c(a6) */
    r->pc = rd32(m, r->a[7]);                                      /* 0x0427AE rts */
    r->a[7] += 4u;
    return 0;
}
