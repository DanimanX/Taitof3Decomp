/* ROM 0x04F3D4: frame clock of the scenery, a task body: ticks A5+0x5EA0 / 0x5EA2 every time the bit shifted through D7 gets there */
#include "kk_auto.h"

int Kk_04F3D4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0004F3D4u: goto L_04F3D4;
    case 0x0004F3E6u: goto L_04F3E6;
    default: goto L_04F3D4;
    }

L_04F3D4:
    r->d[7] = 0u;                                                      /* 0x04F3D4 moveq #$0, d7 */
    wr8(m, a5 + 0x5E9Fu, 0u);                                          /* 0x04F3D6 sf.b $5e9f(a5) */
    wr8(m, a5 + 0x5E9Eu, 0u);                                          /* 0x04F3DA sf.b $5e9e(a5) */
L_04F3DE:
    push_word(m, r, 0x0001u);                                          /* 0x04F3DE move.w #$1, -(a7) */
    push_long(m, r, 0x0004F3E6u);                                      /* 0x04F3E2 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04F3E6:
    r->a[7] += 2u;                                                     /* 0x04F3E6 addq.l #$2, a7 */
    r->d[7] += r->d[7];                                                /* 0x04F3E8 add.l d7, d7 */
    if (rd8(m, a5 + 0x5E9Fu) == 0u) goto L_04F3F6;                     /* 0x04F3EA..0x04F3EE tst.b $5e9f(a5) ; beq.b $4f3f6 */
    wr8(m, a5 + 0x5E9Fu, (uint8_t)(rd8(m, a5 + 0x5E9Fu) - 0x01u));     /* 0x04F3F0 subq.b #$1, $5e9f(a5) */
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[7] + 0x01u); /* 0x04F3F4 addq.b #$1, d7 */
L_04F3F6:
    wr8(m, a5 + 0x5EA0u, 0u);                                          /* 0x04F3F6 sf.b $5ea0(a5) */
    wr8(m, a5 + 0x5EA2u, 0u);                                          /* 0x04F3FA sf.b $5ea2(a5) */
    if ((r->d[7] & 0x4000u) == 0u) goto L_04F3DE;                      /* 0x04F3FE..0x04F402 btst.b #$e, d7 ; beq.b $4f3de */
    wr8(m, a5 + 0x5EA2u, 0xFFu);                                       /* 0x04F404 st.b $5ea2(a5) */
    wr8(m, a5 + 0x5EA0u, ((rd8(m, a5 + 0x5EA1u) < 0x02u) ? 0xFFu : 0u)); /* 0x04F408..0x04F40E cmpi.b #$2, $5ea1(a5) ; scs.b $5ea0(a5) */
    if (rd8(m, a5 + 0x5EA1u) >= 0x03u) goto L_04F3DE;                  /* 0x04F412..0x04F418 cmpi.b #$3, $5ea1(a5) ; bcc.b $4f3de */
    wr8(m, a5 + 0x5EA1u, (uint8_t)(rd8(m, a5 + 0x5EA1u) + 0x01u));     /* 0x04F41A addq.b #$1, $5ea1(a5) */
    goto L_04F3DE;                                                     /* 0x04F41E bra.b $4f3de */
}
