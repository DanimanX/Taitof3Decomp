/* ROM 0x04BC7A: fire the object's per-frame handler through the function
 * pointer at $60(a4).  The vector at $18(a4) is stored as two words ($48/$4a),
 * so it comes back sign-extended.  D3 = $46(a4), D4.b = $44(a4), D5 = $34(a4),
 * A0 = $40(a4).  The result D0/D1 is stored back at $24/$26(a4); a D1.w below
 * $ff48 clears the object's state word (cull).
 *
 *   04BC7A movem.w $48(a4),d0-d1
 *   04BC80 move.w $46(a4),d3 ; move.b $44(a4),d4 ; move.w $34(a4),d5
 *   04BC8C movea.l $40(a4),a0 ; movea.l $60(a4),a1 ; jsr (a1)
 *   04BC96 movem.w d0-d1,$24(a4)
 *   04BC9C cmpi.w #$ff48,d1 ; bge ; 04BCA2 clr.w (a4) ; rts
 *
 * The listing shows the only dispatch target, 0x02A9D4 (translated). */
#include "gl_auto.h"

int Gl_04BC7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0048u); /* 0x04BC7A movem.w $48(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x004Au);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u)); /* 0x04BC80 move.w $46(a4),d3 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x0044u); /* 0x04BC84 move.b $44(a4),d4 */
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x0034u)); /* 0x04BC88 move.w $34(a4),d5 */
    r->a[0] = rd32(m, a4 + 0x0040u);                /* 0x04BC8C movea.l $40(a4),a0 */
    r->a[1] = rd32(m, a4 + 0x0060u);                /* 0x04BC90 movea.l $60(a4),a1 */

    if (r->a[1] != 0x0002A9D4u) {                   /* 0x04BC94 jsr (a1) */
        return -1;                                  /* dispatch target not translated */
    }
    push_long(m, r, 0x04BC96u);
    if (Gl_02A9D4(m, r) < 0) {
        return -1;
    }

    wr16(m, a4 + 0x0024u, (uint16_t)r->d[0]);       /* 0x04BC96 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x0026u, (uint16_t)r->d[1]);
    if ((int16_t)(uint16_t)r->d[1] < (int16_t)0xFF48) { /* 0x04BC9C cmpi.w #$ff48,d1 ; bge.b */
        wr16(m, a4, 0u);                            /* 0x04BCA2 clr.w (a4) */
    }
    r->a[7] += 4u;                                  /* 0x04BCA4 rts */
    return 0;
}
