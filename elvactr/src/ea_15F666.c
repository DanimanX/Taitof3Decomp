/* ROM 0x15F666: initialise actor A4 for the "yank / grab" action: seed its
 * counters, pick the frame count from the character id at A5-0x6104, refresh
 * its position through 0xBD9F2, then re-arm the task to the 0x3A4A spin. */
#include "ea_auto.h"

/* ---- callee 0x0A6954 (static: not translated yet) ----------------------
 * Release the block whose pointer sits at A4+4 back onto the free list
 * hanging off A5-0xAE8, mark it free, and clear A4+4. */
static void h_a6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t a0, a1;

    d0 = rd32(m, r->a[4] + 0x4u);                    /* 0A6954 move.l $4(a4),d0 */
    r->d[0] = d0;
    if (d0 == 0u) {                                  /* 0A6958 beq */
        r->a[7] += 4u;                               /* 0A6974 rts */
        return;
    }
    a1 = d0;                                         /* 0A695A movea.l d0,a1 */
    r->a[1] = a1;
    a0 = rd32(m, r->a[5] - 0xAE8u);                  /* 0A695C */
    r->a[0] = a0;
    a0 -= 4u;                                        /* 0A6960 move.l a1,-(a0) */
    r->a[0] = a0;
    wr32(m, a0, a1);
    wr32(m, r->a[5] - 0xAE8u, a0);                   /* 0A6962 */
    wr8(m, a1 + 0x13u, 0u);                          /* 0A6966 */
    wr32(m, r->a[4] + 0x4u, 0u);                     /* 0A696C */
    r->a[7] += 4u;                                   /* 0A6974 rts */
}

int Ea_15F666(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0, d1;

    wr16(m, a4 + 0x5Eu, 0u);                         /* 15F666 */
    wr16(m, a4 + 0x4Eu, 2u);                         /* 15F66C */
    wr16(m, a4 + 0x52u, 0u);                         /* 15F672 */
    wr16(m, a4 + 0x54u, 3u);                         /* 15F678 */
    wr16(m, a4 + 0x96u, 0x1Au);                      /* 15F67E */
    if (rd16(m, a5 - 0x6104u) == 2u)                 /* 15F684 cmpi.w #2 */
        wr16(m, a4 + 0x96u, 0x74u);                  /* 15F68E */
    if (rd16(m, a5 - 0x6104u) == 3u)                 /* 15F694 cmpi.w #3 */
        wr16(m, a4 + 0x96u, 0x66u);                  /* 15F69E */

    d1 = rd16(m, a4 + 0x4Au);                        /* 15F6A4 */
    d0 = rd16(m, a4 + 0x46u);                        /* 15F6A8 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    push_long(m, r, 0x15F6B2u);                      /* 15F6AC jsr $bd9f2 */
    Ea_0BD9F2(m, r);
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[0]);          /* 15F6B2 */

    wr32(m, a4 + 0x1Cu, 0x15F896u);                  /* 15F6B6 */
    r->a[0] = a4 + 0x34u;                            /* 15F6BE lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                    /* 15F6C2 */
    wr16(m, a4 + 0x44u, 0u);                         /* 15F6C6 clr.w */

    push_long(m, r, 0x15F6D0u);                      /* 15F6CA jsr $a6954 */
    h_a6954(m, r);

    wr32(m, a4 + 0x4u, 0u);                          /* 15F6D0 */

    /* 15F6D8 jmp $3a4a: the 0x3A4A re-arm, inlined up to its rts */
    wr32(m, a4 + 0x0Cu, 0x3A9Au);                    /* 003A4A */
    wr32(m, a4 + 0x10u, 0x3AA0u);                    /* 003A52 */
    wr32(m, a4 + 0x14u, 0x3AA6u);                    /* 003A5A */
    wr32(m, a4 + 0x18u, 0x3AACu);                    /* 003A62 */
    r->a[0] = a4 + 0x34u;                            /* 003A6A lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                    /* 003A6E */
    r->a[6] = 0x3A7Au;                               /* 003A72 lea $3a7a(pc),a6 */
    wr32(m, a4 + 0x0u, r->a[6]);                     /* 003A76 */
    r->a[7] += 4u;                                   /* 003A78 rts */
    return 0;
}
