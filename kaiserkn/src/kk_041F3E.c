/* ROM 0x041F3E: task segment; ease-in/out sprite slide using Kk_041FB6 until stage flag advances. */
#include "kk_auto.h"

int Kk_041F3E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00041F3Eu: goto L_041F3E;
    case 0x00041F72u: goto L_041F72;
    case 0x00041FB2u: goto L_041FB2;
    default: return -1;
    }

L_041F3E:
    push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 0x10u;      /* 0x041F3E link.w a6,#-16 */
    wr32(m, r->a[6] - 0x10u, 0x00300000u);                              /* 0x041F42 move.l #$300000,-$10(a6) */
    wr8(m, r->a[6] - 0xCu, (uint8_t)r->d[0]);                           /* 0x041F4A move.b d0,-$c(a6) */
L_041F4E:
    r->d[0] = 0xFFF40000u;                                              /* 0x041F4E move.l #$fff40000,d0 */
    r->d[1] = rd32(m, r->a[6] - 0x10u);                                 /* 0x041F54 move.l -$10(a6),d1 */
    r->d[0] = r->d[0] - r->d[1];                                        /* 0x041F58 sub.l d1,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);                        /* 0x041F5A asr.l #3,d0 */
    r->d[1] = r->d[1] + r->d[0];                                        /* 0x041F5C add.l d0,d1 */
    if ((int32_t)r->d[1] >= 0) goto L_041F62;                           /* 0x041F5E bpl $41f62 */
    r->d[1] = 0u;                                                       /* 0x041F60 moveq #$0,d1 */
L_041F62:
    wr32(m, r->a[6] - 0x10u, r->d[1]);                                  /* 0x041F62 move.l d1,-$10(a6) */
    push_long(m, r, 0x00041F6Au); if (Kk_041FB6(m, r) < 0) return -1;   /* 0x041F66 jsr $41fb6(pc) */
    push_word(m, r, 0x0001u);                                           /* 0x041F6A move.w #$1,-(a7) */
    push_long(m, r, 0x00041F72u); r->pc = 0x00000A86u; return 0;        /* 0x041F6E jsr $a86.w */
L_041F72:
    r->a[7] += 2u;                                                      /* 0x041F72 addq.l #2,a7 */
    if (rd8(m, r->a[5] + 0x4563u) != 0u) goto L_041F96;                 /* 0x041F74 tst.b $4563(a5); 0x041F78 bne $41f96 */
    if (rd8(m, r->a[6] - 0xCu) != 0u) goto L_041F8A;                    /* 0x041F7A tst.b -$c(a6); 0x041F7E bne $41f8a */
    if (rd8(m, r->a[5] + 0x4562u) < 0x10u) goto L_041F4E;               /* 0x041F80 cmpi.b #$10,$4562(a5); 0x041F86 bcs $41f4e */
    goto L_041F92;                                                      /* 0x041F88 bra $41f92 */
L_041F8A:
    if (rd8(m, r->a[5] + 0x4562u) < 0x11u) goto L_041F4E;               /* 0x041F8A cmpi.b #$11,$4562(a5); 0x041F90 bcs $41f4e */
L_041F92:
    push_long(m, r, 0x00041F96u); r->pc = 0x00000CFEu; return 0;        /* 0x041F92 jsr $cfe.w */
L_041F96:
    r->d[1] = 0u;                                                       /* 0x041F96 moveq #$0,d1 */
L_041F98:
    r->d[1] = r->d[1] + 0x00004000u;                                    /* 0x041F98 addi.l #$4000,d1 */
    wr32(m, r->a[6] - 0x10u, rd32(m, r->a[6] - 0x10u) + r->d[1]);       /* 0x041F9E add.l d1,-$10(a6) */
    push_long(m, r, r->d[1]);                                           /* 0x041FA2 move.l d1,-(a7) */
    push_long(m, r, 0x00041FA8u); if (Kk_041FB6(m, r) < 0) return -1;   /* 0x041FA4 jsr $41fb6(pc) */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x041FA8 move.l (a7)+,d1 */
    push_word(m, r, 0x0001u);                                           /* 0x041FAA move.w #$1,-(a7) */
    push_long(m, r, 0x00041FB2u); r->pc = 0x00000A86u; return 0;        /* 0x041FAE jsr $a86.w */
L_041FB2:
    r->a[7] += 2u;                                                      /* 0x041FB2 addq.l #2,a7 */
    goto L_041F98;                                                      /* 0x041FB4 bra $41f98 */
}
