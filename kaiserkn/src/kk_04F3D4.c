/* ROM 0x04F3D4: task loop that yields every frame via jsr $A86, cycling a 16-frame
 * counter (D7) and a 3-frame sub-counter (A5+0x5EA1) with flag bytes at A5+0x5E9F/0x5EA0/0x5EA2 */
#include "kk_auto.h"

int Kk_04F3D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x04F3D4u: goto L_04F3D4;
    case 0x04F3E6u: goto L_04F3E6;
    default: return -1;
    }

L_04F3D4:
    /* 04F3D4  moveq #$0, d7 */
    r->d[7] = 0;
    /* 04F3D6  sf.b $5e9f(a5) */
    wr8(m, a5 + 0x5E9Fu, 0);
    /* 04F3DA  sf.b $5e9e(a5) */
    wr8(m, a5 + 0x5E9Eu, 0);
L_04F3DE:
    /* 04F3DE  move.w #$1, -(a7) */
    r->a[7] -= 2;
    wr16(m, r->a[7], 1);
    /* 04F3E2  jsr $a86.w */
    push_long(m, r, 0x04F3E6u);
    r->pc = 0x000A86u;
    return 0;

L_04F3E6:
    /* 04F3E6  addq.l #$2, a7 */
    r->a[7] += 2;
    /* 04F3E8  add.l d7, d7 */
    r->d[7] += r->d[7];
    /* 04F3EA  tst.b $5e9f(a5) */
    {
        uint8_t v = rd8(m, a5 + 0x5E9Fu);
        /* 04F3EE  beq.b $4f3f6 */
        if (v == 0) goto L_04F3F6;
        /* 04F3F0  subq.b #$1, $5e9f(a5) */
        wr8(m, a5 + 0x5E9Fu, (uint8_t)(v - 1));
        /* 04F3F4  addq.b #$1, d7 */
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | ((r->d[7] + 1) & 0xFF);
    }
L_04F3F6:
    /* 04F3F6  sf.b $5ea0(a5) */
    wr8(m, a5 + 0x5EA0u, 0);
    /* 04F3FA  sf.b $5ea2(a5) */
    wr8(m, a5 + 0x5EA2u, 0);
    /* 04F3FE  btst.b #$e, d7 */
    if ((r->d[7] & 0x10u) == 0) {
        /* 04F402  beq.b $4f3de */
        goto L_04F3DE;
    }
    /* 04F404  st.b $5ea2(a5) */
    wr8(m, a5 + 0x5EA2u, 1);
    /* 04F408  cmpi.b #$2, $5ea1(a5) */
    {
        uint8_t v = rd8(m, a5 + 0x5EA1u);
        /* 04F40E  scs.b $5ea0(a5) */
        wr8(m, a5 + 0x5EA0u, (v >= 2) ? 1 : 0);
        /* 04F412  cmpi.b #$3, $5ea1(a5) */
        /* 04F418  bcc.b $4f3de */
        if ((int8_t)v >= 3) goto L_04F3DE;
        /* 04F41A  addq.b #$1, $5ea1(a5) */
        wr8(m, a5 + 0x5EA1u, (uint8_t)(v + 1));
        /* 04F41E  bra.b $4f3de */
        goto L_04F3DE;
    }
    }
