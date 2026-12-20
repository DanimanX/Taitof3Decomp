/* ROM 0x0052B0: animate palette/tile fade across 7 rows at 0x626200 + *(int16_t*)(A5-0x7EF8) (incrementing low/high halves by 0x0101 or 0x1101) and yield each frame via 0x000A86. */
#include "kk_auto.h"

int Kk_0052B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d0w, d4w, d5w, d6w, d7w;

    switch (r->pc) {
    case 0x0000530Au:
        goto L_00530A;
    case 0x000052B0u:
    default:
        goto L_0052B0;
    }

L_0052B0:
    push_long(m, r, r->d[7]);                                      /* 0x0052B0 movem.l d4-d7,-(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    r->d[7] = 0x1Fu;                                               /* 0x0052B4 moveq #$1f,d7 */
    r->d[4] = 0x0Fu;                                               /* 0x0052B6 moveq #$f,d4 */

L_0052B8:
    d4w = (uint16_t)r->d[4];
    r->d[6] = 6u;                                                  /* 0x0052B8 moveq #$6,d6 */
    d6w = 6u;
    a0 = 0x00626200u;                                              /* 0x0052BA lea.l $626200.l,a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);       /* 0x0052C0 adda.w -$7ef8(a5),a0 */
    a1 = a0 + 0x10u;                                               /* 0x0052C4 lea.l $10(a0),a1 */
    for (;;) {
        a0 += (uint32_t)(int32_t)(int16_t)d4w * 2u;                /* 0x0052C8 lea.l (a0,d4.w*2),a0 */
        r->d[5] = 0x10u;                                           /* 0x0052CC moveq #$10,d5 */
        d5w = (uint16_t)(0x10u - d4w);                             /* 0x0052CE sub.w d4,d5 */
        d5w = (uint16_t)(d5w + d5w);                               /* 0x0052D0 add.w d5,d5 */
        d5w = (uint16_t)(d5w - 1u);                                /* 0x0052D2 subq.w #$1,d5 */
        for (;;) {
            d0w = rd16(m, a0);                                     /* 0x0052D4 move.w (a0),d0 */
            r->d[0] = set_word(r->d[0], d0w);
            if (a0 < a1) {                                         /* 0x0052D6..0x0052D8 cmpa.l a1,a0 ; bcc.b $52e8 */
                if (d0w != 0x0FFFu) {                              /* 0x0052DA..0x0052DE cmpi.w #$fff,d0 ; beq.b $52f4 */
                    d0w = (uint16_t)(d0w + 0x0101u);               /* 0x0052E0 addi.w #$101,d0 */
                    r->d[0] = set_word(r->d[0], d0w);
                    wr16(m, a0, d0w);                              /* 0x0052E4 move.w d0,(a0) */
                }
            } else {
                if (d0w != 0xFFFFu) {                              /* 0x0052E8..0x0052EC cmpi.w #$ffff,d0 ; beq.b $52f4 */
                    d0w = (uint16_t)(d0w + 0x1101u);               /* 0x0052EE addi.w #$1101,d0 */
                    r->d[0] = set_word(r->d[0], d0w);
                    wr16(m, a0, d0w);                              /* 0x0052F2 move.w d0,(a0) */
                }
            }
            a0 += 2u;                                              /* 0x0052F4 addq.l #$2,a0 */
            if (d5w-- == 0u) {                                     /* 0x0052F6 dbra d5,$52d4 */
                break;
            }
        }
        r->d[5] = set_word(r->d[5], d5w);
        a0 += (uint32_t)(int32_t)(int16_t)d4w * 2u;                /* 0x0052FA lea.l (a0,d4.w*2),a0 */
        if (d6w-- == 0u) {                                         /* 0x0052FE dbra d6,$52c8 */
            break;
        }
    }
    r->d[6] = set_word(r->d[6], d6w);
    r->a[0] = a0;
    r->a[1] = a1;
    push_word(m, r, 1u);                                           /* 0x005302 move.w #$1,-(a7) */
    push_long(m, r, 0x0000530Au);                                  /* 0x005306 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00530A:
    /* 0x00530A..0x00531A (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x00530A addq.l #$2,a7 */
    d4w = (uint16_t)(r->d[4] - 1u);                                /* 0x00530C subq.w #$1,d4 */
    if ((int16_t)d4w < 0) {                                        /* 0x00530E bpl.b $5312 */
        d4w = 0u;                                                  /* 0x005310 clr.w d4 */
    }
    r->d[4] = set_word(r->d[4], d4w);
    d7w = (uint16_t)r->d[7];
    if (d7w-- != 0u) {                                             /* 0x005312 dbra d7,$52b8 */
        r->d[7] = set_word(r->d[7], d7w);
        goto L_0052B8;
    }
    r->d[7] = set_word(r->d[7], d7w);
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x005316 movem.l (a7)+,d4-d7 */
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x00531A rts */
    return 0;
}
