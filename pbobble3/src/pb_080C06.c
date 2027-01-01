/* ROM 0x080C06: advance directional sequence step (recording direction in A5-0x444
 * and advancing expected next direction in A5-0x446: 8->2->4->1->8, incrementing or clearing A5-0x448). */
#include "pb_auto.h"

int Pb_080C06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, a5 - 0x0460u);            /* 0x080C06 movea.l -$460(a5),a0 */
    uint32_t a1 = rd32(m, a5 - 0x045Cu);            /* 0x080C0A movea.l -$45c(a5),a1 */
    uint8_t b;
    uint16_t d0w, d1w, next_dir;

    r->a[0] = a0;
    r->a[1] = a1;
    b = rd8(m, a1);                                 /* 0x080C0E move.b (a1),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                  /* 0x080C10 bne.w $80b24 */
        goto L_080B24;                              /* (no capture reaches it yet, not counted) */
    }
    d0w = (uint16_t)(rd8(m, a0) & 0x0Fu);           /* 0x080C14..0x080C16 move.b (a0),d0 ; andi.w #$f,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (d0w == 0u) {                                /* 0x080C1A beq.w $80b24 */
        goto L_080B24;                              /* (no capture reaches it yet, not counted) */
    }
    d1w = (uint16_t)(rd16(m, a5 - 0x0444u) & d0w);  /* 0x080C1E..0x080C22 move.w -$444(a5),d1 ; and.w d0,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    if (d1w != 0u) {                                /* 0x080C24 bne.b $80c78 */
        r->a[7] = sp + 4u;                          /* 0x080C78 rts */
        return 0;
    }

    /* 0x080C26..0x080C74 (no capture reaches it yet, not counted) */
    if (d0w != rd16(m, a5 - 0x0446u)) {             /* 0x080C26..0x080C2A cmp.w -$446(a5),d0 ; bne.w $80b24 */
        goto L_080B24;
    }
    wr16(m, a5 - 0x0444u, rd16(m, a5 - 0x0446u));   /* 0x080C2E move.w -$446(a5),-$444(a5) */
    if (d0w == 8u) {                                /* 0x080C34..0x080C38 cmpi.w #$8,d0 ; bne.b $80c44 */
        next_dir = 2u;                              /* 0x080C3A..0x080C40 move.w #$2,-$446(a5) ; bra.w $80b2a */
    } else if (d0w == 4u) {                         /* 0x080C44..0x080C48 cmpi.w #$4,d0 ; bne.b $80c54 */
        next_dir = 1u;                              /* 0x080C4A..0x080C50 move.w #$1,-$446(a5) ; bra.w $80b2a */
    } else if (d0w == 1u) {                         /* 0x080C54..0x080C58 cmpi.w #$1,d0 ; bne.b $80c64 */
        next_dir = 8u;                              /* 0x080C5A..0x080C60 move.w #$8,-$446(a5) ; bra.w $80b2a */
    } else if (d0w == 2u) {                         /* 0x080C64..0x080C68 cmpi.w #$2,d0 ; bne.b $80c74 */
        next_dir = 4u;                              /* 0x080C6A..0x080C70 move.w #$4,-$446(a5) ; bra.w $80b2a */
    } else {                                        /* 0x080C74 bra.w $80b24 */
        goto L_080B24;
    }
    wr16(m, a5 - 0x0446u, next_dir);
    wr16(m, a5 - 0x0448u, (uint16_t)(rd16(m, a5 - 0x0448u) + 1u)); /* 0x080B2A addq.w #$1,-$448(a5) (no capture reaches it yet, not counted) */
    r->a[7] = sp + 4u;                              /* 0x080B2E rts */
    return 0;

L_080B24:
    wr16(m, a5 - 0x0448u, 0u);                      /* 0x080B24 clr.w -$448(a5) (no capture reaches it yet, not counted) */
    r->a[7] = sp + 4u;                              /* 0x080B28 rts */
    return 0;
}
