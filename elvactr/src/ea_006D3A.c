/* ROM 0x006D3A: clear sprite/object memory regions and initialize A5+0x0806/0x080A/0x092E/0x0932 to 0 */
#include "ea_auto.h"

int Ea_006D3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t i;

    r->a[7] = sp - 20u;                            /* 0x006D3A movem.l d0-d2/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, a0);
    wr32(m, r->a[7] + 16u, a1);

    a0 = 0x616000u;                                /* 0x006D3E lea.l $616000.l, a0 */
    d0 = 0x7FFu;                                   /* 0x006D44 move.w #$7ff, d0 */
    d1 = 0u;                                       /* 0x006D48 moveq #$0, d1 */
    for (i = 0; i < 2048u; i++) {                  /* 0x006D4A..0x006D4C move.l d1,(a0)+ / dbra */
        wr32(m, a0, d1);
        a0 += 4u;
    }

    a0 = 0x62a600u;                                /* 0x006D50 lea.l $62a600.l, a0 */
    d0 = 0xFFu;                                    /* 0x006D56 move.w #$ff, d0 */
    for (i = 0; i < 256u; i++) {                   /* 0x006D5A..0x006D5C move.w d1,(a0)+ / dbra */
        wr16(m, a0, d1);
        a0 += 2u;
    }

    a0 = 0x628600u;                                /* 0x006D60 lea.l $628600.l, a0 */
    a1 = 0x624600u;                                /* 0x006D66 lea.l $624600.l, a1 */
    d0 = 0xFFu;                                    /* 0x006D6C move.w #$ff, d0 */
    d1 = 0x80u;                                    /* 0x006D70 move.w #$80, d1 */
    d2 = 0u;                                       /* 0x006D74 move.w #$0, d2 */
    for (i = 0; i < 256u; i++) {                   /* 0x006D78..0x006D7C move.w d1,(a0)+ / d2,(a1)+ / dbra */
        wr16(m, a0, d1);
        a0 += 2u;
        wr16(m, a1, d2);
        a1 += 2u;
    }

    wr16(m, a5 - 0x7EFau, d2);                    /* 0x006D80 move.w d2,-$7efa(a5) */
    wr16(m, a5 - 0x7EF6u, d2);                    /* 0x006D84 move.w d2,-$7ef6(a5) */
    wr16(m, a5 - 0x7ED2u, d2);                    /* 0x006D88 move.w d2,-$7ed2(a5) */
    wr16(m, a5 - 0x7ECEu, d2);                    /* 0x006D8C move.w d2,-$7ece(a5) */

    d0 = rd32(m, r->a[7] + 0u);                    /* 0x006D90 movem.l (a7)+, d0-d2/a0-a1 */
    d1 = rd32(m, r->a[7] + 4u);
    d2 = rd32(m, r->a[7] + 8u);
    a0 = rd32(m, r->a[7] + 12u);
    a1 = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                             /* the rts pops the caller's PC */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->a[0] = a0; r->a[1] = a1;
    return 0;
}
