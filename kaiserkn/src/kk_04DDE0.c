/* ROM 0x04DDE0: update falling/moving stage script object (A2), advance anim (0x04DAF6), draw (0x04DBA4), switch to 0x047AE0 when Y >= 0x100. */
#include "kk_auto.h"

int Kk_04DDE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6 = rd32(m, a2 - 8u);                                /* 0x04DDE0 movea.l -$8(a2),a6 */
    uint32_t d2, d3;
    uint16_t d7w;
    int32_t vel;
    int rc;

    r->a[6] = a6;
    r->a[4] = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)rd16(m, a2)); /* 0x04DDE4..0x04DDE6 */

    push_long(m, r, 0x0004DDECu);                                  /* 0x04DDE8 jsr $4dc7c(pc) */
    rc = Kk_04DC7C(m, r);
    if (rc != 0) return rc < 0 ? rc : 0;                           /* 1: the script went to a new handler, which has returned to our caller */

    r->d[2] = 0u;                                                  /* 0x04DDEC moveq #0,d2 */
    r->d[3] = 0u;                                                  /* 0x04DDEE moveq #0,d3 */
    r->d[4] = (uint32_t)rd16(m, a6 + 8u);                          /* 0x04DDF0..0x04DDF2 moveq #0,d4 ; move.w $8(a6),d4 */
    r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));              /* 0x04DDF6 move.w $a(a6),d5 */

    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04DDFA..0x04DE00 btst.b #0,$13a9(a5) ; bne.b $4de56 */
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 0x0Au));          /* 0x04DE56 move.w $a(a2),d2 */
        r->d[3] = set_word(r->d[3], rd16(m, a2 + 0x0Eu));          /* 0x04DE5A move.w $e(a2),d3 ; 0x04DE5E bra.b $4de4a */
    } else {
        /* 0x04DE02..0x04DE22 update X velocity and position */
        d7w = rd16(m, a2 + 0x12u);
        d7w = (uint16_t)(d7w + (uint16_t)((int16_t)(rd16(m, a2 + 0x16u) - d7w) >> 7));
        wr16(m, a2 + 0x12u, d7w);
        vel = (int32_t)(int16_t)d7w << 8;
        d2 = (uint32_t)(rd32(m, a2 + 0x0Au) + (uint32_t)vel);
        wr32(m, a2 + 0x0Au, d2);
        r->d[2] = (d2 >> 16) | (d2 << 16);

        /* 0x04DE24..0x04DE44 update Y velocity and position */
        d7w = rd16(m, a2 + 0x14u);
        d7w = (uint16_t)(d7w + (uint16_t)((int16_t)(rd16(m, a2 + 0x18u) - d7w) >> 7));
        wr16(m, a2 + 0x14u, d7w);
        vel = (int32_t)(int16_t)d7w << 8;
        r->d[7] = (uint32_t)vel;
        d3 = (uint32_t)(rd32(m, a2 + 0x0Eu) + (uint32_t)vel);
        wr32(m, a2 + 0x0Eu, d3);
        r->d[3] = (d3 >> 16) | (d3 << 16);

        push_long(m, r, 0x0004DE4Au);                              /* 0x04DE46 jsr $4daf6(pc) */
        rc = Kk_04DAF6(m, r);
        if (rc < 0) return rc;
    }

    push_long(m, r, 0x0004DE4Eu);                                  /* 0x04DE4A jsr $4dba4(pc) */
    rc = Kk_04DBA4(m, r);
    if (rc < 0) return rc;

    if ((uint16_t)(r->d[3] & 0xFFFFu) >= 0x0100u) {                /* 0x04DE4E..0x04DE52 cmpi.w #$100,d3 ; bcc.b $4de60 */
        wr32(m, a2 - 0x0Cu, 0x00047AE0u);                          /* 0x04DE60 move.l #$47ae0,-$c(a2) */
        r->pc = rd32(m, r->a[7]); r->a[7] += 4u;  /* 0x04DE68 rts */
        return 0;
    }
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;  /* 0x04DE54 rts */
    return 0;
}
