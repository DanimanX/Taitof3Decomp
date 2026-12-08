/* ROM 0x05F4C6: draw the four gun/shield sprite parts of the object at A4
 * (two entries each at 0x0C2BEC, 0x0C2BF2, 0x0C2BFE, 0x0C2C0A, 0x0C2C16) and
 * latch the first part's D0/D1 size into A4+0x24/0x26 and D4.b into A4+0x44. */
#include "gl_auto.h"

int Gl_05F4C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x05F4C6 move.l $8(a4),d0 ; 0x05F4CA move.l $c(a4),d1 ;
     * 0x05F4CE move.w $a0(a4),d3 ; 0x05F4D2 lea $c2bec.l,a0 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0xA0u);
    r->a[0] = 0x000C2BECu;
    push_long(m, r, 0x05F4DEu);                         /* 0x05F4D8 jsr 0x2D904 */
    if (Gl_02D904(m, r) < 0) {
        return -1;
    }
    r->d[4] = (r->d[4] & 0xFFFF0000u) | ((uint16_t)r->d[4] & 0x00FFu); /* 0x05F4DE andi.w #$ff,d4 */
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);             /* 0x05F4E2 move.w d4,$44(a4) */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);             /* 0x05F4E6 move.w d0,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);             /* 0x05F4EA move.w d1,$26(a4) */

    /* 0x05F4EE part at 0x0C2BEC through 0x2BB74 (no 0x2D904) */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    r->d[5] = 0u;                                       /* 0x05F4FE moveq #0,d5 */
    r->a[0] = 0x000C2BECu;
    push_long(m, r, 0x05F50Cu);                         /* 0x05F506 jsr 0x2BB74 */
    if (Gl_02BB74(m, r) < 0) {
        return -1;
    }

    /* 0x05F50C part at 0x0C2BF2: init 0x2DB44(id = A4+0x282) then 0x2BC88 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0xA0u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x282u);
    r->a[0] = 0x000C2BF2u;
    push_long(m, r, 0x05F528u);                         /* 0x05F522 jsr 0x2DB44 */
    if (Gl_02DB44(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    r->a[0] = 0x000C2BF2u;
    push_long(m, r, 0x05F544u);                         /* 0x05F53E jsr 0x2BC88 */
    if (Gl_02BC88(m, r) < 0) {
        return -1;
    }

    /* 0x05F544 part at 0x0C2BFE */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0xA0u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x284u);
    r->a[0] = 0x000C2BFEu;
    push_long(m, r, 0x05F560u);                         /* 0x05F55A jsr 0x2DB44 */
    if (Gl_02DB44(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    r->a[0] = 0x000C2BFEu;
    push_long(m, r, 0x05F57Cu);                         /* 0x05F576 jsr 0x2BC88 */
    if (Gl_02BC88(m, r) < 0) {
        return -1;
    }

    /* 0x05F57C part at 0x0C2C0A */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0xA0u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x280u);
    r->a[0] = 0x000C2C0Au;
    push_long(m, r, 0x05F598u);                         /* 0x05F592 jsr 0x2DB44 */
    if (Gl_02DB44(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    r->a[0] = 0x000C2C0Au;
    push_long(m, r, 0x05F5B4u);                         /* 0x05F5AE jsr 0x2BC88 */
    if (Gl_02BC88(m, r) < 0) {
        return -1;
    }

    /* 0x05F5B4 part at 0x0C2C16 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0xA0u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x286u);
    r->a[0] = 0x000C2C16u;
    push_long(m, r, 0x05F5D0u);                         /* 0x05F5CA jsr 0x2DB44 */
    if (Gl_02DB44(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    r->a[0] = 0x000C2C16u;
    push_long(m, r, 0x05F5ECu);                         /* 0x05F5E6 jsr 0x2BC88 */
    if (Gl_02BC88(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                      /* 0x05F5EC rts */
    return 0;
}
