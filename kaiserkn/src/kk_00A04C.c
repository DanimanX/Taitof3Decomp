/* ROM 0x00A04C: remap 24-bit RGB in D0 through ROM gamma table 0x00A0BE into A5+0x27E4..0x27EA and pack 16-bit F3 color via Kk_009DE0. */
#include "kk_auto.h"

int Kk_00A04C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x0000A0BEu;                                     /* 0x00A068 lea.l $a0be(pc),a0 */
    uint32_t d0 = (r->d[0] & 0x00FF0000u) >> 16;                   /* 0x00A052..0x00A064 andi.l #$ff0000,d0 ; swap d0 */
    uint32_t d1 = (r->d[0] & 0x0000FF00u) >> 8;                    /* 0x00A04E..0x00A066 move.l d0,d1 ; andi.l #$ff00,d1 ; lsr.w #$8,d1 */
    uint32_t d2 = r->d[0] & 0x000000FFu;                           /* 0x00A050..0x00A05E move.l d0,d2 ; andi.l #$ff,d2 */
    int rc;

    push_long(m, r, r->d[3]);                                      /* 0x00A04C move.l d3,-(a7) */

    d0 = (uint32_t)rd8(m, a0 + (uint32_t)(int16_t)d0);             /* 0x00A06C..0x00A078 move.b (a0,d0.w),d0 ; andi.w #$ff,d0 */
    d1 = (uint32_t)rd8(m, a0 + (uint32_t)(int16_t)d1);             /* 0x00A070..0x00A07C move.b (a0,d1.w),d1 ; andi.w #$ff,d1 */
    d2 = (uint32_t)rd8(m, a0 + (uint32_t)(int16_t)d2);             /* 0x00A074..0x00A080 move.b (a0,d2.w),d2 ; andi.w #$ff,d2 */

    wr16(m, a5 + 0x27E4u, (uint16_t)d0);                           /* 0x00A084 move.w d0,$27e4(a5) */
    wr16(m, a5 + 0x27E6u, (uint16_t)d1);                           /* 0x00A088 move.w d1,$27e6(a5) */
    wr16(m, a5 + 0x27E8u, (uint16_t)d2);                           /* 0x00A08C move.w d2,$27e8(a5) */
    wr16(m, a5 + 0x27EAu, 0u);                                     /* 0x00A090 move.w #$0,$27ea(a5) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    push_long(m, r, 0x0000A09Au);                                  /* 0x00A096 jsr $9de0(pc) */
    rc = Kk_009DE0(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[3] = rd32(m, r->a[7]);                                    /* 0x00A09A move.l (a7)+,d3 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x00A09C rts */
    return 0;
}
