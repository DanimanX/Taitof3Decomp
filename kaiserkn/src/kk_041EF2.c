/* ROM 0x041EF2: task entry into 0x041F3E with sprite table 0x041ED6, count D7=1, side flag D0=0. */
#include "kk_auto.h"

static uint32_t asr32(uint32_t v, unsigned shift)
{
    return ((int32_t)v < 0) ? ~((~v) >> shift) : (v >> shift);
}

int Kk_041EF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1;

    switch (r->pc) {
    case 0x00041EF2u:
        goto L_041EF2;
    case 0x00041F72u:
        goto L_041F72;
    case 0x00041FB2u:
        goto L_041FB2;
    default:
        return -1;
    }

L_041EF2:
    r->a[4] = 0x00041ED6u;                                         /* 0x041EF2 lea.l $41ed6(pc), a4 */
    r->d[7] = 1u;                                                  /* 0x041EF6 moveq #$1, d7 */
    r->d[0] = 0u;                                                  /* 0x041EF8 moveq #$0, d0 */
                                                                   /* 0x041EFA bra.b $41f3e */
    /* 0x041F3E (shared task body with 0x041F3E) */
    push_long(m, r, r->a[6]);                                      /* 0x041F3E link.w a6, #$fff0 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x10u;
    wr32(m, r->a[6] - 0x10u, 0x00300000u);                         /* 0x041F42 move.l #$300000, -$10(a6) */
    wr8(m, r->a[6] - 0x0Cu, (uint8_t)(r->d[0] & 0xFFu));           /* 0x041F4A move.b d0, -$c(a6) */

L_041F4E:
    d0 = 0xFFF40000u;                                              /* 0x041F4E move.l #$fff40000, d0 */
    d1 = rd32(m, r->a[6] - 0x10u);                                 /* 0x041F54 move.l -$10(a6), d1 */
    d0 -= d1;                                                      /* 0x041F58 sub.l d1, d0 */
    d0 = asr32(d0, 3u);                                            /* 0x041F5A asr.l #$3, d0 */
    d1 += d0;                                                      /* 0x041F5C add.l d0, d1 */
    if ((int32_t)d1 < 0) {                                         /* 0x041F5E bpl.b $41f62 */
        d1 = 0u;                                                   /* 0x041F60 moveq #$0, d1 */
    }
    r->d[0] = d0;
    r->d[1] = d1;
    wr32(m, r->a[6] - 0x10u, d1);                                  /* 0x041F62 move.l d1, -$10(a6) */
    push_long(m, r, 0x00041F6Au);                                  /* 0x041F66 jsr $41fb6(pc) */
    if (Kk_041FB6(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0001u);                                      /* 0x041F6A move.w #$1, -(a7) */
    push_long(m, r, 0x00041F72u);                                  /* 0x041F6E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_041F72:
    r->a[7] += 2u;                                                 /* 0x041F72 addq.l #$2, a7 */
    if (rd8(m, r->a[5] + 0x4563u) != 0u) {                         /* 0x041F74..0x041F78 tst.b $4563(a5) ; bne.b $41f96 */
        goto L_041F96;
    }
    if (rd8(m, r->a[6] - 0x0Cu) == 0u) {                           /* 0x041F7A..0x041F7E tst.b -$c(a6) ; bne.b $41f8a */
        if (rd8(m, r->a[5] + 0x4562u) < 0x10u) {                   /* 0x041F80..0x041F86 cmpi.b #$10, $4562(a5) ; bcs.b $41f4e */
            goto L_041F4E;
        }
    } else {
        if (rd8(m, r->a[5] + 0x4562u) < 0x11u) {                   /* 0x041F8A..0x041F90 cmpi.b #$11, $4562(a5) ; bcs.b $41f4e */
            goto L_041F4E;
        }
    }
    push_long(m, r, 0x00041F96u);                                  /* 0x041F92 jsr $cfe.w (the task ends) */
    r->pc = 0x00000CFEu;
    return 0;

L_041F96:
    d1 = 0u;                                                       /* 0x041F96 moveq #$0, d1 */
    d1 += 0x00004000u;                                             /* 0x041F98 addi.l #$4000, d1 */
    r->d[1] = d1;
    wr32(m, r->a[6] - 0x10u, rd32(m, r->a[6] - 0x10u) + d1);       /* 0x041F9E add.l d1, -$10(a6) */
    push_long(m, r, d1);                                           /* 0x041FA2 move.l d1, -(a7) */
    push_long(m, r, 0x00041FA8u);                                  /* 0x041FA4 jsr $41fb6(pc) */
    if (Kk_041FB6(m, r) < 0) {
        return -1;
    }
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x041FA8 move.l (a7)+, d1 */
    r->a[7] += 4u;
    push_word(m, r, 0x0001u);                                      /* 0x041FAA move.w #$1, -(a7) */
    push_long(m, r, 0x00041FB2u);                                  /* 0x041FAE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_041FB2:
    r->a[7] += 2u;                                                 /* 0x041FB2 addq.l #$2, a7 */
    d1 = r->d[1] + 0x00004000u;                                    /* 0x041FB4 bra.b $41f98 */
    r->d[1] = d1;
    wr32(m, r->a[6] - 0x10u, rd32(m, r->a[6] - 0x10u) + d1);       /* 0x041F9E add.l d1, -$10(a6) */
    push_long(m, r, d1);                                           /* 0x041FA2 move.l d1, -(a7) */
    push_long(m, r, 0x00041FA8u);                                  /* 0x041FA4 jsr $41fb6(pc) */
    if (Kk_041FB6(m, r) < 0) {
        return -1;
    }
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x041FA8 move.l (a7)+, d1 */
    r->a[7] += 4u;
    push_word(m, r, 0x0001u);                                      /* 0x041FAA move.w #$1, -(a7) */
    push_long(m, r, 0x00041FB2u);                                  /* 0x041FAE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
