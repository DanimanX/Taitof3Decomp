/* ROM 0x000CAC: unpack DIP switch bytes from 0x4079E8 via 0x000F0C into game configuration RAM 0x407967..0x4079D8 and 0x40653C. */
#include "pb_auto.h"

/* ROM 0x000F0C: return 0 if stack arg is 0, else 0xFFFFFFFF (-1). */
static int sub_000F0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    if (rd32(m, sp + 4u) == 0u) {                   /* 0x000F0C..0x000F10 tst.l $4(a7) ; bne.b $f16 */
        r->d[0] = 0u;                               /* 0x000F12 moveq #$0, d0 */
    } else {
        r->d[0] = 0xFFFFFFFFu;                      /* 0x000F16 moveq #$ff, d0 */
    }
    r->a[7] = sp + 4u;                              /* 0x000F18 rts */
    return 0;
}

int Pb_000CAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a2 = 0x004079E8u;                      /* 0x000CB0 movea.l #$4079e8, a2 */
    uint32_t a3 = 0x00000F0Cu;                      /* 0x000CB6 movea.l #$f0c, a3 */
    uint32_t a4 = 0x0040796Au;                      /* 0x000CBC movea.l #$40796a, a4 */
    uint32_t a0 = r->a[0];
    uint32_t d0, d1;

    r->a[7] = save_sp;                              /* 0x000CAC movem.l a2-a4, -(a7) */
    wr32(m, save_sp + 0u, r->a[2]);
    wr32(m, save_sp + 4u, r->a[3]);
    wr32(m, save_sp + 8u, r->a[4]);

    d0 = (rd8(m, a2 + 0x0Bu) >> 2) & 0x07u;         /* 0x000CC2 bfextu $a(a2){11:3}, d0 */
    if (d0 == 0u) {                                 /* 0x000CC8..0x000CCA tst.l d0 ; bne.b $cd2 */
        wr8(m, a4, 1u);                             /* 0x000CCC move.b #$1, (a4) */
    } else {
        wr8(m, a4, 0u);                             /* 0x000CD2 clr.b (a4) */
    }

    d1 = rd8(m, a4);                                /* 0x000CD4..0x000CD6 moveq #$0, d1 ; move.b (a4), d1 */
    d0 = 1u;                                        /* 0x000CD8 moveq #$1, d0 */
    d0 = set_word(d0, (uint16_t)(1u << (d1 & 0x3Fu))); /* 0x000CDA lsl.w d1, d0 */
    wr16(m, 0x00407976u, (uint16_t)d0);             /* 0x000CDC move.w d0, $407976.l */

    d0 = ((rd8(m, a2 + 0x0Au) & 0x80u) != 0u) ? 1u : 0u; /* 0x000CE2..0x000CEC moveq #$0,d0 ; btst #$7,$a(a2) ; sne d0 ; neg.b d0 */
    push_long(m, r, d0);                            /* 0x000CEE move.l d0, -(a7) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[4] = a4;
    push_long(m, r, 0x00000CF2u);                   /* 0x000CF0 jsr (a3) */
    sub_000F0C(m, r);
    d0 = r->d[0];
    wr16(m, 0x004079D8u, (uint16_t)d0);             /* 0x000CF2 move.w d0, $4079d8.l */

    d0 = ((rd8(m, a2 + 0x0Au) & 0x40u) != 0u) ? 1u : 0u; /* 0x000CF8..0x000D02 btst #$6,$a(a2) ; sne d0 ; neg.b d0 */
    push_long(m, r, d0);                            /* 0x000D04 move.l d0, -(a7) */
    r->d[0] = d0;
    push_long(m, r, 0x00000D08u);                   /* 0x000D06 jsr (a3) */
    sub_000F0C(m, r);
    d0 = r->d[0];
    wr8(m, 0x0040796Bu, (uint8_t)d0);               /* 0x000D08 move.b d0, $40796b.l */

    d0 = rd8(m, a2 + 0x0Bu) & 0x03u;                /* 0x000D0E bfextu $a(a2){14:2}, d0 */
    wr8(m, 0x0040796Cu, (uint8_t)d0);               /* 0x000D14 move.b d0, $40796c.l */

    d0 = ((rd8(m, a2 + 0x0Au) & 0x20u) != 0u) ? 1u : 0u; /* 0x000D1A..0x000D24 btst #$5,$a(a2) ; sne d0 ; neg.b d0 */
    push_long(m, r, d0);                            /* 0x000D26 move.l d0, -(a7) */
    r->d[0] = d0;
    push_long(m, r, 0x00000D2Au);                   /* 0x000D28 jsr (a3) */
    sub_000F0C(m, r);
    d0 = r->d[0];
    wr8(m, 0x0040796Eu, (uint8_t)d0);               /* 0x000D2A move.b d0, $40796e.l */

    d0 = rd8(m, a2 + 0x16u);                        /* 0x000D30..0x000D32 moveq #$0, d0 ; move.b $16(a2), d0 */
    push_long(m, r, d0);                            /* 0x000D36 move.l d0, -(a7) */
    r->d[0] = d0;
    push_long(m, r, 0x00000D3Au);                   /* 0x000D38 jsr (a3) */
    sub_000F0C(m, r);
    d0 = r->d[0];
    wr8(m, 0x0040796Du, (uint8_t)d0);               /* 0x000D3A move.b d0, $40796d.l */

    d0 = rd8(m, a2 + 0x14u);                        /* 0x000D40..0x000D42 moveq #$0, d0 ; move.b $14(a2), d0 */
    a0 = d0;                                        /* 0x000D46 movea.l d0, a0 */
    a0 = a0 + a0 + 1u;                              /* 0x000D48 lea.l $1(a0, a0.l), a0 */
    d0 = a0;                                        /* 0x000D4C move.l a0, d0 */
    wr16(m, 0x00407974u, (uint16_t)d0);             /* 0x000D4E move.w d0, $407974.l */

    d0 = rd8(m, a2 + 0x15u);                        /* 0x000D54..0x000D56 moveq #$0, d0 ; move.b $15(a2), d0 */
    push_long(m, r, d0);                            /* 0x000D5A move.l d0, -(a7) */
    r->d[0] = d0;
    push_long(m, r, 0x00000D5Eu);                   /* 0x000D5C jsr (a3) */
    sub_000F0C(m, r);
    d0 = r->d[0];
    wr8(m, 0x0040796Fu, (uint8_t)d0);               /* 0x000D5E move.b d0, $40796f.l */

    a0 = (rd8(m, a2 + 0x0Cu) >> 4) & 0x0Fu;         /* 0x000D64..0x000D6A bfextu $c(a2){0:4}, d0 ; movea.l d0, a0 */
    d0 = rd8(m, a2 + 0x0Cu) & 0x0Fu;                /* 0x000D6C bfextu $c(a2){4:4}, d0 */
    a0 = a0 + d0 * 4u - 5u;                         /* 0x000D72 lea.l -$5(a0, d0.l * 4), a0 (ext 0cfb) */
    d0 = a0;                                        /* 0x000D76 move.l a0, d0 */
    wr8(m, 0x00407967u, (uint8_t)d0);               /* 0x000D78 move.b d0, $407967.l */

    a0 = (rd8(m, a2 + 0x0Du) >> 4) & 0x0Fu;         /* 0x000D7E..0x000D84 bfextu $c(a2){8:4}, d0 ; movea.l d0, a0 */
    d0 = rd8(m, a2 + 0x0Du) & 0x0Fu;                /* 0x000D86 bfextu $c(a2){12:4}, d0 */
    a0 = a0 + d0 * 4u - 5u;                         /* 0x000D8C lea.l -$5(a0, d0.l * 4), a0 (ext 0cfb) */
    d0 = a0;                                        /* 0x000D90 move.l a0, d0 */
    wr8(m, 0x00407968u, (uint8_t)d0);               /* 0x000D92 move.b d0, $407968.l */

    d0 = rd8(m, a2 + 0x0Eu);                        /* 0x000D98..0x000D9A moveq #$0, d0 ; move.b $e(a2), d0 */
    wr16(m, 0x0040653Cu, (uint16_t)d0);             /* 0x000D9E move.w d0, $40653c.l */

    d0 = rd8(m, a2 + 0x17u);                        /* 0x000DA4..0x000DA6 moveq #$0, d0 ; move.b $17(a2), d0 */
    push_long(m, r, d0);                            /* 0x000DAA move.l d0, -(a7) */
    r->d[0] = d0;
    push_long(m, r, 0x00000DAEu);                   /* 0x000DAC jsr (a3) */
    sub_000F0C(m, r);
    d0 = r->d[0];
    r->a[7] += 0x18u;                               /* 0x000DAE lea.l $18(a7), a7 */
    wr8(m, 0x00407970u, (uint8_t)d0);               /* 0x000DB2 move.b d0, $407970.l */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[2] = rd32(m, save_sp + 0u);                /* 0x000DB8 movea.l (a7)+, a2 */
    r->a[3] = rd32(m, save_sp + 4u);                /* 0x000DBA movea.l (a7)+, a3 */
    r->a[4] = rd32(m, save_sp + 8u);                /* 0x000DBC movea.l (a7)+, a4 */
    r->a[7] = sp + 4u;                              /* 0x000DBE rts */
    return 0;
}
